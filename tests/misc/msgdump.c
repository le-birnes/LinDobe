/* msgdump: print the English messages of a DLL's message table for an id range (to copy Windows' wording).
 * Usage: msgdump.exe bitsmsg.dll 0x80190190 0x80190200   Build: x86_64-w64-mingw32-gcc -O2 -municode -o msgdump.exe msgdump.c */
#include <windows.h>
#include <stdio.h>
#include <wchar.h>
int wmain( int argc, WCHAR **argv )
{
    HMODULE mod = LoadLibraryExW( argv[1], NULL, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE );
    DWORD first = wcstoul( argv[2], NULL, 16 ), last = wcstoul( argv[3], NULL, 16 ), id;
    if (!mod) { printf( "load failed %lu\n", GetLastError() ); return 1; }
    for (id = first; id <= last; id++)
    {
        WCHAR buf[1024]; char out[3072]; DWORD n = FormatMessageW( FORMAT_MESSAGE_FROM_HMODULE | FORMAT_MESSAGE_IGNORE_INSERTS,
                                                       mod, id, MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), buf, 1024, NULL );
        if (!n) continue;
        while (n && (buf[n-1] == '\r' || buf[n-1] == '\n')) buf[--n] = 0;
        WideCharToMultiByte( CP_UTF8, 0, buf, -1, out, sizeof(out), NULL, NULL );
        printf( "%#lx\t%s\n", id, out );
    }
    return 0;
}
