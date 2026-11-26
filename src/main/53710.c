// 53710.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <abs.h>
#include <memory.h>
#include <rand.h>
#include <stdarg.h>

// .sdata
char *D_800D2738 = "0123456789ABCDEF";
s32 D_800D273C = 0;

// .sbss: the state of the effect of func_80065310 and func_80065B20
s32 D_800D29E0;
s32 D_800D29E4;
s32 D_800D29E8;
s32 D_800D29EC;
s32 D_800D29F0;
s32 D_800D29F4;
s32 D_800D29F8;
s32 D_800D29FC;
s32 D_800D2A00;
s32 D_800D2A04;
s32 D_800D2A08;
s32 D_800D2A0C;
s32 D_800D2A10;
s32 D_800D2A14;
s32 D_800D2A18;
RECT D_800D2A1C;

// .sbss commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2)
u8 D_800D2C94;
u8 *D_800D2E78;
u8 *D_800D2EC8;
RECT D_800D2ED0;
u8 *D_800D2EF4;
u16 D_800D2F96;
s32 D_800D2FBC;
s32 D_800D2FC4;
s32 D_800D3004;
s16 D_800D2FC0;

// .bss
UnkStruct_800DC9F8 D_800DC9F8;

#ifdef NON_MATCHING
// NON_MATCHING: same CFG, size and instructions as retail; register allocation differs (retail:
// value $a3, n $a0, p $a2; built: value $a0, n $a2, p $a3). abs() gives retail's bgez/move/negu
// sequence (MIPS abssi2), the block-scoped digit keeps GCC from rotating the loop as retail
// does, and digit = n % base; n /= base; gives one div. Tried: ABS(), ?:, if/else, the sign copy
// in its own local, declaration order, p first. Wall: register (allocation), open.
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

/*
================
func_80064958

Expands the LZSS data at src into the VRAM rect at r, loading 4 KB of it at a time
================
*/
void func_80064958( RECT *r, u8 *src )
{
    RECT    rect;
    s32     chunk;
    s32     count;
    s32     left;
    u16     flags;
    u8      *in;
    u8      *out;
    u8      *ring;
    u8      *from;
    s32     i;
    s16     j;
    s32     c;

    if ( r->w != 0 ) {
        bzero( D_800D2540, 0xFEE );
        rect.x = r->x;
        rect.y = r->y;
        rect.w = r->w;
        rect.h = 0x1000 / rect.w / 2;
        count = 0;
        flags = 0;
        in = src + 4;
        out = D_80105460;
        left = r->w * r->h * 2;
        ring = D_800D2540 + 0xFEE;
        chunk = rect.w * rect.h * 2;
        while ( left > 0 ) {
            if ( ( ( flags >>= 1 ) & 0x100 ) == 0 ) {
                flags = *in++ | 0xFF00;
            }
            if ( flags & 1 ) {
                c = *in++;
                left--;
                count++;
                *ring++ = c;
                *out++ = c;
                ring = (u8 *)( (u32)ring & 0xFFFF0FFF );
                if ( count == chunk ) {
                    count = 0;
                    out = D_80105460;
                    LoadImage( &rect, (u_long *)out );
                    DrawSync( 0 );
                    rect.y += rect.h;
                }
            } else {
                i = *in++;
                j = *in++;
                i |= ( j & 0xF0 ) << 4;
                j = ( j & 0x0F ) + 2;
                from = D_800D2540 + i;
                while ( j-- >= 0 ) {
                    c = *from++;
                    from = (u8 *)( (u32)from & 0xFFFF0FFF );
                    left--;
                    count++;
                    *ring++ = c;
                    *out++ = c;
                    ring = (u8 *)( (u32)ring & 0xFFFF0FFF );
                    if ( count == chunk ) {
                        count = 0;
                        out = D_80105460;
                        LoadImage( &rect, (u_long *)out );
                        DrawSync( 0 );
                        rect.y += rect.h;
                    }
                }
            }
        }
        if ( count != 0 ) {
            rect.h = count / rect.w / 2;
            LoadImage( &rect, (u_long *)D_80105460 );
            DrawSync( 0 );
        }
    }
}

