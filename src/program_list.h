// XShell's program list: the launch menu and its entries, written from the
// console's binary. Names are descriptions, not Microsoft's.
#pragma once

#include <string.h>

#include "dialogs.h"
#include "variables.h"
#include "vtables.h"
#include "descriptions.h"
#include "typeinfo.h"

// The C++ library strings in the original objects. Text shorter than the
// inline buffer is held in it.
struct XboxString {
    DWORD allocator;
    union {
        char inlined[16];
        char* pointer;
    };
    DWORD size;
    DWORD capacity;

    const char* c_str() const { return capacity < 16 ? inlined : pointer; }

    void Init()
    {
        size = 0;
        capacity = 15;
        inlined[0] = 0;
    }
    void Free()
    {
        if (capacity >= 16)
            xs_delete(pointer);
        Init();
    }
    void Assign(const char* text, size_t length)
    {
        if (length > capacity) {
            char* grown = static_cast<char*>(xs_new(length + 1));
            if (!grown)
                return;
            Free();
            pointer = grown;
            capacity = length;
        }
        char* to = capacity < 16 ? inlined : pointer;
        memmove(to, text, length);
        to[length] = 0;
        size = length;
    }
    void Assign(const char* text) { Assign(text, strlen(text)); }
};

// The C++ library's list in the original objects: a ring through a head node.
template <class T>
struct XsList {
    struct Node {
        Node* next;
        Node* previous;
        T value;
    };

    DWORD allocator;
    Node* head;
    DWORD size;

    void Init()
    {
        head = static_cast<Node*>(xs_new(sizeof(Node)));
        head->next = head->previous = head;
        size = 0;
    }
    Node* Begin() const { return head->next; }
    void InsertBefore(Node* at, const T& value)
    {
        Node* node = static_cast<Node*>(xs_new(sizeof(Node)));
        if (!node)
            return;
        node->next = at;
        node->previous = at->previous;
        node->value = value;
        at->previous->next = node;
        at->previous = node;
        ++size;
    }
    void PushBack(const T& value) { InsertBefore(head, value); }
    // Returns the node that followed.
    Node* Erase(Node* node)
    {
        Node* next = node->next;
        node->previous->next = next;
        next->previous = node->previous;
        xs_delete(node);
        --size;
        return next;
    }
    void Free()
    {
        while (head->next != head)
            Erase(head->next);
        xs_delete(head);
        head = nullptr;
    }
};

class CProgramItem;
struct OtherInfo;

// An executable that has its own entry and name: a game's default.xbe, or the
// first one found in its directory.
struct TitleInfo {
    XboxString directory;    // 00
    XboxString file;         // 1c
    DWORD written[2];        // 38  last write time; cleared once deleted
    DWORD totalSize[2];      // 40  of everything under the directory
    DWORD fileCount;         // 48
    XsList<OtherInfo*> others;  // 4c  its other executables
    wchar_t name[0x28];      // 58
    DWORD titleId;           // a8
    void* icon;              // ac
    CProgramItem* item;      // b0
    bool parity;             // b4  matches the scanner's when still on disk
    bool isNew;              // b5  not yet in the list control
    bool cannotDelete;       // b6
    bool sizeChanged;        // b7
};

// Any other executable.
struct OtherInfo {
    XboxString directory;    // 00
    XboxString file;         // 1c
    DWORD written[2];        // 38
    wchar_t name[0x28];      // 40
    DWORD titleId;           // 90
    CProgramItem* item;      // 94
    bool parity;             // 98
    bool isNew;              // 99
    bool cannotDelete;       // 9a
};

class CProgramItemEntry : public CMenuItem {
public:
    void SetScreenBody(CMenuScreen* screen);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void HighlightedBody();

    OtherInfo* m_other;  // 04
    TitleInfo* m_title;  // 08
    bool m_isTitle;      // 0c
    bool m_special1;     // 0d  has its own layout and help string 0x1E
    bool m_special2;     // 0e  help string 0x20
};

class CProgramItem : public CCompositeControl {
public:
    CProgramItem* Construct();
    void* DeletingDestructor(unsigned flags);
    static HRESULT __stdcall Create(void* context, const ControlDescription* description,
                                     CProgramItem** created);

    void SetVisibleUnlessTitle(bool visible);
    bool CanDelete() const;
    void Hide();
    // Deletes the title's files: 0 done, 1 something was left, 2 cancelled.
    int DeleteFiles(void* progress);
    void SetSize(DWORD low, DWORD high);
    void SetSelectedIcon(bool selected);
    void Layout(bool large);
    HRESULT SetOther(OtherInfo* other);
    HRESULT SetTitle(TitleInfo* title);

    CProgramItemEntry m_item;  // 64
};

