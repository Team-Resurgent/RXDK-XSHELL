// Background music. A theme has it by holding sounds\music.ogg, which is decoded
// from the disk as it plays, over and over; "Theme Music" in the system settings
// turns it off or sets how loud it is.
#include <wchar.h>

#include <xtl.h>

#include "menu.h"
#include "music.h"
#include "saved_settings.h"
#include "settings.h"
#include "theme.h"
#include "theme_colours.h"
#include "vtables.h"

#define STB_VORBIS_HEADER_ONLY
#define STB_VORBIS_NO_PUSHDATA_API
#include "../third_party/stb/stb_vorbis.c"

extern "C" const char MusicValue_tableDataType[];
extern "C" const char MusicValue_toggleTableDataType[];

namespace {

const DWORD kMusicId = 0xf4;  // no setting of the console's has it

// Off, then three loudnesses, in hundredths of a decibel.
const DWORD kLevels = 4;
const wchar_t* const kNames[kLevels] = {L"Off", L"Low", L"Medium", L"High"};
const long kVolumes[kLevels] = {0, -2400, -1200, 0};
const DWORD kStockLevel = 3;  // High

// The sound buffer is a ring that plays round and round; a thread keeps it
// filled just ahead of where it is playing. Under a second at 44100 Hz stereo.
const DWORD kRing = 0x20000;

// All the decoder's memory, handed to it: left to find its own it runs out, the C
// library's heap being small here. A stereo 44100 Hz track needs under 256 KB.
const int kDecoderMemory = 0x80000;

DWORD s_level = kStockLevel;
stb_vorbis* s_file;
IDirectSoundBuffer* s_buffer;
short* s_ring;
int s_channels;
DWORD s_written;  // bytes into the ring
bool s_playing;
bool s_loaded;
bool s_failed;  // there is a track, and it would not play

// Decodes the next `bytes`, going back to the start of the track at its end.
void Fill(DWORD bytes)
{
    bool rewound = false;
    while (bytes) {
        const DWORD run = bytes < kRing - s_written ? bytes : kRing - s_written;
        short* to = s_ring + s_written / sizeof(short);
        const int frames = stb_vorbis_get_samples_short_interleaved(
            s_file, s_channels, to, static_cast<int>(run / sizeof(short)));
        DWORD made = static_cast<DWORD>(frames) * s_channels * sizeof(short);
        if (!made) {
            if (!rewound) {
                stb_vorbis_seek_start(s_file);
                rewound = true;
                continue;
            }
            made = run;  // nothing can be read: silence
            memset(to, 0, made);
        }
        rewound = false;
        s_written = (s_written + made) % kRing;
        bytes -= made;
    }
}

DWORD WINAPI Feed(void*)
{
    const DWORD frame = s_channels * sizeof(short);
    for (;;) {
        Sleep(30);
        DWORD playing = 0;
        if (FAILED(s_buffer->GetCurrentPosition(&playing, nullptr)))
            continue;
        const DWORD room = ((playing + kRing - s_written) % kRing) / frame * frame;
        if (room >= kRing / 8)
            Fill(room);
    }
}

void Apply()
{
    if (!s_loaded)
        return;
    if (!s_level) {
        s_buffer->Stop();
        s_playing = false;
        return;
    }
    s_buffer->SetVolume(kVolumes[s_level]);
    if (!s_playing) {
        s_buffer->Play(0, 0, DSBPLAY_LOOPING);
        s_playing = true;
    }
}

bool Open(IDirectSound* device, const char* path)
{
    int error = 0;
    stb_vorbis_alloc memory = {static_cast<char*>(xs_new(kDecoderMemory)), kDecoderMemory};
    if (!memory.alloc_buffer)
        return false;
    s_file = stb_vorbis_open_filename(path, &error, &memory);
    if (!s_file)
        return false;
    const stb_vorbis_info info = stb_vorbis_get_info(s_file);
    s_channels = info.channels < 2 ? 1 : 2;

    WAVEFORMATEX format = {};
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = static_cast<WORD>(s_channels);
    format.nSamplesPerSec = info.sample_rate;
    format.wBitsPerSample = 16;
    format.nBlockAlign = static_cast<WORD>(s_channels * sizeof(short));
    format.nAvgBytesPerSec = info.sample_rate * format.nBlockAlign;
    DSBUFFERDESC description = {};
    description.dwSize = sizeof(description);
    description.lpwfxFormat = &format;

    s_ring = static_cast<short*>(xs_new(kRing));
    if (!s_ring || FAILED(device->CreateSoundBuffer(&description, &s_buffer, nullptr)) ||
        FAILED(s_buffer->SetBufferData(s_ring, kRing)))
        return false;
    Fill(kRing);  // all of it, leaving s_written back at the start

    DWORD id = 0;
    const HANDLE thread = CreateThread(nullptr, 0x10000, Feed, nullptr, 0, &id);
    if (!thread)
        return false;
    SetThreadPriority(thread, THREAD_PRIORITY_ABOVE_NORMAL);
    CloseHandle(thread);
    return true;
}

class CMusicValue : public CValueItem {
public:
    const wchar_t* TitleText() { return L"Theme Music"; }
    void Help();
    bool FormatBody(wchar_t* text, DWORD* count);
    bool SetTextBody(const wchar_t*) { return false; }
    DWORD StateBody() { return 0; }
    CPopupHandler* HandlerBody() { return nullptr; }