/*
================
func_80064C44

Expands the LZSS data at src (a byte count, then flag bytes and codes) through a 1 KB ring
buffer into D_80105460 and loads it to the VRAM rect at rect
================
*/
void func_80064C44( RECT *rect, u8 *src )
{
    u8  *in;
    u8  *out;
    u8  *ring;
    u8  *from;
    u16 flags;
    s32 size;
    s32 i;
    s16 j;

    if ( rect->w != 0 ) {
        bzero( D_800D2540, 0x3EE );
        flags = 0;
        in = src + 4;
        out = D_80105460;
        size = rect->w * rect->h * 2;
        ring = D_800D2540 + 0x3EE;
        while ( size != 0 ) {
            if ( ( ( flags >>= 1 ) & 0x100 ) == 0 ) {
                flags = *in++ | 0xFF00;
            }
            if ( flags & 1 ) {
                u8 c;

                c = *in++;
                size--;
                *ring++ = c;
                *out++ = c;
                ring = (u8 *)( (u32)ring & 0xFFFF03FF );
            } else {
                i = *in++;
                j = *in++;
                i |= ( j & 0xF0 ) << 4;
                j = ( j & 0x0F ) + 2;
                from = (u8 *)( (u32)( D_800D2540 + i ) & 0xFFFF03FF );
                while ( j-- >= 0 ) {
                    u8 c;

                    c = *from++;
                    from = (u8 *)( (u32)from & 0xFFFF03FF );
                    size--;
                    *ring++ = c;
                    *out++ = c;
                    ring = (u8 *)( (u32)ring & 0xFFFF03FF );
                }
            }
        }
        LoadImage( rect, (u_long *)D_80105460 );
    }
}

/*
================
func_80064DA8

Expands the LZSS data at src (a byte count, then flag bytes and codes) into dst, through the
4 KB ring buffer at D_800D2540; size 0 takes the count from src
================
*/
void func_80064DA8( s32 *src, u8 *dst, s32 size )
{
    u8  *in;
    u8  *out;
    u8  *ring;
    u8  *from;
    u16 flags;
    s32 i;
    s32 j;
    s32 c;

    bzero( D_800D2540, 0xFEE );
    flags = 0;
    if ( size == 0 ) {
        size = *src;
    }
    in = (u8 *)( src + 1 );
    out = dst;
    ring = D_800D2540 + 0xFEE;
    while ( size != 0 ) {
        if ( ( ( flags >>= 1 ) & 0x100 ) == 0 ) {
            flags = *in++ | 0xFF00;
        }
        if ( flags & 1 ) {
            c = *in++;
            size--;
            *ring++ = c;
            *out++ = c;
            ring = (u8 *)( (u32)ring & 0xFFFF0FFF );
        } else {
            i = *in++;
            j = *in++;
            i |= ( j & 0xF0 ) << 4;
            j = ( j & 0x0F ) + 2;
            from = D_800D2540 + i;
            while ( j-- >= 0 ) {
                c = *from++;
                from = (u8 *)( (u32)from & 0xFFFF0FFF );
                size--;
                *ring++ = c;
                *out++ = c;
                ring = (u8 *)( (u32)ring & 0xFFFF0FFF );
            }
        }
    }
}

/*
================
func_80064EE0

Starts streaming the LZSS data at src into the VRAM rect at rect, size bytes at a time (see
func_80065010)
================
*/
void func_80064EE0( RECT *rect, u8 *src, s32 size )
{
    if ( rect->w != 0 ) {
        bzero( D_800D2540, 0xFEE );
        D_800D2ED0.x = rect->x;
        D_800D2ED0.y = rect->y;
        D_800D2ED0.w = rect->w;
        D_800D2ED0.h = size / D_800D2ED0.w / 2;
        D_800D2FBC = 0;
        D_800D2F96 = 0;
        D_800D2EC8 = src + 4;
        D_800D2EF4 = D_80105460;
        D_800D273C = 1;
        D_800D2E78 = D_800D2540 + 0xFEE;
        D_800D2FC4 = D_800D2ED0.w * D_800D2ED0.h * 2;
        D_800D3004 = rect->w * rect->h * 2;
    }
}

