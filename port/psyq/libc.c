// libc.c -- libc and libc2: the BIOS's string, memory and print functions
//
// Written here, and not taken from the host, because the game relies on their details: rand's sequence, copies that
// run upwards over themselves (Fld_MoveMap), null pointers that do nothing.
#include <sys/types.h>
#include "port.h"
#include "state.h"

#define NULL    0

/* ===== Memory and strings ===== */

void *memcpy( unsigned char *to, const unsigned char *from, int n )
{
    unsigned char *p = to;

    if ( !to ) {
        return NULL;
    }
    if ( (unsigned)( to - from ) >= sizeof( unsigned ) ) {
        for ( ; n >= (int)sizeof( unsigned ); n -= sizeof( unsigned ) ) {
            *(unsigned *)p = *(const unsigned *)from;       // the same, and quicker
            p += sizeof( unsigned );
            from += sizeof( unsigned );
        }
    }
    while ( n-- > 0 ) {
        *p++ = *from++;                 // upwards, a byte at a time: an overlapping copy depends on it
    }
    return to;
}

void *memset( unsigned char *to, int value, int n )
{
    unsigned char *p = to;

    if ( !to ) {
        return NULL;
    }
    for ( ; n >= (int)sizeof( unsigned ); n -= sizeof( unsigned ) ) {
        *(unsigned *)p = ( value & 0xFF ) * 0x01010101u;
        p += sizeof( unsigned );
    }
    while ( n-- > 0 ) {
        *p++ = value;
    }
    return to;
}

void *bzero( unsigned char *to, int n )
{
    return memset( to, 0, n );
}

int strlen( const char *s )
{
    int n = 0;

    if ( s ) {
        while ( s[n] ) {
            n++;
        }
    }
    return n;
}

char *strcpy( char *to, const char *from )
{
    char *p = to;

    if ( !to || !from ) {
        return NULL;
    }
    while ( ( *p++ = *from++ ) != 0 ) {
    }
    return to;
}

char *strncpy( char *to, const char *from, int n )
{
    int i;

    if ( !to || !from ) {
        return NULL;
    }
    for ( i = 0; i < n && from[i]; i++ ) {
        to[i] = from[i];
    }
    for ( ; i < n; i++ ) {
        to[i] = 0;
    }
    return to;
}

char *strcat( char *to, const char *from )
{
    if ( !to || !from ) {
        return NULL;
    }
    strcpy( to + strlen( to ), from );
    return to;
}

/* ===== Random numbers ===== */

unsigned randomSeed = 0;

int rand( void )
{
    randomSeed = randomSeed * 1103515245 + 12345;
    return randomSeed >> 16 & 0x7FFF;
}

/* ===== Printing ===== */

typedef struct {
    int     left, zero, plus, space, alternate;
    int     width, precision;           // precision -1: not given
} format_t;

static char *PutPadded( char *out, const format_t *f, const char *sign, const char *text, int length, int zeros )
{
    int fill = f->width - strlen( sign ) - zeros - length;
    int i;

    for ( i = 0; !f->left && i < fill; i++ ) {
        *out++ = ' ';
    }
    while ( *sign ) {
        *out++ = *sign++;
    }
    for ( i = 0; i < zeros; i++ ) {
        *out++ = '0';
    }
    for ( i = 0; i < length; i++ ) {
        *out++ = text[i];
    }
    for ( i = 0; f->left && i < fill; i++ ) {
        *out++ = ' ';
    }
    return out;
}

static char *PutNumber( char *out, const format_t *f, unsigned value, int base, int upper, const char *sign )
{
    const char  *digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";
    char        text[32];
    int         at = sizeof( text ), length, zeros = 0;

    while ( value ) {
        text[--at] = digits[value % base];
        value /= base;
    }
    if ( at == sizeof( text ) && f->precision != 0 ) {
        text[--at] = '0';
    }
    length = sizeof( text ) - at;
    if ( f->precision > length ) {
        zeros = f->precision - length;
    } else if ( f->precision < 0 && f->zero && !f->left ) {
        zeros = f->width - strlen( sign ) - length;
        if ( zeros < 0 ) {
            zeros = 0;
        }
    }
    return PutPadded( out, f, sign, text + at, length, zeros );
}

