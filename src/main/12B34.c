// 12B34.c -- loading the file blocks and their images into VRAM; placeholder unit name (R7)

#include "common.h"
#include <memory.h>
#include "main/main.h"

/*
================
func_80023754

Loads file blocks -1 and -10: from the CD, or else copies them from the development unit's
memory (block -10 from 0x806E0000 when D_800D2C4F is set)
================
*/
void func_80023754( void )
{
    u16     *id;
    s32     size;

    if ( D_800D2C4E & 0x80 ) {
        id = D_800D2EEC;
        if ( D_800D2C4F ) {
            id++;
        }
        size = 0x51000;
        if ( D_800D2C4F ) {
            size = 0x5B000;
        }
        do {
            do {
                func_80023448( id );
            } while ( func_800233B0( 0 ) < 0 );
            func_8002356C( id, func_80025208( -1 ), size );
        } while ( func_800233B0( 1 ) < 0 );
        return;
    }
    memcpy( func_80025208( -1 ), func_80025440( -1 ), 0xB000 );
    if ( D_800D2C4F ) {
        memcpy( func_80025208( -10 ), (void *)0x806E0000, 0x50000 );
        return;
    }
    memcpy( func_80025208( -10 ), func_80025440( -10 ), 0x46000 );
}

/*
================
func_80023A28

Loads the images and colour tables of blocks 0 to 5 into VRAM
================
*/
void func_80023A28( void )
{
    RECT    rect;
    u_char  *clut;

    clut = func_80025208( 0 );
    setRECT( &rect, 960, 256, 64, 256 );
    func_80064958( &rect, func_80025208( 1 ) );
    setRECT( &rect, 960, 256, 16, 16 );
    LoadImage( &rect, (u_long *)clut );
    setRECT( &rect, 976, 256, 16, 16 );
    LoadImage( &rect, (u_long *)( clut + 0x200 ) );
    setRECT( &rect, 992, 256, 16, 16 );
    LoadImage( &rect, (u_long *)( clut + 0x400 ) );
    setRECT( &rect, 1008, 256, 16, 16 );
    LoadImage( &rect, (u_long *)( clut + 0x600 ) );
    setRECT( &rect, 896, 256, 64, 256 );
    func_80064958( &rect, func_80025208( 2 ) );
    setRECT( &rect, 0, 499, 256, 1 );
    LoadImage( &rect, (u_long *)( clut + 0x800 ) );
    setRECT( &rect, 832, 256, 64, 256 );
    func_80064958( &rect, func_80025208( 3 ) );
    setRECT( &rect, 0, 492, 256, 1 );
    LoadImage( &rect, (u_long *)( clut + 0xA00 ) );
    setRECT( &rect, 960, 448, 36, 64 );
    func_80064958( &rect, func_80025208( 4 ) );
    setRECT( &rect, 960, 256, 16, 1 );
    LoadImage( &rect, (u_long *)( clut + 0xC00 ) );
    setRECT( &rect, 832, 480, 64, 32 );
    func_80064958( &rect, func_80025208( 5 ) );
}

/*
================
func_80023C3C

Loads file blocks -2, -15 and -8: from the CD (block -2 only), or else from the development
unit's memory (block -8 from 0x80688000 when D_800D2C4F is set)
================
*/
void func_80023C3C( void )
{
    u16     *id;

    if ( D_800D2C4E & 0x80 ) {
        if ( D_800D2C4F ) {
            id = &D_800D2EEC[3];
        } else {
            id = &D_800D2EEC[2];
        }
        do {
            do {
                func_80023448( id );
            } while ( func_800233B0( 0 ) < 0 );
            func_8002356C( id, func_80025208( -2 ), 0xCC00 );
        } while ( func_800233B0( 1 ) < 0 );
        return;
    }
    memcpy( func_80025208( -2 ), func_80025440( -2 ), 0x5E00 );
    memcpy( func_80025208( -15 ), func_80025440( -15 ), 0x200 );
    if ( D_800D2C4F ) {
        memcpy( func_80025208( -8 ), (void *)0x80688000, 0x6C00 );
        return;
    }
    memcpy( func_80025208( -8 ), func_80025440( -8 ), 0x6C00 );
}

/*
================
func_80023FA8

Loads the colour table of block 600 and the image of block 601 into VRAM
================
*/
void func_80023FA8( void )
{
    RECT    rect;
    void    *clut;

    clut = func_80025208( 600 );
    setRECT( &rect, 0, 498, 256, 1 );
    LoadImage( &rect, clut );
    setRECT( &rect, 768, 256, 64, 256 );
    func_80064958( &rect, func_80025208( 601 ) );
}

