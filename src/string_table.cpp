// The launcher's strings, one JSON file for each language in data. The console's
// XShell reads them all from a binary file, xlaunch.strings; what it makes of
// them in memory, which LookupString reads, is as here.
//
// A file is {"language": "English", "text": {"0x0017": "XDK LAUNCHER", ...}}.
// Every name starting "0x" is a string's number, in whatever objects it is put.
// The chosen theme's file, if it has one, need hold only what it changes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include <map>
#include <string>

#include <xtl.h>

#include "menu.h"
#include "theme.h"
#include "theme_colours.h"

extern "C" void* __stdcall LoadStrings(const void* language);

namespace {

const DWORD kMemory = 0x24830000;    // XMemAlloc attributes
const DWORD kLargestFile = 0x40000;  // several times what a language takes

const char* const kFiles[] = {"b:\\data\\english.json", "b:\\data\\japanese.json"};
const char* const kDefaults[] = {"b:\\Default\\data\\english.json",
                                 "b:\\Default\\data\\japanese.json"};

typedef std::map<DWORD, std::wstring> Strings;

struct Table {
    std::wstring language;
    Strings strings;
};

struct Json {
    const char* at;

    void Space()
    {
        while (*at == ' ' || *at == '\t' || *at == '\r' || *at == '\n')
            ++at;
    }

    bool Take(char wanted)
    {
        Space();
        if (*at != wanted)
            return false;
        ++at;
        return true;
    }

    bool Hex(DWORD& value)
    {
        value = 0;
        for (int i = 0; i < 4; ++i, ++at) {
            const char c = *at;
            if (c >= '0' && c <= '9')
                value = value * 16 + (c - '0');
            else if ((c | 0x20) >= 'a' && (c | 0x20) <= 'f')
                value = value * 16 + ((c | 0x20) - 'a' + 10);
            else
                return false;
        }
        return true;
    }

    // UTF-8 and JSON's escapes, to the console's UTF-16.
    bool String(std::wstring& to)
    {
        to.clear();
        if (!Take('"'))
            return false;
        while (*at != '"') {
            const BYTE first = static_cast<BYTE>(*at);
            if (first < 0x20)
                return false;  // the end, or a line not closed
            ++at;
            DWORD code = first;
            if (first == '\\') {
                switch (*at++) {
                case '"': code = '"'; break;
                case '\\': code = '\\'; break;
                case '/': code = '/'; break;
                case 'n': code = '\n'; break;
                case 'r': code = '\r'; break;
                case 't': code = '\t'; break;
                case 'b': code = '\b'; break;
                case 'f': code = '\f'; break;
                case 'u':
                    if (!Hex(code))
                        return false;
                    break;
                default: return false;
                }
            } else if (first >= 0x80) {
                const int more = first >= 0xf0 ? 3 : first >= 0xe0 ? 2 : 1;
                code = first & (0x3f >> more);
                for (int i = 0; i < more; ++i, ++at) {
                    if ((*at & 0xc0) != 0x80)
                        return false;
                    code = code << 6 | (*at & 0x3f);
                }
            }
            if (code >= 0x10000) {
                code -= 0x10000;
                to += static_cast<wchar_t>(0xd800 | code >> 10);
                code = 0xdc00 | (code & 0x3ff);
            }
            to += static_cast<wchar_t>(code);
        }
        ++at;
        return true;
    }

