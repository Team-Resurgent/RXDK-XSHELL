// The launcher's global objects that more than one file uses. Each is the memory
// of an object whose class another header describes; globals.cpp and start-up
// construct them. The number after each is where the console's binary kept it.
#include <xtl.h>

extern "C" {

alignas(8) BYTE g_settings[0x26C];                         // 001c5050
alignas(8) BYTE g_frame[0xD4];                             // 001c5830
alignas(8) BYTE g_config[0x418];                           // 001c5908
alignas(8) BYTE g_sounds[0x8];                             // 001c5d20
alignas(8) BYTE g_hardDisk[0x78];                          // 001c5d28
alignas(8) BYTE g_memoryUnitData[8 * 0x64];                // 001c5da0
alignas(8) BYTE g_programList[0x24];                       // 001c60c0
alignas(8) BYTE g_fontCache[0x10];                         // 001c9864
void* g_controlContext = INVALID_HANDLE_VALUE;             // 001bdd84
DWORD g_accountsStale;                                     // 001c5034
void* g_menuSystem;                                        // 001c5038
void* g_keyboard;                                          // 001c54b0

}  // extern "C"
