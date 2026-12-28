/* Test GetIconInfo on a shared resource cursor loaded by another process.
 * Build: x86_64-w64-mingw32-gcc -O2 -Wall -Wextra -o shared-cursor.exe shared-cursor.c -luser32 -lgdi32
 * Run: wine shared-cursor.exe
 */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

static int read_shared_cursor(HCURSOR cursor)
{
    ICONINFO info;

    if (!GetIconInfo(cursor, &info))
    {
        printf("foreign cursor unreadable: %lu\n", GetLastError());
        return 1;
    }

    printf("foreign cursor readable: hotspot=(%lu,%lu)\n", info.xHotspot, info.yHotspot);
    if (info.hbmColor) DeleteObject(info.hbmColor);
    if (info.hbmMask) DeleteObject(info.hbmMask);
    return info.fIcon ? 2 : 0;
}

int main(int argc, char **argv)
{
    char program[MAX_PATH], command[MAX_PATH + 64];
    DWORD length, status;
    STARTUPINFOA startup = { .cb = sizeof(startup) };
    PROCESS_INFORMATION child;
    HCURSOR cursor;

    if (argc == 2) return read_shared_cursor((HCURSOR)(ULONG_PTR)strtoull(argv[1], NULL, 16));
    cursor = LoadCursorA(NULL, MAKEINTRESOURCEA(32512));
    length = GetModuleFileNameA(NULL, program, MAX_PATH);
    if (!cursor || !length || length == MAX_PATH) return 3;
    snprintf(command, sizeof(command), "\"%s\" %llx", program, (unsigned long long)(ULONG_PTR)cursor);
    if (!CreateProcessA(NULL, command, NULL, NULL, TRUE, 0, NULL, NULL, &startup, &child)) return 4;
    CloseHandle(child.hThread);
    status = WaitForSingleObject(child.hProcess, 10000);
    if (status != WAIT_OBJECT_0 || !GetExitCodeProcess(child.hProcess, &status)) status = 5;
    CloseHandle(child.hProcess);
    return (int)status;
}