// What one directory held, while it is being scanned.
struct ScanDirectory {
    DWORD executables;              // 00
    XboxString path;                // 04
    XsList<OtherInfo*> others;      // 20
    XsList<XboxString> subdirs;     // 2c
    OtherInfo* defaultXbe;          // 38
    ULONGLONG totalSize;            // 40
    DWORD fileCount;                // 48
};

// Finds titles on a thread of its own. The list control takes them from it a few
// at a time.
class CTitleScanner {
public:
    CTitleScanner* Construct();
    void Start(DWORD interval);
    void Stop();
    void Lock();
    void Unlock();
    // Brings the list control up to date; true if it changed.
    bool Fill(CCompositeControl* list, DWORD sortOrder);

    XsList<TitleInfo*> m_titles;      // 00
    XsList<OtherInfo*> m_others;      // 0c  executables that belong to no title
    XsList<TitleInfo*>::Node* m_nextTitle;  // 18
    XsList<OtherInfo*>::Node* m_nextOther;  // 1c
    CCommonControl* m_previous;       // 20  the entry placed last
    DWORD m_scanning;                 // 24
    DWORD m_stop;                     // 28
    HANDLE m_wake;                    // 2c
    HANDLE m_thread;                  // 30
    DWORD m_scannedAt;                // 34
    DWORD m_interval;                 // 38
    bool m_first;                     // 3c
    DWORD m_depth;                    // 40
    bool m_inSubdirectory;            // 44  never set in the original
    bool m_tools;                     // 45  scanning c:\devkit\tools
    bool m_diskParity;                // 46
    bool m_discParity;                // 47
    bool m_onDisc;                    // 48
    char m_path[0x107];               // 49  search pattern, ends in "*"
    CRITICAL_SECTION m_lock;          // 150
    DWORD m_trayCount;                // 16c
    DWORD m_accessCount;              // 170

private:
    static DWORD WINAPI Thread(void* scanner);
    void Pass();
    bool DiscChanged();
    void Scan();
    void CollectNested(TitleInfo* title);
    OtherInfo* Found(const WIN32_FIND_DATAA& found);
    void AddTitle(ScanDirectory* directory);
    void AddOther(XsList<OtherInfo*>& list, OtherInfo* info);
    void AddDashboard();
    void Descend(size_t length, const char* name);
    void Ascend(size_t length);
    bool Parity() const { return m_onDisc ? m_discParity : m_diskParity; }
    bool StillThere(const XboxString& directory, bool parity) const;
    bool AddNext(CCompositeControl* list, DWORD sortOrder);
};

static_assert(sizeof(CTitleScanner) == 0x174);

class CLaunchMenu : public CStdMenuScreen {
public:
    CLaunchMenu* Construct();
    void Destruct();
    void* DeletingDestructor(unsigned flags);
    HRESULT InitBody(void* context, const ControlDescription* description);
    bool HandleButtonBody(int button);
    int GetButtonHintBody(int kind);
    void HandleInputBody(void* a, DWORD b);
    void OnEnterBody();
    int Slot15Body();

    void ShowSortTitle();
    void StopScanning();
    void ApplySortOrder();
    void LayoutList();
    bool DeleteCurrent();

    // Deleting a title: confirm, then work on a thread, then report.
    void Confirmed(int result);
    int DeleteWork(void* progress);
    void Deleted(int result);
    static void __stdcall ConfirmedCallback(int result, void* menu);
    static int __stdcall DeleteWorkCallback(void* progress, void* menu);
    static void __stdcall DeletedCallback(int result, void* menu);

    CTitleScanner* m_scanner;  // 14
    bool m_sortOrder;          // 18
    CMenuItem* m_tools;        // 1c  what the X button opens
    bool m_stopped;            // 20
};

static_assert(sizeof(TitleInfo) == 0xb8);
static_assert(offsetof(TitleInfo, name) == 0x58);
static_assert(offsetof(TitleInfo, icon) == 0xac);
static_assert(offsetof(OtherInfo, cannotDelete) == 0x9a);
static_assert(sizeof(ScanDirectory) == 0x50);
static_assert(sizeof(CProgramItem) == 0x74);
static_assert(offsetof(CTitleScanner, m_path) == 0x49);
static_assert(offsetof(CTitleScanner, m_lock) == 0x150);
static_assert(sizeof(CLaunchMenu) == 0x24);

// Hands a texture image what to show; in images.cpp.
void SetImage(void* image, void* texture, DWORD width, DWORD height, DWORD second,
              DWORD secondWidth, DWORD secondHeight);
extern "C" void __stdcall FormatSize(DWORD low, DWORD high, wchar_t* out,
                                      DWORD count);

extern "C" void __thiscall SetScrollPosition(void* bar, int a, int b, int c,
                                             int d);
void ListRefresh(CCompositeControl* list);  // in list.cpp
extern "C" void __thiscall PlaySortSound(void* sounds);

