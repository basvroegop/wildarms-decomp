// sys_print.c -- the number and text printer: digits, the format conversion and the text sprites
// Also linked into SCUS_946.08 and OPENING.EXE (reports/units.md, section 9).
// Starts at file offset 0x53710 of WILDARMS.EXE (its place in the other programs: their
// config/*.yaml), formerly 53710.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <stdarg.h>

// .sdata
char *hexDigits = "0123456789ABCDEF";

// .bss
fontPage_t fontPage;

/*
================
Sys_IntToStr

Writes value in base backwards into the number buffer; returns its first character
================
*/
char *Sys_IntToStr( s32 value, s16 base )
{
    char    *p;
    s32     n;

    n = abs( value );
    p = numBufEnd;
    for ( ;; ) {
        s32 digit;

        digit = n % base;
        *p = hexDigits[digit];
        n /= base;
        if ( n == 0 ) {
            break;
        }
        p--;
    }
    if ( value < 0 ) {
        *--p = '-';
    }
    return p;
}

/*
================
Sys_UIntToStr

Sys_IntToStr for an unsigned value
================
*/
char *Sys_UIntToStr( u32 n, s16 base )
{
    char    *p;

    p = numBufEnd;
    for ( ;; ) {
        u32 digit;

        digit = n % base;
        n /= base;
        *p = hexDigits[digit];
        if ( n == 0 ) {
            break;
        }
        p--;
    }
    return p;
}

INCLUDE_RODATA("asm/main/nonmatchings/sys_print", D_80011A08);

/*
================
Sys_VSprintf

A vsprintf for %s, %d, %u, %x, %X and %c with an optional 0 flag, width and l; a string
argument may hold two-byte (Shift-JIS) characters

width is a plain int: with s32 (a typedef of the same type) GCC 2.7 keeps a copy of the old
value in each while ( width-- ) test, where retail decrements and compares with -1. buf is set
on every pass: loop.c hoists that one assignment into a register, as retail has it.
================
*/
char *Sys_VSprintf( char *dst, char *fmt, va_list ap )
{
    char    *out;
    char    *p;
    char    *str;
    char    *buf;
    int     width;
    char    pad;
    u8      c;

    out = dst;
    for ( p = fmt; ( c = *p ) != '\0'; p++ ) {
        width = 0;
        buf = charStr;
        if ( c == '%' ) {
            c = *++p;
            pad = ' ';
            if ( c == '0' ) {
                pad = '0';
                c = *++p;
            }
            while ( c >= '0' && c <= '9' ) {
                width = width * 10 + ( c - '0' );
                c = *++p;
            }
            if ( c == 'l' ) {
                c = *++p;
            }
            switch ( c ) {
            case 's':
                str = va_arg( ap, char * );
                break;
            case 'd':
                str = Sys_IntToStr( va_arg( ap, s32 ), 10 );
                break;
            case 'u':
                str = Sys_UIntToStr( va_arg( ap, u32 ), 10 );
                break;
            case 'X':
            case 'x':
                str = Sys_UIntToStr( va_arg( ap, u32 ), 16 );
                break;
            case 'c':
                buf[0] = va_arg( ap, s32 );
                buf[1] = '\0';
                str = buf;
                break;
            default:
                buf[0] = c;
                buf[1] = '\0';
                str = buf;
                break;
            }
            if ( c == 's' ) {
                while ( *str != '\0' ) {
                    *out++ = *str++;
                    if ( (u8)( out[-1] + 0x7F ) < 0x1F || (u8)( out[-1] + 0x20 ) < 0x1D ) {
                        *out++ = *str++;
                    }
                    width--;
                }
                if ( width > 0 ) {
                    while ( width-- ) {
                        *out++ = pad;
                    }
                }
            } else {
                if ( strlen( str ) < width ) {
                    width -= strlen( str );
                    while ( width-- ) {
                        *out++ = pad;
                    }
                }
                while ( *str != '\0' ) {
                    *out++ = *str++;
                }
            }
        } else {
            *out++ = c;
        }
    }
    *out = '\0';
    return dst;
}

/*
================
Sys_SetFontPage

Sets up the texture page at VRAM x, y
================
*/
void Sys_SetFontPage( s16 x, s16 y )
{
    fontPage.x = x;
    fontPage.y = y;
    fontPage.tpage = GetTPage( 0, 0, x, y );
    fontPage.u = (s16)( fontPage.x % 64 ) << 2;
    fontPage.v = (s16)( fontPage.y % 256 );
}

/*
================
Sys_Print

Prints fmt at x, y as 7 x 12 sprites from the font page that Sys_SetFontPage set up, then a draw
mode for that page; returns the primitive space after them
================
*/
void *Sys_Print( u16 x, s16 y, u_long *ot, void *prim, char *fmt, ... )
{
    char    buf[1024];
    u16     left;
    va_list ap;
    char    *p;
    s16     i;
    SPRT    *sprt;
    DR_MODE *mode;

    left = x;
    va_start( ap, fmt );
    Sys_VSprintf( buf, fmt, ap );
    sprt = prim;
    p = buf;
    for ( i = 0; i < 1024; i++, p++ ) {
        if ( *p == '\0' ) {
            break;
        }
        if ( *p == '\n' ) {
            x = left;
            y += 12;
        } else {
            // a textured sprite with shading off, as setSprt and setShadeTex( sprt, 1 ) give;
            // retail stores the code once, so not through those macros
            setlen( sprt, 4 );
            setcode( sprt, 0x65 );
            sprt->clut = GetClut( fontPage.x, fontPage.y + 14 );
            sprt->w = 7;
            sprt->x0 = x;
            x += 7;
            sprt->y0 = y;
            sprt->h = 12;
            sprt->u0 = ( *p & 0x1F ) * 8 + fontPage.u;
            sprt->v0 = ( (u8)*p >> 5 ) * 16 + fontPage.v;
            addPrim( ot, sprt );
            sprt++;
        }
    }
    mode = (DR_MODE *)sprt;
    SetDrawMode( mode, 0, 0, fontPage.tpage, &noTexWindow );
    AddPrim( ot, mode );
    return mode + 1;
}
