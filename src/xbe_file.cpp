// Reading what a program's file says about itself: its title, its title id and
// the picture in its $$XTIMAGE section. Written from the console's binary.
#include <string.h>
#include <wchar.h>

#include <xtl.h>

#include "menu.h"
#include "xbe_file.h"

namespace {

const DWORD kHeaderRead = 0x1000;
const DWORD kXbeMagic = 0x48454258;  // XBEH
const DWORD kXprMagic = 0x30525058;  // XPR0
const DWORD kXprHeaderSize = 0x0C;
const DWORD kCertificateRead = 0x1EC;

// Where the header holds what is used.
const DWORD kBaseAt = 0x104;
const DWORD kHeadersSizeAt = 0x108;
const DWORD kCertificateAt = 0x118;
const DWORD kSectionCountAt = 0x11C;
const DWORD kSectionsAt = 0x120;

struct Section {
    DWORD flags, address, size, raw, rawSize, name;
    BYTE rest[0x38 - 24];
};
static_assert(sizeof(Section) == 0x38);

DWORD Field(const BYTE* header, DWORD at) { return *reinterpret_cast<const DWORD*>(header + at); }

// A failed read that set no error is still a failure.
HRESULT ReadError()
{
    const DWORD error = GetLastError();
    const HRESULT hr = static_cast<long>(error) > 0
                           ? static_cast<HRESULT>((error & 0xFFFF) | 0x80070000)
                           : static_cast<HRESULT>(error);
    return SUCCEEDED(hr) ? E_FAIL : hr;
}

bool Read(HANDLE file, void* into, DWORD size)
{
    DWORD read = 0;
    return ReadFile(file, into, size, &read, nullptr) && read == size;
}

// Opens the file and reads all of its headers. On success the caller closes
// the file and frees the headers.
HRESULT __stdcall OpenXbe(const char* path, HANDLE* file, BYTE** header)
{
    BYTE* headers = static_cast<BYTE*>(xs_new(kHeaderRead));
    if (!headers)
        return E_OUTOFMEMORY;

    HRESULT hr = S_OK;
    const HANDLE opened = CreateFileA(path, GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    if (opened == INVALID_HANDLE_VALUE) {
        const DWORD error = GetLastError();
        hr = static_cast<long>(error) > 0 ? static_cast<HRESULT>((error & 0xFFFF) | 0x80070000)
                                          : static_cast<HRESULT>(error);
    } else if (!Read(opened, headers, kHeaderRead)) {
        hr = ReadError();
    } else if (Field(headers, 0) != kXbeMagic) {
        hr = E_INVALIDARG;
    } else if (Field(headers, kHeadersSizeAt) > kHeaderRead) {
        const DWORD size = Field(headers, kHeadersSizeAt);
        BYTE* all = static_cast<BYTE*>(xs_new(size));
        if (!all) {
            hr = E_OUTOFMEMORY;
        } else {
            memcpy(all, headers, kHeaderRead);
            xs_delete(headers);
            headers = all;
            if (!Read(opened, headers + kHeaderRead, size - kHeaderRead))
                hr = ReadError();
        }
    }

    if (FAILED(hr)) {
        xs_delete(headers);
        if (opened != INVALID_HANDLE_VALUE)
            CloseHandle(opened);
        return hr;
    }
    *file = opened;
    *header = headers;
    return hr;
}

// The contents of the section called `name`, in memory the caller frees.
HRESULT __stdcall ReadSection(HANDLE file, const BYTE* header, const char* name, BYTE** data,
                               DWORD* size)
{
    *data = nullptr;
    *size = 0;
    const DWORD base = Field(header, kBaseAt);
    const Section* section =
        reinterpret_cast<const Section*>(header + (Field(header, kSectionsAt) - base));
    const DWORD count = Field(header, kSectionCountAt);
    for (DWORD i = 0; i < count; ++i, ++section) {
        if (_stricmp(reinterpret_cast<const char*>(header + (section->name - base)), name))
            continue;
        SetFilePointer(file, section->raw, nullptr, FILE_BEGIN);
        const DWORD wanted = section->rawSize;
        BYTE* contents = static_cast<BYTE*>(xs_new(wanted));
        if (!contents)
            return E_OUTOFMEMORY;
        if (!Read(file, contents, wanted))
            return ReadError();  // as the original, the memory is not freed
        *data = contents;
        *size = wanted;
        return S_OK;
    }
    return E_INVALIDARG;
}

}  // namespace

extern "C" HRESULT __stdcall LoadImageSection(const char* path, const char* name, BYTE** data,
                                               DWORD* size)
{
    *data = nullptr;
    *size = 0;
    HANDLE file = INVALID_HANDLE_VALUE;
    BYTE* header = nullptr;
    HRESULT hr = OpenXbe(path, &file, &header);
    if (SUCCEEDED(hr)) {
        hr = ReadSection(file, header, name, data, size);
        CloseHandle(file);
        xs_delete(header);
    }
    return hr;
}

// Any of the results may be null. The picture is a texture: its header in
// ordinary memory, its pixels in contiguous memory.
extern "C" HRESULT __stdcall ReadXbeInfo(const char* path, DWORD* titleId, wchar_t* name,
                                          DWORD count, void** icon)
{
    if (titleId)
        *titleId = 0;
    if (name)
        *name = 0;
    if (icon)
        *icon = nullptr;

    HANDLE file = INVALID_HANDLE_VALUE;
    BYTE* header = nullptr;
    const HRESULT hr = OpenXbe(path, &file, &header);
    if (FAILED(hr))
        return hr;

    if (titleId || name) {
        const DWORD at = Field(header, kCertificateAt) - Field(header, kBaseAt);
        BYTE certificate[kCertificateRead];
        if (SetFilePointer(file, at, nullptr, FILE_BEGIN) != INVALID_SET_FILE_POINTER
            && Read(file, certificate, sizeof(certificate))) {
            if (titleId)
                *titleId = Field(certificate, 8);
            if (name && count) {
                wcsncpy(name, reinterpret_cast<const wchar_t*>(certificate + 12), count);
                name[count - 1] = 0;
            }
        }
    }

    BYTE* image = nullptr;
    DWORD imageSize = 0;
    if (icon && SUCCEEDED(ReadSection(file, header, "$$XTIMAGE", &image, &imageSize))) {
        const DWORD magic = Field(image, 0);
        const DWORD totalSize = Field(image, 4);
        const DWORD headerSize = Field(image, 8);
        if (magic == kXprMagic && totalSize > headerSize) {
            void* resource = xs_new(headerSize - kXprHeaderSize);
            if (resource) {
                void* pixels = D3D_AllocContiguousMemory(totalSize - headerSize,
                                                         D3DTEXTURE_ALIGNMENT);
                if (pixels) {
                    memcpy(resource, image + kXprHeaderSize, headerSize - kXprHeaderSize);
                    memcpy(pixels, image + headerSize, totalSize - headerSize);
                    *icon = resource;
                    static_cast<D3DResource*>(*icon)->Register(pixels);
                } else {
                    xs_delete(resource);
                }
            }
        }
        // As the original: the section is only freed when no picture was made.
        if (!*icon)
            xs_delete(image);
    }

    CloseHandle(file);
    xs_delete(header);
    return hr;
}