    void* const* m_toggle;  // the CToggleableValue base
};

static_assert(sizeof(CMusicValue) == 0x28);

CMusicValue* s_setting;

// Entered with the address of the base inside the setting.
struct CMusicToggle {
    void ToggleBody(int)
    {
        s_level = (s_level + 1) % kLevels;
        Apply();
        AsSavedSettings(g_settings)->Save();
        if (s_setting)
            s_setting->NotifyChanged();
    }
};

void CMusicValue::Help()
{
    g_menuSystem->SetHelpText(s_loaded   ? L"Press A to change how loud the music is"
                              : s_failed ? L"The theme's music.ogg could not be played"
                                         : L"This theme has no music",
                              0, colour::kText);
}

bool CMusicValue::FormatBody(wchar_t* text, DWORD* count)
{
    const DWORD size = *count;
    wcsncpy(text, kNames[s_level], size - 1);
    text[size - 1] = 0;
    *count = static_cast<DWORD>(wcslen(text));
    return true;
}

}  // namespace

void MusicStart(IDirectSound* device)
{
    char path[MAX_PATH];
    AssetPath("b:\\sounds\\music.ogg", path);
    if (!device || GetFileAttributesA(path) == 0xFFFFFFFF)
        return;
    s_loaded = Open(device, path);
    s_failed = !s_loaded;
    Apply();
}

bool MusicRead(const wchar_t* name, const wchar_t* value)
{
    if (_wcsicmp(name, L"ThemeMusic"))
        return false;
    if (value) {
        const DWORD level = wcstoul(value, nullptr, 0);
        s_level = level < kLevels ? level : kStockLevel;
    }
    return true;
}

DWORD MusicLevel() { return s_level; }

void MusicReset()
{
    s_level = kStockLevel;
    Apply();
}

// The compiler needs these pointed at before SLOT, being only declared here.
SEEN(&CValueItem::CheckTextBody);
SEEN(&CValueItem::ResetBody);

extern "C" void RegisterMusicSetting();
extern "C" void RegisterMusicSetting()
{
    void* memory = xs_new(sizeof(CMusicValue));
    if (!memory)
        return;
    CMusicValue* setting = static_cast<CMusicValue*>(memory);
    setting->CValueItem::Construct();
    extern const VTable<9> MusicValue_tableData;
    extern const VTable<1> MusicValue_toggleTableData;
    *reinterpret_cast<void* const**>(setting) = MusicValue_tableData.slot;
    setting->m_toggle = MusicValue_toggleTableData.slot;
    setting->Register(kMusicId, 0, 0, 0);
    s_setting = setting;
}

extern const VTable<9> MusicValue_tableData = {
    MusicValue_tableDataType,
    {
        SLOT(CMusicValue::TitleText),    // 00
        SLOT(CMusicValue::Help),         // 01
        SLOT(CMusicValue::TitleText),    // 02  the caption
        SLOT(CMusicValue::FormatBody),   // 03
        SLOT(CMusicValue::SetTextBody),  // 04
        SLOT(CMusicValue::StateBody),    // 05
        SLOT(CValueItem::CheckTextBody), // 06
        SLOT(CValueItem::ResetBody),     // 07
        SLOT(CMusicValue::HandlerBody),  // 08
    },
};

extern const VTable<1> MusicValue_toggleTableData = {
    MusicValue_toggleTableDataType,
    {
        SLOT(CMusicToggle::ToggleBody),  // 00
    },
};
