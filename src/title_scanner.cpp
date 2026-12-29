// CTitleScanner: the thread that finds titles on the hard disk's development
// area and on a disc, written from the console's binary.
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "program_list.h"
#include "xbe_file.h"
#include "descriptions.h"
#include "typeinfo.h"
#include "programs_drive.h"
#include <xboxkrnl/xboxkrnl.h>
#include <xbdm.h>
#include <xsystem.h>

// The entry shown until the first title arrives, and the dashboard's.
static bool s_placeholderShown = true;
static TitleInfo* s_dashboard;

static CProgramItem* CreateEntry(const void* description)
{
    CCommonControl* control = nullptr;
    if (CreateControl(g_controlContext, description, &control) < 0)
        return nullptr;
    return ControlAs<CProgramItem>(control, CProgramItem_type);
}

// Reads the name and icon out of an executable; one without a name is called by
// its file name.
static void Describe(const XboxString& directory, const XboxString& file, DWORD* titleId,
                     wchar_t* name, void** icon)
{
    char path[0x210];
    _snprintf(path, sizeof(path), "%s\\%s", directory.c_str(), file.c_str());
    path[sizeof(path) - 1] = 0;
    ReadXbeInfo(path, titleId, name, 0x28, icon);
    if (!name[0]) {
        // A file name can be longer than the buffer, which PrintWide would empty.
        _snwprintf(name, 0x28, L"%.39hs", file.c_str());
        name[0x27] = 0;
    }
}

static bool SameFile(const XboxString& directory, const XboxString& file,
                     const DWORD (&written)[2], const XboxString& otherDirectory,
                     const XboxString& otherFile, const DWORD (&otherWritten)[2])
{
    return !_stricmp(directory.c_str(), otherDirectory.c_str()) &&
           !_stricmp(file.c_str(), otherFile.c_str()) && written[1] == otherWritten[1] &&
           written[0] == otherWritten[0];
}

// The list control is kept in name order.
template <class T>
static void InsertByName(XsList<T*>& list, T* info)
{
    typename XsList<T*>::Node* at = list.Begin();
    while (at != list.head && _wcsicmp(info->name, at->value->name) >= 0)
        at = at->next;
    list.InsertBefore(at, info);
}

static void Delete(OtherInfo* info)
{
    info->directory.Free();
    info->file.Free();
    xs_delete(info);
}

static void Delete(ScanDirectory* directory)
{
    while (directory->subdirs.head->next != directory->subdirs.head) {
        directory->subdirs.head->next->value.Free();
        directory->subdirs.Erase(directory->subdirs.head->next);
    }
    directory->subdirs.Free();
    directory->others.Free();
    directory->path.Free();
    xs_delete(directory);
}

static bool IsExecutable(const char* name)
{
    const size_t length = strlen(name);
    return length > 4 && !_stricmp(name + length - 4, ".xbe");
}

CTitleScanner* CTitleScanner::Construct()
{
    m_titles.Init();
    m_others.Init();
    m_previous = nullptr;
    m_scanning = 0;
    m_stop = 0;
    m_wake = nullptr;
    m_thread = nullptr;
    m_scannedAt = 0;
    m_interval = 0;
    m_first = true;
    m_depth = 0;
    m_inSubdirectory = false;
    m_tools = false;
    m_diskParity = false;
    m_discParity = false;
    m_onDisc = false;
    m_trayCount = 0;
    m_accessCount = 0;
    m_nextTitle = m_titles.Begin();
    m_nextOther = m_others.Begin();
    InitializeCriticalSection(&m_lock);
    return this;
}

void CTitleScanner::Start(DWORD interval)
{
    if (m_thread)
        return;
    m_scanning = 0;
    m_stop = 0;
    m_interval = interval;
    m_scannedAt = 0;
    m_wake = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (!m_wake)
        return;
    DWORD id = 0;
    m_thread = CreateThread(nullptr, 0, Thread, this, 0, &id);
    if (!m_thread) {
        CloseHandle(m_wake);
        m_wake = nullptr;
        return;
    }
    m_scanning = 1;
    SetEvent(m_wake);
}

void CTitleScanner::Stop()
{
    m_stop = 1;
    SetEvent(m_wake);
    WaitForSingleObject(m_thread, INFINITE);
    CloseHandle(m_thread);
    m_thread = nullptr;
    CloseHandle(m_wake);
    m_wake = nullptr;
}

