// The soundtrack database. Written from the console's binary.
//
// The file is made of 512-byte sectors: the header, then one for each of up to
// 100 soundtracks, then the blocks listing their songs, six to a block. Each
// soundtrack's song files are in a folder of T:\MUSIC named by its number.
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "soundtrack_db.h"

namespace {

const DWORD kSectorSize = 512;
const DWORD kMaxSoundtracks = 100;
const DWORD kSoundtrackMagic = 0x21371;
const DWORD kSongBlockMagic = 0x31073;
const DWORD kSongsPerBlock = 6;
const DWORD kNewDatabaseSize = 0xCA00;  // the header and 100 soundtracks

const char kFolder[] = "T:\\MUSIC\\";
const char kDatabase[] = "T:\\MUSIC\\ST.DB";

struct Header {
    DWORD version;
    DWORD count;
    DWORD nextId;
    DWORD ids[kMaxSoundtracks];  // in the order of their sectors
    DWORD unused;
};

struct Record {
    DWORD magic;
    DWORD id;
    DWORD songCount;
    DWORD blocks[85];
    wchar_t name[32];
};

struct SongBlock {
    DWORD magic;
    DWORD soundtrack;
    DWORD index;
    DWORD songCount;
};

static_assert(sizeof(Header) == 0x1A0);
static_assert(sizeof(Record) == 0x1A0);

// The open file, a copy of its header, and the sector last read or written.
struct Database {
    HANDLE file;
    Header header;
    union {
        BYTE sector[kSectorSize];
        DWORD magic;
        Header asHeader;
        Record record;
        SongBlock songs;
    };
};

static_assert(sizeof(Database) == 0x3A4);

}  // namespace


static Database g_soundtrackDatabase;
static Database& Db() { return g_soundtrackDatabase; }

void __stdcall CopyTruncated(wchar_t* to, const wchar_t* from, size_t count);
BOOL __stdcall ReadSector(DWORD magic);
BOOL WriteSector();
BOOL WriteHeader();
DWORD __stdcall FindSoundtrack(DWORD id);

void __stdcall CopyTruncated(wchar_t* to, const wchar_t* from, size_t count)
{
    wcsncpy(to, from, count);
    to[count - 1] = 0;
}

static void Seek(DWORD sector)
{
    SetFilePointer(Db().file, sector * kSectorSize, nullptr, FILE_BEGIN);
}

// Back over the sectors just read, to write there.
static void SeekBack(LONG sectors)
{
    SetFilePointer(Db().file, -sectors * static_cast<LONG>(kSectorSize), nullptr, FILE_CURRENT);
}

// Reads a sector and, unless `magic` is 0, checks what kind it is.
BOOL __stdcall ReadSector(DWORD magic)
{
    DWORD read = 0;
    if (!ReadFile(Db().file, Db().sector, kSectorSize, &read, nullptr) || read != kSectorSize)
        return FALSE;
    return magic == 0 || Db().magic == magic;
}

BOOL WriteSector()
{
    DWORD written = 0;
    return WriteFile(Db().file, Db().sector, kSectorSize, &written, nullptr) &&
           written == kSectorSize;
}

BOOL WriteHeader()
{
    Db().asHeader = Db().header;
    Seek(0);
    return WriteSector();
}

static void Discard()
{
    CloseHandle(Db().file);
    Db().file = INVALID_HANDLE_VALUE;
}

static HANDLE OpenFile(DWORD disposition)
{
    return CreateFileA(kDatabase, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                       disposition, FILE_ATTRIBUTE_NORMAL, nullptr);
}

int OpenSoundtrackDatabase()
{
    memset(&g_soundtrackDatabase, 0, sizeof(Database));
    CreateDirectoryA(kFolder, nullptr);

    Db().file = OpenFile(OPEN_EXISTING);
    if (Db().file != INVALID_HANDLE_VALUE) {
        if (!ReadSector(0)) {
            Discard();
        } else {
            Db().header = Db().asHeader;
            if (Db().header.count > kMaxSoundtracks)
                Discard();
        }
        if (Db().file != INVALID_HANDLE_VALUE)
            return 1;
    }

    // Make one if the file is missing, then open it as above.
    if (GetLastError() == ERROR_FILE_NOT_FOUND) {
        Db().file = OpenFile(CREATE_ALWAYS);
        if (Db().file != INVALID_HANDLE_VALUE) {
            DWORD* blank = static_cast<DWORD*>(LocalAlloc(LMEM_ZEROINIT, kNewDatabaseSize));
            BOOL made = FALSE;
            if (blank) {
                blank[0] = 1;  // the version
                DWORD written = 0;
                made = WriteFile(Db().file, blank, kNewDatabaseSize, &written, nullptr) &&
                       written == kNewDatabaseSize;
                LocalFree(blank);
            }
            if (made) {
                CloseHandle(Db().file);
                return OpenSoundtrackDatabase();
            }
            Discard();
        }
    }
    return Db().file != INVALID_HANDLE_VALUE;
}

