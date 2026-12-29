// CCertTools: the work behind each certification command, written from the
// console's binary. CCertToolsMenuScreen calls it on a pop-up's thread.
#pragma once

#include <xtl.h>


class CCertTools {
public:
    static CCertTools* Get();

    // One method for each command of the screen.
    HRESULT RemoveSoundtracksAndNicknames();
    HRESULT RemoveSoundtracks();
    HRESULT ConsumeSaveSlots(const char* name);
    HRESULT ClearUtilityDrive(int choice);
    HRESULT FillBlocks(DWORD blocks);
    HRESULT CreateSoundtrack();
    HRESULT SetNickname();
    HRESULT CreateSavedGame(char* titleId);
    HRESULT FragmentFolders(void* progress);
    HRESULT NameMemoryUnits();
    HRESULT ListAllFiles();
    HRESULT FindReservedFolder(char* titleId, int* found, char* where);
    HRESULT FindUserSignature(char* titleId, int* found, BYTE* user,
                              char* where);
    HRESULT DeleteCertFiles(const char* directory);

private:
    static int __stdcall Cancelled(void* popup);

    void ListFiles(const char* directory, const char* listing, int partition);
    static HRESULT __stdcall DeleteBySuffix(const char* directory, const char* suffix);
    HRESULT SearchForReserved(const char* pattern, int* found, char* where);
    HRESULT SearchForSignature(const BYTE* users, DWORD count, const char* directory, int* found,
                               char* where, DWORD* user);

    BOOL m_utilityMounted;
};
