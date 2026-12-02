// 53710.c -- the number and text printer: digits, the format conversion and the text sprites;
// placeholder unit name (R7; boundary evidence in reports/units.md)
// Also linked into SCUS_946.08 and OPENING.EXE (reports/units.md, section 9).

#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <stdarg.h>

// .sdata
char *D_800D2738 = "0123456789ABCDEF";

// .bss
UnkStruct_800DC9F8 D_800DC9F8;

#ifdef NON_MATCHING
// NON_MATCHING: same CFG, size and instructions as retail; register allocation differs (retail:
// value $a3, n $a0, p $a2; built: value $a0, n $a2, p $a3). abs() gives retail's bgez/move/negu
// sequence (MIPS abssi2), the block-scoped digit keeps GCC from rotating the loop as retail
// does, and digit = n % base; n /= base; gives one div. Tried: ABS(), ?:, if/else, the sign copy
// in its own local, declaration order, p first. Wall: register (allocation), open.
// Sweep 2 (2026-12-02): every scalar local declared at each other width (s32, u32, s16, u16, s8,
// u8; func_8007E340 closed with a u8 flag): none closer than the base
/*
================
func_80064330

Writes value in base backwards into the number buffer; returns its first character
================
*/
char *func_80064330( s32 value, s16 base )
{
    char    *p;
    s32     n;

    n = abs( value );
    p = D_8012D744;
    for ( ;; ) {
        s32 digit;

        digit = n % base;
        n /= base;
        *p = D_800D2738[digit];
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
#else
INCLUDE_ASM("asm/main/nonmatchings/53710", func_80064330);
#endif

/*
================
func_800643BC

func_80064330 for an unsigned value
================
*/
char *func_800643BC( u32 n, s16 base )
{
    char    *p;

    p = D_8012D744;
    for ( ;; ) {
        u32 digit;

        digit = n % base;
        n /= base;
        *p = D_800D2738[digit];
        if ( n == 0 ) {
            break;
        }
        p--;
    }
    return p;
}

INCLUDE_RODATA("asm/main/nonmatchings/53710", D_80011A08);

#ifdef NON_MATCHING
// NON_MATCHING: same CFG up to the pad loops; size 0x2C4 against 0x2D0. Found: the builtin
// strlen (size_t, retail's sltu; <strings.h> declares int strlen()), width * 10 + ( c - '0' )
// (retail folds the '0' into the multiply, and the 0 flag then shares the digit loop's
// advance). Left: retail duplicates the exit test of both while ( width-- ) pad loops (the
// decrement-and-compare-with--1 form) where this source jumps to a bottom test; the same loops
// alone, or without the copy loop after them, do duplicate. Retail also keeps D_8012D730 in $s7
// and dst in $fp. Wall: control flow (loop entry), open
/*
================
func_8006440C

A vsprintf for %s, %d, %u, %x, %X and %c with an optional 0 flag, width and l; a string
argument may hold two-byte (Shift-JIS) characters
================
*/
char *func_8006440C( char *dst, char *fmt, va_list ap )
{
    char    *out;
    char    *str;
    s32     width;
    char    pad;
    u8      c;

    out = dst;
    while ( ( c = *fmt ) != '\0' ) {
        width = 0;
        if ( c == '%' ) {
            c = *++fmt;
            pad = ' ';
            if ( c == '0' ) {
                pad = '0';
                c = *++fmt;
            }
            while ( c >= '0' && c <= '9' ) {
                width = width * 10 + ( c - '0' );
                c = *++fmt;
            }
            if ( c == 'l' ) {
                c = *++fmt;
            }
            switch ( c ) {
            case 's':
                str = va_arg( ap, char * );
                break;
            case 'd':
                str = func_80064330( va_arg( ap, s32 ), 10 );
                break;
            case 'u':
                str = func_800643BC( va_arg( ap, u32 ), 10 );
                break;
            case 'X':
            case 'x':
                str = func_800643BC( va_arg( ap, u32 ), 16 );
                break;
            case 'c':
                str = D_8012D730;
                D_8012D730[1] = '\0';
                D_8012D730[0] = va_arg( ap, s32 );
                break;
            default:
                str = D_8012D730;
                D_8012D730[0] = c;
                D_8012D730[1] = '\0';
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
        fmt++;
    }
    *out = '\0';
    return dst;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/53710", func_8006440C);
#endif

/*
================
func_800646E0

Sets up the texture page at VRAM x, y
================
*/
void func_800646E0( s16 x, s16 y )
{
    D_800DC9F8.unk_0 = x;
    D_800DC9F8.unk_2 = y;
    D_800DC9F8.unk_4 = GetTPage( 0, 0, x, y );
    D_800DC9F8.unk_8 = (s16)( D_800DC9F8.unk_0 % 64 ) << 2;
    D_800DC9F8.unk_C = (s16)( D_800DC9F8.unk_2 % 256 );
}

/*
================
func_800647A0

Prints fmt at x, y as 7 x 12 sprites from the font page that func_800646E0 set up, then a draw
mode for that page; returns the primitive space after them
================
*/
void *func_800647A0( u16 x, s16 y, u_long *ot, void *prim, char *fmt, ... )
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
    func_8006440C( buf, fmt, ap );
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
            sprt->clut = GetClut( D_800DC9F8.unk_0, D_800DC9F8.unk_2 + 14 );
            sprt->w = 7;
            sprt->x0 = x;
            x += 7;
            sprt->y0 = y;
            sprt->h = 12;
            sprt->u0 = ( *p & 0x1F ) * 8 + D_800DC9F8.unk_8;
            sprt->v0 = ( (u8)*p >> 5 ) * 16 + D_800DC9F8.unk_C;
            addPrim( ot, sprt );
            sprt++;
        }
    }
    mode = (DR_MODE *)sprt;
    SetDrawMode( mode, 0, 0, D_800DC9F8.unk_4, &D_800D2548 );
    AddPrim( ot, mode );
    return mode + 1;
}