void CTitleScanner::Lock() { EnterCriticalSection(&m_lock); }
void CTitleScanner::Unlock() { LeaveCriticalSection(&m_lock); }

DWORD WINAPI CTitleScanner::Thread(void* scanner)
{
    CTitleScanner* self = static_cast<CTitleScanner*>(scanner);
    do {
        WaitForSingleObject(self->m_wake, INFINITE);
        self->Pass();
    } while (!self->m_stop);
    return 0;
}

// One look for changes. The parity flags are flipped before a scan, so that
// what the scan does not mark again is known to have gone.
void CTitleScanner::Pass()
{
    DWORD count = 0;
    DmGetFileAccessCount(&count);
    if (m_first || m_accessCount != count) {
        m_accessCount = count;
        m_depth = 0;
        m_diskParity = !m_diskParity;
        m_inSubdirectory = false;
        strcpy(m_path, ProgramsPattern());
        Scan();
        AddDashboard();
    }
    if (DiscChanged()) {
        m_depth = 0;
        m_onDisc = true;
        m_inSubdirectory = false;
        strcpy(m_path, "a:\\*");
        Scan();
        m_onDisc = false;
    }
    m_nextTitle = m_titles.Begin();
    m_nextOther = m_nextTitle != m_titles.head ? m_nextTitle->value->others.Begin()
                                               : m_others.Begin();
    m_previous = nullptr;
    m_first = false;
    m_scannedAt = GetTickCount();
    m_scanning = 0;
}

// True when there is a disc to scan again.
bool CTitleScanner::DiscChanged()
{
    bool changed = m_first;
    DWORD state = 0x40;
    if (XboxHardwareInfo.Flags & 0x100)
        return false;
    DWORD count;
    if (HalReadSMCTrayState(&state, &count) >= 0 && count != m_trayCount) {
        m_trayCount = count;
        STRING drive;
        RtlInitAnsiString(&drive, "\\??\\CdRom0:");
        IoDismountVolumeByName(&drive);
        changed = true;
        m_discParity = !m_discParity;
    }
    // 0x60: there is media in the drive.
    return state == 0x60 && changed;
}

void CTitleScanner::Descend(size_t length, const char* name)
{
    // The name takes the place of the "*" the pattern ends in.
    _snprintf(m_path + length - 1, sizeof(m_path) - length + 1, "%s\\*", name);
    m_path[sizeof(m_path) - 1] = 0;
}

void CTitleScanner::Ascend(size_t length)
{
    m_path[length - 1] = '*';
    m_path[length] = 0;
}

// A record for an executable in the directory being scanned.
OtherInfo* CTitleScanner::Found(const WIN32_FIND_DATAA& found)
{
    OtherInfo* info = static_cast<OtherInfo*>(xs_new(sizeof(OtherInfo)));
    if (!info)
        return nullptr;
    info->directory.Init();
    info->file.Init();
    // The path without its "\*".
    info->directory.Assign(m_path, strlen(m_path) - 2);
    info->file.Assign(found.cFileName);
    info->written[0] = found.ftLastWriteTime.dwLowDateTime;
    info->written[1] = found.ftLastWriteTime.dwHighDateTime;
    info->name[0] = 0;
    info->titleId = 0;
    info->item = nullptr;
    info->parity = Parity();
    info->isNew = true;
    info->cannotDelete = m_tools;
    return info;
}

static ULONGLONG SizeOf(const WIN32_FIND_DATAA& found)
{
    return (static_cast<ULONGLONG>(found.nFileSizeHigh) << 32) + found.nFileSizeLow;
}

