// CStorage: the file work behind the certification commands, written from the
// console's binary.
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "menu.h"
#include "storage.h"
#include "save_list.h"
#include "vtables.h"
#include "soundtrack_db.h"
#include "variables.h"
#include "theme.h"
#include <xsystem.h>


namespace {

const DWORD kBlockShift = 14;               // 16 KB
const DWORD kBlocksPerFile = 0x3ffff;       // the largest fill file, under 4 GB
const int kSkipLimit = 0x1000;              // names already taken
const DWORD kFragmentFolderFiles = 2000;
const DWORD kMoveFlags = 0xb;               // replace, copy if needed, write through
const char kFragmentDirectory[] = "c:\\devkit\\xdk_frag_files";
const char kFillFile[] = "c:\\devkit\\xdk_frag_files\\xdk_fill_file.xdk";

struct Name {
    Name* next;
    char* text;
};

bool EndsInSlash(const char* path) { return path[strlen(path) - 1] == '\\'; }

// The languages a title's metadata is written for.
const wchar_t* const kLanguageTags[] = {L"[default]", L"[EN]", L"[JA]", L"[DE]",
                                        L"[IT]", L"[FR]", L"[ES]"};

const char kUserDevice[] = "\\Device\\Harddisk0\\partition1\\udata";

// Attributes copied from the source would keep the copy read-only.
void CopyWritable(const char* from, const char* to)
{
    if (CopyFileA(from, to, FALSE))
        SetFileAttributesA(to, FILE_ATTRIBUTE_NORMAL);
}

// A saved game's icon as the console reads it, an .xbx file, made from the
// skin's PNG: an XPR0 header and one DXT1 texture. The PNG's sides must be
// powers of two.
void WriteXbx(const char* from, const char* to)
{
    char path[MAX_PATH];
    AssetPath(from, path);
    IDirect3DTexture8* texture = nullptr;
    if (FAILED(D3DXCreateTextureFromFileExA(
            g_device, path, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0, D3DFMT_DXT1,
            static_cast<D3DPOOL>(0), D3DX_FILTER_NONE, D3DX_FILTER_NONE, 0, nullptr, nullptr,
            &texture)))
        return;
    D3DSURFACE_DESC level;
    D3DLOCKED_RECT locked;
    if (SUCCEEDED(texture->GetLevelDesc(0, &level)) &&
        SUCCEEDED(texture->LockRect(0, &locked, nullptr, D3DLOCK_READONLY))) {
        DWORD widthBits = 0, heightBits = 0;
        while ((1u << widthBits) < level.Width)
            ++widthBits;
        while ((1u << heightBits) < level.Height)
            ++heightBits;
        const DWORD size = level.Width * level.Height / 2;
        DWORD header[512];
        memset(header, 0xAD, sizeof(header));
        const DWORD start[] = {
            0x30525058,  // "XPR0"
            sizeof(header) + size, sizeof(header),
            // The texture: common, data, lock, format and size.
            0x00840001, 0, 0, 0x00010C2A | widthBits << 20 | heightBits << 24, 0,
            0xFFFFFFFF};  // no more resources
        memcpy(header, start, sizeof(start));
        const HANDLE file = CreateFileA(to, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                                        FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file != INVALID_HANDLE_VALUE) {
            DWORD written;
            WriteFile(file, header, sizeof(header), &written, nullptr);
            WriteFile(file, locked.pBits, size, &written, nullptr);
            CloseHandle(file);
        }
        texture->UnlockRect(0);
    }
    texture->Release();
}

// One of the two characters that make each test title's name differ.
wchar_t TestCharacter() { return static_cast<wchar_t>(rand() % 74 + '0'); }

}  // namespace

// Which fragment file comes next, up to 2000.



// Maps \??\<letter>: onto a device path.
DWORD CStorage::MapBody(char letter, const char* device)
{
    char link[20] = {};
    sprintf(link, "\\??\\%c:", letter);
    STRING from, to;
    RtlInitAnsiString(&from, link);
    RtlInitAnsiString(&to, device);
    return RtlNtStatusToDosError(IoCreateSymbolicLink(&from, &to));
}

DWORD CStorage::UnmapBody(char letter)
{
    char link[20] = {};
    sprintf(link, "\\??\\%c:", letter);
    STRING from;
    RtlInitAnsiString(&from, link);
    return RtlNtStatusToDosError(IoDeleteSymbolicLink(&from));
}

