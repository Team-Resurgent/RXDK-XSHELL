// CStorage: a drive the launcher works on, written from the console's binary.
// The hard disk and each memory unit derive from it.
//
// The objects keep the console's virtual tables, so the methods are declared
// here in slot order and never defined: each has a body of the same name with
// "Body" or a plain name beside it, which its virtual table holds.
#pragma once

#include <xtl.h>

#include "save_list.h"

class CStorage {
public:
    // Asked between files. Non-zero stops the work.
    typedef int(__stdcall* CancelCheck)(void* context);

    virtual void Destroy(int flags);                                  // 00
    virtual HRESULT Resize(const char* path, LONGLONG change);        // 04
    virtual HRESULT CopyImages(const char* directory, BOOL title, BOOL save);  // 08
    virtual HRESULT WriteTitleMeta(const char* directory, const wchar_t* title,
                                   const wchar_t* language, const wchar_t* skip,
                                   BOOL tagged);                       // 0c
    virtual HRESULT CreateTitle(char drive, const char* folder, const wchar_t* title,
                                BOOL tagged);                          // 10
    virtual HRESULT CreateSave(const wchar_t* name, char* path, UINT pathSize,
                               const SYSTEMTIME* time, const char* image,
                               BOOL noCopy);                           // 14
    virtual HRESULT CreateEmpty(const char* path);                    // 18
    virtual HRESULT CreateSized(const char* path, LONGLONG size);     // 1c
    virtual void CopyTree(const char* from, const char* to);          // 20
    virtual BOOL ClearStart(void* device);                            // 24
    virtual BOOL DeleteTree(const char* directory);                   // 28
    virtual BOOL DeleteDrive(char letter);                            // 2c
    virtual DWORD FileSize(const char* path);                         // 30
    virtual DWORD FreeBlocks();                                       // 34
    virtual DWORD TotalBlocks();                                      // 38
    virtual char Drive();                                             // 3c
    virtual void SetDrive(char letter);                               // 40
    virtual BOOL Exists(const char* path);                            // 44
    virtual void Fill(const char* directory, DWORD blocks);           // 48
    virtual HRESULT FragmentStart();                                  // 4c
    virtual HRESULT FragmentFolder(const char* directory);            // 50
    virtual HRESULT FragmentFiles(const char* directory);             // 54
    virtual HRESULT FragmentFile(const char* directory, const char* name);  // 58
    virtual DWORD Map(char letter, const char* device);               // 5c
    virtual DWORD Unmap(char letter);                                 // 60
    virtual HRESULT CopyName(wchar_t* name, int size);                // 64
    virtual const wchar_t* Label();                                   // 68
    virtual void ReadSaves();                                         // 6c
    virtual HRESULT UnmountTitle();                                   // 70
    virtual HRESULT MountTitleId(DWORD titleId);                      // 74
    virtual HRESULT MountTitleWide(const wchar_t* titleId);           // 78
    virtual HRESULT MountTitle(const char* titleId);                  // 7c
    virtual void SetCancelled(int cancelled);                         // 80
    virtual int Cancelled();                                          // 84
    virtual void SetCancelCheck(CancelCheck check, void* context);    // 88

