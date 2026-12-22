// game_save.c -- the save data put back in place (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x966F8 of WILDARMS.EXE, formerly 966F8.c and until lane 140 the start of
// menu_name.c; the file name is invented (R7).

#include "common.h"
#include <memory.h>
#include "main/main.h"

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
u_long  *saveBlock;

/* ===== The save data ===== */

/*
================
Gfx_LoadImage

Loads an image to VRAM and waits for it (LoadImage, DrawSync)
================
*/
void Gfx_LoadImage( u_long *data, s16 x, s16 y, s16 w, s16 h )
{
    RECT    rect;

    setRECT( &rect, x, y, w, h );
    LoadImage( &rect, data );
    DrawSync( 0 );
}

/*
================
Gfx_StoreImage

Stores an image from VRAM and waits for it (StoreImage, DrawSync)
================
*/
void Gfx_StoreImage( u_long *data, s16 x, s16 y, s16 w, s16 h )
{
    RECT    rect;

    setRECT( &rect, x, y, w, h );
    StoreImage( &rect, data );
    DrawSync( 0 );
}

/*
================
Game_RestoreSave

Puts the save data in workBuffer back in place, as UT0.OVR's Card_Save laid it out (saveData_t): its
images to VRAM, then the character names, the spell and ARM names, the game state, the settings, the
flags, the message block, the button masks and the runners' names
================
*/
void Game_RestoreSave( void )
{
    s32 i;

    saveBlock = workBuffer;
    Gfx_LoadImage( saveBlock, 0x382, 0x108, 8, 32 );
    Gfx_LoadImage( saveBlock + 0x80, 0x3D0, 0x100, 16, 1 );
    for ( i = 0; i < 6; i++ ) {
        Gfx_LoadImage( saveBlock + 0x94 + i * 0x20, 0x380 + i * 4, 0x128, 4, 16 );
        Gfx_LoadImage( saveBlock + 0x314 + i * 8, 0x3D0, 0x102 + i, 16, 1 );
    }
    for ( i = 6; i < 20; i++ ) {
        Gfx_LoadImage( saveBlock + 0x94 + i * 0x20, 0x380 + ( i - 6 ) * 4, 0x140, 4, 16 );
        Gfx_LoadImage( saveBlock + 0x314 + i * 8, 0x3E0, 0x100 + ( i - 6 ), 16, 1 );
    }
    // the block's tables, at the byte offsets of UT0.OVR's saveData_t: 0xED0 (names), 0xF14,
    // 0x1494, 0x14AC (the game state), 0x1928 (the settings), 0x1938, 0x19D8 (the message block),
    // 0x1BD8 and 0x1C78
    memcpy( charNames, saveBlock + 0x3B4, 0x44 );
    memcpy( spellNames[0], saveBlock + 0x3C5, 0x580 );
    memcpy( armNames[7], saveBlock + 0x525, 0x16 );
    memcpy( &gameState, saveBlock + 0x52B, 0x47C );
    memcpy( &gameSettings, saveBlock + 0x64A, 0x10 );
    memcpy( gameFlags, saveBlock + 0x64E, 0xA0 );
    memcpy( &scriptBlock, saveBlock + 0x676, 0x200 );
    memcpy( padActionMasks, saveBlock + 0x6F6, 0xA0 );
    memcpy( runnerNames, saveBlock + 0x71E, 0x5A );
}

/*
================
Game_GetSavedMap

The map in the save data in workBuffer: its game state's map
================
*/
s32 Game_GetSavedMap( void )
{
    saveBlock = workBuffer;
    return savedMap;
}