/*
================
func_80065010

Expands the next part of the LZSS stream that func_80064EE0 started, loading each full buffer
to VRAM; returns nonzero while there is more to expand
================
*/
s32 func_80065010( void )
{
    // MATCH-PENDING, R17: retail's frame has 8 bytes below the spill slot of chunk that no
    // instruction touches (the deferred unused-RECT case of 48D0C, AGENTS.md "Uitgestelde
    // besluiten"). Evidence for a leftover: func_80064958, the one-shot twin of this function,
    // has its RECT local at that same slot (sp+0x10) with chunk spilled at sp+0x18, as here;
    // this function keeps the rect in D_800D2ED0 instead. Tried without it: do/while, while and
    // for outer loops, s16/u16 i, s32 c, s16 count, the code bytes read as in[0]/in[1]; none
    // adds the slot
    RECT rect;
    s16 more;
    s32 left;
    s32 count;
    s32 chunk;
    u16 flags;
    u8  *in;
    u8  *out;
    u8  *ring;
    u8  *from;
    s32 i;
    s16 j;
    u8  c;

    if ( D_800D273C == 0 ) {
        return 0;
    }
    more = 1;
    left = D_800D3004;
    count = D_800D2FBC;
    chunk = D_800D2FC4;
    flags = D_800D2F96;
    in = D_800D2EC8;
    out = D_800D2EF4;
    ring = D_800D2E78;
    while ( more ) {
        if ( ( ( flags >>= 1 ) & 0x100 ) == 0 ) {
            flags = *in++ | 0xFF00;
        }
        if ( flags & 1 ) {
            c = *in++;
            count++;
            *ring++ = c;
            *out++ = c;
            ring = (u8 *)( (u32)ring & 0xFFFF0FFF );
            if ( count == chunk ) {
                count = 0;
                out = D_80105460;
                LoadImage( &D_800D2ED0, (u_long *)out );
                DrawSync( 0 );
                more = 0;
                D_800D2ED0.y += D_800D2ED0.h;
            }
            if ( --left <= 0 ) {
                more = 0;
            }
        } else {
            i = *in++;
            j = *in++;
            i |= ( j & 0xF0 ) << 4;
            j = ( j & 0x0F ) + 2;
            from = D_800D2540 + i;
            while ( j-- >= 0 ) {
                c = *from++;
                from = (u8 *)( (u32)from & 0xFFFF0FFF );
                count++;
                *ring++ = c;
                *out++ = c;
                ring = (u8 *)( (u32)ring & 0xFFFF0FFF );
                if ( count == chunk ) {
                    count = 0;
                    out = D_80105460;
                    LoadImage( &D_800D2ED0, (u_long *)out );
                    DrawSync( 0 );
                    more = 0;
                    D_800D2ED0.y += D_800D2ED0.h;
                }
                if ( --left <= 0 ) {
                    more = 0;
                    break;
                }
            }
        }
    }
    D_800D273C = left > 0;
    if ( D_800D273C == 0 && count != 0 ) {
        D_800D2ED0.h = count / D_800D2ED0.w / 2;
        LoadImage( &D_800D2ED0, (u_long *)D_80105460 );
        DrawSync( 0 );
    }
    D_800D3004 = left;
    D_800D2FBC = count;
    D_800D2F96 = flags;
    D_800D2EC8 = in;
    D_800D2EF4 = out;
    D_800D2E78 = ring;
    D_800D2FC4 = chunk;
    return D_800D273C;
}

/*
================
func_800652D4
================
*/
void func_800652D4( void )
{
    D_800E10F8.unk_C = 0;
    D_800E10F8.unk_8 = 0;
    D_800E10F8.unk_4 = 0;
    D_800E10F8.unk_2 = 0;
    D_800E10F8.unk_1 = 0;
    D_800E10F8.unk_0 = 0;
    D_800D2C94 = 0;
}

/*
================
func_80065310

Starts the effect in mode (mode 1 starts at 0x6A, 0x50) with a random phase and direction, and
sets D_800D2C50 bit 0x4000000
================
*/
void func_80065310( s32 mode )
{
    D_800D29F0 = 2;
    D_800D29F4 = 0x80;
    D_800D29E0 = mode;
    D_800D29EC = 0;
    D_800D29E8 = 0;
    D_800D29E4 = 0;
    D_800D2C50 |= 0x4000000;
    D_800D29F8 = rand() & 0x7F;
    D_800D29FC = ( rand() & 1 ) ? 1 : -1;
    D_800D2A00 = 0x200;
    D_800D2A08 = 0x400;
    D_800D2A18 = 0x100;
    D_800D2A04 = 0;
    D_800D2A0C = 0;
    D_800D2A10 = 0;
    D_800D2A14 = 0;
    if ( D_800D29E0 == 1 ) {
        D_800D29E8 = 0x6A;
        D_800D29EC = 0x50;
    }
}

/*
================
func_800653D0
================
*/
s32 func_800653D0( void )
{
    return D_800E10F8.unk_0;
}

INCLUDE_ASM("asm/main/nonmatchings/53710", func_800653E0);

/*
================
func_800654CC
================
*/
void func_800654CC( void )
{
    D_800E10F8.unk_1 = 1;
}

INCLUDE_ASM("asm/main/nonmatchings/53710", func_800654E0);

