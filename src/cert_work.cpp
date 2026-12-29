// The certification tools' work, written from the console's binary.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cert_work.h"
#include "menu.h"
#include "storage.h"
#include "soundtrack_db.h"
#include "accounts.h"
#include "cache_partitions.h"
#include "variables.h"
#include <xboxkrnl/xboxkrnl.h>
#include <xsystem.h>

namespace {

const DWORD kXdkFileLimit = 0x1000;
const DWORD kUserSize = 0x70;       // one Xbox Live account
const DWORD kSignatureOffset = 0x24;
const DWORD kSignatureSize = 0x48;  // the part of it that is searched for
}  // namespace


namespace {

// The Japanese word for "memory" and the characters 1, 2 and 3, so that names
// are not all ASCII.
const wchar_t kTestName[] = L"\x0E01\x30E1\x30E2\x30EA\x0001\x0002\x0003";

}  // namespace

CCertTools* CCertTools::Get()
{
    if (!g_certTools) {
        void* memory = xs_new(sizeof(CCertTools));
        if (memory)
            static_cast<CCertTools*>(memory)->m_utilityMounted = FALSE;
        g_certTools = static_cast<CCertTools*>(memory);
    }
    return g_certTools;
}

HRESULT CCertTools::RemoveSoundtracksAndNicknames()
{
    const HRESULT nickname = HardDisk()->RemoveNicknames();
    const HRESULT soundtracks = HardDisk()->RemoveSoundtracks();
    return (nickname < 0 || soundtracks < 0) ? E_FAIL : S_OK;
}

HRESULT CCertTools::RemoveSoundtracks() { return HardDisk()->RemoveSoundtracks(); }

// Makes empty saved games for a title until the disk is full, the user cancels
// or there are 4096.
HRESULT CCertTools::ConsumeSaveSlots(const char* name)
{
    if (!name)
        return E_INVALIDARG;
    char path[0x104] = {};
    _snprintf(path, 0x103, "%c:\\%s", 'V', name);
    CreateDirectoryA(path, nullptr);
    for (DWORD i = 0; HardDisk()->Cancelled() != 1;) {
        _snprintf(path, 0x103, "%c:\\%s\\%s%d.xdk", 'V', name, "xdk_entry_", i);
        if (HardDisk()->CreateEmpty(path) == ERROR_DISK_FULL)
            break;
        if (++i >= kXdkFileLimit)
            break;
    }
    return S_OK;
}

HRESULT CCertTools::ClearUtilityDrive(int choice)
{
    ForgetCachePartition(choice);
    return S_OK;
}

// Fills `blocks` blocks, or all that are free, in c:\devkit.
HRESULT CCertTools::FillBlocks(DWORD blocks)
{
    if (!blocks)
        return S_OK;
    const DWORD free_ = HardDisk()->FreeBlocks();
    if (!free_)
        return S_OK;
    if (blocks > free_)
        blocks = free_;
    char* path = static_cast<char*>(xs_new(11));
    if (!path)
        return E_OUTOFMEMORY;
    memset(path, 0, 11);
    _snprintf(path, 10, "%hs\\", "c:\\devkit");
    HardDisk()->Fill(path, blocks);
    free(path);
    return S_OK;
}

HRESULT CCertTools::CreateSoundtrack()
{
    if (!OpenSoundtrackDatabase())
        return E_FAIL;
    int id = 0;
    AddSoundtrack(kTestName, &id);
    CloseSoundtrackDatabase();
    return S_OK;
}

HRESULT CCertTools::SetNickname()
{
    return XSetNicknameW(kTestName, TRUE) ? S_OK : E_FAIL;
}

HRESULT CCertTools::CreateSavedGame(char* titleId)
{
    if (!titleId)
        return E_INVALIDARG;
    char path[0x105] = {};
    _snprintf(path, 0x104, "%hc:\\%hs", 'V', titleId);
    CreateDirectoryA(path, nullptr);

    HardDisk()->MountTitle(titleId);
    memset(path, 0, sizeof(path));
    XCreateSaveGame("U:\\", kTestName, OPEN_ALWAYS, 0, path, 0x104);
    HardDisk()->UnmountTitle();
    return S_OK;
}

