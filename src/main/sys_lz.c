// sys_lz.c -- the LZSS expander: unpacks to memory and to VRAM
// Also linked into SCUS_946.08 and OPENING.EXE (reports/units.md, section 9).
// Starts at file offset 0x53D38 of WILDARMS.EXE (its place in the other programs: their
// config/*.yaml), formerly 53D38.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

#include <memory.h>

// .sdata
s32 lzStreaming = 0;

// .sbss commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2)
u8 *lzRingPos;
u8 *lzIn;
RECT lzRect;
u8 *lzOut;
u16 lzFlags;
s32 lzCount;
s32 lzChunk;
s32 lzLeft;

/*
================
Sys_LzLoadImage

Expands the LZSS data at src into the VRAM rect at r, loading 4 KB of it at a time
================
*/
void Sys_LzLoadImage( RECT *r, u8 *src )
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
        bzero( lzRing, 0xFEE );
        rect.x = r->x;
        rect.y = r->y;
        rect.w = r->w;
        rect.h = 0x1000 / rect.w / 2;
        count = 0;
        flags = 0;
        in = src + 4;
        out = lzBuf;
        left = r->w * r->h * 2;
        ring = lzRing + 0xFEE;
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
                    out = lzBuf;
                    LoadImage( &rect, (u_long *)out );
                    DrawSync( 0 );
                    rect.y += rect.h;
                }
            } else {
                i = *in++;
                j = *in++;
                i |= ( j & 0xF0 ) << 4;
                j = ( j & 0x0F ) + 2;
                from = lzRing + i;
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
                        out = lzBuf;
                        LoadImage( &rect, (u_long *)out );
                        DrawSync( 0 );
                        rect.y += rect.h;
                    }
                }
            }
        }
        if ( count != 0 ) {
            rect.h = count / rect.w / 2;
            LoadImage( &rect, (u_long *)lzBuf );
            DrawSync( 0 );
        }
    }
}

/*
================
Sys_LzLoadSmallImage

Expands the LZSS data at src (a byte count, then flag bytes and codes) through a 1 KB ring
buffer into lzBuf and loads it to the VRAM rect at rect
================
*/
void Sys_LzLoadSmallImage( RECT *rect, u8 *src )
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
        bzero( lzRing, 0x3EE );
        flags = 0;
        in = src + 4;
        out = lzBuf;
        size = rect->w * rect->h * 2;
        ring = lzRing + 0x3EE;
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
                from = (u8 *)( (u32)( lzRing + i ) & 0xFFFF03FF );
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
        LoadImage( rect, (u_long *)lzBuf );
    }
}

/*
================
Sys_LzExpand

Expands the LZSS data at src (a byte count, then flag bytes and codes) into dst, through the
4 KB ring buffer at lzRing; size 0 takes the count from src
================
*/
void Sys_LzExpand( s32 *src, u8 *dst, s32 size )
{
    u8  *in;
    u8  *out;
    u8  *ring;
    u8  *from;
    u16 flags;
    s32 i;
    s32 j;

    bzero( lzRing, 0xFEE );
    flags = 0;
    if ( size == 0 ) {
        size = *src;
    }
    in = (u8 *)( src + 1 );
    out = dst;
    ring = lzRing + 0xFEE;
    while ( size != 0 ) {
        if ( ( ( flags >>= 1 ) & 0x100 ) == 0 ) {
            flags = *in++ | 0xFF00;
        }
        if ( flags & 1 ) {
            *out++ = *ring++ = *in++;
            size--;
            ring = (u8 *)( (u32)ring & 0xFFFF0FFF );
        } else {
            i = *in++;
            j = *in++;
            i |= ( j & 0xF0 ) << 4;
            j = ( j & 0x0F ) + 2;
            from = lzRing + i;
            while ( j-- >= 0 ) {
                *out++ = *ring++ = *from++;
                from = (u8 *)( (u32)from & 0xFFFF0FFF );
                size--;
                ring = (u8 *)( (u32)ring & 0xFFFF0FFF );
            }
        }
    }
}

/*
================
Sys_LzStartStream

Starts streaming the LZSS data at src into the VRAM rect at rect, size bytes at a time (see
Sys_LzStepStream)
================
*/
void Sys_LzStartStream( RECT *rect, u8 *src, s32 size )
{
    if ( rect->w != 0 ) {
        bzero( lzRing, 0xFEE );
        lzRect.x = rect->x;
        lzRect.y = rect->y;
        lzRect.w = rect->w;
        lzRect.h = size / lzRect.w / 2;
        lzCount = 0;
        lzFlags = 0;
        lzIn = src + 4;
        lzOut = lzBuf;
        lzStreaming = 1;
        lzRingPos = lzRing + 0xFEE;
        lzChunk = lzRect.w * lzRect.h * 2;
        lzLeft = rect->w * rect->h * 2;
    }
}

/*
================
Sys_LzStepStream

Expands the next part of the LZSS stream that Sys_LzStartStream started, loading each full buffer
to VRAM; returns nonzero while there is more to expand
================
*/
s32 Sys_LzStepStream( void )
{
    // this streaming twin keeps the rect in lzRect; both spill chunk at sp+0x18
    // R36: declared, unused; Sys_LzLoadImage uses it at sp+0x10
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

    if ( lzStreaming == 0 ) {
        return 0;
    }
    more = 1;
    left = lzLeft;
    count = lzCount;
    chunk = lzChunk;
    flags = lzFlags;
    in = lzIn;
    out = lzOut;
    ring = lzRingPos;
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
                out = lzBuf;
                LoadImage( &lzRect, (u_long *)out );
                DrawSync( 0 );
                more = 0;
                lzRect.y += lzRect.h;
            }
            if ( --left <= 0 ) {
                more = 0;
            }
        } else {
            i = *in++;
            j = *in++;
            i |= ( j & 0xF0 ) << 4;
            j = ( j & 0x0F ) + 2;
            from = lzRing + i;
            while ( j-- >= 0 ) {
                c = *from++;
                from = (u8 *)( (u32)from & 0xFFFF0FFF );
                count++;
                *ring++ = c;
                *out++ = c;
                ring = (u8 *)( (u32)ring & 0xFFFF0FFF );
                if ( count == chunk ) {
                    count = 0;
                    out = lzBuf;
                    LoadImage( &lzRect, (u_long *)out );
                    DrawSync( 0 );
                    more = 0;
                    lzRect.y += lzRect.h;
                }
                if ( --left <= 0 ) {
                    more = 0;
                    break;
                }
            }
        }
    }
    lzStreaming = left > 0;
    if ( lzStreaming == 0 && count != 0 ) {
        lzRect.h = count / lzRect.w / 2;
        LoadImage( &lzRect, (u_long *)lzBuf );
        DrawSync( 0 );
    }
    lzLeft = left;
    lzCount = count;
    lzFlags = flags;
    lzIn = in;
    lzOut = out;
    lzRingPos = ring;
    lzChunk = chunk;
    return lzStreaming;
}
