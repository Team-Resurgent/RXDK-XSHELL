// "Programs Drive": the drive whose devkit folder the launcher lists programs
// from. The console's XShell only looks at E:.
#pragma once

#include <xtl.h>

// Maps the other partitions, and goes back to E: if the saved drive is not
// there. Call once the settings are loaded.
void ProgramsDriveStart();

// The folder's pattern for the scanner, "c:\devkit\*" for E:.
const char* ProgramsPattern();
const char* ToolsPattern();
// The letter the console calls a path XShell reaches through `letter`, or 0.
char ProgramsDriveName(char letter);
// The partition behind a letter XShell reaches programs through, or null.
const char* ProgramsDevice(char letter);

// For xlaunch.ini.
bool ProgramsDriveRead(const wchar_t* name, const wchar_t* value);
const wchar_t* ProgramsDriveSaved();
void ProgramsDriveReset();