int __stdcall CCertTools::Cancelled(void* popup)
{
    return *reinterpret_cast<int*>(static_cast<BYTE*>(popup) + 0x74) != 0;
}

HRESULT CCertTools::FragmentFolders(void* progress)
{
    if (!m_utilityMounted) {
        m_utilityMounted = XMountUtilityDrive(TRUE);
        if (!m_utilityMounted)
            return E_FAIL;
    }
    HardDisk()->SetCancelCheck(Cancelled, progress);
    HardDisk()->FragmentStart();
    HardDisk()->FragmentFolder("c:\\tdata");
    HardDisk()->FragmentFolder("c:\\udata");
    HardDisk()->DeleteTree("c:\\devkit\\xdk_frag_files");
    HardDisk()->SetCancelCheck(nullptr, nullptr);
    return S_OK;
}

HRESULT CCertTools::NameMemoryUnits()
{
    for (int i = 0; i < kMemoryUnits; ++i) {
        if (MemoryUnits()[i].m_mounted)
            MemoryUnits()[i].SetName(kTestName);
    }
    return S_OK;
}

// Appends a line for each file under `directory` to `listing`.
void CCertTools::ListFiles(const char* directory, const char* listing, int partition)
{
    if (!directory || !listing)
        return;
    char pattern[0x104] = {};
    _snprintf(pattern, 0x103, "%s\\*", directory);
    WIN32_FIND_DATAA found = {};
    const HANDLE search = FindFirstFileA(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) {
        GetLastError();
        return;
    }
    do {
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            char child[0x104] = {};
            _snprintf(child, 0x103, "%s\\%s", directory, found.cFileName);
            ListFiles(child, listing, partition);
        } else {
            const HANDLE file = CreateFileA(listing, GENERIC_WRITE, 0, nullptr, OPEN_ALWAYS,
                                            FILE_ATTRIBUTE_NORMAL, nullptr);
            if (file != INVALID_HANDLE_VALUE) {
                char line[0x104] = {};
                SYSTEMTIME time = {};
                FileTimeToSystemTime(&found.ftLastWriteTime, &time);
                _snprintf(line, 0x103,
                          "Partition: %2d   %02d/%02d/%d   %02d:%02d/%02d   %10d   %s\\%s\r\n",
                          partition, time.wMonth, time.wDay, time.wYear, time.wHour, time.wMinute,
                          time.wSecond, found.nFileSizeLow, directory + 2, found.cFileName);
                if (SetFilePointer(file, 0, nullptr, FILE_END) != 0xFFFFFFFF) {
                    DWORD written = 0;
                    WriteFile(file, line, strlen(line), &written, nullptr);
                }
                CloseHandle(file);
            }
        }
    } while (FindNextFileA(search, &found) && HardDisk()->Cancelled() != 1);
    FindClose(search);
}

// Every file on the hard disk's data and cache partitions and on the memory
// units, listed in c:\devkit\xbox_all_files.xdk.
HRESULT CCertTools::ListAllFiles()
{
    const char* listing = "c:\\devkit\\xbox_all_files.xdk";
    if (!DeleteFileA(listing))
        GetLastError();

    char drive[3] = {};
    sprintf(drive, "%c:", 'W');
    const DWORD cached = HalDiskCachePartitionCount;
    for (DWORD partition = 1; partition < 3 + cached; ++partition) {
        char device[0x104] = {};
        _snprintf(device, 0x103, "%s%d", "\\Device\\Harddisk0\\Partition", partition);
        HardDisk()->Map('W', device);
        ListFiles(drive, listing, partition);
        HardDisk()->Unmap('W');
    }

    for (int i = 0; i < kMemoryUnits; ++i) {
        if (MemoryUnits()[i].m_mounted) {
            char root[0x104] = {};
            _snprintf(root, 0x103, "%c:", MemoryUnits()[i].m_letter);
            ListFiles(root, listing, i + 6);
        }
    }
    return S_OK;
}

