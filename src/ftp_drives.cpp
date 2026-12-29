// The drives the FTP server shows: the hard disk's partitions and the disc drive.
// They get drive letters of their own, apart from the launcher's and the memory
// units'.
#include <string.h>

#include <xtl.h>
#include <xboxkrnl/xboxkrnl.h>

#include "ftp_server.h"
#include "network.h"
#include "storage.h"

extern "C" BOOL LaunchedFromDisc();

namespace {

struct Drive {
    char name;    // what FTP calls it
    char letter;  // what it is mapped to here
    const char* device;
};

const Drive kDrives[] = {
    {'C', 'N', "\\Device\\Harddisk0\\Partition2"},
    {'D', 'R', "\\Device\\CdRom0"},
    {'E', 'O', "\\Device\\Harddisk0\\Partition1"},
    {'F', 'P', "\\Device\\Harddisk0\\Partition6"},
    {'G', 'Q', "\\Device\\Harddisk0\\Partition7"},
    {'X', 'S', "\\Device\\Harddisk0\\Partition3"},
    {'Y', 'X', "\\Device\\Harddisk0\\Partition4"},
    {'Z', 'Z', "\\Device\\Harddisk0\\Partition5"},
};

const char kDiscName = 'D';

class CDrives : public FtpFiles {
public:
    void Map()
    {
        for (const Drive& drive : kDrives)
            HardDisk()->Map(drive.letter, drive.device);
    }

