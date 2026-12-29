// The utility partition record. Written from the console's binary.
#include "cache_partitions.h"

#include <string.h>
#include <xboxkrnl/xboxkrnl.h>
#include <xsystem.h>

namespace {

const LONGLONG kRecordOffset = 0x800;

struct Record {
    DWORD signature;        // 000
    DWORD version;          // 004
    CachePartition entries[kCachePartitions];
    BYTE unused[4];         // 1f4
    DWORD trailer;          // 1f8
    BYTE padding[4];        // 1fc
};

static_assert(sizeof(Record) == 0x200);

bool IsValid(const Record& record)
{
    return record.signature == 0x97315286 && record.trailer == 0xAA550000 &&
           record.version == 2;
}

DWORD EntryCount()
{
    DWORD count = HalDiskCachePartitionCount;
    return count > kCachePartitions ? kCachePartitions : count;
}

LONG OpenDisk(HANDLE* disk)
{
    static const char path[] = "\\Device\\Harddisk0\\partition0";
    STRING name = {sizeof(path) - 1, sizeof(path), const_cast<PCHAR>(path)};
    OBJECT_ATTRIBUTES attributes = {nullptr, &name, 0x40};
    IO_STATUS_BLOCK status;
    return NtOpenFile(disk, 0xC0100000, &attributes, &status,
                      FILE_SHARE_READ | FILE_SHARE_WRITE, 0x10);
}

}  // namespace

extern "C" LONG __stdcall ReadCachePartitions(CachePartition* entries, DWORD size,
                                              DWORD* count)
{
    *count = 0;
    HANDLE disk;
    LONG result = OpenDisk(&disk);
    if (result < 0)
        return result;

    Record record;
    IO_STATUS_BLOCK status;
    LARGE_INTEGER at;
    at.QuadPart = kRecordOffset;
    result = NtReadFile(disk, nullptr, nullptr, nullptr, &status, &record, sizeof(record), &at);
    if (result >= 0) {
        if (!IsValid(record))
            memset(&record, 0, sizeof(record));
        for (DWORD i = 0; i < EntryCount(); ++i) {
            if (!record.entries[i].titleId)
                continue;
            if (entries && *count * sizeof(CachePartition) + sizeof(CachePartition) <= size)
                entries[*count] = record.entries[i];
            ++*count;
        }
    }
    NtClose(disk);
    return result;
}

extern "C" LONG __stdcall ForgetCachePartition(DWORD titleId)
{
    HANDLE disk;
    LONG result = OpenDisk(&disk);
    if (result < 0)
        return result;

    Record record;
    IO_STATUS_BLOCK status;
    LARGE_INTEGER at;
    at.QuadPart = kRecordOffset;
    result = NtReadFile(disk, nullptr, nullptr, nullptr, &status, &record, sizeof(record), &at);
    if (result >= 0 && IsValid(record)) {
        for (DWORD i = 0; i < EntryCount(); ++i) {
            if (record.entries[i].titleId == titleId) {
                record.entries[i].titleId = 0;
                record.entries[i].inUse = 0;
                break;
            }
        }
        NtWriteFile(disk, nullptr, nullptr, nullptr, &status, &record, sizeof(record), &at);
    }
    return NtClose(disk);
}