// Makes the title's folder under UDATA and maps U: to it.
HRESULT CStorage::MountTitleBody(const char* titleId)
{
    if (!titleId)
        return E_INVALIDARG;
    char path[0x105] = {};
    _snprintf(path, 0x104, "%c:\\%hs", Drive(), titleId);
    CreateDirectoryA(path, nullptr);

    memset(path, 0, sizeof(path));
    _snprintf(path, 0x104, "%hs\\%hs", "\\Device\\Harddisk0\\partition1\\udata", titleId);
    Unmap('U');
    return static_cast<LONG>(Map('U', path)) < 0 ? E_FAIL : S_OK;
}

// Puts the drive's own letter back on UDATA.
HRESULT CStorage::UnmountTitleBody()
{
    Unmap(Drive());
    Map(Drive(), "\\Device\\Harddisk0\\partition1\\udata");
    return S_OK;
}

HRESULT CStorage::DiskSpace(DWORD* total, DWORD* free_)
{
    *total = 0;
    *free_ = 0;
    char root[8] = {};
    sprintf(root, "%c:\\", Drive());
    ULARGE_INTEGER available, size, unused;
    if (!GetDiskFreeSpaceExA(root, &available, &size, &unused))
        return E_FAIL;
    *total = static_cast<DWORD>(size.QuadPart >> kBlockShift);
    *free_ = static_cast<DWORD>(unused.QuadPart >> kBlockShift);
    return S_OK;
}

DWORD CStorage::FreeBlocksBody()
{
    DWORD total, free_;
    DiskSpace(&total, &free_);
    return free_;
}

DWORD CStorage::TotalBlocksBody()
{
    DWORD total, free_;
    DiskSpace(&total, &free_);
    return total;
}

BOOL CStorage::ExistsBody(const char* path)
{
    if (!path)
        return FALSE;
    const HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return FALSE;
    CloseHandle(file);
    return TRUE;
}

// Returns the Win32 error, so that a full disk can be told apart.
HRESULT CStorage::CreateEmptyBody(const char* path)
{
    if (!path)
        return E_INVALIDARG;
    const HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                                    FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return GetLastError();
    CloseHandle(file);
    return S_OK;
}

HRESULT CStorage::CreateSizedBody(const char* path, LONGLONG size)
{
    if (!path)
        return E_INVALIDARG;
    const HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                                    FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return E_FAIL;
    LARGE_INTEGER end;
    end.QuadPart = size;
    SetFilePointerEx(file, end, nullptr, FILE_CURRENT);
    SetEndOfFile(file);
    CloseHandle(file);
    return S_OK;
}

// Grows or shrinks a file.
HRESULT CStorage::ResizeBody(const char* path, LONGLONG change)
{
    if (!path)
        return E_INVALIDARG;
    const HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return E_FAIL;
    HRESULT result = S_OK;
    LARGE_INTEGER size = {};
    GetFileSizeEx(file, &size);
    size.QuadPart += change;
    if (!SetFilePointerEx(file, size, nullptr, FILE_BEGIN))
        result = E_FAIL;
    if (!SetEndOfFile(file))
        result = E_FAIL;
    CloseHandle(file);
    return result;
}

DWORD CStorage::FileSizeBody(const char* path)
{
    if (!path)
        return 0xFFFFFFFF;
    const HANDLE file = CreateFileA(path, GENERIC_READ, 0, nullptr, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return 0xFFFFFFFF;
    const DWORD size = GetFileSize(file, nullptr);
    CloseHandle(file);
    return size;
}

// Fills `blocks` blocks with files of the largest size and then the rest,
// stepping over names that are taken.
void CStorage::FillBody(const char* directory, DWORD blocks)
{
    if (!directory || blocks > TotalBlocks())
        return;
    DWORD files = 0;
    if (blocks > kBlocksPerFile) {
        files = blocks / kBlocksPerFile;
        blocks %= kBlocksPerFile;
    }

    char path[0x105] = {};
    DWORD file = 0;
    int skipped = 0;
    auto name = [&]() {
        _snprintf(path, 0x104, "%s%s%d.xdk", directory, "xdk_data_", file + skipped);
    };
    // False once too many names are taken.
    auto find = [&]() {
        while (Exists(path)) {
            ++skipped;
            name();
            if (skipped == kSkipLimit)
                return false;
        }
        return true;
    };

    for (; file < files; ++file) {
        name();
        if (!find())
            return;
        CreateSized(path, static_cast<LONGLONG>(kBlocksPerFile) << kBlockShift);
    }
    const DWORD rest = blocks << kBlockShift;
    ++skipped;
    name();
    if (find())
        CreateSized(path, rest);
}

// Deletes everything under `directory`, and the directory itself unless it is
// a drive. Names starting with '.' are left.
BOOL CStorage::DeleteTreeBody(const char* directory)
{
    char path[0x105] = {};
    sprintf(path, "%s\\*.*", directory);
    WIN32_FIND_DATAA entry;
    const HANDLE search = FindFirstFileA(path, &entry);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            if (entry.cFileName[0] == '.')
                continue;
            _snprintf(path, 0x104, "%s\\%s", directory, entry.cFileName);
            const BOOL deleted = (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                                     ? DeleteTree(path)
                                     : DeleteFileA(path);
            if (!deleted)
                return FALSE;
        } while (FindNextFileA(search, &entry));
        CloseHandle(search);
    } else {
        GetLastError();
    }
    if (strlen(directory) == 2 && directory[1] == ':')
        return TRUE;
    return RemoveDirectoryA(directory) != 0;
}

