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

    if ( sysFlags & SYSF_FILES ) {
        id = sysFileIds;
        if ( D_800D2C4F ) {
            id++;
        }
        size = 0x51000;
        if ( D_800D2C4F ) {
            size = 0x5B000;
        }
        do {
            do {
                Cd_Seek( id );
            } while ( Cd_Wait( 0 ) < 0 );
            Cd_Read( id, Sys_GetResource( -1 ), size );
        } while ( Cd_Wait( 1 ) < 0 );
        return;
    }
    memcpy( Sys_GetResource( -1 ), Sys_GetDevBuffer( -1 ), 0xB000 );
    if ( D_800D2C4F ) {
        memcpy( Sys_GetResource( -10 ), (void *)0x806E0000, 0x50000 );
        return;
    }
    memcpy( Sys_GetResource( -10 ), Sys_GetDevBuffer( -10 ), 0x46000 );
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

    clut = Sys_GetResource( 0 );
    setRECT( &rect, 960, 256, 64, 256 );
    Sys_LzLoadImage( &rect, Sys_GetResource( 1 ) );
    setRECT( &rect, 960, 256, 16, 16 );
    LoadImage( &rect, (u_long *)clut );
    setRECT( &rect, 976, 256, 16, 16 );
    LoadImage( &rect, (u_long *)( clut + 0x200 ) );
    setRECT( &rect, 992, 256, 16, 16 );
    LoadImage( &rect, (u_long *)( clut + 0x400 ) );
    setRECT( &rect, 1008, 256, 16, 16 );
    LoadImage( &rect, (u_long *)( clut + 0x600 ) );
    setRECT( &rect, 896, 256, 64, 256 );
    Sys_LzLoadImage( &rect, Sys_GetResource( 2 ) );
    setRECT( &rect, 0, 499, 256, 1 );
    LoadImage( &rect, (u_long *)( clut + 0x800 ) );
    setRECT( &rect, 832, 256, 64, 256 );
    Sys_LzLoadImage( &rect, Sys_GetResource( 3 ) );
    setRECT( &rect, 0, 492, 256, 1 );
    LoadImage( &rect, (u_long *)( clut + 0xA00 ) );
    setRECT( &rect, 960, 448, 36, 64 );
    Sys_LzLoadImage( &rect, Sys_GetResource( 4 ) );
    setRECT( &rect, 960, 256, 16, 1 );
    LoadImage( &rect, (u_long *)( clut + 0xC00 ) );
    setRECT( &rect, 832, 480, 64, 32 );
    Sys_LzLoadImage( &rect, Sys_GetResource( 5 ) );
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

    if ( sysFlags & SYSF_FILES ) {
        if ( D_800D2C4F ) {
            id = &sysFileIds[SYS_PC1];
        } else {
            id = &sysFileIds[SYS_PC0];
        }
        do {
            do {
                Cd_Seek( id );
            } while ( Cd_Wait( 0 ) < 0 );
            Cd_Read( id, Sys_GetResource( -2 ), 0xCC00 );
        } while ( Cd_Wait( 1 ) < 0 );
        return;
    }
    memcpy( Sys_GetResource( -2 ), Sys_GetDevBuffer( -2 ), 0x5E00 );
    memcpy( Sys_GetResource( -15 ), Sys_GetDevBuffer( -15 ), 0x200 );
    if ( D_800D2C4F ) {
        memcpy( Sys_GetResource( -8 ), (void *)0x80688000, 0x6C00 );
        return;
    }
    memcpy( Sys_GetResource( -8 ), Sys_GetDevBuffer( -8 ), 0x6C00 );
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

    clut = Sys_GetResource( 600 );
    setRECT( &rect, 0, 498, 256, 1 );
    LoadImage( &rect, clut );
    setRECT( &rect, 768, 256, 64, 256 );
    Sys_LzLoadImage( &rect, Sys_GetResource( 601 ) );
}