    void* DeletingDestructor(unsigned flags);
    void Destruct();
    HRESULT CopyImagesBody(const char* directory, BOOL title, BOOL save);
    HRESULT WriteTitleMetaBody(const char* directory, const wchar_t* title,
                               const wchar_t* language, const wchar_t* skip,
                               BOOL tagged);
    HRESULT CreateTitleBody(char drive, const char* folder, const wchar_t* title,
                            BOOL tagged);
    HRESULT CreateSaveBody(const wchar_t* name, char* path, UINT pathSize,
                           const SYSTEMTIME* time, const char* image,
                           BOOL noCopy);
    void CopyTreeBody(const char* from, const char* to);
    BOOL ClearStartBody(void* device);
    BOOL DeleteDriveBody(char letter);
    char DriveBody();
    void SetDriveBody(char letter);
    HRESULT CopyNameBody(wchar_t* name, int size);
    const wchar_t* LabelBody();
    void ReadSavesBody();
    HRESULT ResizeBody(const char* path, LONGLONG change);
    HRESULT CreateEmptyBody(const char* path);
    HRESULT CreateSizedBody(const char* path, LONGLONG size);
    BOOL DeleteTreeBody(const char* directory);
    DWORD FileSizeBody(const char* path);
    DWORD FreeBlocksBody();
    DWORD TotalBlocksBody();
    BOOL ExistsBody(const char* path);
    void FillBody(const char* directory, DWORD blocks);
    HRESULT FragmentStartBody();
    HRESULT FragmentFolderBody(const char* directory);
    HRESULT FragmentFilesBody(const char* directory);
    HRESULT FragmentFileBody(const char* directory, const char* name);
    DWORD MapBody(char letter, const char* device);
    DWORD UnmapBody(char letter);
    HRESULT UnmountTitleBody();
    HRESULT MountTitleBody(const char* titleId);
    void SetCancelledBody(int cancelled);
    int CancelledBody();
    void SetCancelCheckBody(CancelCheck check, void* context);

    HRESULT DiskSpace(DWORD* total, DWORD* free_);
    HRESULT RemoveSoundtracks();
    HRESULT RemoveNicknames();

    wchar_t* m_name;              // 04
    char m_letter;                // 08
    SaveList<SaveTitle> m_saves;  // 0c  the saved games, by title
    CRITICAL_SECTION m_lock;      // 28
    int m_cancelled;              // 44
    CancelCheck m_cancelCheck;    // 48
    void* m_cancelContext;        // 4c
};

static_assert(offsetof(CStorage, m_lock) == 0x28);
static_assert(offsetof(CStorage, m_cancelled) == 0x44);
static_assert(sizeof(CStorage) == 0x50);

// The console's hard disk object.
extern "C" BYTE g_hardDisk[];
inline CStorage* HardDisk() { return reinterpret_cast<CStorage*>(g_hardDisk); }

// The hard disk: the object has the letter of its second mapping after it.
class CHardDisk : public CStorage {
public:
    void* DeletingDestructor(unsigned flags);
    void Destruct();
    HRESULT MountTitleIdBody(DWORD titleId);
    HRESULT MountTitleWideBody(const wchar_t* titleId);
    // As CStorage::CreateSaveBody, with U: standing for the drive.
    HRESULT CreateSaveBody(const wchar_t* name, char* path, UINT pathSize,
                           const SYSTEMTIME* time, const char* image,
                           BOOL noCopy);

    char m_secondLetter;          // 50
};

// A memory unit in a controller. The console keeps eight of these, one for
// each port and slot.
class CMemoryUnit : public CStorage {
public:
    void* DeletingDestructor(unsigned flags);
    void Destruct();
    HRESULT Unmount();
    HRESULT ReadName();
    HRESULT ReadNameAfterMount();
    HRESULT SetName(const wchar_t* name);
    DWORD TotalBlocksIfMounted();
    DWORD FreeBlocksIfMounted();
    HRESULT GetName(wchar_t* name, int size);
    HRESULT SetPosition(const wchar_t* kind, DWORD port, DWORD slot);
    int HasName();
    DWORD Index();
    HRESULT Erase();
    HRESULT Mount(int forTitle);
    HRESULT Remount();
    HRESULT MountAsTitle(const char* titleId);
    HRESULT MountAsTitleWide(const wchar_t* titleId);
    HRESULT MountAsTitleId(DWORD titleId);
    HRESULT Format(int mountAfter);

    wchar_t* m_volumeName;  // 50
    int m_mounted;          // 54
    int m_formatted;        // 58
    DWORD m_port;           // 5c
    DWORD m_slot;           // 60
};

static_assert(offsetof(CMemoryUnit, m_volumeName) == 0x50);
static_assert(sizeof(CMemoryUnit) == 0x64);

const int kMemoryUnits = 8;
extern "C" BYTE g_memoryUnitData[];
inline CMemoryUnit* MemoryUnits() { return reinterpret_cast<CMemoryUnit*>(g_memoryUnitData); }