void CTitleScanner::Scan()
{
    if (m_stop)
        return;
    ScanDirectory* directory = static_cast<ScanDirectory*>(xs_new(sizeof(ScanDirectory)));
    if (!directory)
        return;
    directory->executables = 0;
    directory->path.Init();
    directory->others.Init();
    directory->subdirs.Init();
    directory->defaultXbe = nullptr;
    directory->totalSize = 0;
    directory->fileCount = 0;

    bool tools = false;
    if (!_stricmp(m_path, ToolsPattern()) || !_stricmp(m_path, "a:\\*")) {
        tools = true;
        m_tools = true;
    }
    directory->path.Assign(m_path);

    WIN32_FIND_DATAA found;
    const HANDLE find = FindFirstFileA(m_path, &found);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            directory->totalSize += SizeOf(found);
            if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                ++directory->fileCount;
                if (!IsExecutable(found.cFileName))
                    continue;
                if (OtherInfo* info = Found(found)) {
                    ++directory->executables;
                    if (!m_inSubdirectory && !_stricmp(found.cFileName, "default.xbe"))
                        directory->defaultXbe = info;
                    else
                        directory->others.PushBack(info);
                }
            } else {
                // Some folders at the top are not the user's.
                if (!m_depth && (!_stricmp(found.cFileName, "Hidden") ||
                                 !_stricmp(found.cFileName, "Dxt") ||
                                 !_stricmp(found.cFileName, "Cert")))
                    continue;
                XboxString name;
                name.Init();
                name.Assign(found.cFileName);
                directory->subdirs.PushBack(name);
            }
        } while (FindNextFileA(find, &found) && !m_stop);
        CloseHandle(find);
    }

    // A directory with executables is a title, unless it is the top of the
    // development area.
    if ((m_depth || m_onDisc) && directory->executables && !m_inSubdirectory) {
        Lock();
        AddTitle(directory);  // frees the directory
        Unlock();
    } else {
        if (directory->defaultXbe)
            AddOther(m_others, directory->defaultXbe);
        for (XsList<OtherInfo*>::Node* node = directory->others.Begin();
             node != directory->others.head; node = node->next)
            AddOther(m_others, node->value);

        const size_t length = strlen(m_path);
        ++m_depth;
        for (XsList<XboxString>::Node* node = directory->subdirs.Begin();
             node != directory->subdirs.head; node = node->next) {
            Descend(length, node->value.c_str());
            Scan();
        }
        --m_depth;
        Ascend(length);
        if (tools)
            m_tools = false;
        Delete(directory);
    }
}