// Divides the free space into 2000 files, ready to be given up a block at a
// time.
HRESULT CStorage::FragmentStartBody()
{
    DeleteTree(kFragmentDirectory);
    CreateDirectoryA(kFragmentDirectory, nullptr);
    const LONGLONG size = static_cast<DWORD>((FreeBlocks() / kFragmentFolderFiles) << kBlockShift);
    for (DWORD i = 0; i < kFragmentFolderFiles && Cancelled() != 1; ++i) {
        char path[0x105] = {};
        _snprintf(path, 0x103, "%s\\%s%d.xdk", kFragmentDirectory, "xdk_file_", i);
        CreateSized(path, size);
    }
    return S_OK;
}

// Fragments the files of `directory` and of each directory under it.
HRESULT CStorage::FragmentFolderBody(const char* directory)
{
    if (!directory)
        return E_INVALIDARG;
    if (Cancelled() == 1)
        return S_OK;
    FragmentFiles(directory);

    char pattern[0x105] = {};
    _snprintf(pattern, 0x103, EndsInSlash(directory) ? "%s*" : "%s\\*", directory);
    WIN32_FIND_DATAA entry = {};
    const HANDLE search = FindFirstFileA(pattern, &entry);
    if (search == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_NOT_FOUND ? S_OK : E_FAIL;
    do {
        if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            char child[0x105] = {};
            _snprintf(child, 0x103, EndsInSlash(directory) ? "%s%s" : "%s\\%s", directory,
                      entry.cFileName);
            FragmentFolder(child);
        }
    } while (FindNextFileA(search, &entry) && !Cancelled());
    CloseHandle(search);
    return S_OK;
}

