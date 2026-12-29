// Which characters count as letters, where the console asked its C runtime. RXDK's
// keeps to ASCII.
#pragma once

// ASCII's letters and Latin-1's; nothing further on.
inline bool IsLetter(wchar_t c)
{
    return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
           (c >= 0xC0 && c <= 0xFF && c != 0xD7 && c != 0xF7);  // times and divide
}
