/* mktlb OUT.tlb : writes a type library whose functions have default values of all simple types, a dispatch interface with and
 * without IDispatch as its base, and constants. Read it with typefuncs, on Windows and in Wine, whoever wrote it.
 * Build: x86_64-w64-mingw32-gcc -O2 -Wall -municode -o mktlb.exe mktlb.c -loleaut32 -lole32 -luuid */
#define COBJMACROS
#include <windows.h>
#include <oleauto.h>
#include <stdio.h>

#define CHECK(x) do { HRESULT hr_ = (x); if (FAILED(hr_)) printf( "%d: %s = %08lx\n", __LINE__, #x, hr_ ); } while (0)
static const GUID lib_guid = { 0x5a1b7e10, 0x3c44, 0x4d4a, { 0x9a, 0x10, 0x4c, 0x69, 0x6e, 0x44, 0x6f, 0x62 } };

static VARIANT defaults[40];
static int count;
static VARIANT *next( VARTYPE vt ) { VARIANT *v = &defaults[count++]; VariantInit( v ); V_VT( v ) = vt; return v; }

static void fill(void)
{
    V_I2( next( VT_I2 )) = 7;            V_I2( next( VT_I2 )) = -7;
    V_I4( next( VT_I4 )) = 1234;         V_I4( next( VT_I4 )) = -1;             V_I4( next( VT_I4 )) = 0x69436e76;
    V_R4( next( VT_R4 )) = 1.5f;         V_R8( next( VT_R8 )) = 0;              V_R8( next( VT_R8 )) = 3.14159265358979;
    V_CY( next( VT_CY )).int64 = 123456789;  V_DATE( next( VT_DATE )) = 46382.5;
    V_BSTR( next( VT_BSTR )) = SysAllocString( L"hello" );  V_BSTR( next( VT_BSTR )) = SysAllocString( L"" );
    V_BOOL( next( VT_BOOL )) = VARIANT_TRUE;  V_BOOL( next( VT_BOOL )) = VARIANT_FALSE;
    V_I1( next( VT_I1 )) = 5;            V_I1( next( VT_I1 )) = -5;             V_UI1( next( VT_UI1 )) = 250;
    V_UI2( next( VT_UI2 )) = 65000;      V_UI4( next( VT_UI4 )) = 4000000000u;  V_INT( next( VT_INT )) = 99;  V_UINT( next( VT_UINT )) = 98;
    V_I8( next( VT_I8 )) = -5000000000ll; V_UI8( next( VT_UI8 )) = 5000000000ull;
}

static void add_funcs( ICreateTypeInfo *info )
{
    int i;
    for (i = 0; i < count; i++)
    {
        PARAMDESCEX ex = { sizeof(ex) };
        ELEMDESC param = {{{ 0 }}};
        FUNCDESC f = { 0 };
        WCHAR name[32], *names[2] = { name, (WCHAR *)L"Value" };

        ex.varDefaultValue = defaults[i];
        param.tdesc.vt = V_VT( &defaults[i] );
        param.paramdesc.wParamFlags = PARAMFLAG_FIN | PARAMFLAG_FOPT | PARAMFLAG_FHASDEFAULT;
        param.paramdesc.pparamdescex = &ex;
        f.memid = 100 + i; f.lprgelemdescParam = &param; f.cParams = 1; f.funckind = FUNC_DISPATCH; f.invkind = INVOKE_FUNC;
        f.callconv = CC_STDCALL; f.cParamsOpt = 1; f.elemdescFunc.tdesc.vt = VT_BOOL;
        swprintf( name, 32, L"Func%d_vt%d", i, V_VT( &defaults[i] ));
        CHECK( ICreateTypeInfo_AddFuncDesc( info, i, &f ));
        CHECK( ICreateTypeInfo_SetFuncAndParamNames( info, i, names, 2 ));
    }
}

static void add_virtual_funcs( ICreateTypeInfo *info )
{
    int i;
    for (i = 0; i < 3; i++)
    {
        FUNCDESC f = { 0 };
        WCHAR name[32], *names[1] = { name };
        f.memid = 300 + i; f.funckind = FUNC_PUREVIRTUAL; f.invkind = INVOKE_FUNC; f.callconv = CC_STDCALL; f.elemdescFunc.tdesc.vt = VT_HRESULT;
        swprintf( name, 32, L"Virtual%d", i );
        CHECK( ICreateTypeInfo_AddFuncDesc( info, i, &f ));
        CHECK( ICreateTypeInfo_SetFuncAndParamNames( info, i, names, 1 ));
    }
}