static int Format( char *buffer, const char *fmt, __builtin_va_list args )
{
    char *out = buffer;

    while ( *fmt ) {
        format_t    f = { 0, 0, 0, 0, 0, 0, -1 };
        int         isShort = 0;

        if ( *fmt != '%' ) {
            *out++ = *fmt++;
            continue;
        }
        for ( fmt++; ; fmt++ ) {
            if ( *fmt == '-' ) {
                f.left = 1;
            } else if ( *fmt == '0' ) {
                f.zero = 1;
            } else if ( *fmt == '+' ) {
                f.plus = 1;
            } else if ( *fmt == ' ' ) {
                f.space = 1;
            } else if ( *fmt == '#' ) {
                f.alternate = 1;
            } else {
                break;
            }
        }
        if ( *fmt == '*' ) {
            f.width = __builtin_va_arg( args, int );
            if ( f.width < 0 ) {
                f.left = 1;
                f.width = -f.width;
            }
            fmt++;
        } else {
            while ( *fmt >= '0' && *fmt <= '9' ) {
                f.width = f.width * 10 + *fmt++ - '0';
            }
        }
        if ( *fmt == '.' ) {
            fmt++;
            f.precision = 0;
            if ( *fmt == '*' ) {
                f.precision = __builtin_va_arg( args, int );
                fmt++;
            } else {
                while ( *fmt >= '0' && *fmt <= '9' ) {
                    f.precision = f.precision * 10 + *fmt++ - '0';
                }
            }
        }
        while ( *fmt == 'h' || *fmt == 'l' || *fmt == 'L' ) {
            isShort = *fmt++ == 'h';
        }
        switch ( *fmt ) {
        case 'd':
        case 'i': {
            int         n = __builtin_va_arg( args, int );
            const char  *sign;

            n = isShort ? (short)n : n;
            sign = n < 0 ? "-" : f.plus ? "+" : f.space ? " " : "";
            out = PutNumber( out, &f, n < 0 ? 0u - n : n, 10, 0, sign );
            break;
        }
        case 'u':
        case 'o':
        case 'x':
        case 'X':
        case 'p': {
            unsigned    n = __builtin_va_arg( args, unsigned );
            const char  *sign = "";

            n = isShort ? (unsigned short)n : n;
            if ( f.alternate && n && *fmt != 'u' ) {
                sign = *fmt == 'o' ? "0" : *fmt == 'X' ? "0X" : "0x";
            }
            out = PutNumber( out, &f, n, *fmt == 'u' ? 10 : *fmt == 'o' ? 8 : 16, *fmt == 'X', sign );
            break;
        }
        case 'c': {
            char c = __builtin_va_arg( args, int );

            out = PutPadded( out, &f, "", &c, 1, 0 );
            break;
        }
        case 's': {
            const char  *s = __builtin_va_arg( args, const char * );
            int         length;

            s = s ? s : "<NULL>";
            for ( length = 0; s[length] && ( f.precision < 0 || length < f.precision ); length++ ) {
            }
            out = PutPadded( out, &f, "", s, length, 0 );
            break;
        }
        case '%':
            *out++ = '%';
            break;
        default:
            Port_Stop( "sprintf does not know %%%c", *fmt );
        }
        fmt++;
    }
    *out = 0;
    return out - buffer;
}

int sprintf( char *buffer, const char *fmt, ... )
{
    __builtin_va_list   args;
    int                 n;

    __builtin_va_start( args, fmt );
    n = Format( buffer, fmt, args );
    __builtin_va_end( args );
    return n;
}

int printf( const char *fmt, ... )
{
    __builtin_va_list   args;
    char                text[1024];
    int                 n;

    __builtin_va_start( args, fmt );
    n = Format( text, fmt, args );
    __builtin_va_end( args );
    while ( n > 0 && ( text[n - 1] == '\n' || text[n - 1] == '\r' ) ) {
        text[--n] = 0;
    }
    Log_Always( "printf: %s", text );
    return n;
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, randomSeed );
