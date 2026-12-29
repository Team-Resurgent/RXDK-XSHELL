// Deleting a title's files, written from the console's binary. It runs on the
// progress pop-up's thread.
#include <stdio.h>
#include <string.h>

#include "popups.h"
#include "program_list.h"

namespace {

struct Deletion {
    void* progress;
    const wchar_t* format;  // "file %d of %d"
    DWORD total;
    int deleted;
    bool failed;

    void Report(int number)
    {
        if (!progress)
            return;
        wchar_t text[50];
        _snwprintf(text, 50, format, number, total);
        text[49] = 0;
        static_cast<CProgressControl*>(progress)->SetText(text);
    }

    bool Cancelled() const
    {
        return progress && static_cast<const CProgressControl*>(progress)->Cancelled();
    }

    void File(const char* path)
    {
        const DWORD attributes = GetFileAttributesA(path);
        if (attributes != 0xFFFFFFFF) {
            if (attributes & FILE_ATTRIBUTE_READONLY)
                SetFileAttributesA(path, attributes & ~FILE_ATTRIBUTE_READONLY);
            if (DeleteFileA(path)) {
                Report(++deleted + 1);
                return;
            }
        }
        failed = true;
    }
};

void Join(char (&out)[0x210], const char* directory, const char* name)
{
    _snprintf(out, sizeof(out), "%s\\%s", directory, name);
    out[sizeof(out) - 1] = 0;
}

}  // namespace

// Without recursion: it goes down into the first folder it meets, and comes back
// up once that one has been emptied and removed. The executable the entry
// stands for goes last, so a title half deleted is still listed.
int CProgramItem::DeleteFiles(void* progress)
{
    if (!CanDelete())
        return 1;
    const TitleInfo* title = m_item.m_title;

    char executable[0x210];
    char current[0x210];
    Join(executable, title->directory.c_str(), title->file.c_str());
    strncpy(current, title->directory.c_str(), sizeof(current) - 1);
    current[sizeof(current) - 1] = 0;

    Deletion deletion = {progress, LocalisedString(0x122E), title->fileCount, 0, false};
    deletion.Report(1);
    int depth = 0;
    for (;;) {
        const DWORD attributes = GetFileAttributesA(current);
        if (attributes & FILE_ATTRIBUTE_READONLY)
            SetFileAttributesA(current, attributes & ~FILE_ATTRIBUTE_READONLY);

        char pattern[0x210];
        Join(pattern, current, "*");
        WIN32_FIND_DATAA found;
        const HANDLE find = FindFirstFileA(pattern, &found);
        if (find != INVALID_HANDLE_VALUE) {
            bool descended = false;
            do {
                if (deletion.Cancelled()) {
                    CloseHandle(find);
                    return 2;
                }
                char child[0x210];
                Join(child, current, found.cFileName);
                if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                    strcpy(current, child);
                    ++depth;
                    descended = true;
                    break;
                }
                if (strcmp(child, executable))
                    deletion.File(child);
            } while (FindNextFileA(find, &found));
            CloseHandle(find);
            if (descended)
                continue;
        }

        if (!deletion.failed && !depth)
            deletion.File(executable);
        if (!RemoveDirectoryA(current))
            deletion.failed = true;
        if (depth <= 0)
            break;
        char* slash = strrchr(current, '\\');
        if (!slash || slash - current < 4)
            break;
        *slash = 0;
        --depth;
    }
    return deletion.failed ? 1 : 0;
}