// Looks for a reserved folder name, one starting with '$'. `pattern` names the directory
// to start at.
HRESULT CCertTools::SearchForReserved(const char* pattern, int* found, char* where)
{
    char path[0x104];
    const char* format = pattern[strlen(pattern) - 1] == '\\' ? "%hs*.*" : "%hs\\*.*";
    _snprintf(path, 0x104, format, pattern);

    WIN32_FIND_DATAA entry = {};
    const HANDLE search = FindFirstFileA(path, &entry);
    if (search == INVALID_HANDLE_VALUE)
        return (GetLastError() == ERROR_FILE_NOT_FOUND || GetLastError() == ERROR_PATH_NOT_FOUND)
                   ? S_OK
                   : E_FAIL;
    do {
        if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (entry.cFileName[0] == '$') {
                *found = 1;
                strcpy(where, entry.cFileName);
                break;
            }
            // The next directory takes the place of the "*.*".
            char* name = strrchr(path, '\\') + 1;
            strncpy(name, entry.cFileName, 0x104 - strlen(path));
            SearchForReserved(path, found, where);
        }
    } while (FindNextFileA(search, &entry));
    FindClose(search);
    return S_OK;
}

HRESULT CCertTools::FindReservedFolder(char* titleId, int* found, char* where)
{
    if (!titleId || !found || !where)
        return E_INVALIDARG;
    *found = 0;
    *where = 0;
    char path[0x104];
    _snprintf(path, 0x104, "c:\\tdata\\%hs", titleId);
    return SearchForReserved(path, found, where);
}

// Looks in every file under `directory` for the signature of one of `users`.
HRESULT CCertTools::SearchForSignature(const BYTE* users, DWORD count, const char* directory,
                                       int* found, char* where, DWORD* user)
{
    static char pattern[0x104];
    static BYTE buffer[0x2d0];

    *found = 0;
    *where = 0;
    *user = 0;
    WIN32_FIND_DATAA entry = {};
    _snprintf(pattern, 0x104, "%hs\\*.*", directory);
    const HANDLE search = FindFirstFileA(pattern, &entry);
    if (search == INVALID_HANDLE_VALUE)
        return (GetLastError() == ERROR_PATH_NOT_FOUND || GetLastError() == ERROR_FILE_NOT_FOUND)
                   ? S_OK
                   : E_FAIL;
    do {
        char path[0x104];
        _snprintf(path, 0x104, "%hs\\%hs", directory, entry.cFileName);
        if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            SearchForSignature(users, count, path, found, where, user);
            continue;
        }
        const HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr,
                                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE)
            continue;
        memset(buffer, 0, sizeof(buffer));
        // The end of each block is kept for a signature that spans two.
        DWORD kept = 0;
        do {
            DWORD read = 0;
            if (!ReadFile(file, buffer + kept, sizeof(buffer) - kept, &read, nullptr) || !read)
                break;
            BYTE* at = buffer;
            for (DWORD i = 0; i < count; ++i) {
                at = buffer;
                for (DWORD position = 0;
                     position < read && kept - position + read >= kSignatureSize;
                     ++position, ++at) {
                    if (!memcmp(at, users + i * kUserSize + kSignatureOffset, kSignatureSize)) {
                        *found = 1;
                        strcpy(where, path);
                        *user = i;
                        break;
                    }
                }
                if (*found)
                    break;
            }
            if (!*found) {
                memmove(buffer, at, kSignatureSize - 1);
                kept = kSignatureSize - 1;
            }
        } while (!*found);
        CloseHandle(file);
    } while (FindNextFileA(search, &entry) && !*found);
    FindClose(search);
    return S_OK;
}

