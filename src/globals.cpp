// The launcher's global objects, made before main. Their memory is in objects.cpp;
// these are their initialisers and the table the C runtime calls them from. Written
// from the console's binary.
//
// The console's also ask for the objects to be destroyed at exit. The launcher leaves only
// by starting another program, so nothing here does.
#include <stdlib.h>
#include <string.h>

#include <xtl.h>

#include "config.h"
#include "menu.h"
#include "program_list.h"
#include "sounds.h"
#include "storage.h"
#include "vtables.h"

extern "C" char g_programList[];

extern "C" HRESULT __thiscall StorageSetLabel(CStorage* storage, const wchar_t* label);

extern "C" void PureCall()
{
    abort();
}

namespace {

const char kTitleData[] = "\\Device\\Harddisk0\\partition1\\tdata";
const char kUserData[] = "\\Device\\Harddisk0\\partition1\\udata";
const wchar_t kHardDiskName[] = L"Xbox Hard Disk";

void SetTable(CStorage* storage, void* const* table)
{
    *reinterpret_cast<void* const**>(storage) = table;
}

// What the hard disk and a memory unit have in common.
void ConstructStorage(CStorage* storage)
{
    SetTable(storage, CStorage_vtable);
    storage->m_name = nullptr;
    // An empty list of saved games.
    storage->m_saves.Initialise();
    storage->m_cancelled = 0;
    storage->m_cancelCheck = nullptr;
    storage->m_cancelContext = nullptr;
    storage->m_letter = 0;
    InitializeCriticalSection(&storage->m_lock);
}

}  // namespace

extern "C" void MakeConfig()
{
    g_config.Construct();
}

// The sounds are an array from new[], with its length in front.
extern "C" void MakeSounds()
{
    CSoundBank* bank = reinterpret_cast<CSoundBank*>(g_sounds);
    bank->m_sounds = nullptr;
    void* memory = xs_new_array(sizeof(DWORD) + CSoundBank::Count * sizeof(CWaveSound));
    if (!memory)
        return;
    *static_cast<DWORD*>(memory) = CSoundBank::Count;
    CWaveSound* sounds = reinterpret_cast<CWaveSound*>(static_cast<DWORD*>(memory) + 1);
    for (int i = 0; i < CSoundBank::Count; ++i)
        sounds[i].Construct();
    bank->m_sounds = sounds;
}

// The hard disk has the game data folders under two more drive letters.
extern "C" void MakeHardDisk()
{
    CStorage* disk = HardDisk();
    ConstructStorage(disk);
    SetTable(disk, CHardDisk_vtable);
    *reinterpret_cast<char*>(disk + 1) = 'S';
    disk->m_letter = 'V';
    disk->MapBody('S', kTitleData);
    disk->MapBody(disk->m_letter, kUserData);
    StorageSetLabel(disk, kHardDiskName);
}

extern "C" void MakeMemoryUnits()
{
    for (int i = 0; i < kMemoryUnits; ++i) {
        CMemoryUnit* unit = &MemoryUnits()[i];
        ConstructStorage(unit);
        unit->m_volumeName = nullptr;
        unit->m_mounted = 0;
        unit->m_formatted = 0;
        unit->m_port = 0;
        unit->m_slot = 0;
        SetTable(unit, CMemoryUnit_vtable);
    }
}

extern "C" void MakeProgramList()
{
    reinterpret_cast<CLaunchMenu*>(g_programList)->Construct();
}

// The C runtime calls every entry between ___xc_a and ___xc_z, which the linker
// fills from the .CRT$XC sections. In the console's order.
typedef void (*Initialiser)();
__attribute__((section(".CRT$XCU"), used)) Initialiser g_initialisers[] = {
    MakeConfig, MakeSounds, MakeHardDisk, MakeMemoryUnits, MakeProgramList,
};