    bool Object(Table& table, int depth)
    {
        if (!Take('{'))
            return false;
        if (Take('}'))
            return true;
        std::wstring name, value;
        do {
            if (!String(name) || !Take(':'))
                return false;
            Space();
            if (*at == '{') {
                if (depth >= 4 || !Object(table, depth + 1))
                    return false;
                continue;
            }
            if (!String(value))
                return false;
            if (name == L"language")
                table.language = value;
            else if (!wcsncmp(name.c_str(), L"0x", 2))
                table.strings[wcstoul(name.c_str(), nullptr, 16)] = value;
        } while (Take(','));
        return Take('}');
    }
};

// Reads what it can. False with `line` 0 if there is no file, else the line it
// stopped at.
bool Read(const char* path, Table& table, int& line)
{
    line = 0;
    const HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr,
                                    OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    bool whole = false;
    const DWORD size = GetFileSize(file, nullptr);
    char* text = size <= kLargestFile ? static_cast<char*>(xs_new(size + 1)) : nullptr;
    DWORD read = 0;
    line = 1;
    if (text && ReadFile(file, text, size, &read, nullptr)) {
        text[read] = 0;
        // Past the mark some editors put at the start of UTF-8.
        Json json = {text + (strncmp(text, "\xef\xbb\xbf", 3) ? 0 : 3)};
        whole = json.Object(table, 0);
        if (!whole) {
            for (const char* c = text; c < json.at; ++c)
                line += *c == '\n';
        }
    }
    if (text)
        xs_delete(text);
    CloseHandle(file);
    return whole;
}

void Complain(const wchar_t* whose, const char* path, int line)
{
    wchar_t text[128];
    _snwprintf(text, 127, L"%s %S: mistake at line %d", whose, strrchr(path, '\\') + 1, line);
    text[127] = 0;
    ThemeReport(text);
}

// A count, then pairs of id and offset in order of id, then the text.
void* Build(const Strings& strings)
{
    size_t size = 4 + 8 * strings.size();
    for (const auto& entry : strings)
        size += (entry.second.size() + 1) * sizeof(wchar_t);
    DWORD* words = static_cast<DWORD*>(XMemAlloc(size, kMemory));
    if (!words) {
        SetLastError(ERROR_OUTOFMEMORY);
        return INVALID_HANDLE_VALUE;
    }
    words[0] = strings.size();
    DWORD at = 4 + 8 * strings.size();
    size_t i = 0;
    for (const auto& entry : strings) {
        words[1 + 2 * i] = entry.first;
        words[2 + 2 * i] = at;
        const size_t bytes = (entry.second.size() + 1) * sizeof(wchar_t);
        memcpy(reinterpret_cast<BYTE*>(words) + at, entry.second.c_str(), bytes);
        at += bytes;
        ++i;
    }
    return words;
}

}  // namespace

// INVALID_HANDLE_VALUE if no file is for the language.
extern "C" void* __stdcall LoadStrings(const void* language)
{
    for (size_t i = 0; i < sizeof(kFiles) / sizeof(kFiles[0]); ++i) {
        Table table;
        int line;
        // A mistake in Default's own file leaves what comes before it.
        if (!Read(kDefaults[i], table, line) && line)
            Complain(L"Default", kDefaults[i], line);
        if (table.language != static_cast<const wchar_t*>(language))
            continue;
        char chosen[MAX_PATH];
        AssetPath(kFiles[i], chosen);
        if (_stricmp(chosen, kDefaults[i])) {
            // A theme's file with a mistake is left out altogether.
            Table theme;
            if (Read(chosen, theme, line)) {
                for (const auto& entry : theme.strings)
                    table.strings[entry.first] = entry.second;
            } else if (line) {
                Complain(L"Theme's", chosen, line);
            }
        }
        return Build(table.strings);
    }
    return INVALID_HANDLE_VALUE;
}

// The table is a count, then pairs of id and offset in order of id.
extern "C" const wchar_t* __stdcall LookupString(void* table, DWORD id)
{
    const DWORD* words = static_cast<const DWORD*>(table);
    DWORD low = 0;
    DWORD high = words[0];
    while (low != high) {
        const DWORD middle = (low + high) / 2;
        const DWORD found = words[1 + 2 * middle];
        if (id == found)
            return reinterpret_cast<const wchar_t*>(static_cast<const char*>(table) +
                                                    words[2 + 2 * middle]);
        if (id < found)
            high = middle;
        else
            low = middle + 1;
    }
    return nullptr;
}
