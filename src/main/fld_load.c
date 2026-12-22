// fld_load.c -- loading the common files (SY, PC), the leader's look (CH) and the map's block of
// CDSTG.BIN, and their images into VRAM
// Starts at file offset 0x12B34 of WILDARMS.EXE, formerly 12B34.c; the file name is invented (R7).

#include "common.h"
#include <memory.h>
#include "main/main.h"

/* ===== The common files ===== */

/*
================
Sys_LoadSyBin

Loads SY0.BIN into resources -1 (the windows' images) and -10 (sounds); with attractMode set
SY1.BIN, whose -10 is longer. Without the disc's files both come from the development unit's memory
================
*/
void Sys_LoadSyBin( void )
{
    u16     *id;
    s32     size;

    if ( sysFlags & SYSF_FILES ) {
        id = sysFileIds;
        if ( attractMode ) {
            id++;
        }
        size = 0x51000;
        if ( attractMode ) {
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
    if ( attractMode ) {
        memcpy( Sys_GetResource( -10 ), (void *)0x806E0000, 0x50000 );
        return;
    }
    memcpy( Sys_GetResource( -10 ), Sys_GetDevBuffer( -10 ), 0x46000 );
}

/*
================
Sys_LoadSyImages

Loads the windows' images (resources 1 to 5; 5 is the cursor's pattern) into VRAM, and their
colour tables, all in resource 0
================
*/
void Sys_LoadSyImages( void )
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
Sys_LoadPcBin

Loads PC0.BIN (PC1.BIN with attractMode set) into resources -2 (the common field images), -15 (the
start of a new game, Game_InitNewGame) and -8 (sounds), one after the other.
Without the disc's files they come from the development unit's memory
================
*/
void Sys_LoadPcBin( void )
{
    u16     *id;

    if ( sysFlags & SYSF_FILES ) {
        if ( attractMode ) {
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
    if ( attractMode ) {
        memcpy( Sys_GetResource( -8 ), (void *)0x80688000, 0x6C00 );
        return;
    }
    memcpy( Sys_GetResource( -8 ), Sys_GetDevBuffer( -8 ), 0x6C00 );
}

/*
================
Sys_LoadPcImages

Loads the image of resource 601 and its colour table (resource 600) into VRAM, at start-up and
when the field comes back
================
*/
void Sys_LoadPcImages( void )
{
    RECT    rect;
    void    *clut;

    clut = Sys_GetResource( 600 );
    setRECT( &rect, 0, 498, 256, 1 );
    LoadImage( &rect, clut );
    setRECT( &rect, 768, 256, 64, 256 );
    Sys_LzLoadImage( &rect, Sys_GetResource( 601 ) );
}

/* ===== The leader's look ===== */

/*
================
Sys_LoadChBin

Loads the leader's look, CH_R.BIN .. CH_H.BIN by Game_GetCharLook (the last while
scriptBlock.walkOnly is set), and unpacks it into resource -6. The file is read into resource -7,
over the map's cells, so Fld_ReloadMap unpacks those again. Last, the leader's cell and colours
count as not shown
================
*/
void Sys_LoadChBin( void )
{
    s32     n;

    n = leaderId;
    if ( scriptBlock.walkOnly ) {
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
Fld_ClearLeaderImage

Clears the place of the leader's sprite cell in VRAM and what is next to it
================
*/
void Fld_ClearLeaderImage( void )
{
    RECT    rect;

    setRECT( &rect, 320, 256, 64, 128 );
    ClearImage( &rect, 0, 0, 0 );
}

/*
================
Fld_ResetLeaderImage
================
*/
void Fld_ResetLeaderImage( void )
{
    Fld_ClearLeaderImage();
}

/* ===== The map's block ===== */

/*
================
Fld_SeekMap

Moves the CD to the block of the map gameState.map in CDSTG.BIN
================
*/
void Fld_SeekMap( void )
{
    if ( sysFlags & SYSF_FILES ) {
        Cd_SeekAt( stgFileIds, gameState.map * MAPBLOCK_SIZE );
    }
}

/*
================
Fld_ReadMap

Starts reading the map's block, MAPDATA_SIZE bytes past its place (Fld_MoveMap brings it there), so
that the old map's data stays until the read is done. Without the disc's files its three parts
come from the development unit's memory
================
*/
void Fld_ReadMap( void )
{
    if ( sysFlags & SYSF_FILES ) {
        Cd_Read( stgFileIds, (u_char *)Sys_GetResource( -4 ) + MAPDATA_SIZE, MAPBLOCK_SIZE );
        return;
    }
    memcpy( (u_char *)Sys_GetResource( -4 ) + MAPDATA_SIZE, Sys_GetDevBuffer( -4 ), MAPDATA_SIZE );
    memcpy( (u_char *)Sys_GetResource( -5 ) + MAPDATA_SIZE, Sys_GetDevBuffer( -5 ),
            MAPIMAGES_SIZE );
    memcpy( (u_char *)Sys_GetResource( -11 ) + MAPDATA_SIZE, Sys_GetDevBuffer( -11 ),
            MAPSOUNDS_SIZE );
}

/*
================
Fld_SeekMapImages

Moves the CD to the images in the map's block
================
*/
void Fld_SeekMapImages( void )
{
    if ( sysFlags & SYSF_FILES ) {
        Cd_SeekAt( stgFileIds, gameState.map * MAPBLOCK_SIZE + MAPDATA_SIZE );
    }
}

/*
================
Fld_ReadMapImages

Starts reading the map's images alone: a menu or a battle used their place, the map's data is still
there
================
*/
void Fld_ReadMapImages( void )
{
    if ( sysFlags & SYSF_FILES ) {
        Cd_Read( stgFileIds, Sys_GetResource( -5 ), MAPIMAGES_SIZE );
        return;
    }
    memcpy( Sys_GetResource( -5 ), Sys_GetDevBuffer( -5 ), MAPIMAGES_SIZE );
}

/*
================
Fld_MoveMap

Moves the block Fld_ReadMap read to its place
================
*/
void Fld_MoveMap( void )
{
    memcpy( Sys_GetResource( -4 ), (u_char *)Sys_GetResource( -4 ) + MAPDATA_SIZE, MAPBLOCK_SIZE );
}

/*
================
Fld_LoadMapImages

Loads the map's images into VRAM where fldMap.images places them: the n-th record in use takes the
n-th colour table of resource 200 and image 206 + n. Unless imagesOnly, opens the map's sounds as
well
================
*/
void Fld_LoadMapImages( s32 imagesOnly )
{
    s32     i;
    s32     n;
    u_char  *clut;

    clut = Sys_GetResource( 200 );
    n = 0;
    for ( i = 0; i < 18; i++ ) {
        if ( fldMap.images->recs[i].clut.x >= 0 ) {
            LoadImage( &fldMap.images->recs[i].clut, (u_long *)( clut + n * 0x200 ) );
            DrawSync( 0 );
            Sys_LzLoadImage( &fldMap.images->recs[i].image, Sys_GetResource( n + 206 ) );
            n++;
        }
    }
    mapImagesEnd = n + 6;
    if ( !imagesOnly ) {
        Snd_OpenMapVabs();
        Snd_SetupSfxTables( 7, 0 );
    }
    Snd_SetMono( gameSettings.soundMode );
}

/*
================
Fld_RequestReload

Lets the next Fld_ReloadMap unpack the map's cells again
================
*/
void Fld_RequestReload( void )
{
    reloadMap = 1;
}
