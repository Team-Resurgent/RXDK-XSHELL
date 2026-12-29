// Who may sign in to the FTP server: set in Network Settings and kept in
// y:\xlaunch.ini with the launcher's other choices.
#pragma once
#include <xtl.h>

enum { kFtpUser, kFtpPassword };

const wchar_t* FtpAccount(int which);
// Both back to "xbox".
void FtpAccountReset();
// A "name=value" line of xlaunch.ini; false if it isn't one of these.
bool FtpAccountRead(const wchar_t* name, const wchar_t* value);