// Below a title: its other executables, and the size of everything.
void CTitleScanner::CollectNested(TitleInfo* title)
{
    if (m_stop)
        return;
    WIN32_FIND_DATAA found;
    const HANDLE find = FindFirstFileA(m_path, &found);
    if (find == INVALID_HANDLE_VALUE)
        return;
    const size_t length = strlen(m_path);
    do {
        ULONGLONG total;
        memcpy(&total, title->totalSize, sizeof(total));
        total += SizeOf(found);
        memcpy(title->totalSize, &total, sizeof(total));

        if (!(found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            ++title->fileCount;
            if (IsExecutable(found.cFileName)) {
                if (OtherInfo* info = Found(found))
                    AddOther(title->others, info);
            }
        } else {
            ++m_depth;
            Descend(length, found.cFileName);
            CollectNested(title);
            Ascend(length);
            --m_depth;
        }
    } while (FindNextFileA(find, &found) && !m_stop);
    CloseHandle(find);
}

void CTitleScanner::AddTitle(ScanDirectory* directory)
{
    TitleInfo* title = static_cast<TitleInfo*>(xs_new(sizeof(TitleInfo)));
    if (!title)
        return;
    title->directory.Init();
    title->file.Init();
    title->others.Init();
    title->name[0] = 0;
    title->titleId = 0;
    title->icon = nullptr;
    title->item = nullptr;

    // default.xbe stands for the title; without one, the first by file name.
    OtherInfo* chosen = directory->defaultXbe;
    if (!chosen) {
        XsList<OtherInfo*>::Node* node = directory->others.Begin();
        chosen = node->value;
        for (node = node->next; node != directory->others.head; node = node->next) {
            if (_stricmp(node->value->file.c_str(), chosen->file.c_str()) < 0)
                chosen = node->value;
        }
        for (node = directory->others.Begin(); node != directory->others.head;)
            node = node->value == chosen ? directory->others.Erase(node) : node->next;
    }

    title->directory.Assign(chosen->directory.c_str(), chosen->directory.size);
    title->file.Assign(chosen->file.c_str(), chosen->file.size);
    title->written[0] = chosen->written[0];
    title->written[1] = chosen->written[1];
    memcpy(title->totalSize, &directory->totalSize, sizeof(title->totalSize));
    title->fileCount = directory->fileCount;
    title->isNew = true;
    title->cannotDelete = m_tools;
    title->parity = Parity();
    title->sizeChanged = false;
    Delete(chosen);

    // Already known? Then only its size may have changed.
    DWORD oldSize[2] = {};
    TitleInfo* known = nullptr;
    if (!m_first) {
        for (XsList<TitleInfo*>::Node* node = m_titles.Begin(); node != m_titles.head;
             node = node->next) {
            TitleInfo* other = node->value;
            if (SameFile(other->directory, other->file, other->written, title->directory,
                         title->file, title->written)) {
                known = other;
                break;
            }
        }
    }
    if (known) {
        known->parity = Parity();
        oldSize[0] = known->totalSize[0];
        oldSize[1] = known->totalSize[1];
        known->totalSize[0] = title->totalSize[0];
        known->totalSize[1] = title->totalSize[1];
        known->fileCount = title->fileCount;
        title->directory.Free();
        title->file.Free();
        title->others.Free();
        xs_delete(title);
        title = known;
    } else {
        Describe(title->directory, title->file, &title->titleId, title->name, &title->icon);
        title->item = CreateEntry(g_titleEntryDescription);
        if (title->item)
            title->item->SetTitle(title);
        InsertByName(m_titles, title);
    }

    for (XsList<OtherInfo*>::Node* node = directory->others.Begin();
         node != directory->others.head; node = node->next)
        AddOther(title->others, node->value);

    const size_t length = strlen(m_path);
    ++m_depth;
    for (XsList<XboxString>::Node* node = directory->subdirs.Begin();
         node != directory->subdirs.head; node = node->next) {
        Descend(length, node->value.c_str());
        CollectNested(title);
    }
    Ascend(length);
    --m_depth;

    if (title->totalSize[0] != oldSize[0] || title->totalSize[1] != oldSize[1])
        title->sizeChanged = true;
    Delete(directory);
}

// Takes `info` into `list`, or frees it if the list already has that file.
void CTitleScanner::AddOther(XsList<OtherInfo*>& list, OtherInfo* info)
{
    if (!m_first) {
        for (XsList<OtherInfo*>::Node* node = list.Begin(); node != list.head;
             node = node->next) {
            OtherInfo* other = node->value;
            if (SameFile(other->directory, other->file, other->written, info->directory,
                         info->file, info->written)) {
                other->parity = Parity();
                Delete(info);
                return;
            }
        }
    }
    Describe(info->directory, info->file, &info->titleId, info->name, nullptr);
    info->item = CreateEntry(g_otherEntryDescription);
    if (info->item)
        info->item->SetOther(info);
    InsertByName(list, info);
}

void CTitleScanner::AddDashboard()
{
    if (!s_dashboard) {
        TitleInfo* title = static_cast<TitleInfo*>(xs_new(sizeof(TitleInfo)));
        if (!title)
            return;
        title->directory.Init();
        title->file.Init();
        title->others.Init();
        title->directory.Assign("\\Device\\Harddisk0\\Partition2");
        title->file.Assign("XBOXDASH.XBE");
        title->written[0] = title->written[1] = 0;
        title->totalSize[0] = title->totalSize[1] = 0;
        title->fileCount = 0;
        title->name[0] = 0;
        title->titleId = 0;
        title->icon = nullptr;
        title->item = nullptr;
        title->isNew = true;
        title->cannotDelete = true;
        title->sizeChanged = false;
        if (const wchar_t* name = LocalisedString(0x1D))
            wcscpy(title->name, name);
        title->item = CreateEntry(g_dashboardEntryDescription);
        if (title->item) {
            title->item->m_item.m_special1 = true;
            title->item->SetTitle(title);
        }
        InsertByName(m_titles, title);
        s_dashboard = title;
    }
    s_dashboard->parity = Parity();
}

// Whether the last scan of its drive saw the file.
bool CTitleScanner::StillThere(const XboxString& directory, bool parity) const
{
    return parity == (directory.c_str()[0] == 'a' ? m_discParity : m_diskParity);
}

static void SelectIcon(CCommonControl* entry, bool selected)
{
    if (CProgramItem* item = ControlAs<CProgramItem>(entry, CProgramItem_type))
        item->SetSelectedIcon(selected);
}

// Puts one record's entry into the list control, or takes it out. Titles come
// first, each followed by its other executables, then those of no title.
bool CTitleScanner::AddNext(CCompositeControl* list, DWORD sortOrder)
{
    if (s_placeholderShown) {
        s_placeholderShown = false;
        if (CCommonControl* placeholder = list->FindChild(0x452, 0xFFFFFFFF)) {
            list->RemoveChild(placeholder);
            placeholder->Destroy(1);
        }
    }
    if (m_nextOther == m_others.head)
        return false;

    TitleInfo* title = nullptr;
    XsList<OtherInfo*>* others = &m_others;
    if (m_nextTitle != m_titles.head) {
        title = m_nextTitle->value;
        others = &title->others;
        if (title->others.Begin() == m_nextOther) {  // the title itself is due
            if (title->sizeChanged)
                title->item->SetSize(title->totalSize[0], title->totalSize[1]);
            if (title->isNew) {
                title->item->SetVisibleUnlessTitle(sortOrder != 0);
                list->InsertChild(title->item, m_previous);
                m_previous = title->item;
                title->isNew = false;
            } else if (!StillThere(title->directory, title->parity)) {
                m_nextTitle = m_titles.Erase(m_nextTitle);
                for (XsList<OtherInfo*>::Node* node = title->others.Begin();
                     node != title->others.head; node = node->next) {
                    OtherInfo* info = node->value;
                    list->RemoveChild(info->item);
                    if (info->item)
                        info->item->Destroy(1);
                    info->item = nullptr;
                }
                list->RemoveChild(title->item);
                title->directory.Free();
                title->file.Free();
                title->others.Free();
                xs_delete(title);
                m_nextOther = m_nextTitle != m_titles.head ? m_nextTitle->value->others.Begin()
                                                           : m_others.Begin();
                return true;
            } else {
                m_previous = title->item;
            }
        }
    }

    if (m_nextOther == others->head) {  // on to the next title
        m_nextTitle = m_nextTitle->next;
        if (m_nextTitle != m_titles.head) {
            m_nextOther = m_nextTitle->value->others.Begin();
        } else {
            // What belongs to no title goes below the divider.
            m_nextOther = m_others.Begin();
            if (CCommonControl* divider = list->FindChild(0x450, 0))
                m_previous = divider;
        }
        return true;
    }

    OtherInfo* info = m_nextOther->value;
    if (!info) {
        m_nextOther = m_nextOther->next;
    } else if (info->isNew) {
        info->isNew = false;
        info->item->SetVisibleUnlessTitle(sortOrder != 0);
        list->InsertChild(info->item, m_previous);
        if (m_nextOther->next == others->head) {
            // The last of its group carries the closing icon.
            info->item->SetSelectedIcon(true);
            if (CProgramItem* above = ControlAs<CProgramItem>(m_previous, CProgramItem_type))
                above->SetSelectedIcon(false);
            else if (!title)
                m_previous->SetVisible(true);
        }
        m_previous = info->item;
        m_nextOther = m_nextOther->next;
    } else if (StillThere(info->directory, info->parity)) {
        m_previous = info->item;
        m_nextOther = m_nextOther->next;
    } else {
        XsList<OtherInfo*>::Node* gone = m_nextOther;
        m_nextOther = gone->next;
        if (m_nextOther == others->head) {
            if (CProgramItem* above = ControlAs<CProgramItem>(m_previous, CProgramItem_type))
                above->SetSelectedIcon(true);
            else if (!title)
                m_previous->SetVisible(false);
        }
        others->Erase(gone);
        list->RemoveChild(info->item);
        Delete(info);
    }
    return true;
}

// A few entries at a time, so the screen keeps moving. When the list is up to
// date the thread is woken again after the interval.
bool CTitleScanner::Fill(CCompositeControl* list, DWORD sortOrder)
{
    if (m_scanning)
        return false;
    const DWORD start = GetTickCount();
    bool changed = false;
    do {
        if (!AddNext(list, sortOrder)) {
            if (m_thread && start - m_scannedAt >= m_interval) {
                m_scanning = 1;
                SetEvent(m_wake);
            }
            return changed;
        }
        changed = true;
    } while (GetTickCount() - start < 3);
    return true;
}
