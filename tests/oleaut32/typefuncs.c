/* typefuncs FILE.tlb : for every type of a type library the numbers of GetTypeAttr and how many functions GetFuncDesc
 * really gives; the .NET Framework's "dynamic" asks for exactly TYPEATTR.cFuncs of them and gives up at the first error.
 * With a second argument everything about every function. Compare the output with Windows'.  Build: x86_64-w64-mingw32-gcc -O2 -Wall -municode -o typefuncs.exe typefuncs.c -loleaut32 -lole32 -luuid */
#define COBJMACROS
#include <windows.h>
#include <oleauto.h>
#include <stdio.h>
#include <locale.h>

static const char *kind( TYPEKIND k )
{
    static const char *names[] = { "enum", "record", "module", "interface", "dispatch", "coclass", "alias", "union" };
    return k < 8 ? names[k] : "?";
}

static void type( TYPEDESC *t, char *buf )
{
    if (t->vt == VT_PTR || t->vt == VT_SAFEARRAY) { sprintf( buf, "%s", t->vt == VT_PTR ? "*" : "[]" ); type( t->lptdesc, buf + strlen( buf )); }
    else sprintf( buf, "%u", t->vt );
}

/* everything about a function in one line */
static void func( ITypeInfo *info, UINT i )
{
    FUNCDESC *d;
    BSTR names[64], doc = NULL;
    UINT n = 0, j;
    char buf[100];
    HRESULT hr = ITypeInfo_GetFuncDesc( info, i, &d );

    if (hr) { printf( "  %u: %08lx\n", i, hr ); return; }
    ITypeInfo_GetNames( info, d->memid, names, 64, &n );
    type( &d->elemdescFunc.tdesc, buf );
    printf( "  %u %08lx %ls kind %u inv %u conv %u params %u opt %u vft %u flags %x scodes %d ret %s", i, d->memid, n ? names[0] : L"-", d->funckind,
            d->invkind, d->callconv, d->cParams, d->cParamsOpt, d->oVft, d->wFuncFlags, d->cScodes, buf );
    for (j = 0; j < d->cParams; j++)
    {
        ELEMDESC *e = &d->lprgelemdescParam[j];
        type( &e->tdesc, buf );
        printf( " (%s %x %ls", buf, e->paramdesc.wParamFlags, j + 1 < n ? names[j + 1] : L"-" );
        if (e->paramdesc.wParamFlags & PARAMFLAG_FHASDEFAULT)
        {
            VARIANT v;
            VariantInit( &v );
            if (!VariantChangeTypeEx( &v, &e->paramdesc.pparamdescex->varDefaultValue, 0x409, VARIANT_NOUSEROVERRIDE, VT_BSTR )) printf( " = %ls", V_BSTR( &v ));
            else printf( " = no text" );
            printf( " vt %u", V_VT( &e->paramdesc.pparamdescex->varDefaultValue ));
            VariantClear( &v );
        }
        printf( ")" );
    }
    if (!ITypeInfo_GetDocumentation( info, d->memid, NULL, &doc, NULL, NULL ) && doc) printf( " \"%ls\"", doc );
    printf( "\n" );
    SysFreeString( doc );
    for (j = 0; j < n; j++) SysFreeString( names[j] );
    ITypeInfo_ReleaseFuncDesc( info, d );
}

static BOOL all;