// The names are read first, as fragmenting a file moves it.
HRESULT CStorage::FragmentFilesBody(const char* directory)
{
    if (!directory)
        return E_INVALIDARG;
    char pattern[0x105] = {};
    _snprintf(pattern, 0x103, EndsInSlash(directory) ? "%s*" : "%s\\*", directory);

    WIN32_FIND_DATAA entry = {};
    const HANDLE search = FindFirstFileA(pattern, &entry);
    if (search == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_NOT_FOUND ? S_OK : E_FAIL;

    Name* first = nullptr;
    Name** end = &first;
    do {
        if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            continue;
        Name* name = static_cast<Name*>(xs_new(sizeof(Name)));
        char* text = static_cast<char*>(xs_new(strlen(entry.cFileName) + 1));
        if (!name || !text) {
            xs_delete(name);
            xs_delete(text);
            continue;
        }
        strcpy(text, entry.cFileName);
        name->next = nullptr;
        name->text = text;
        *end = name;
        end = &name->next;
    } while (FindNextFileA(search, &entry) && !Cancelled());
    CloseHandle(search);

    for (Name* name = first; name && !Cancelled(); name = name->next) {
        if (FragmentFile(directory, name->text) == E_UNEXPECTED)
            FragmentFile(directory, name->text);
    }
    while (first) {
        Name* next = first->next;
        xs_delete(first->text);
        xs_delete(first);
        first = next;
    }
    return S_OK;
}

// Fragments one file. It waits on the utility drive while the free space is
// taken up, and is then copied back into blocks freed one at a time from the
// 2000 files. E_UNEXPECTED means those ran out and were made again.
HRESULT CStorage::FragmentFileBody(const char* directory, const char* name)
{
    if (!directory || !name)
        return E_INVALIDARG;
    DeleteTree("z:");

    char source[0x104] = {};
    char temporary[0x104] = {};
    _snprintf(source, 0x103, EndsInSlash(directory) ? "%s%s" : "%s\\%s", directory, name);
    _snprintf(temporary, 0x103, "z:\\%s", name);
    if (!MoveFileExA(source, temporary, kMoveFlags))
        return E_FAIL;
    const DWORD size = FileSize(temporary);
    if (size == 0xFFFFFFFF)
        return E_FAIL;
    CreateSized(kFillFile, static_cast<DWORD>(FreeBlocks() << kBlockShift));

    const DWORD blocks = (size >> kBlockShift) + 1;
    for (DWORD i = 0; i < blocks; ++i) {
        char path[0x105] = {};
        _snprintf(path, 0x103, "%s\\%s%d.xdk", kFragmentDirectory, "xdk_file_",
                  g_fragmentNumber++);
        if (g_fragmentNumber == kFragmentFolderFiles)
            g_fragmentNumber = 0;
        if (FAILED(Resize(path, -(1LL << kBlockShift)))) {
            DeleteTree(kFragmentDirectory);
            MoveFileExA(temporary, source, kMoveFlags);
            FragmentStart();
            g_fragmentNumber = 0;
            return E_UNEXPECTED;
        }
    }
    MoveFileExA(temporary, source, kMoveFlags);
    DeleteFileA(kFillFile);
    return S_OK;
}

void CStorage::SetCancelledBody(int cancelled)
{
    EnterCriticalSection(&m_lock);
    m_cancelled = cancelled;
    LeaveCriticalSection(&m_lock);
}

int CStorage::CancelledBody()
{
    if (m_cancelCheck)
        return m_cancelCheck(m_cancelContext);
    EnterCriticalSection(&m_lock);
    const int cancelled = m_cancelled;
    LeaveCriticalSection(&m_lock);
    return cancelled;
}

void CStorage::SetCancelCheckBody(CancelCheck check, void* context)
{
    m_cancelCheck = check;
    m_cancelContext = context;
}

HRESULT CStorage::RemoveSoundtracks()
{
    if (!OpenSoundtrackDatabase())
        return E_FAIL;
    HRESULT result = S_OK;
    const DWORD count = SoundtrackCount();
    if (count) {
        UINT* ids = static_cast<UINT*>(xs_new(count * sizeof(UINT)));
        CloseSoundtrackDatabase();
        if (!ids)
            return E_FAIL;
        memset(ids, 0, count * sizeof(UINT));

        XSOUNDTRACK_DATA data = {};
        const HANDLE search = XFindFirstSoundtrack(&data);
        if (search != INVALID_HANDLE_VALUE) {
            DWORD found = 0;
            do {
                ids[found++] = data.uSoundtrackId;
            } while (found < count && XFindNextSoundtrack(search, &data));
            XFindClose(search);
        }
        if (!OpenSoundtrackDatabase()) {
            result = E_FAIL;
        } else {
            for (DWORD i = 0; i < count; ++i)
                DeleteSoundtrack(ids[i]);
        }
        xs_delete(ids);
    }
    CloseSoundtrackDatabase();
    return result;
}

HRESULT CStorage::RemoveNicknames()
{
    char path[0x104] = {};
    sprintf(path, "%c:\\%s", 'V', "NICKNAME.XBN");
    if (!DeleteFileA(path) && GetLastError() != ERROR_FILE_NOT_FOUND)
        return E_FAIL;
    return S_OK;
}

void* CStorage::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

void CStorage::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CStorage_vtable;
    if (m_name) {
        xs_delete(m_name);
        m_name = nullptr;
    }
    m_saves.Clear();
}

void* CHardDisk::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

void CHardDisk::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CHardDisk_vtable;
    UnmapBody(m_secondLetter);
    UnmapBody(m_letter);
    CStorage::Destruct();
}

void* CMemoryUnit::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

void CMemoryUnit::Destruct()
{
    *reinterpret_cast<void* const**>(this) = CMemoryUnit_vtable;
    if (m_volumeName) {
        xs_delete(m_volumeName);
        m_volumeName = nullptr;
    }
    CStorage::Destruct();
}

