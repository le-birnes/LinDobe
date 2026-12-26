/* Private namespaces: CreateBoundaryDescriptor, AddSIDToBoundaryDescriptor, CreatePrivateNamespace, ... as Microsoft's
 * .NET Framework uses them when it starts. Prints one line per check; compare the output with Windows'.
 * Build: x86_64-w64-mingw32-gcc -O2 -Wall -o privns.exe privns.c -ladvapi32   (i686 for the 32-bit one) */
#define _WIN32_WINNT 0x0a00
#include <windows.h>
#include <sddl.h>
#include <stdio.h>

#ifndef CREATE_BOUNDARY_DESCRIPTOR_ADD_APPCONTAINER_SID
#define CREATE_BOUNDARY_DESCRIPTOR_ADD_APPCONTAINER_SID 0x1
#endif
WINBASEAPI BOOL WINAPI AddIntegrityLabelToBoundaryDescriptor(HANDLE*,PSID);

static void sid( const WCHAR *str, PSID *ret ) { if (!ConvertStringSidToSidW( str, ret )) printf( "bad sid %ls\n", str ); }

static HANDLE boundary( const WCHAR *name, const WCHAR *s1, const WCHAR *s2 )
{
    HANDLE b = CreateBoundaryDescriptorW( name, 0 );
    const WCHAR *s[] = { s1, s2 };
    int i;
    for (i = 0; i < 2; i++) if (s[i]) { PSID p; sid( s[i], &p ); if (!AddSIDToBoundaryDescriptor( &b, p )) printf( "AddSID %ls failed %lu\n", s[i], GetLastError() ); LocalFree( p ); }
    return b;
}

#define T(what, expr) do { HANDLE h_; SetLastError( 0xdead ); h_ = (HANDLE)(expr); printf( "%-58s %s error %lu\n", what, h_ ? "ok  " : "NULL", GetLastError() ); last = h_; } while (0)
#define TB(what, expr) do { BOOL r_; SetLastError( 0xdead ); r_ = (expr) & 0xff; printf( "%-58s %d error %lu\n", what, !!r_, GetLastError() ); } while (0)

static int child(void)
{
    HANDLE last, b = boundary( L"lindobe-test", L"S-1-1-0", NULL ), ns, m;
    T( "  child: open namespace, other alias", OpenPrivateNamespaceW( b, L"childalias" )); ns = last;
    T( "  child: open the parent's mutex", OpenMutexW( SYNCHRONIZE, FALSE, L"childalias\\mut" )); m = last;
    T( "  child: open it by the parent's alias", OpenMutexW( SYNCHRONIZE, FALSE, L"alias1\\mut" ));
    T( "  child: open the parent's file mapping", OpenFileMappingW( FILE_MAP_READ, FALSE, L"childalias\\map" ));
    if (last) { const char *p = MapViewOfFile( last, FILE_MAP_READ, 0, 0, 0 ); printf( "  child: reads \"%s\"\n", p ? p : "(null)" ); }
    T( "  child: create event in it", CreateEventW( NULL, 0, 0, L"childalias\\ev" ));
    DeleteBoundaryDescriptor( b );
    b = boundary( L"lindobe-test", L"S-1-5-32-545", NULL );
    T( "  child: same name, other SID", OpenPrivateNamespaceW( b, L"other" ));
    if (m) CloseHandle( m );
    if (ns) TB( "  child: close namespace", ClosePrivateNamespace( ns, 0 ));
    fflush( stdout );
    return 0;
}