static void show( const char *what, UINT n, ITypeInfo *info )
{
    TYPEATTR *attr;
    BSTR name = NULL;
    UINT i, bad = 0, first = 0;
    HRESULT hr = ITypeInfo_GetTypeAttr( info, &attr ), err = 0;

    if (hr) { printf( "%s %u: GetTypeAttr %08lx\n", what, n, hr ); return; }
    ITypeInfo_GetDocumentation( info, MEMBERID_NIL, &name, NULL, NULL, NULL );
    for (i = 0; i < attr->cFuncs; i++)
    {
        FUNCDESC *desc;
        hr = ITypeInfo_GetFuncDesc( info, i, &desc );
        if (!hr) ITypeInfo_ReleaseFuncDesc( info, desc );
        else if (!bad++) { first = i; err = hr; }
    }
    {
        FUNCDESC *desc;
        hr = ITypeInfo_GetFuncDesc( info, attr->cFuncs, &desc );
        if (!hr) ITypeInfo_ReleaseFuncDesc( info, desc );
    }
    printf( "%s %u %ls %s funcs %u vars %u impl %u vft %u flags %x next %08lx", what, n, name ? name : L"-", kind( attr->typekind ),
            attr->cFuncs, attr->cVars, attr->cImplTypes, attr->cbSizeVft, attr->wTypeFlags, hr );
    if (bad) printf( " BAD %u from %u: %08lx", bad, first, err );
    printf( "\n" );
    if (all) for (i = 0; i < attr->cFuncs; i++) func( info, i );
    if (all) for (i = 0; i < attr->cVars; i++)
    {
        VARDESC *v;
        BSTR n1 = NULL;
        UINT c;
        if (ITypeInfo_GetVarDesc( info, i, &v )) { printf( "  var %u: failed\n", i ); continue; }
        ITypeInfo_GetNames( info, v->memid, &n1, 1, &c );
        printf( "  var %u %08lx %ls kind %u flags %x vt %u", i, v->memid, n1 ? n1 : L"-", v->varkind, v->wVarFlags, v->elemdescVar.tdesc.vt );
        if (v->varkind == VAR_CONST)
        {
            VARIANT t;
            VariantInit( &t );
            if (!VariantChangeTypeEx( &t, v->lpvarValue, 0x409, VARIANT_NOUSEROVERRIDE, VT_BSTR )) printf( " = vt %u %ls", V_VT( v->lpvarValue ), V_BSTR( &t ));
            else printf( " = vt %u", V_VT( v->lpvarValue ));
            VariantClear( &t );
        }
        printf( "\n" );
        SysFreeString( n1 );
        ITypeInfo_ReleaseVarDesc( info, v );
    }
    if (all) for (i = 0; i < attr->cImplTypes; i++)
    {
        HREFTYPE ref;
        INT fl = 0;
        ITypeInfo *other;
        BSTR n1 = NULL;
        ITypeInfo_GetImplTypeFlags( info, i, &fl );
        if (!ITypeInfo_GetRefTypeOfImplType( info, i, &ref ) && !ITypeInfo_GetRefTypeInfo( info, ref, &other ))
        {
            ITypeInfo_GetDocumentation( other, MEMBERID_NIL, &n1, NULL, NULL, NULL );
            ITypeInfo_Release( other );
        }
        printf( "  impl %u flags %x %ls\n", i, fl, n1 ? n1 : L"-" );
        SysFreeString( n1 );
    }
    SysFreeString( name );
    ITypeInfo_ReleaseTypeAttr( info, attr );
}

int wmain( int argc, WCHAR **argv )
{
    ITypeLib *lib;
    HRESULT hr;
    UINT i, count;

    setlocale( LC_ALL, ".UTF8" );
    CoInitialize( NULL );
    if (argc < 2) return 1;
    all = argc > 2;  /* any second argument: everything about every function */
    setvbuf( stdout, NULL, _IOFBF, 1 << 16 );
    hr = LoadTypeLibEx( argv[1], REGKIND_NONE, &lib );
    if (hr) { printf( "LoadTypeLibEx %08lx\n", hr ); return 1; }
    count = ITypeLib_GetTypeInfoCount( lib );
    printf( "%u types\n", count );
    for (i = 0; i < count; i++)
    {
        ITypeInfo *info, *other;
        HREFTYPE ref;

        if ((hr = ITypeLib_GetTypeInfo( lib, i, &info ))) { printf( "%u: GetTypeInfo %08lx\n", i, hr ); continue; }
        show( "type", i, info );
        /* the other half of a dual interface */
        if (!ITypeInfo_GetRefTypeOfImplType( info, -1, &ref ) && !ITypeInfo_GetRefTypeInfo( info, ref, &other ))
        {
            show( " dual", i, other );
            ITypeInfo_Release( other );
        }
        ITypeInfo_Release( info );
    }
    return 0;
}