// Gives a title or saved game the dashboard's images.
HRESULT CStorage::CopyImagesBody(const char* directory, BOOL title, BOOL save)
{
    char path[0x105] = {};
    if (title) {
        _snprintf(path, 0x104, "%s\\%s", directory, "titleimage.xbx");
        WriteXbx("b:\\images\\titleimage.png", path);
    }
    if (save) {
        _snprintf(path, 0x104, "%s\\%s", directory, "saveimage.xbx");
        WriteXbx("b:\\data\\defsave.png", path);
    }
    return S_OK;
}

// Writes titlemeta.xbx. Without a `language` it names the title under each of
// the languages but `skip`. Without a `title` the names are made up, and
// `tagged` puts the language into each.
HRESULT CStorage::WriteTitleMetaBody(const char* directory, const wchar_t* title,
                                     const wchar_t* language, const wchar_t* skip, BOOL tagged)
{
    if (!directory)
        return E_INVALIDARG;
    char path[0x105] = {};
    _snprintf(path, 0x104, "%s\\%s", directory, "titlemeta.xbx");
    const HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                                    FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return E_FAIL;

    wchar_t text[0x105] = {};
    auto write = [&](int length) {
        DWORD written;
        return WriteFile(file, text, length * sizeof(wchar_t), &written, nullptr) != 0;
    };
    auto section = [&](const wchar_t* tag) {
        const wchar_t* const key = L"TitleName=";
        if (title) {
            return write(tagged ? _snwprintf(text, 0x104, L"%ls\r\n%ls%ls:%ls\r\n", tag, key,
                                              tag, title)
                                : _snwprintf(text, 0x104, L"%ls\r\n%ls%ls\r\n", tag, key, title));
        }
        const wchar_t first = TestCharacter();
        const wchar_t second = TestCharacter();
        return write(tagged ? _snwprintf(text, 0x104, L"%ls\r\n%ls%ls:Test Game %c%c\r\n", tag,
                                          key, tag, second, first)
                            : _snwprintf(text, 0x104, L"%ls\r\n%lsTest Game %c%c\r\n", tag, key,
                                          second, first));
    };

    HRESULT result = S_OK;
    // A byte order mark.
    if (!write(_snwprintf(text, 0x104, L"%c", 0xfeff))) {
        result = E_FAIL;
    } else if (language) {
        if (!section(language))
            result = E_FAIL;
    } else {
        for (const wchar_t* tag : kLanguageTags) {
            if (skip && wcscmp(skip, tag) == 0)
                continue;
            if (!section(tag)) {
                result = E_FAIL;
                break;
            }
        }
    }
    CloseHandle(file);
    return result;
}

// A title's folder on `drive`, with its name and images.
HRESULT CStorage::CreateTitleBody(char drive, const char* folder, const wchar_t* title,
                                  BOOL tagged)
{
    if (!folder)
        return E_INVALIDARG;
    char path[0x105] = {};
    _snprintf(path, 0x104, "%c:\\%s", drive, folder);
    if (!CreateDirectoryA(path, nullptr))
        return E_FAIL;
    WriteTitleMeta(path, title, nullptr, nullptr, tagged);
    CopyImages(path, TRUE, TRUE);
    return S_OK;
}

// Makes a saved game on the drive. `path` may be null; `image` names the save's
// picture, or is empty for the dashboard's; `time` stamps its folder.
HRESULT CStorage::CreateSaveBody(const wchar_t* name, char* path, UINT pathSize,
                                 const SYSTEMTIME* time, const char* image, BOOL noCopy)
{
    if (!name)
        return E_INVALIDARG;
    char root[8] = {};
    sprintf(root, "%c:\\", Drive());
    char own[0x105] = {};
    if (!path) {
        path = own;
        pathSize = 0x104;
    }
    if (XCreateSaveGame(root, name, OPEN_ALWAYS, noCopy ? XSAVEGAME_NOCOPY : 0, path, pathSize)
        != ERROR_SUCCESS)
        return S_OK;
    if (image) {
        char file[0x105] = {};
        _snprintf(file, 0x104, "%s%s", path, "saveimage.xbx");
        if (*image)
            CopyWritable(image, file);
        else
            WriteXbx("b:\\images\\saveimage.png", file);
    }
    if (time) {
        const size_t last = strlen(path) - 1;
        const char backslash = path[last];
        path[last] = 0;  // the folder, without its backslash
        const HANDLE folder = CreateFileA(path, GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
                                          FILE_FLAG_BACKUP_SEMANTICS, nullptr);
        path[last] = backslash;  // which the console leaves off what it returns
        if (folder != INVALID_HANDLE_VALUE) {
            FILETIME stamp;
            SystemTimeToFileTime(time, &stamp);
            SetFileTime(folder, &stamp, &stamp, &stamp);
            CloseHandle(folder);
        }
    }
    return S_OK;
}

