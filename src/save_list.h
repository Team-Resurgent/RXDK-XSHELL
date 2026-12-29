// The list of a drive's saved games, by title, written from the console's binary.
// Each title is itself a list of its saves. Nothing in the launcher reads it
// but CStorage::ReadSaves, which fills it.
#pragma once
#include <xtl.h>

#include "menu.h"

class CStorage;

// A list that owns its items and deletes them with it. The order of the fields
// is the console's; the objects holding one are laid out around it.
template <class T>
struct SaveList {
    struct Node {
        T* item;
        Node* next;
        Node* previous;
    };

    DWORD count;
    Node* head;
    Node* tail;
    Node* cursor;
    DWORD cursorPosition;
    BOOL owns;
    DWORD unused;

    void Initialise()
    {
        count = 0;
        head = tail = cursor = nullptr;
        cursorPosition = 0;
        owns = TRUE;
        unused = 0;
    }

    HRESULT Append(T* item)
    {
        Node* node = static_cast<Node*>(xs_new(sizeof(Node)));
        if (!node)
            return E_OUTOFMEMORY;
        node->item = item;
        node->next = nullptr;
        node->previous = tail;
        if (!head) {
            head = cursor = node;
            cursorPosition = 0;
        } else {
            tail->next = node;
        }
        tail = node;
        ++count;
        return S_OK;
    }

    void Clear()
    {
        while (head) {
            Node* node = head;
            head = node->next;
            if (owns && node->item) {
                node->item->Destruct();
                xs_delete(node->item);
            }
            xs_delete(node);
        }
        count = 0;
        tail = cursor = nullptr;
        cursorPosition = 0;
    }
};

// One saved game.
struct SaveGame {
    wchar_t* m_name;
    DWORD m_unused;
    char* m_leaf;       // the last part of the directory
    char* m_directory;
    SYSTEMTIME m_written;

    void Initialise();
    void Destruct();
    HRESULT Read(const XGAME_FIND_DATA* found);
};

// A title's saves.
struct SaveTitle {
    SaveList<SaveGame> m_saves;
    wchar_t* m_title;   // TitleName from titlemeta.xbx
    DWORD m_unused;
    char* m_leaf;
    char* m_directory;

    void Initialise();
    void Destruct();
    HRESULT Read(const char* directory, CStorage* storage);
    HRESULT ReadSaves(const char* titleId, CStorage* storage);
};

static_assert(sizeof(SaveList<SaveGame>) == 0x1c);
static_assert(sizeof(SaveGame) == 0x20);
static_assert(sizeof(SaveTitle) == 0x2c);
