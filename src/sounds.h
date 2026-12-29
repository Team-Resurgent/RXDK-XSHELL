// The menu's sounds: five wave files played through DirectSound. Written from
// the console's binary.
#pragma once

#include <xtl.h>
#include <dsound.h>


class CWaveSound {
public:
    CWaveSound* Construct();
    void Destroy();
    bool Open(IDirectSound* device, const char* path, long volume);
    void SetVolume(long volume);
    bool Playing();
    void Rewind();
    void Play();

    IDirectSound* m_device;        // 00
    IDirectSoundBuffer* m_buffer;  // 04
    XFileMediaObject* m_file;      // 08
    XMEDIAPACKET m_data;           // 0c  the samples and their size
    char* m_path;                  // 24
    long m_volume;                 // 28
    DWORD m_open;                  // 2c

private:
    bool Load();
};

static_assert(sizeof(XMEDIAPACKET) == 0x18);
static_assert(sizeof(CWaveSound) == 0x30);

// The five sounds, at g_sounds. The original's start-up code makes the array.
class CSoundBank {
public:
    enum Kind { Select, Back, Move, Key, Error, Count };

    HRESULT Load(IDirectSound* device);
    DWORD Playing(DWORD which);

    CWaveSound* m_sounds;
};