/*
================
func_80024024

Loads part n of file block -6 (from the CD, or from the development unit's memory) into block
-7, n from func_80045F84 (4 while D_8010DFB8.unk_D4 is set), and unpacks it with block -6
================
*/
void func_80024024( void )
{
    s32     n;

    n = D_800D3038;
    if ( D_8010DFB8.unk_D4 ) {
        n = 4;
    } else {
        n = func_80045F84( n );
    }
    if ( D_800D2C4E & 0x80 ) {
        do {
            do {
                func_80023448( &D_800D2EEC[n + 9] );
            } while ( func_800233B0( 0 ) < 0 );
            func_8002356C( &D_800D2EEC[n + 9], func_80025208( -7 ), 0x16000 );
        } while ( func_800233B0( 1 ) < 0 );
    } else {
        memcpy( func_80025208( -7 ), (u_char *)func_80025440( -6 ) + n * 0x30000, 0x16000 );
    }
    func_80064DA8( func_80025208( -7 ), func_80025208( -6 ), 0 );
    func_800248CC();
    D_800D3030 = -1;
    D_800D302C = -1;
}

/*
================
func_800241F0
================
*/
void func_800241F0( void )
{
    RECT    rect;

    setRECT( &rect, 320, 256, 64, 128 );
    ClearImage( &rect, 0, 0, 0 );
}

/*
================
func_8002423C
================
*/
void func_8002423C( void )
{
    func_800241F0();
}

/*
================
func_8002425C

Seeks to the 0x91000-byte block of D_80133DD8.unk_6 in file D_800D2EB8
================
*/
void func_8002425C( void )
{
    if ( D_800D2C4E & 0x80 ) {
        func_800234C0( D_800D2EB8, D_80133DD8.unk_6 * 0x91000 );
    }
}

/*
================
func_800242AC

Loads file blocks -4, -5 and -11, each 0x15000 bytes in: from the CD (block -4 only), or else
from the development unit's memory
================
*/
void func_800242AC( void )
{
    if ( D_800D2C4E & 0x80 ) {
        func_8002356C( D_800D2EB8, (u_char *)func_80025208( -4 ) + 0x15000, 0x91000 );
        return;
    }
    memcpy( (u_char *)func_80025208( -4 ) + 0x15000, func_80025440( -4 ), 0x15000 );
    memcpy( (u_char *)func_80025208( -5 ) + 0x15000, func_80025440( -5 ), 0x44000 );
    memcpy( (u_char *)func_80025208( -11 ) + 0x15000, func_80025440( -11 ), 0x38000 );
}

/*
================
func_80024560

Seeks to 0x15000 bytes into the block of func_8002425C
================
*/
void func_80024560( void )
{
    if ( D_800D2C4E & 0x80 ) {
        func_800234C0( D_800D2EB8, D_80133DD8.unk_6 * 0x91000 + 0x15000 );
    }
}

/*
================
func_800245BC

Loads file block -5: from the CD, or else copies it from the development unit's memory
================
*/
void func_800245BC( void )
{
    if ( D_800D2C4E & 0x80 ) {
        func_8002356C( D_800D2EB8, func_80025208( -5 ), 0x44000 );
        return;
    }
    memcpy( func_80025208( -5 ), func_80025440( -5 ), 0x44000 );
}

/*
================
func_800246CC

Moves block -4 down by 0x15000 bytes
================
*/
void func_800246CC( void )
{
    memcpy( func_80025208( -4 ), (u_char *)func_80025208( -4 ) + 0x15000, 0x91000 );
}

#ifdef NON_MATCHING
// NON_MATCHING: retail holds the address of D_8012D108.unk_38 in $s4 across the calls and
// reloads the pointer through it: what GCC does for a member of a larger object. With the block
// typed (game_state.h) the loop is retail's; the scheduling of the loop set-up is left (16 words).
// Sweep (2026-12-01): n = 0 after the call, as retail clears $s2 there: closer (permuter score
// 215, was 290). Left: retail copies clut out of $v0 after the loop's hoisted set-up (&unk_38 in
// $s4, the giv 4 in $s0), GCC before it
// Sweep 2 (2026-12-02): clut as u_long *, the loop as do/while, clut = clut + 0x200: flat (215)
// Lane 78: n = 0 in the for header flat (6), n = 0 before the call 14. Retail's copy of clut after the
// hoisted set-up means its RTL insn came after them (sched breaks the tie by insn order)
/*
================
func_800247AC

Loads the colour tables (from block 200) and images (blocks 206 on) of the D_8012D108.unk_38 records
whose colour table is placed
================
*/
void func_800247AC( s32 arg0 )
{
    s32     i;
    s32     n;
    u_char  *clut;

    clut = func_80025208( 200 );
    n = 0;
    for ( i = 0; i < 18; i++ ) {
        if ( D_8012D108.unk_38->unk_4[i].unk_0.x >= 0 ) {
            LoadImage( &D_8012D108.unk_38->unk_4[i].unk_0, (u_long *)clut );
            clut += 0x200;
            DrawSync( 0 );
            func_80064958( &D_8012D108.unk_38->unk_4[i].unk_8, func_80025208( n + 206 ) );
            n++;
        }
    }
    D_800D2C98 = n + 6;
    if ( !arg0 ) {
        func_80062C44();
        func_80062B40( 7, 0 );
    }
    func_800628F0( D_80134268.unk_0 );
}
#else
INCLUDE_ASM("asm/main/nonmatchings/12B34", func_800247AC);
#endif

/*
================
func_800248B8
================
*/
void func_800248B8( void )
{
    D_800D2C68 = 1;
}
