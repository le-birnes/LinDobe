/* mkids FILE.tlb NAME... : interface numbers of a type library as C, as the VB6 compiler writes them into a program.
 * Build: x86_64-w64-mingw32-gcc -O2 -Wall -municode -o mkids.exe mkids.c -loleaut32 -lole32 -luuid */
#define COBJMACROS
#include <windows.h>
#include <oleauto.h>
#include <stdio.h>
int wmain( int argc, WCHAR **argv )
{
    ITypeLib *lib; ITypeInfo *info; TYPEATTR *a; int i, j; HRESULT hr;
    if (argc < 3 || FAILED(hr = LoadTypeLibEx( argv[1], REGKIND_NONE, &lib ))) return 1;
    for (i = 0; i < ITypeLib_GetTypeInfoCount( lib ); i++)
    {
        BSTR name;
        if (FAILED(ITypeLib_GetTypeInfo( lib, i, &info ))) continue;
        ITypeInfo_GetDocumentation( info, -1, &name, NULL, NULL, NULL );
        ITypeInfo_GetTypeAttr( info, &a );
        for (j = 2; j < argc; j++)
            if (a->typekind == TKIND_DISPATCH && !wcscmp( name, argv[j] ))
                printf( "static const GUID IID_%ls = { 0x%08lx, 0x%04x, 0x%04x, { 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x, 0x%02x } };\n",
                        name[0] == '_' ? name + 1 : name, a->guid.Data1, a->guid.Data2, a->guid.Data3, a->guid.Data4[0], a->guid.Data4[1],
                        a->guid.Data4[2], a->guid.Data4[3], a->guid.Data4[4], a->guid.Data4[5], a->guid.Data4[6], a->guid.Data4[7] );
        ITypeInfo_ReleaseTypeAttr( info, a );
        SysFreeString( name );
        ITypeInfo_Release( info );
    }
    return 0;
}