    bool List(const std::string& path, std::vector<FtpEntry>& out) override
    {
        if (path == "/") {
            Remount();
            for (const Drive& drive : kDrives) {
                if (Present(drive)) {
                    FtpEntry entry;
                    entry.name.assign(1, drive.name);
                    entry.folder = true;
                    out.push_back(entry);
                }
            }
            return true;
        }
        if (IsDisc(path) && path.size() == 2)
            Remount();
        std::string native;
        if (!Native(path, native))
            return false;
        if (native[native.size() - 1] != '\\')
            native += '\\';
        WIN32_FIND_DATAA found;
        const HANDLE search = FindFirstFileA((native + "*").c_str(), &found);
        if (search == INVALID_HANDLE_VALUE) {
            const DWORD error = GetLastError();
            return error == ERROR_NO_MORE_FILES || error == ERROR_FILE_NOT_FOUND;
        }
        do {
            FtpEntry entry;
            entry.name = found.cFileName;
            entry.folder = (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
            entry.size = static_cast<ULONGLONG>(found.nFileSizeHigh) << 32 | found.nFileSizeLow;
            entry.written = found.ftLastWriteTime;
            out.push_back(entry);
        } while (FindNextFileA(search, &found));
        FindClose(search);
        return true;
    }

    bool Find(const std::string& path, FtpEntry& out) override
    {
        std::string native;
        if (!Native(path, native))
            return false;
        if (path.size() == 2) {  // a drive itself
            if (IsDisc(path))
                Remount();
            out.folder = true;
            out.size = 0;
            return Present(*DriveOf(path));
        }
        WIN32_FILE_ATTRIBUTE_DATA data;
        if (!GetFileAttributesExA(native.c_str(), GetFileExInfoStandard, &data))
            return false;
        out.folder = (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        out.size = static_cast<ULONGLONG>(data.nFileSizeHigh) << 32 | data.nFileSizeLow;
        out.written = data.ftLastWriteTime;
        return true;
    }

    void* Open(const std::string& path, bool write) override
    {
        std::string native;
        if (!Native(path, native) || path.size() == 2)
            return nullptr;
        const HANDLE file = CreateFileA(native.c_str(), write ? GENERIC_WRITE : GENERIC_READ,
                                        write ? 0 : FILE_SHARE_READ, nullptr,
                                        write ? CREATE_ALWAYS : OPEN_EXISTING,
                                        FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
        if (file == INVALID_HANDLE_VALUE)
            return nullptr;
        if (IsDisc(path)) {
            for (HANDLE& slot : m_onDisc) {
                if (!slot) {
                    slot = file;
                    break;
                }
            }
        }
        return file;
    }

    bool Seek(void* file, ULONGLONG at) override
    {
        LONG high = static_cast<LONG>(at >> 32);
        return SetFilePointer(file, static_cast<LONG>(at), &high, FILE_BEGIN) !=
                   INVALID_SET_FILE_POINTER ||
               GetLastError() == NO_ERROR;
    }

    DWORD Read(void* file, void* data, DWORD size) override
    {
        DWORD read = 0;
        return ReadFile(file, data, size, &read, nullptr) ? read : 0;
    }

    DWORD Write(void* file, const void* data, DWORD size) override
    {
        DWORD written = 0;
        return WriteFile(file, data, size, &written, nullptr) ? written : 0;
    }

    void Close(void* file) override
    {
        for (HANDLE& slot : m_onDisc) {
            if (slot == file)
                slot = nullptr;
        }
        CloseHandle(file);
    }

    bool Remove(const std::string& path, bool folder) override
    {
        std::string native;
        if (!Native(path, native))
            return false;
        return folder ? RemoveDirectoryA(native.c_str()) != 0 : DeleteFileA(native.c_str()) != 0;
    }

    bool MakeFolder(const std::string& path) override
    {
        std::string native;
        return Native(path, native) && CreateDirectoryA(native.c_str(), nullptr) != 0;
    }

    bool Rename(const std::string& from, const std::string& to) override
    {
        std::string old, now;
        return Native(from, old) && Native(to, now) && MoveFileA(old.c_str(), now.c_str()) != 0;
    }

private:
    static const Drive* DriveOf(const std::string& path)
    {
        if (path.size() < 2 || (path.size() > 2 && path[2] != '/'))
            return nullptr;
        const char name = path[1] >= 'a' && path[1] <= 'z' ? path[1] - 32 : path[1];
        for (const Drive& drive : kDrives) {
            if (drive.name == name)
                return &drive;
        }
        return nullptr;
    }

    static bool IsDisc(const std::string& path)
    {
        const Drive* drive = DriveOf(path);
        return drive && drive->name == kDiscName;
    }

    // "/E/a/b" to "O:\a\b".
    static bool Native(const std::string& path, std::string& out)
    {
        const Drive* drive = DriveOf(path);
        if (!drive)
            return false;
        out.assign(1, drive->letter);
        out += ":\\";
        if (path.size() > 3)
            out += path.substr(3);
        for (char& c : out) {
            if (c == '/')
                c = '\\';
        }
        return true;
    }

    static bool Present(const Drive& drive)
    {
        const char root[] = {drive.letter, ':', '\\', 0};
        if (drive.name != kDiscName) {
            ULARGE_INTEGER available, total;
            return GetDiskFreeSpaceExA(root, &available, &total, nullptr) != 0;
        }
        const char everything[] = {drive.letter, ':', '\\', '*', 0};
        WIN32_FIND_DATAA found;
        const HANDLE search = FindFirstFileA(everything, &found);
        if (search == INVALID_HANDLE_VALUE)
            return GetLastError() == ERROR_NO_MORE_FILES;
        FindClose(search);
        return true;
    }

    // Lets go of the disc so that whatever is in the drive now is read. Not while a
    // file of it is being sent, nor when the launcher itself came from a disc.
    void Remount()
    {
        for (HANDLE slot : m_onDisc) {
            if (slot)
                return;
        }
        if (LaunchedFromDisc())
            return;
        char device[] = "\\Device\\CdRom0";
        ANSI_STRING name = {sizeof(device) - 1, sizeof(device), device};
        IoDismountVolumeByName(&name);
    }

    HANDLE m_onDisc[4] = {};
};

CDrives s_drives;

}  // namespace

FtpFiles* ConsoleDrives()
{
    s_drives.Map();
    return &s_drives;
}
