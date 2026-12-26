/* vb6ind: a program in the form that Visual Basic 6 gives a small tool that controls InDesign from outside. No VB6 was at hand,
 * so the tables of the EXE and the calls to its runtime (msvbvm60.dll) are written by hand here, after a program that VB6 made.
 *
 *   vb6ind         Dim app As Object:               every member is looked up by its name
 *   vb6ind early   Dim app As InDesign.Application: with a reference to InDesign's type library, numbers instead of names
 *   vb6ind wrong   CreateObject with a name that doesn't exist: VB6's own error window must come up
 *
 * msvbvm60.dll has to lie next to it or in C:\windows\syswow64. idids.h comes from mkids.
 * Build: i686-w64-mingw32-dlltool -k -d msvbvm60.def -l libmsvbvm60.a
 *        i686-w64-mingw32-gcc -O1 -Wall -fno-stack-protector -nostdlib -Wl,-e,_start -Wl,--image-base,0x400000 -Wl,--disable-dynamicbase
 *            -Wl,--subsystem,windows:4.0 -o vb6ind.exe vb6ind.c -L. -lmsvbvm60 -lkernel32 -loleaut32 -luser32 */
#define COBJMACROS
#include <windows.h>
#include <oleauto.h>
#include "idids.h"

static void __stdcall sub_main(void);
void __stdcall ThunRTMain( void *header );

/* ---- the tables of the program ---- */

static DWORD thread_space[0x400];           /* data of the project, its one module and the runtime's own fields in it */
#define DATA(n) (&thread_space[(n) / 4])
extern struct object_table { DWORD heap_link; void *exec_proj, *info2; int reserved; DWORD null; void *project_object; GUID uuid;
    WORD state, total, compiled, used; void *objects; DWORD ide[3]; const char *name; DWORD lcid, lcid2, ide3, identifier; } object_table;
extern struct object { void *info; int reserved; void *public_bytes, *static_bytes, *module_public, *module_static; const char *name;
    DWORD methods; void *method_names; DWORD static_vars, type, null; } objects[1];

static DWORD public_bytes[2] = { 0x0008000c, 0 }, no_methods[4], no_constants[4], object_list[2], gui_table[24], external_table[4];

static struct { WORD refs, index; void *table; DWORD ide; int private_object, reserved; DWORD null; void *object, *data; WORD methods, methods2;
    void *method_table; WORD constants, max_constants; DWORD ide2, ide3; void *constant_table; }
    object_info = { 1, 0, &object_table, 0, -1, -1, 0, objects, DATA(0x40), 0, 0, no_methods, 0, 0, 0, 0, no_constants };

struct object objects[1] = {{ &object_info, -1, public_bytes, NULL, DATA(0x48), NULL, "Module1", 0, NULL, 0xffff, 0x18001, 0 }};

static struct { DWORD heap_link; void *table; int reserved; DWORD unused; void *object_list; DWORD unused2; const char *description, *help;
    int reserved2; DWORD help_context; } info2 = { 0, &object_table, -1, 0, object_list, 0, "vb6ind", "", -1, 0 };

struct object_table object_table = { 0, DATA(0x20), &info2, -1, 0, DATA(0x10), { 0x4c696e44, 0x6f62, 0x4d65, { 0x9a, 0x10, 'V', 'B', '6', 'I', 'N', 'D' } },
    2, 1, 1, 1, objects, { 0 }, "vb6ind", 0x409, 0x409, 0, 2 };

static struct { DWORD version; void *table; DWORD null; void *code_start, *code_end; DWORD data_size; void *thread_space, *seh, *native_code;
    WCHAR path[0x108]; void *external_table; DWORD externals; }
    project = { 0x1f4, &object_table, 0, sub_main, (char *)sub_main + 0x4000, sizeof(thread_space), DATA(8), NULL, DATA(0), { 0 }, external_table, 0 };

static struct { DWORD info, name, help, description; GUID uuid; DWORD lcid; WORD unknown, major, minor, pad; DWORD end; char names[24]; }
    com_data = { 0, 0x30, 0x37, 0x38, { 0x4c696e44, 0x6f62, 0x4d66, { 0x9a, 0x10, 'V', 'B', '6', 'I', 'N', 'D' } }, 0, 0, 1, 0, 0, 0, "vb6ind\0\0vb6ind" };

