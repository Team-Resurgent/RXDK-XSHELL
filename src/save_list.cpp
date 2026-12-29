// Reading the saved games on a drive, written from the console's binary.
#include <stdio.h>
#include <string.h>

#include "save_list.h"
#include "storage.h"

namespace {

const int kTitlesMost = 0x1000;
const DWORD kLineLength = 0x104;
const wchar_t kTitleName[] = L"TitleName=";

char* Copy(const char* text)
{
    char* copy = static_cast<char*>(xs_new(strlen(text) + 1));
    if (copy)
        strcpy(copy, text);
    return copy;
}

template <class T>
void Free(T*& memory)
{
    if (memory) {
        xs_delete(memory);
        memory = nullptr;
    }
}

// The next line of a UTF-16 file, with its CR LF, as the console's fgetws reads
// a file opened in binary. RXDK's reads multibyte text instead.
bool ReadLine(FILE* file, wchar_t* line, DWORD size)
{
    DWORD length = 0;
    wchar_t character;
    while (length + 1 < size && fread(&character, sizeof(character), 1, file) == 1) {
        line[length++] = character;
        if (character == L'\n')
            break;
    }
    line[length] = 0;
    return length != 0;
}

}  // namespace

void SaveGame::Initialise()
{
    m_name = nullptr;
    m_unused = 0;
    m_leaf = nullptr;
    m_directory = nullptr;
    memset(&m_written, 0, sizeof(m_written));
}

void SaveGame::Destruct()
{
    Free(m_name);
    Free(m_leaf);
    Free(m_directory);
}

HRESULT SaveGame::Read(const XGAME_FIND_DATA* found)
{
    Free(m_name);
    m_name = static_cast<wchar_t*>(
        xs_new((wcslen(found->szSaveGameName) + 1) * sizeof(wchar_t)));
    if (!m_name)
        return E_OUTOFMEMORY;
    wcscpy(m_name, found->szSaveGameName);
    Free(m_directory);
    m_directory = Copy(found->szSaveGameDirectory);
    if (!m_directory)
        return E_OUTOFMEMORY;
    const HRESULT result =
        FileTimeToSystemTime(&found->wfd.ftLastWriteTime, &m_written) ? S_OK : E_FAIL;
    Free(m_leaf);
    const char* slash = strrchr(m_directory, '\\');
    if (!slash)
        return E_FAIL;
    m_leaf = Copy(slash + 1);
    return m_leaf ? result : E_OUTOFMEMORY;
}

void SaveTitle::Initialise()
{
    m_saves.Initialise();
    m_title = nullptr;
    m_unused = 0;
    m_leaf = nullptr;
    m_directory = nullptr;
}

void SaveTitle::Destruct()
{
    Free(m_leaf);
    Free(m_directory);
    Free(m_title);
    m_saves.Clear();
}

// Mounts the title's folder for as long as its saves are listed.
HRESULT SaveTitle::ReadSaves(const char* titleId, CStorage* storage)
{
    if (!titleId)
        return E_INVALIDARG;
    m_saves.Clear();
    storage->MountTitle(titleId);
    // The hard disk mounts a title on U:, and a memory unit on its own letter. The
    // console searches the drive's letter for both, so it misses every save the
    // hard disk holds in a title's folder.
    const bool hardDisk = storage == HardDisk();
    char root[8] = {};
    sprintf(root, "%c:\\", hardDisk ? 'U' : storage->Drive());
    XGAME_FIND_DATA found = {};
    const HANDLE search = XFindFirstSaveGame(root, &found);
    if (search == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_NOT_FOUND ? S_OK : E_FAIL;
    do {
        // Another title takes U: next, so name the folder through the drive.
        const char* slash = strrchr(found.szSaveGameDirectory, '\\');
        if (hardDisk && slash) {
            char directory[sizeof(found.szSaveGameDirectory)] = {};
            _snprintf(directory, sizeof(directory) - 1, "%c:\\%s\\%s", storage->Drive(),
                      titleId, slash + 1);
            memcpy(found.szSaveGameDirectory, directory, sizeof(directory));
        }
        SaveGame* save = static_cast<SaveGame*>(xs_new(sizeof(SaveGame)));
        if (save) {
            save->Initialise();
            save->Read(&found);
            m_saves.Append(save);
        }
    } while (XFindNextSaveGame(search, &found));
    XFindClose(search);
    storage->UnmountTitle();
    return S_OK;
}

HRESULT SaveTitle::Read(const char* directory, CStorage* storage)
{
    if (!directory)
        return E_INVALIDARG;
    Free(m_directory);
    m_directory = Copy(directory);
    if (!m_directory)
        return E_OUTOFMEMORY;
    Free(m_leaf);
    const char* slash = strrchr(m_directory, '\\');
    if (!slash)
        return E_FAIL;
    m_leaf = Copy(slash + 1);
    if (!m_leaf)
        return E_OUTOFMEMORY;
    HRESULT result = ReadSaves(m_leaf, storage);

    Free(m_title);
    char path[0x105] = {};
    _snprintf(path, 0x104, "%s\\%s", m_directory, "titlemeta.xbx");
    FILE* file = fopen(path, "rb");
    if (!file)
        return E_FAIL;
    wchar_t line[0x105] = {};
    while (ReadLine(file, line, kLineLength)) {
        const wchar_t* found = wcsstr(line, kTitleName);
        if (!found)
            continue;
        // All but the CR LF.
        const wchar_t* name = found + wcslen(kTitleName);
        const size_t length = wcslen(name);
        if (length < 2) {
            result = E_FAIL;
            break;
        }
        m_title = static_cast<wchar_t*>(xs_new((length - 1) * sizeof(wchar_t)));
        if (!m_title) {
            result = E_FAIL;
            break;
        }
        memcpy(m_title, name, (length - 2) * sizeof(wchar_t));
        m_title[length - 2] = 0;
        break;
    }
    fclose(file);
    return result;
}
