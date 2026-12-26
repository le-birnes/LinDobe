/* CheckTokenMembership for the SIDs of the own token: user, groups, logon session, owner, integrity label and strangers.
 * Build: x86_64-w64-mingw32-gcc -O2 -Wall -o member.exe member.c -ladvapi32 */
#include <windows.h>
#include <sddl.h>
#include <stdio.h>

static void check( const char *what, PSID sid )
{
    BOOL member = 7, ret;
    SetLastError( 0xdead );
    ret = CheckTokenMembership( NULL, sid, &member );
    printf( "%-28s ret %d member %d error %lu\n", what, ret, member, ret ? 0 : GetLastError() );
}

int main(void)
{
    char buf[4096]; HANDLE tok; DWORD n, i; PSID sid; TOKEN_GROUPS *groups = (TOKEN_GROUPS *)buf;
    int enabled = 0, member_enabled = 0, disabled = 0, member_disabled = 0;
    static const struct { const char *name; const WCHAR *str; } list[] = { { "Everyone", L"S-1-1-0" }, { "Users", L"S-1-5-32-545" },
        { "Authenticated Users", L"S-1-5-11" }, { "Interactive", L"S-1-5-4" }, { "This Organization", L"S-1-5-15" }, { "Local account", L"S-1-5-113" },
        { "SYSTEM", L"S-1-5-18" }, { "Guests", L"S-1-5-32-546" }, { "All app packages", L"S-1-15-2-1" }, { "Self", L"S-1-5-10" }, { "a stranger", L"S-1-5-21-1-2-3-1000" } };

    OpenProcessToken( GetCurrentProcess(), TOKEN_QUERY | TOKEN_DUPLICATE, &tok );
    GetTokenInformation( tok, TokenUser, buf, sizeof(buf), &n ); check( "the user", ((TOKEN_USER *)buf)->User.Sid );
    GetTokenInformation( tok, TokenOwner, buf, sizeof(buf), &n ); check( "the owner", ((TOKEN_OWNER *)buf)->Owner );
    GetTokenInformation( tok, TokenPrimaryGroup, buf, sizeof(buf), &n ); check( "the primary group", ((TOKEN_PRIMARY_GROUP *)buf)->PrimaryGroup );
    GetTokenInformation( tok, TokenGroups, buf, sizeof(buf), &n );
    for (i = 0; i < groups->GroupCount; i++)
    {
        BOOL m = FALSE;
        if (groups->Groups[i].Attributes & SE_GROUP_INTEGRITY) continue;
        CheckTokenMembership( NULL, groups->Groups[i].Sid, &m );
        if (groups->Groups[i].Attributes & SE_GROUP_ENABLED) { enabled++; member_enabled += m; } else { disabled++; member_disabled += m; }
    }
    printf( "every enabled group is a member: %d, no disabled one: %d\n", enabled == member_enabled, !member_disabled ); (void)disabled;
    for (i = 0; i < sizeof(list) / sizeof(list[0]); i++) { ConvertStringSidToSidW( list[i].str, &sid ); check( list[i].name, sid ); LocalFree( sid ); }
    return 0;
}