static struct { char magic[4]; WORD build; char lang[14], lang2[14]; WORD revision; DWORD lcid, lcid2; void *sub_main, *project; DWORD controls, controls2,
    thread_flags, threads; WORD forms, externals; DWORD thunks; void *gui, *external, *com; DWORD description, exe, help, name; char names[24]; }
    header = { "VB5!", 0x2636, "*", "~", 10, 0x409, 0, sub_main, &project, 0x30f000, 0xffffff00, 8, 1, 0, 0, 0xe9, gui_table, external_table, &com_data,
               0x68, 0x6f, 0x76, 0x77, "vb6ind\0vb6ind\0\0vb6ind" };

void __attribute__((naked)) start(void) { asm( "pushl %0; call _ThunRTMain@4" :: "i" (&header) ); }

/* ---- what the compiler makes of the source lines ---- */

static VARIANT * (__stdcall *rtcCreateObject2)( VARIANT *ret, BSTR class, BSTR server );
static VARIANT * (__cdecl *LateMemCallLd)( VARIANT *ret, IDispatch *obj, const WCHAR *name, int count, ... );
static VARIANT * (__cdecl *VarLateMemCallLd)( VARIANT *ret, VARIANT *obj, const WCHAR *name, int count, ... );
static VARIANT * (__cdecl *LateIdCallLd)( VARIANT *ret, IDispatch *obj, DISPID id, int count, ... );
static void (__stdcall *LateMemSt)( IDispatch *obj, const WCHAR *name, VARIANT value );
static void (__stdcall *LateIdSt)( IDispatch *obj, DISPID id, VARIANT value );
static IDispatch * (__stdcall *ObjVar)( VARIANT *v );
static IDispatch * (__stdcall *CastObjVar)( VARIANT *v, const GUID *iid );
static IDispatch * (__stdcall *ObjSet)( IDispatch **dst, IDispatch *src );
static IDispatch * (__stdcall *ObjSetAddref)( IDispatch **dst, IDispatch *src );
static BSTR (__stdcall *rtcCommandBstr)(void);

/* the compiler puts the length in front of its strings, like in a BSTR */
#define STRING(name, text) static const struct { DWORD len; WCHAR s[sizeof(text)]; } name = { sizeof(L##text) - sizeof(WCHAR), L##text }
STRING( empty, "" ); STRING( class_indesign, "InDesign.Application" ); STRING( class_wrong, "InDesign.NoSuchThing" );

static void print( const WCHAR *text, VARIANT *v )
{
    static char buffer[600];
    VARIANT s; DWORD n; int len;
    VariantInit( &s );
    if (v && FAILED(VariantChangeType( &s, v, 0, VT_BSTR ))) return;
    len = WideCharToMultiByte( CP_ACP, 0, text, -1, buffer, 300, NULL, NULL ) - 1;
    if (v) len += WideCharToMultiByte( CP_ACP, 0, V_BSTR( &s ), -1, buffer + len, 280, NULL, NULL ) - 1;
    buffer[len++] = '\r'; buffer[len++] = '\n';
    WriteFile( GetStdHandle( STD_OUTPUT_HANDLE ), buffer, len, &n, NULL );
    VariantClear( &s );
}
static VARIANT str( const WCHAR *s ) { VARIANT v; V_VT( &v ) = VT_BSTR; V_BSTR( &v ) = SysAllocString( s ); return v; }
static VARIANT num( int i ) { VARIANT v; V_VT( &v ) = VT_I4; V_I4( &v ) = i; return v; }
static VARIANT bounds(void)  /* Array("20mm", "20mm", "60mm", "150mm") */
{
    static const WCHAR *const text[4] = { L"20mm", L"20mm", L"60mm", L"150mm" };
    SAFEARRAYBOUND b = { 4, 0 }; VARIANT v; LONG i;
    V_VT( &v ) = VT_ARRAY | VT_VARIANT; V_ARRAY( &v ) = SafeArrayCreate( VT_VARIANT, 1, &b );
    for (i = 0; i < 4; i++) { VARIANT s = str( text[i] ); SafeArrayPutElement( V_ARRAY( &v ), &i, &s ); }
    return v;
}