HRESULT CHardDisk::CreateSaveBody(const wchar_t* name, char* path, UINT pathSize,
                                  const SYSTEMTIME* time, const char* image, BOOL noCopy)
{
    const char drive = Drive();
    SetDrive('U');
    const HRESULT result = CStorage::CreateSaveBody(name, path, pathSize, time, image, noCopy);
    SetDrive(drive);
    return result;
}

void CStorage::CopyTreeBody(const char* from, const char* to)
{
    if (!from || !to)
        return;
    char source[0x105] = {};
    char target[0x105] = {};
    sprintf(source, "%s\\*.*", from);
    WIN32_FIND_DATAA entry;
    const HANDLE search = FindFirstFileA(source, &entry);
    if (search == INVALID_HANDLE_VALUE) {
        GetLastError();
        return;
    }
    CreateDirectoryA(to, nullptr);
    do {
        if (entry.cFileName[0] == '.')
            continue;
        _snprintf(source, 0x104, "%s\\%s", from, entry.cFileName);
        _snprintf(target, 0x104, "%s\\%s", to, entry.cFileName);
        if (entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            CopyTree(source, target);
        else
            CopyWritable(source, target);
    } while (FindNextFileA(search, &entry));
    CloseHandle(search);
}

// Zeroes the first 4 KB of a volume, named as the kernel names it.
BOOL CStorage::ClearStartBody(void* device)
{
    // Case does not matter.
    OBJECT_ATTRIBUTES object = {nullptr, static_cast<PSTRING>(device), 0x40};
    IO_STATUS_BLOCK status;
    HANDLE volume;
    const LONG opened = NtOpenFile(&volume, SYNCHRONIZE | FILE_READ_DATA | FILE_WRITE_DATA, &object,
                                       &status, 0, 0x18);
    if (opened < 0) {
        SetLastError(RtlNtStatusToDosError(opened));
        return FALSE;
    }
    BYTE zeroes[0x1000] = {};
    DWORD written;
    const BOOL cleared = WriteFile(volume, zeroes, sizeof(zeroes), &written, nullptr) != 0;
    NtClose(volume);
    return cleared;
}

// Empties a drive: this one if `letter` is zero.
BOOL CStorage::DeleteDriveBody(char letter)
{
    char root[4] = {};
    sprintf(root, "%c:", letter ? letter : Drive());
    return DeleteTree(root);
}

char CStorage::DriveBody() { return m_letter; }

void CStorage::SetDriveBody(char letter) { m_letter = letter; }

HRESULT CStorage::CopyNameBody(wchar_t* name, int size)
{
    if (!name)
        return E_INVALIDARG;
    memset(name, 0, size * sizeof(wchar_t));
    if (!m_name)
        return E_FAIL;
    wcscpy(name, m_name);
    return S_OK;
}

const wchar_t* CStorage::LabelBody() { return m_name; }

// Lists the titles that have folders on the drive, and their saves. The folders
// are found first, as reading a title's saves mounts it.
void CStorage::ReadSavesBody()
{
    if (!Drive())
        return;
    char root[4] = {};
    sprintf(root, "%c:", Drive());
    m_saves.Clear();
    char pattern[0x105] = {};
    _snprintf(pattern, 0x104, "%hs\\*.*", root);
    WIN32_FIND_DATAA entry = {};
    const HANDLE search = FindFirstFileA(pattern, &entry);
    if (search == INVALID_HANDLE_VALUE)
        return;
    const int kMost = 0x1000;
    char** folders = static_cast<char**>(xs_new(kMost * sizeof(char*)));
    int count = 0;
    do {
        if (entry.cFileName[0] == '.' || !(entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            || !folders || count == kMost)
            continue;
        char path[0x105] = {};
        _snprintf(path, 0x104, "%s\\%s", root, entry.cFileName);
        folders[count] = static_cast<char*>(xs_new(strlen(path) + 1));
        if (folders[count])
            strcpy(folders[count++], path);
    } while (FindNextFileA(search, &entry));
    CloseHandle(search);
    for (int i = 0; i < count; ++i) {
        SaveTitle* title = static_cast<SaveTitle*>(xs_new(sizeof(SaveTitle)));
        if (title) {
            title->Initialise();
            title->Read(folders[i], this);
            m_saves.Append(title);
        }
        xs_delete(folders[i]);
    }
    xs_delete(folders);
}

HRESULT CHardDisk::MountTitleIdBody(DWORD titleId)
{
    char path[0x105] = {};
    _snprintf(path, 0x104, "%c:\\%.8X", Drive(), titleId);
    CreateDirectoryA(path, nullptr);
    _snprintf(path, 0x104, "%hs\\%.8X", kUserDevice, titleId);
    Unmap('U');
    return static_cast<LONG>(Map('U', path)) < 0 ? E_FAIL : S_OK;
}

HRESULT CHardDisk::MountTitleWideBody(const wchar_t* titleId)
{
    if (!titleId)
        return E_INVALIDARG;
    char path[0x105] = {};
    _snprintf(path, 0x104, "%c:\\%ls", Drive(), titleId);
    CreateDirectoryA(path, nullptr);
    _snprintf(path, 0x104, "%hs\\%ls", kUserDevice, titleId);
    Unmap('U');
    return static_cast<LONG>(Map('U', path)) < 0 ? E_FAIL : S_OK;
}

// -- virtual tables, slot for slot as the console's ------------------------------


SEEN(&CMemoryUnit::FreeBlocksIfMounted);
SEEN(&CMemoryUnit::MountAsTitle);
SEEN(&CMemoryUnit::MountAsTitleId);
SEEN(&CMemoryUnit::MountAsTitleWide);
SEEN(&CMemoryUnit::Remount);
SEEN(&CMemoryUnit::TotalBlocksIfMounted);

// 0007ea08
const VTable<35> CHardDisk_table = {
    nullptr,
    {
        SLOT(CHardDisk::DeletingDestructor),  // 00
        SLOT(CStorage::ResizeBody),  // 01
        SLOT(CStorage::CopyImagesBody),  // 02
        SLOT(CStorage::WriteTitleMetaBody),  // 03
        SLOT(CStorage::CreateTitleBody),  // 04
        SLOT(CHardDisk::CreateSaveBody),  // 05
        SLOT(CStorage::CreateEmptyBody),  // 06
        SLOT(CStorage::CreateSizedBody),  // 07
        SLOT(CStorage::CopyTreeBody),  // 08
        SLOT(CStorage::ClearStartBody),  // 09
        SLOT(CStorage::DeleteTreeBody),  // 10
        SLOT(CStorage::DeleteDriveBody),  // 11
        SLOT(CStorage::FileSizeBody),  // 12
        SLOT(CStorage::FreeBlocksBody),  // 13
        SLOT(CStorage::TotalBlocksBody),  // 14
        SLOT(CStorage::DriveBody),  // 15
        SLOT(CStorage::SetDriveBody),  // 16
        SLOT(CStorage::ExistsBody),  // 17
        SLOT(CStorage::FillBody),  // 18
        SLOT(CStorage::FragmentStartBody),  // 19
        SLOT(CStorage::FragmentFolderBody),  // 20
        SLOT(CStorage::FragmentFilesBody),  // 21
        SLOT(CStorage::FragmentFileBody),  // 22
        SLOT(CStorage::MapBody),  // 23
        SLOT(CStorage::UnmapBody),  // 24
        SLOT(CStorage::CopyNameBody),  // 25
        SLOT(CStorage::LabelBody),  // 26
        SLOT(CStorage::ReadSavesBody),  // 27
        SLOT(CStorage::UnmountTitleBody),  // 28
        SLOT(CHardDisk::MountTitleIdBody),  // 29
        SLOT(CHardDisk::MountTitleWideBody),  // 30
        SLOT(CStorage::MountTitleBody),  // 31
        SLOT(CStorage::SetCancelledBody),  // 32
        SLOT(CStorage::CancelledBody),  // 33
        SLOT(CStorage::SetCancelCheckBody),  // 34
    },
};

// 0007ead0
const VTable<35> CStorage_table = {
    nullptr,
    {
        SLOT(CStorage::DeletingDestructor),  // 00
        SLOT(CStorage::ResizeBody),  // 01
        SLOT(CStorage::CopyImagesBody),  // 02
        SLOT(CStorage::WriteTitleMetaBody),  // 03
        SLOT(CStorage::CreateTitleBody),  // 04
        SLOT(CStorage::CreateSaveBody),  // 05
        SLOT(CStorage::CreateEmptyBody),  // 06
        SLOT(CStorage::CreateSizedBody),  // 07
        SLOT(CStorage::CopyTreeBody),  // 08
        SLOT(CStorage::ClearStartBody),  // 09
        SLOT(CStorage::DeleteTreeBody),  // 10
        SLOT(CStorage::DeleteDriveBody),  // 11
        SLOT(CStorage::FileSizeBody),  // 12
        SLOT(CStorage::FreeBlocksBody),  // 13
        SLOT(CStorage::TotalBlocksBody),  // 14
        SLOT(CStorage::DriveBody),  // 15
        SLOT(CStorage::SetDriveBody),  // 16
        SLOT(CStorage::ExistsBody),  // 17
        SLOT(CStorage::FillBody),  // 18
        SLOT(CStorage::FragmentStartBody),  // 19
        SLOT(CStorage::FragmentFolderBody),  // 20
        SLOT(CStorage::FragmentFilesBody),  // 21
        SLOT(CStorage::FragmentFileBody),  // 22
        SLOT(CStorage::MapBody),  // 23
        SLOT(CStorage::UnmapBody),  // 24
        SLOT(CStorage::CopyNameBody),  // 25
        SLOT(CStorage::LabelBody),  // 26
        SLOT(CStorage::ReadSavesBody),  // 27
        PLAIN_SLOT(PureCall),  // 28
        PLAIN_SLOT(PureCall),  // 29
        PLAIN_SLOT(PureCall),  // 30
        PLAIN_SLOT(PureCall),  // 31
        SLOT(CStorage::SetCancelledBody),  // 32
        SLOT(CStorage::CancelledBody),  // 33
        SLOT(CStorage::SetCancelCheckBody),  // 34
    },
};

// 0007ed00
const VTable<35> CMemoryUnit_table = {
    nullptr,
    {
        SLOT(CMemoryUnit::DeletingDestructor),  // 00
        SLOT(CStorage::ResizeBody),  // 01
        SLOT(CStorage::CopyImagesBody),  // 02
        SLOT(CStorage::WriteTitleMetaBody),  // 03
        SLOT(CStorage::CreateTitleBody),  // 04
        SLOT(CStorage::CreateSaveBody),  // 05
        SLOT(CStorage::CreateEmptyBody),  // 06
        SLOT(CStorage::CreateSizedBody),  // 07
        SLOT(CStorage::CopyTreeBody),  // 08
        SLOT(CStorage::ClearStartBody),  // 09
        SLOT(CStorage::DeleteTreeBody),  // 10
        SLOT(CStorage::DeleteDriveBody),  // 11
        SLOT(CStorage::FileSizeBody),  // 12
        SLOT(CMemoryUnit::FreeBlocksIfMounted),  // 13
        SLOT(CMemoryUnit::TotalBlocksIfMounted),  // 14
        SLOT(CStorage::DriveBody),  // 15
        SLOT(CStorage::SetDriveBody),  // 16
        SLOT(CStorage::ExistsBody),  // 17
        SLOT(CStorage::FillBody),  // 18
        SLOT(CStorage::FragmentStartBody),  // 19
        SLOT(CStorage::FragmentFolderBody),  // 20
        SLOT(CStorage::FragmentFilesBody),  // 21
        SLOT(CStorage::FragmentFileBody),  // 22
        SLOT(CStorage::MapBody),  // 23
        SLOT(CStorage::UnmapBody),  // 24
        SLOT(CStorage::CopyNameBody),  // 25
        SLOT(CStorage::LabelBody),  // 26
        SLOT(CStorage::ReadSavesBody),  // 27
        SLOT(CMemoryUnit::Remount),  // 28
        SLOT(CMemoryUnit::MountAsTitleId),  // 29
        SLOT(CMemoryUnit::MountAsTitleWide),  // 30
        SLOT(CMemoryUnit::MountAsTitle),  // 31
        SLOT(CStorage::SetCancelledBody),  // 32
        SLOT(CStorage::CancelledBody),  // 33
        SLOT(CStorage::SetCancelCheckBody),  // 34
    },
};