static void details(void)
{
    HANDLE last, b1 = boundary( L"lindobe-d", L"S-1-1-0", L"S-1-5-32-545" ), b2, ns, ns2, m;
    PSID p;

    T( "two SIDs, create", CreatePrivateNamespaceW( NULL, b1, L"Dt1" )); ns = last;
    b2 = boundary( L"lindobe-d", L"S-1-5-32-545", L"S-1-1-0" );
    T( "the SIDs in the other order, open", OpenPrivateNamespaceW( b2, L"Dt2" )); if (last) ClosePrivateNamespace( last, 0 );
    DeleteBoundaryDescriptor( b2 );
    b2 = boundary( L"LINDOBE-D", L"S-1-1-0", L"S-1-5-32-545" );
    T( "the name in upper case, open", OpenPrivateNamespaceW( b2, L"Dt3" )); if (last) ClosePrivateNamespace( last, 0 );
    DeleteBoundaryDescriptor( b2 );
    b2 = boundary( L"lindobe-d2", L"S-1-1-0", NULL );
    T( "another namespace, alias in use", CreatePrivateNamespaceW( NULL, b2, L"Dt1" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    T( "another namespace, alias in use in upper case", CreatePrivateNamespaceW( NULL, b2, L"DT1" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    T( "it wasn't left behind", OpenPrivateNamespaceW( b2, L"Dt4" )); if (last) ClosePrivateNamespace( last, 0 );
    T( "mutex by the alias in upper case", CreateMutexW( NULL, FALSE, L"DT1\\mut" )); if (last) CloseHandle( last );
    T( "mutex Dt1\\mut", CreateMutexW( NULL, FALSE, L"Dt1\\mut" )); m = last;
    T( "mutex Dt1\\MUT", OpenMutexW( SYNCHRONIZE, FALSE, L"Dt1\\MUT" ));
    T( "mutex Dt1\\sub\\mut", CreateMutexW( NULL, FALSE, L"Dt1\\sub\\mut" ));
    T( "mutex Dt1\\", CreateMutexW( NULL, FALSE, L"Dt1\\" ));
    T( "mutex Dt1", CreateMutexW( NULL, FALSE, L"Dt1" ));
    T( "mutex \\Dt1\\mut", OpenMutexW( SYNCHRONIZE, FALSE, L"\\Dt1\\mut" ));
    T( "Local\\Dt1\\mut", OpenMutexW( SYNCHRONIZE, FALSE, L"Local\\Dt1\\mut" ));
    T( "open with a second alias", OpenPrivateNamespaceW( b1, L"Dt5" )); ns2 = last;
    TB( "destroy by the first", ClosePrivateNamespace( ns, PRIVATE_NAMESPACE_FLAG_DESTROY ));
    T( "the second alias still works", OpenMutexW( SYNCHRONIZE, FALSE, L"Dt5\\mut" ));
    T( "create a mutex by it", CreateMutexW( NULL, FALSE, L"Dt5\\mut5" ));
    T( "open the destroyed one again", OpenPrivateNamespaceW( b1, L"Dt6" ));
    T( "create a new one while the old is open", CreatePrivateNamespaceW( NULL, b1, L"Dt7" )); ns = last;
    T( "mutex isn't in the new one", OpenMutexW( SYNCHRONIZE, FALSE, L"Dt7\\mut" ));
    if (ns2) TB( "close the old one", ClosePrivateNamespace( ns2, 0 ));
    T( "a mutex in the new one", CreateMutexW( NULL, FALSE, L"Dt7\\mut7" )); m = last;
    if (ns) TB( "close it, the mutex stays open", ClosePrivateNamespace( ns, 0 ));
    T( "open the namespace", OpenPrivateNamespaceW( b1, L"Dt8" )); if (last) ClosePrivateNamespace( last, 0 );
    T( "create the namespace", CreatePrivateNamespaceW( NULL, b1, L"Dt9" )); if (last) ClosePrivateNamespace( last, 0 );
    if (m) CloseHandle( m );
    T( "alias with a backslash", CreatePrivateNamespaceW( NULL, b2, L"a\\b" )); ns = last;
    T( "mutex a\\b\\mut", CreateMutexW( NULL, FALSE, L"a\\b\\mut" ));
    if (ns) ClosePrivateNamespace( ns, PRIVATE_NAMESPACE_FLAG_DESTROY );
    T( "empty alias", CreatePrivateNamespaceW( NULL, b2, L"" )); ns = last;
    T( "mutex \\mut", CreateMutexW( NULL, FALSE, L"\\mut" ));
    if (ns) ClosePrivateNamespace( ns, PRIVATE_NAMESPACE_FLAG_DESTROY );
    T( "NULL boundary, create", CreatePrivateNamespaceW( NULL, NULL, L"x1" ));
    T( "NULL boundary, open", OpenPrivateNamespaceW( NULL, L"x1" ));
    sid( L"S-1-16-8192", &p );
    TB( "AddIntegrityLabelToBoundaryDescriptor", AddIntegrityLabelToBoundaryDescriptor( &b2, p ));
    T( "create with an integrity label", CreatePrivateNamespaceW( NULL, b2, L"il" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    printf( "descriptor %08lx %08lx %08lx %08lx  %08lx %08lx\n", ((DWORD *)b2)[0], ((DWORD *)b2)[1], ((DWORD *)b2)[2], ((DWORD *)b2)[3], ((DWORD *)b2)[4], ((DWORD *)b2)[5] );
    LocalFree( p );
    p = NULL; b2 = CreateBoundaryDescriptorW( L"lindobe-c", CREATE_BOUNDARY_DESCRIPTOR_ADD_APPCONTAINER_SID );
    printf( "with the app container flag: %08lx %08lx %08lx %08lx\n", ((DWORD *)b2)[0], ((DWORD *)b2)[1], ((DWORD *)b2)[2], ((DWORD *)b2)[3] );
}

static void more(void)
{
    HANDLE last, b = boundary( L"lindobe-m", L"S-1-1-0", NULL ), b2, ns, old;
    HANDLE tok; char buf[256], path[64]; DWORD n; PSID p; WCHAR longname[600]; int i;

    sid( L"S-1-1-0", &p ); old = b;
    TB( "add the same SID again", AddSIDToBoundaryDescriptor( &b, p ));
    printf( "descriptor %08lx %08lx %08lx %08lx\n", ((DWORD *)b)[0], ((DWORD *)b)[1], ((DWORD *)b)[2], ((DWORD *)b)[3] );
    TB( "AddSID( NULL sid )", AddSIDToBoundaryDescriptor( &b, NULL ));
    LocalFree( p );
    DeleteBoundaryDescriptor( b );
    b = boundary( L"lindobe-m", L"S-1-1-0", NULL );
    T( "create without the app container flag", CreatePrivateNamespaceW( NULL, b, L"Mm1" )); ns = last;
    b2 = CreateBoundaryDescriptorW( L"lindobe-m", CREATE_BOUNDARY_DESCRIPTOR_ADD_APPCONTAINER_SID );
    sid( L"S-1-1-0", &p ); AddSIDToBoundaryDescriptor( &b2, p ); LocalFree( p );
    T( "open it with the flag", OpenPrivateNamespaceW( b2, L"Mm2" )); if (last) ClosePrivateNamespace( last, 0 );
    DeleteBoundaryDescriptor( b2 );
    b2 = CreateBoundaryDescriptorW( L"lindobe-m", 0 );
    T( "open it without any SID", OpenPrivateNamespaceW( b2, L"Mm3" )); if (last) ClosePrivateNamespace( last, 0 );
    DeleteBoundaryDescriptor( b2 );
    b2 = boundary( L"lindobe-m", L"S-1-1-0", NULL );
    sid( L"S-1-16-8192", &p ); TB( "AddIntegrityLabelToBoundaryDescriptor", AddIntegrityLabelToBoundaryDescriptor( &b2, p ));
    TB( "add it twice", AddIntegrityLabelToBoundaryDescriptor( &b2, p )); LocalFree( p );
    printf( "descriptor %08lx %08lx %08lx %08lx\n", ((DWORD *)b2)[0], ((DWORD *)b2)[1], ((DWORD *)b2)[2], ((DWORD *)b2)[3] );
    T( "open it with an integrity label", OpenPrivateNamespaceW( b2, L"Mm4" )); if (last) ClosePrivateNamespace( last, 0 );
    DeleteBoundaryDescriptor( b2 );
    b2 = boundary( L"lindobe-m", L"S-1-1-0", NULL );
    sid( L"S-1-16-16384", &p ); TB( "AddIntegrityLabel, system's", AddIntegrityLabelToBoundaryDescriptor( &b2, p )); LocalFree( p );
    T( "create with the system's integrity label", CreatePrivateNamespaceW( NULL, b2, L"Mm5" )); if (last) ClosePrivateNamespace( last, 0 );
    sid( L"S-1-1-0", &p ); TB( "AddIntegrityLabel, not a label", AddIntegrityLabelToBoundaryDescriptor( &b2, p )); LocalFree( p );
    DeleteBoundaryDescriptor( b2 );
    /* the user's own SID, as many programs add it */
    if (OpenProcessToken( GetCurrentProcess(), TOKEN_QUERY, &tok ) && GetTokenInformation( tok, TokenUser, buf, sizeof(buf), &n ))
    {
        b2 = CreateBoundaryDescriptorW( L"lindobe-u", 0 );
        TB( "add the user's own SID", AddSIDToBoundaryDescriptor( &b2, ((TOKEN_USER *)buf)->User.Sid ));
        T( "create with the user's SID", CreatePrivateNamespaceW( NULL, b2, L"Mm6" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
        DeleteBoundaryDescriptor( b2 );
    }
    b2 = boundary( L"lindobe\\with\\backslashes", L"S-1-1-0", NULL );
    T( "a name with backslashes", CreatePrivateNamespaceW( NULL, b2, L"Mm7" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    DeleteBoundaryDescriptor( b2 );
    for (i = 0; i < 599; i++) longname[i] = 'a' + i % 26;
    longname[599] = 0;
    b2 = boundary( longname, L"S-1-1-0", NULL );
    T( "a name of 599 characters", CreatePrivateNamespaceW( NULL, b2, L"Mm8" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    T( "an alias of 599 characters", CreatePrivateNamespaceW( NULL, b2, longname )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    DeleteBoundaryDescriptor( b2 );
    T( "CreatePrivateNamespaceA", CreatePrivateNamespaceA( NULL, (b2 = boundary( L"lindobe-v", L"S-1-1-0", NULL )), "MmA" ));
    T( "mutex MmA\\m", CreateMutexA( NULL, FALSE, "MmA\\m" ));
    T( "OpenPrivateNamespaceA", OpenPrivateNamespaceA( b2, "MmB" ));
    T( "mutex MmB\\m", OpenMutexA( SYNCHRONIZE, FALSE, "MmB\\m" ));
    /* with the handle of a namespace itself */
    TB( "CloseHandle of the namespace", CloseHandle( ns ));
    T( "open by its alias", CreateMutexW( NULL, FALSE, L"Mm1\\x" ));
    T( "create it again, the same alias", CreatePrivateNamespaceW( NULL, b, L"Mm1" ));
    (void)old; (void)path;
}

int main( int argc, char **argv )
{
    HANDLE last, b, b2, ns1, ns2, m, map;
    PROCESS_INFORMATION pi;
    STARTUPINFOW si = { sizeof(si) };
    WCHAR path[MAX_PATH + 8];
    PSID p;

    if (argc > 1) return child();
    T( "CreateBoundaryDescriptorW( NULL )", CreateBoundaryDescriptorW( NULL, 0 ));
    T( "CreateBoundaryDescriptorW( \"\" )", CreateBoundaryDescriptorW( L"", 0 ));
    T( "CreateBoundaryDescriptorW( flags 2 )", CreateBoundaryDescriptorW( L"x", 2 ));
    T( "CreateBoundaryDescriptorA", CreateBoundaryDescriptorA( "lindobe-a", 0 ));
    T( "CreateBoundaryDescriptorW", CreateBoundaryDescriptorW( L"lindobe-test", 0 )); b = last;
    printf( "descriptor %08lx %08lx %08lx %08lx  %08lx %08lx\n", ((DWORD *)b)[0], ((DWORD *)b)[1], ((DWORD *)b)[2], ((DWORD *)b)[3], ((DWORD *)b)[4], ((DWORD *)b)[5] );
    T( "create without a SID", CreatePrivateNamespaceW( NULL, b, L"nosid" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    sid( L"S-1-1-0", &p );
    TB( "AddSIDToBoundaryDescriptor", AddSIDToBoundaryDescriptor( &b, p ));
    printf( "descriptor %08lx %08lx %08lx %08lx\n", ((DWORD *)b)[0], ((DWORD *)b)[1], ((DWORD *)b)[2], ((DWORD *)b)[3] );
    LocalFree( p );
    T( "open before it exists", OpenPrivateNamespaceW( b, L"alias1" ));
    T( "create", CreatePrivateNamespaceW( NULL, b, L"alias1" )); ns1 = last;
    T( "create again, same alias", CreatePrivateNamespaceW( NULL, b, L"alias1" ));
    T( "create again, other alias", CreatePrivateNamespaceW( NULL, b, L"alias2" ));
    T( "open, same alias", OpenPrivateNamespaceW( b, L"alias1" )); if (last) ClosePrivateNamespace( last, 0 );
    T( "open, other alias", OpenPrivateNamespaceW( b, L"alias2" )); ns2 = last;
    T( "create mutex alias1\\mut", CreateMutexW( NULL, FALSE, L"alias1\\mut" )); m = last;
    T( "create it again by alias2", CreateMutexW( NULL, FALSE, L"alias2\\mut" )); if (last) CloseHandle( last );
    T( "open \"mut\" without the alias", OpenMutexW( SYNCHRONIZE, FALSE, L"mut" ));
    T( "open by an unknown alias", OpenMutexW( SYNCHRONIZE, FALSE, L"nope\\mut" ));
    T( "create by an unknown alias", CreateMutexW( NULL, FALSE, L"nope\\mut" ));
    T( "create semaphore", CreateSemaphoreW( NULL, 0, 1, L"alias1\\sem" ));
    T( "create waitable timer", CreateWaitableTimerW( NULL, FALSE, L"alias1\\timer" ));
    T( "create job", CreateJobObjectW( NULL, L"alias1\\job" ));
    T( "open job", OpenJobObjectW( JOB_OBJECT_QUERY, FALSE, L"alias2\\job" ));
    T( "create file mapping", CreateFileMappingW( INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, 4096, L"alias1\\map" )); map = last;
    if (map) strcpy( MapViewOfFile( map, FILE_MAP_WRITE, 0, 0, 0 ), "hello from the parent" );
    T( "Global\\alias1\\mut", OpenMutexW( SYNCHRONIZE, FALSE, L"Global\\alias1\\mut" ));
    T( "create mutex A", CreateMutexA( NULL, FALSE, "alias1\\mutA" ));

    b2 = boundary( L"lindobe-test", L"S-1-5-32-545", NULL );
    T( "same name, other SID", CreatePrivateNamespaceW( NULL, b2, L"alias3" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    DeleteBoundaryDescriptor( b2 );
    b2 = boundary( L"lindobe-test2", L"S-1-5-21-1-2-3-4", NULL );
    T( "a SID that isn't in the token", CreatePrivateNamespaceW( NULL, b2, L"alias4" ));
    T( "open with a SID that isn't in the token", OpenPrivateNamespaceW( b2, L"alias4" ));
    DeleteBoundaryDescriptor( b2 );
    b2 = boundary( L"lindobe-test3", L"S-1-1-0", L"S-1-5-32-545" );
    T( "two SIDs", CreatePrivateNamespaceW( NULL, b2, L"alias5" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    DeleteBoundaryDescriptor( b2 );

    GetModuleFileNameW( NULL, path, MAX_PATH ); wcscat( path, L" c" ); fflush( stdout );
    if (CreateProcessW( NULL, path, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi )) { WaitForSingleObject( pi.hProcess, 20000 ); CloseHandle( pi.hProcess ); CloseHandle( pi.hThread ); }

    if (ns2) TB( "close alias2", ClosePrivateNamespace( ns2, 0 ));
    T( "open by the closed alias2", OpenMutexW( SYNCHRONIZE, FALSE, L"alias2\\mut" ));
    T( "open by alias1", OpenMutexW( SYNCHRONIZE, FALSE, L"alias1\\mut" )); if (last) CloseHandle( last );
    if (ns1) TB( "close and destroy alias1", ClosePrivateNamespace( ns1, PRIVATE_NAMESPACE_FLAG_DESTROY ));
    T( "open the namespace after it was destroyed", OpenPrivateNamespaceW( b, L"alias6" ));
    T( "create it again", CreatePrivateNamespaceW( NULL, b, L"alias7" )); ns1 = last;
    T( "the old mutex isn't in it", OpenMutexW( SYNCHRONIZE, FALSE, L"alias7\\mut" ));
    if (ns1) TB( "close without destroy", ClosePrivateNamespace( ns1, 0 ));
    T( "open after the last handle was closed", OpenPrivateNamespaceW( b, L"alias8" ));
    TB( "close an invalid handle", ClosePrivateNamespace( (HANDLE)0xdeadbee0, 0 ));
    TB( "close handle of a mutex", ClosePrivateNamespace( m, 0 ));
    T( "empty alias", CreatePrivateNamespaceW( NULL, b, L"" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    T( "NULL alias", CreatePrivateNamespaceW( NULL, b, NULL )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    T( "alias with a backslash", CreatePrivateNamespaceW( NULL, b, L"a\\b" )); if (last) ClosePrivateNamespace( last, PRIVATE_NAMESPACE_FLAG_DESTROY );
    DeleteBoundaryDescriptor( b );
    details();
    more();
    return 0;
}
