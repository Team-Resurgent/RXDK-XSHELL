// Loading and playing the menu's sounds. Written from the console's binary.
#include <string.h>

#include "menu.h"
#include "sounds.h"
#include "theme.h"

CWaveSound* CWaveSound::Construct()
{
    m_device = nullptr;
    m_buffer = nullptr;
    m_file = nullptr;
    memset(&m_data, 0, sizeof(m_data));
    m_path = nullptr;
    m_volume = 0;
    m_open = 0;
    return this;
}

// The console's version does not release the file object either.
void CWaveSound::Destroy()
{
    if (m_path) {
        xs_delete(m_path);
        m_path = nullptr;
    }
    if (m_buffer) {
        m_buffer->Release();
        m_buffer = nullptr;
    }
    if (m_data.pvBuffer) {
        xs_delete(m_data.pvBuffer);
        m_data.pvBuffer = nullptr;
    }
    if (m_device) {
        m_device->Release();
        m_device = nullptr;
    }
    m_open = 0;
}

bool CWaveSound::Open(IDirectSound* device, const char* path, long volume)
{
    if (m_open || !device || !path)
        return false;
    m_open = 1;
    m_device = device;
    device->AddRef();
    const size_t size = strlen(path) + 1;
    m_path = static_cast<char*>(xs_new(size));
    if (!m_path)
        return false;
    memcpy(m_path, path, size);
    m_volume = volume;
    const bool loaded = Load();
    if (loaded)
        SetVolume(m_volume);
    return loaded;
}

bool CWaveSound::Load()
{
    LPCWAVEFORMATEX format = nullptr;
    if (FAILED(XWaveFileCreateMediaObject(m_path, &format, &m_file)))
        return false;

    DSBUFFERDESC description = {};
    description.dwSize = sizeof(description);
    description.lpwfxFormat = const_cast<LPWAVEFORMATEX>(format);
    if (FAILED(m_device->CreateSoundBuffer(&description, &m_buffer, nullptr)))
        return false;

    if (FAILED(m_file->GetLength(&m_data.dwMaxSize)))
        return false;
    m_data.pvBuffer = xs_new(m_data.dwMaxSize);
    if (!m_data.pvBuffer)
        return false;
    if (FAILED(m_file->Process(nullptr, &m_data)))
        return false;
    return SUCCEEDED(m_buffer->SetBufferData(m_data.pvBuffer, m_data.dwMaxSize));
}

void CWaveSound::SetVolume(long volume)
{
    if (m_open) {
        m_volume = volume;
        m_buffer->SetVolume(volume);
    }
}

bool CWaveSound::Playing()
{
    if (!m_open)
        return false;
    DWORD status = 0;
    if (FAILED(m_buffer->GetStatus(&status)))
        return false;
    return status & 1;
}

void CWaveSound::Rewind()
{
    if (m_open)
        m_buffer->SetCurrentPosition(0);
}

void CWaveSound::Play()
{
    if (m_open) {
        Rewind();
        m_buffer->Play(0, 0, 0);
    }
}

HRESULT CSoundBank::Load(IDirectSound* device)
{
    static const char* const files[Count] = {
        "b:\\sounds\\select_button.wav", "b:\\sounds\\back_button.wav",
        "b:\\sounds\\menu_item_select.wav", "b:\\sounds\\keyboard_stroke.wav",
        "b:\\sounds\\error.wav"};
    HRESULT result = S_OK;
    for (int i = 0; i < Count; ++i) {
        char path[MAX_PATH];
        AssetPath(files[i], path);
        if (!m_sounds[i].Open(device, path, 0))
            result = E_FAIL;
    }
    for (int i = 0; i < Count; ++i)
        m_sounds[i].SetVolume(-1200);
    return result;
}

DWORD CSoundBank::Playing(DWORD which)
{
    return which < Count && m_sounds[which].Playing();
}

static void PlayKind(void* bank, CSoundBank::Kind kind)
{
    static_cast<CSoundBank*>(bank)->m_sounds[kind].Play();
}

extern "C" void __thiscall PlaySelectSound(void* sounds);
extern "C" void __thiscall PlaySelectSound(void* sounds)
{
    PlayKind(sounds, CSoundBank::Select);
}

extern "C" void __thiscall PlayBackSound(void* sounds);
extern "C" void __thiscall PlayBackSound(void* sounds)
{
    PlayKind(sounds, CSoundBank::Back);
}

extern "C" void __thiscall PlayMoveSound(void* sounds);
extern "C" void __thiscall PlayMoveSound(void* sounds)
{
    PlayKind(sounds, CSoundBank::Move);
}

extern "C" void __thiscall PlaySortSound(void* sounds);
extern "C" void __thiscall PlaySortSound(void* sounds)
{
    PlayKind(sounds, CSoundBank::Key);
}

extern "C" void __thiscall PlayErrorSound(void* sounds);
extern "C" void __thiscall PlayErrorSound(void* sounds)
{
    PlayKind(sounds, CSoundBank::Error);
}
