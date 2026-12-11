/* uirec: which hRecord does an external record UI handler (MsiSetExternalUIRecord) get for messages without data,
 * such as INSTALLMESSAGE_INITIALIZE at MsiOpenPackage? Prints type, handle and MsiRecordGetFieldCount.
 * #116: Wine passed a handle wrapping NULL; Adobe's updater looped over its "fields" (count -1) for 22 min.
 * Usage: uirec.exe C:\path\some.msi   Build: i686-w64-mingw32-gcc -O2 -o uirec.exe uirec.c -lmsi */
#include <windows.h>
#include <msi.h>
#include <msiquery.h>
#include <stdio.h>

static int n;
static INT CALLBACK handler( void *ctx, UINT type, MSIHANDLE rec )
{
    if (n++ < 12) printf( "type %08x hRecord %lu fields %d\n", type, rec, rec ? (int)MsiRecordGetFieldCount( rec ) : -2 );
    return 0;
}

int wmain( int argc, WCHAR **argv )
{
    MSIHANDLE pkg = 0; UINT r;
    if (argc < 2) return 2;
    MsiSetInternalUI( INSTALLUILEVEL_NONE, NULL );
    r = MsiSetExternalUIRecord( handler, 0xffffffff, NULL, NULL );
    printf( "MsiSetExternalUIRecord %u\n", r );
    r = MsiOpenPackageW( argv[1], &pkg );
    printf( "MsiOpenPackage %u\n", r );
    if (pkg) MsiCloseHandle( pkg );
    printf( "MsiRecordGetFieldCount(0) = %d\n", (int)MsiRecordGetFieldCount( 0 ) );
    return 0;
}
