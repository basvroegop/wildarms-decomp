// 53D38.c -- the LZSS expander: unpacks to memory and to VRAM; placeholder unit name (R7;
// boundary evidence in reports/units.md)
// Also linked into SCUS_946.08 and OPENING.EXE (reports/units.md, section 9).

#include "common.h"
#include "main/main.h"

#include <memory.h>

// .sdata
s32 D_800D273C = 0;

// .sbss commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2)
u8 *D_800D2E78;
u8 *D_800D2EC8;
RECT D_800D2ED0;
u8 *D_800D2EF4;
u16 D_800D2F96;
s32 D_800D2FBC;
s32 D_800D2FC4;
s32 D_800D3004;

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
