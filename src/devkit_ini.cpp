// Settings XShell reads from C:\DEVKIT\XONLINE.INI, such as the name of the
// Xbox Live network. Written from the console's binary.
#include <stdio.h>
#include <string.h>


// Copies what follows the '=' on the first line containing `key`. 0 if there is
// no such line.
extern "C" int __stdcall ReadXonlineSetting(const char* key, char* value,
                                             int size);

extern "C" int __stdcall ReadXonlineSetting(const char* key, char* value, int size)
{
    FILE* file = fopen("C:\\DEVKIT\\XONLINE.INI", "rt");
    if (!file)
        return 0;

    int found = 0;
    char line[0x104];
    while (fgets(line, sizeof(line), file)) {
        // The console's C library turns CR LF into LF when reading text. RXDK's
        // does not, so both are removed here.
        line[strcspn(line, "\r\n")] = 0;
        if (!strstr(line, key))
            continue;
        if (const char* equals = strstr(line, "=")) {
            strncpy(value, equals + 1, size - 1);
            value[size - 1] = 0;
            found = 1;
        }
        break;
    }
    fclose(file);
    return found;
}
