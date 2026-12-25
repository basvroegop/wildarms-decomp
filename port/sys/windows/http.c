// http.c -- for Windows, in place of port/sys/http.c: one question to a server, with Windows' own WinHTTP
//
// It looks at the server's certificate by itself, with the authorities that Windows trusts, and goes through the player's proxy if there is one.
// Being sent on to another address is not followed: what is sent along is for this one.
#include <windows.h>
#include <winhttp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../net.h"

#define MOST_BYTES      0x1000000               // of an answer
#define SECOND          1000

void Http_Say( httpAnswer_t *answer, const char *why )
{
    free( answer->body );
    answer->status = HTTP_NO_ANSWER;
    answer->body = strdup( why );
    answer->size = strlen( why );
}

int Http_IsLocal( const char *url )
{
    static const char *const    local[] = { "http://127.0.0.1", "https://127.0.0.1", "http://localhost", "https://localhost" };
    int                         i;

    for ( i = 0; i < 4; i++ ) {
        int length = strlen( local[i] );

        if ( !strncmp( url, local[i], length ) && ( !url[length] || strchr( ":/", url[length] ) ) ) {
            return 1;
        }
    }
    return 0;
}

static WCHAR *Wide( const char *text )
{
    int     size = MultiByteToWideChar( CP_UTF8, 0, text, -1, NULL, 0 );
    WCHAR   *wide = calloc( size + 1, sizeof( *wide ) );

    MultiByteToWideChar( CP_UTF8, 0, text, -1, wide, size );
    return wide;
}

static const char *WhyNot( DWORD error )
{
    switch ( error ) {
    case ERROR_WINHTTP_TIMEOUT:
        return "The server took too long to answer.";
    case ERROR_WINHTTP_SECURE_FAILURE:
    case ERROR_WINHTTP_CLIENT_AUTH_CERT_NEEDED:
        return "There is no secure connection to it.";
    }
    return "The server cannot be reached.";
}

// 0 when it breaks off.
static int ReadAll( HINTERNET request, httpAnswer_t *answer )
{
    unsigned    room = 4096;
    DWORD       n = 1;

    answer->body = malloc( room );
    while ( n ) {
        if ( answer->size + 1 >= room ) {
            room *= 2;
            answer->body = realloc( answer->body, room );
        }
        if ( !WinHttpReadData( request, answer->body + answer->size, room - 1 - answer->size, &n ) || answer->size + n > MOST_BYTES ) {
            return 0;
        }
        answer->size += n;
    }
    answer->body[answer->size] = 0;
    return 1;
}

static int Ask( HINTERNET request, const char *post, const char *type, httpAnswer_t *answer )
{
    DWORD   status = 0, size = sizeof( status ), off = WINHTTP_DISABLE_REDIRECTS | WINHTTP_DISABLE_COOKIES;
    WCHAR   header[200];
    int     sent;

    WinHttpSetOption( request, WINHTTP_OPTION_DISABLE_FEATURE, &off, sizeof( off ) );
    if ( post ) {
        _snwprintf( header, 199, L"Content-Type: %hs", type ? type : "application/x-www-form-urlencoded" );
        header[199] = 0;
        sent = WinHttpSendRequest( request, header, -1, (void *)post, strlen( post ), strlen( post ), 0 );
    } else {
        sent = WinHttpSendRequest( request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0 );
    }
    if ( !sent || !WinHttpReceiveResponse( request, NULL )
         || !WinHttpQueryHeaders( request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &size,
                                  WINHTTP_NO_HEADER_INDEX )
         || !ReadAll( request, answer ) ) {
        return 0;
    }
    answer->status = status;
    return 1;
}

void Http_Ask( const char *agent, const char *url, const char *post, const char *type, httpAnswer_t *answer )
{
    WCHAR           *wideUrl = Wide( url ), *wideAgent = Wide( agent ), host[256] = L"", path[2048] = L"", rest[2048] = L"";
    URL_COMPONENTS  parts = { .dwStructSize = sizeof( parts ), .lpszHostName = host, .dwHostNameLength = 255,
                              .lpszUrlPath = path, .dwUrlPathLength = 2047, .lpszExtraInfo = rest, .dwExtraInfoLength = 2047 };
    HINTERNET       session = NULL, server = NULL, request = NULL;
    DWORD           error = 0;
    int             isGood = 0, isSecure;

    memset( answer, 0, sizeof( *answer ) );
    if ( WinHttpCrackUrl( wideUrl, 0, 0, &parts ) ) {
        isSecure = parts.nScheme == INTERNET_SCHEME_HTTPS;
        if ( isSecure || Http_IsLocal( url ) ) {
            session = WinHttpOpen( wideAgent, Http_IsLocal( url ) ? WINHTTP_ACCESS_TYPE_NO_PROXY : WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                   WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0 );
        }
        if ( session ) {
            WinHttpSetTimeouts( session, 10 * SECOND, 10 * SECOND, 30 * SECOND, 30 * SECOND );
            server = WinHttpConnect( session, host, parts.nPort, 0 );
        }
        if ( server ) {
            WCHAR whole[4096];

            _snwprintf( whole, 4095, L"%ls%ls", path, rest );
            whole[4095] = 0;
            request = WinHttpOpenRequest( server, post ? L"POST" : L"GET", whole, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                          isSecure ? WINHTTP_FLAG_SECURE : 0 );
        }
        isGood = request && Ask( request, post, type, answer );
    }
    error = GetLastError();
    if ( !isGood ) {
        Http_Say( answer, WhyNot( error ) );
    }
    if ( request ) {
        WinHttpCloseHandle( request );
    }
    if ( server ) {
        WinHttpCloseHandle( server );
    }
    if ( session ) {
        WinHttpCloseHandle( session );
    }
    free( wideUrl );
    free( wideAgent );
}