static void late(void)
{
    IDispatch *app = NULL, *doc = NULL, *frame = NULL;
    VARIANT a, b, c, d;
    /* Set app = CreateObject("InDesign.Application") */
    ObjSetAddref( &app, ObjVar( rtcCreateObject2( &a, (BSTR)class_indesign.s, (BSTR)empty.s )));
    print( L"InDesign ", LateMemCallLd( &a, app, L"Version", 0 ));
    print( L"documents open: ", VarLateMemCallLd( &b, LateMemCallLd( &a, app, L"Documents", 0 ), L"Count", 0 ));
    /* Set doc = app.Documents.Add */
    ObjSetAddref( &doc, ObjVar( VarLateMemCallLd( &b, LateMemCallLd( &a, app, L"Documents", 0 ), L"Add", 0 )));
    print( L"document ", LateMemCallLd( &a, doc, L"Name", 0 ));
    /* Set frame = doc.Pages.Item(1).TextFrames.Add */
    ObjSetAddref( &frame, ObjVar( VarLateMemCallLd( &d, VarLateMemCallLd( &c, VarLateMemCallLd( &b, LateMemCallLd( &a, doc, L"Pages", 0 ),
                                                    L"Item", 1, num( 1 )), L"TextFrames", 0 ), L"Add", 0 )));
    LateMemSt( frame, L"GeometricBounds", bounds() );
    LateMemSt( frame, L"Contents", str( L"Hello from VB6" ));
    print( L"text read back: ", LateMemCallLd( &a, frame, L"Contents", 0 ));
    /* app.DoScript("...", 1246973031): the last argument comes first */
    print( L"script: ", LateMemCallLd( &a, app, L"DoScript", 2, num( 1246973031 ), str( L"app.documents.length + ' document(s), InDesign ' + app.version" )));
    LateMemCallLd( &a, doc, L"Close", 1, num( 1852776480 ));
    print( L"closed, documents open: ", VarLateMemCallLd( &b, LateMemCallLd( &a, app, L"Documents", 0 ), L"Count", 0 ));
}

static void early(void)
{
    IDispatch *app = NULL, *docs = NULL, *doc = NULL, *pages = NULL, *page = NULL, *frames = NULL, *frame = NULL;
    VARIANT a;
    /* Dim app As InDesign.Application: Set app = CreateObject("InDesign.Application") */
    ObjSet( &app, CastObjVar( rtcCreateObject2( &a, (BSTR)class_indesign.s, (BSTR)empty.s ), &IID_Application ));
    ObjSet( &docs, CastObjVar( LateIdCallLd( &a, app, 0x646f6373, 0 ), &IID_Documents ));   /* app.Documents */
    print( L"documents open: ", LateIdCallLd( &a, docs, 0x636e7465, 0 ));
    ObjSet( &doc, CastObjVar( LateIdCallLd( &a, docs, 0x6372656c, 0 ), &IID_Document ));    /* .Add */
    print( L"document ", LateIdCallLd( &a, doc, 0, 0 ));
    ObjSet( &pages, CastObjVar( LateIdCallLd( &a, doc, 0x70616773, 0 ), &IID_Pages ));
    ObjSet( &page, CastObjVar( LateIdCallLd( &a, pages, 0, 1, num( 1 )), &IID_Page ));      /* .Item(1) */
    ObjSet( &frames, CastObjVar( LateIdCallLd( &a, page, 0x74786673, 0 ), &IID_TextFrames ));
    ObjSet( &frame, CastObjVar( LateIdCallLd( &a, frames, 0x6372656c, 0 ), &IID_TextFrame ));
    LateIdSt( frame, 0x67626e64, bounds() );
    LateIdSt( frame, 0x70636e74, str( L"Hello from VB6" ));
    print( L"text read back: ", LateIdCallLd( &a, frame, 0x70636e74, 0 ));
    LateIdCallLd( &a, doc, 0x636c6f73, 1, num( 1852776480 ));
    print( L"closed, documents open: ", LateIdCallLd( &a, docs, 0x636e7465, 0 ));
}

static void __stdcall sub_main(void)
{
    HMODULE vb = GetModuleHandleA( "msvbvm60.dll" );
    WCHAR first;
    VARIANT a;
#define F(name, export) *(FARPROC *)&name = GetProcAddress( vb, export )
    F( rtcCreateObject2, "rtcCreateObject2" ); F( LateMemCallLd, "__vbaLateMemCallLd" ); F( VarLateMemCallLd, "__vbaVarLateMemCallLd" );
    F( LateIdCallLd, "__vbaLateIdCallLd" ); F( LateMemSt, "__vbaLateMemSt" ); F( LateIdSt, "__vbaLateIdSt" ); F( ObjVar, "__vbaObjVar" );
    F( CastObjVar, "__vbaCastObjVar" ); F( ObjSet, "__vbaObjSet" ); F( ObjSetAddref, "__vbaObjSetAddref" ); F( rtcCommandBstr, "rtcCommandBstr" );
    first = *rtcCommandBstr();   /* Command$ */
    print( L"Sub Main", NULL );
    if (first == 'e') early();
    else if (first == 'w') rtcCreateObject2( &a, (BSTR)class_wrong.s, (BSTR)empty.s );
    else late();
    print( L"end of Sub Main", NULL );
}