/*
================
func_80024024

Loads part n of file block -6 (from the CD, or from the development unit's memory) into block
-7, n from Game_GetCharLook (4 while D_8010DFB8.unk_D4 is set), and unpacks it with block -6
================
*/
void func_80024024( void )
{
    s32     n;

    n = leaderId;
    if ( D_8010DFB8.unk_D4 ) {
        n = 4;
    } else {
        n = Game_GetCharLook( n );
    }
    if ( sysFlags & SYSF_FILES ) {
        do {
            do {
                Cd_Seek( &sysFileIds[n + SYS_CH] );
            } while ( Cd_Wait( 0 ) < 0 );
            Cd_Read( &sysFileIds[n + SYS_CH], Sys_GetResource( -7 ), 0x16000 );
        } while ( Cd_Wait( 1 ) < 0 );
    } else {
        memcpy( Sys_GetResource( -7 ), (u_char *)Sys_GetDevBuffer( -6 ) + n * 0x30000, 0x16000 );
    }
    Sys_LzExpand( Sys_GetResource( -7 ), Sys_GetResource( -6 ), 0 );
    Fld_ReloadMap();
    leaderCellShown = -1;
    leaderClutShown = -1;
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

Seeks to the 0x91000-byte block of gameState.map in file stgFileIds
================
*/
void func_8002425C( void )
{
    if ( sysFlags & SYSF_FILES ) {
        Cd_SeekAt( stgFileIds, gameState.map * 0x91000 );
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
    if ( sysFlags & SYSF_FILES ) {
        Cd_Read( stgFileIds, (u_char *)Sys_GetResource( -4 ) + 0x15000, 0x91000 );
        return;
    }
    memcpy( (u_char *)Sys_GetResource( -4 ) + 0x15000, Sys_GetDevBuffer( -4 ), 0x15000 );
    memcpy( (u_char *)Sys_GetResource( -5 ) + 0x15000, Sys_GetDevBuffer( -5 ), 0x44000 );
    memcpy( (u_char *)Sys_GetResource( -11 ) + 0x15000, Sys_GetDevBuffer( -11 ), 0x38000 );
}

/*
================
func_80024560

Seeks to 0x15000 bytes into the block of func_8002425C
================
*/
void func_80024560( void )
{
    if ( sysFlags & SYSF_FILES ) {
        Cd_SeekAt( stgFileIds, gameState.map * 0x91000 + 0x15000 );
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
    if ( sysFlags & SYSF_FILES ) {
        Cd_Read( stgFileIds, Sys_GetResource( -5 ), 0x44000 );
        return;
    }
    memcpy( Sys_GetResource( -5 ), Sys_GetDevBuffer( -5 ), 0x44000 );
}

/*
================
func_800246CC

Moves block -4 down by 0x15000 bytes
================
*/
void func_800246CC( void )
{
    memcpy( Sys_GetResource( -4 ), (u_char *)Sys_GetResource( -4 ) + 0x15000, 0x91000 );
}

/*
================
func_800247AC

Loads the colour tables (from block 200) and images (blocks 206 on) of the fldMap.unk_38 records
whose colour table is placed; the n-th placed record takes the n-th colour table
================
*/
void func_800247AC( s32 arg0 )
{
    s32     i;
    s32     n;
    u_char  *clut;

    clut = Sys_GetResource( 200 );
    n = 0;
    for ( i = 0; i < 18; i++ ) {
        if ( fldMap.unk_38->unk_4[i].unk_0.x >= 0 ) {
            LoadImage( &fldMap.unk_38->unk_4[i].unk_0, (u_long *)( clut + n * 0x200 ) );
            DrawSync( 0 );
            Sys_LzLoadImage( &fldMap.unk_38->unk_4[i].unk_8, Sys_GetResource( n + 206 ) );
            n++;
        }
    }
    D_800D2C98 = n + 6;
    if ( !arg0 ) {
        Snd_OpenMapVabs();
        Snd_SetupSfxTables( 7, 0 );
    }
    Snd_SetMono( gameSettings.soundMode );
}

/*
================
func_800248B8
================
*/
void func_800248B8( void )
{
    D_800D2C68 = 1;
}