#ifdef NON_MATCHING
// NON_MATCHING: the s16 parameters give retail's sll/bgez tests and its untruncated store of
// arg0. Left: retail keeps &D_800E10F8 in $s0 for unk_0, unk_4, unk_6 and unk_10 but stores
// unk_2 by absolute address, and does not duplicate the unk_10 store into both arg1 arms; neither
// direct member access nor a local pointer gives that mix. Wall: CSE of the struct address
// (register/schedule class), open
/*
================
func_800656DC

Sets up D_800E10F8 for a start; a negative arg0 takes D_8012D108.unk_78's unk_1, a negative arg1 a
random entry of its list
================
*/
void func_800656DC( s16 arg0, s16 arg1, u8 arg2, s32 arg3, s32 arg4 )
{
    UnkStruct_800E10F8 *p;

    p = &D_800E10F8;
    p->unk_0 = ( arg4 << 1 ) | 1;
    if ( arg0 < 0 ) {
        arg0 = D_8012D108.unk_78->unk_1;
    }
    p->unk_2 = arg0;
    if ( arg1 >= 0 ) {
        p->unk_4 = arg1;
    } else {
        p->unk_4 = D_8012D108.unk_78->unk_2[rand() % p->unk_6];
    }
    p->unk_10 = arg2;
    D_800D2CCC = arg3;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/53710", func_800656DC);
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 2 words. Retail adds the record offset to the pointer (addu base, offset); every
// spelling of the indexing tried (unk_2C[i], unk_2C + i, a local pointer, an int index) adds the
// pointer to the offset. Register/schedule class, open
/*
================
func_800657C8

The value unk_19 of the current map record D_800D2FC0, or 0 while anything else runs: a battle,
a menu, a message, an effect, a script or the start of D_800E10F8
================
*/
s32 func_800657C8( void )
{
    unk801341E8_t *p;

    if ( D_800D2C50 & 0x60000006 ) {
        return 0;
    }
    if ( D_800D2C38 != 0 || D_800D2C7C != 0 || D_800D2638 != 0 || func_8004CF6C() >= 0
         || D_8010DFB8.unk_D4 != 0 || D_800D2C94 == 0 || D_800D2EBE != 0
         || ( D_800D25FA | D_800D25FC ) != 0 || D_800D2D3C != 0 || D_800D2620 != 0
         || D_800E10F8.unk_0 != 0 || ( D_80133DD8.unk_408->unk_0.unk_0 & 0x80 ) ) {
        return 0;
    }
    p = D_80133DD8.unk_410;
    if ( p->unk_74.unk_0 != 0 || p->unk_7C.word != 0 || p->unk_E0 != 0 ) {
        return 0;
    }
    if ( p->unk_14A != 0 && ( p->unk_14C == 2 || p->unk_14C == 6 ) ) {
        return 0;
    }
    if ( p->unk_12 != 0 && p->unk_14E > 0 ) {
        return 0;
    }
    return D_8012D108.unk_2C[D_800D2FC0].unk_19;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/53710", func_800657C8);
#endif

#ifdef NON_MATCHING
// NON_MATCHING: 16 words, register/schedule class. Retail reads and writes D_800E10F8.unk_8 by
// absolute address, while GCC here keeps &D_800E10F8.unk_8 in a register for the read and the
// write (and so gives dx, dy other registers); +=, a plain assignment and summing into the locals
// first all keep it. Open
/*
================
func_800659B0

Steps D_800E10F8 each frame: counts the distance walked (D_80133DD8.unk_410's unk_4, unk_8) and,
past 1000 weighted steps, starts a random one at 1 in 128
================
*/
void func_800659B0( void )
{
    unk801341E8_t   *p;
    s32             dx;
    s32             dy;
    s32             steps;

    if ( D_800D2FB4 ) {
        D_800E10F8.unk_1 = 1;
    }
    func_800654E0();
    if ( D_800D2D3C != 0 ) {
        D_800D2D3C--;
    }
    if ( func_800657C8() == 0 || ( D_800D2C4E & 0x22 ) ) {
        return;
    }
    p = D_80133DD8.unk_410;
    dx = abs( p->unk_4 );
    dy = abs( p->unk_8 );
    if ( ( dx | dy ) == 0 ) {
        return;
    }
    D_800E10F8.unk_8 += dx;
    D_800E10F8.unk_C += dy;
    steps = ( D_800E10F8.unk_8 + D_800E10F8.unk_C ) / 16 * D_8012D108.unk_78->unk_0;
    if ( p->unk_F6 != 0 ) {
        steps *= 8;
    }
    if ( p->unk_F4 != 0 ) {
        steps /= 4;
    }
    if ( steps >= 1000 && ( rand() & 0x7F ) == 0 ) {
        func_800656DC( -1, -1, 0, 0, 1 );
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/53710", func_800659B0);
#endif

INCLUDE_ASM("asm/main/nonmatchings/53710", func_80065B20);