/* what the new type says about itself before it's saved */
static void show( const char *what, ICreateTypeInfo *create )
{
    ITypeInfo *info;
    TYPEATTR *attr;
    FUNCDESC *f;
    int i, found = 0, vft = -1;
    CHECK( ICreateTypeInfo_QueryInterface( create, &IID_ITypeInfo, (void **)&info ));
    CHECK( ITypeInfo_GetTypeAttr( info, &attr ));
    for (i = 0; i < 100 && SUCCEEDED(ITypeInfo_GetFuncDesc( info, i, &f )); i++) { found++; if (i == 1) vft = f->oVft; ITypeInfo_ReleaseFuncDesc( info, f ); }
    printf( "%s: funcs %u, found %d, impl %u, table %u, second function at %d\n", what, attr->cFuncs, found, attr->cImplTypes, attr->cbSizeVft, vft );
    ITypeInfo_ReleaseTypeAttr( info, attr );
    ITypeInfo_Release( info );
}

int wmain( int argc, WCHAR **argv )
{
    ICreateTypeLib2 *lib;
    ICreateTypeInfo *info;
    ITypeLib *stdole;
    ITypeInfo *dispatch = NULL;
    HREFTYPE ref;
    WCHAR path[MAX_PATH];
    int i;

    CoInitialize( NULL );
    if (argc < 2 || !GetFullPathNameW( argv[1], MAX_PATH, path, NULL )) return 1;
    fill();
    CHECK( CreateTypeLib2( SYS_WIN64, path, &lib ));
    CHECK( ICreateTypeLib2_SetName( lib, (WCHAR *)L"LinDobeTest" ));
    CHECK( ICreateTypeLib2_SetGuid( lib, &lib_guid ));
    CHECK( ICreateTypeLib2_SetVersion( lib, 1, 0 ));

    CHECK( ICreateTypeLib2_CreateTypeInfo( lib, (WCHAR *)L"Plain", TKIND_DISPATCH, &info ));
    add_funcs( info );
    CHECK( ICreateTypeInfo_LayOut( info ));
    show( "Plain", info );
    ICreateTypeInfo_Release( info );

    if (!LoadTypeLib( L"stdole2.tlb", &stdole ))
    {
        CHECK( ITypeLib_GetTypeInfoOfGuid( stdole, &IID_IDispatch, &dispatch ));
        CHECK( ICreateTypeLib2_CreateTypeInfo( lib, (WCHAR *)L"Derived", TKIND_DISPATCH, &info ));
        CHECK( ICreateTypeInfo_AddRefTypeInfo( info, dispatch, &ref ));
        CHECK( ICreateTypeInfo_AddImplType( info, 0, ref ));
        add_funcs( info );
        CHECK( ICreateTypeInfo_LayOut( info ));
        show( "Derived", info );
        ICreateTypeInfo_Release( info );

        /* dual: described as the dispatch interface, and as the interface */
        for (i = 0; i < 2; i++)
        {
            GUID guid = lib_guid;
            guid.Data1 += 1 + i;
            CHECK( ICreateTypeLib2_CreateTypeInfo( lib, i ? (WCHAR *)L"DualInterface" : (WCHAR *)L"DualDispatch", i ? TKIND_INTERFACE : TKIND_DISPATCH, &info ));
            CHECK( ICreateTypeInfo_SetGuid( info, &guid ));
            CHECK( ICreateTypeInfo_SetTypeFlags( info, TYPEFLAG_FDUAL | TYPEFLAG_FOLEAUTOMATION | TYPEFLAG_FDISPATCHABLE ));
            CHECK( ICreateTypeInfo_AddRefTypeInfo( info, dispatch, &ref ));
            CHECK( ICreateTypeInfo_AddImplType( info, 0, ref ));
            add_virtual_funcs( info );
            CHECK( ICreateTypeInfo_LayOut( info ));
            show( i ? "DualInterface" : "DualDispatch", info );
            ICreateTypeInfo_Release( info );
        }
    }

    CHECK( ICreateTypeLib2_CreateTypeInfo( lib, (WCHAR *)L"Constants", TKIND_MODULE, &info ));
    for (i = 0; i < count; i++)
    {
        VARDESC v = { 0 };
        WCHAR name[32];
        v.memid = 200 + i; v.varkind = VAR_CONST; v.lpvarValue = &defaults[i]; v.elemdescVar.tdesc.vt = V_VT( &defaults[i] );
        swprintf( name, 32, L"Const%d_vt%d", i, V_VT( &defaults[i] ));
        CHECK( ICreateTypeInfo_AddVarDesc( info, i, &v ));
        CHECK( ICreateTypeInfo_SetVarName( info, i, name ));
    }
    CHECK( ICreateTypeInfo_LayOut( info ));
    ICreateTypeInfo_Release( info );
    CHECK( ICreateTypeLib2_SaveAllChanges( lib ));
    ICreateTypeLib2_Release( lib );
    return 0;
}