// The handle is left as it was, as in the original.
void CloseSoundtrackDatabase() { CloseHandle(Db().file); }

DWORD SoundtrackCount()
{
    if (Db().file == INVALID_HANDLE_VALUE) {
        SetLastError(ERROR_INVALID_HANDLE);
        return 0;
    }
    return Db().header.count;
}

BOOL __stdcall AddSoundtrack(const wchar_t* name, int* id)
{
    if (Db().file == INVALID_HANDLE_VALUE) {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    if (Db().header.count >= kMaxSoundtracks) {
        SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        return FALSE;
    }
    memset(&Db().record, 0, sizeof(Record));
    Db().record.id = Db().header.nextId++;
    *id = Db().record.id;
    Db().record.magic = kSoundtrackMagic;
    CopyTruncated(Db().record.name, name, 32);
    const DWORD index = Db().header.count++;
    Db().header.ids[index] = Db().record.id;
    Seek(index + 1);

    char folder[MAX_PATH];
    sprintf(folder, "%s%04x", kFolder, *id);
    if (!CreateDirectoryA(folder, nullptr) && GetLastError() != ERROR_ALREADY_EXISTS)
        return FALSE;
    return WriteSector() && WriteHeader();
}

// Where the soundtrack is, or kMaxSoundtracks. Entries past the count are
// looked at too, as in the original.
DWORD __stdcall FindSoundtrack(DWORD id)
{
    DWORD index = 0;
    while (index < kMaxSoundtracks && Db().header.ids[index] != id)
        ++index;
    return index;
}

// Empties the folder of a soundtrack's song files and removes it.
static BOOL RemoveSongs(UINT id)
{
    char path[MAX_PATH];
    sprintf(path, "%s%04x\\*.*", kFolder, id);
    BOOL removed = TRUE;
    WIN32_FIND_DATAA found;
    const HANDLE search = FindFirstFileA(path, &found);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                continue;
            sprintf(path, "%s%04x\\%s", kFolder, id, found.cFileName);
            if (!DeleteFileA(path)) {
                SetFileAttributesA(path, FILE_ATTRIBUTE_NORMAL);
                removed = DeleteFileA(path);
            }
        } while (FindNextFileA(search, &found));
        CloseHandle(search);
    }
    if (removed) {
        sprintf(path, "%s%04x", kFolder, id);
        removed = RemoveDirectoryA(path);
    }
    return removed;
}

BOOL __stdcall DeleteSoundtrack(UINT id)
{
    if (Db().file == INVALID_HANDLE_VALUE) {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    const DWORD index = FindSoundtrack(id);
    if (index == kMaxSoundtracks) {
        SetLastError(ERROR_INVALID_INDEX);
        return FALSE;
    }

    Seek(index + 1);
    BOOL ok = ReadSector(kSoundtrackMagic);
    if (!ok)
        return ok;
    const Record record = Db().record;

    // Mark its song blocks empty.
    for (DWORD song = 0, block = 0; song < record.songCount; song += kSongsPerBlock, ++block) {
        Seek(record.blocks[block] + kMaxSoundtracks + 1);
        ok = ReadSector(kSongBlockMagic);
        if (ok) {
            Db().songs.songCount = 0;
            SeekBack(1);
            ok = WriteSector();
        }
    }
    if (!ok)
        return ok;

    // Move the later soundtracks down a place.
    for (DWORD later = index + 1; ok && later < Db().header.count; ++later) {
        Db().header.ids[later - 1] = Db().header.ids[later];
        Seek(later + 1);
        ok = ReadSector(kSoundtrackMagic);
        if (ok) {
            SeekBack(2);
            ok = WriteSector();
        }
    }
    if (!ok)
        return ok;

    --Db().header.count;
    WriteHeader();
    return RemoveSongs(id);
}