// Looks for any account's signature in a title's saved data: the hard disk,
// the title's cache partition and the memory units. `where` gets a drive
// letter, T, U and Z naming the hard disk's folders.
HRESULT CCertTools::FindUserSignature(char* titleId, int* found, BYTE* user, char* where)
{
    if (!titleId || !found || !user || !where)
        return E_INVALIDARG;

    BYTE users[16 * kUserSize] = {};
    DWORD count = 0;
    HRESULT hr = ReadUsersOnDisk(users, &count);
    if (FAILED(hr))
        return hr;
    for (DWORD port = 0; port < 4; ++port) {
        for (DWORD slot = 0; slot < 2; ++slot) {
            int present = 0;
            if (SUCCEEDED(ReadUserOnUnit(port, slot, users + count * kUserSize, &present)) &&
                present)
                ++count;
        }
    }
    if (!count)
        return S_OK;

    DWORD index = 0;
    char path[0x104];
    const struct {
        const char* device;
        char letter;
    } folders[] = {{"\\Device\\Harddisk0\\partition1\\tdata", 'T'},
                   {"\\Device\\Harddisk0\\partition1\\udata", 'U'}};
    for (const auto& folder : folders) {
        _snprintf(path, 0x104, "%hs\\%hs", folder.device, titleId);
        if (HardDisk()->Map('W', path) != 0)
            continue;
        hr = SearchForSignature(users, count, "W:", found, where, &index);
        HardDisk()->Unmap('W');
        if (FAILED(hr))
            return hr;
        if (*found) {
            memcpy(user, users + index * kUserSize, kUserSize);
            *where = folder.letter;
            return S_OK;
        }
    }

    // The cache partition is mounted by taking on the title's id.
    char* end = nullptr;
    const DWORD id = strtol(titleId, &end, 10);
    if (HasCachePartition(ReadCachePartitions, id)) {
        BYTE** certificate = reinterpret_cast<BYTE**>(0x10118);
        DWORD* own = reinterpret_cast<DWORD*>(*certificate + 8);
        const DWORD old = *own;
        *own = id;
        const BOOL mounted = XMountUtilityDrive(FALSE);
        *own = old;
        if (!mounted)
            return E_FAIL;
        hr = SearchForSignature(users, count, "Z:", found, where, &index);
        if (FAILED(hr))
            return hr;
        if (*found) {
            memcpy(user, users + index * kUserSize, kUserSize);
            *where = 'Z';
            return S_OK;
        }
    }

    for (int i = 0; i < kMemoryUnits; ++i) {
        if (!MemoryUnits()[i].m_mounted)
            continue;
        _snprintf(path, 0x104, "%c:\\%hs", MemoryUnits()[i].m_letter, titleId);
        hr = SearchForSignature(users, count, path, found, where, &index);
        if (FAILED(hr))
            return hr;
        if (*found) {
            memcpy(user, users + index * kUserSize, kUserSize);
            *where = MemoryUnits()[i].m_letter;
            return S_OK;
        }
    }
    return S_OK;
}

// Deletes the files under `directory` whose names end in `suffix`.
HRESULT __stdcall CCertTools::DeleteBySuffix(const char* directory, const char* suffix)
{
    if (!directory || !suffix)
        return E_INVALIDARG;
    char path[0x105] = {};
    _snprintf(path, 0x103, "%s\\*.*", directory);

    HRESULT result = S_OK;
    WIN32_FIND_DATAA entry = {};
    const HANDLE search = FindFirstFileA(path, &entry);
    if (search == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_NOT_FOUND ? S_OK : E_FAIL;
    do {
        if (entry.cFileName[0] == '.')
            continue;
        if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            memset(path, 0, sizeof(path));
            _snprintf(path, 0x103, "%s\\%s", directory, entry.cFileName);
            DeleteBySuffix(path, suffix);
        } else {
            const char* match = strstr(entry.cFileName, suffix);
            if (match && match == entry.cFileName + strlen(entry.cFileName) - strlen(suffix)) {
                memset(path, 0, sizeof(path));
                _snprintf(path, 0x103, "%s\\%s", directory, entry.cFileName);
                DeleteFileA(path);
            }
        }
    } while (FindNextFileA(search, &entry) && HardDisk()->Cancelled() != 1);
    FindClose(search);
    return result;
}

// Removes the files the other commands made, under `directory` or everywhere.
HRESULT CCertTools::DeleteCertFiles(const char* directory)
{
    if (directory) {
        DeleteBySuffix(directory, ".xdk");
        return S_OK;
    }
    DeleteBySuffix("c:", ".xdk");
    for (int i = 0; i < kMemoryUnits; ++i) {
        if (MemoryUnits()[i].m_mounted) {
            char root[3];
            sprintf(root, "%c:", MemoryUnits()[i].m_letter);
            root[2] = 0;
            DeleteBySuffix(root, ".xdk");
        }
    }
    return S_OK;
}
