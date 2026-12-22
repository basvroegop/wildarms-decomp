// 9E058.c -- the button configuration panel; placeholder unit name (R7)

#include "common.h"
#include "main/main.h"

RECT    screenPanelRect = { 48, 40, 224, 160 };

s16     D_800D2B80;                 /* .sbss: this unit reaches them through $gp */
s16     D_800D2B84;

/*
================
func_800AEC78

Draws the panel: the title and the six entries' names, the two column headings and row labels,
the frames of the twelve bindings, each binding's button glyph (D_800CAD50, by bit number)
centred in its frame, and the cursor box of D_800D2B84's row (D_800CADB0) in column D_800D2B80
================
*/
void func_800AEC78( u_long *ot, s32 buf )
{
    s32     n;
    s32     i;
    s32     j;

    Menu_SetDrawTarget( ot, &screenPanel );
    textSpacing.unk_0 = -7;
    Menu_Printf( 8, 8, textColour, 0, D_80019A08[0] );
    for ( i = 0; i < 6; i++ ) {
        Menu_Printf( 16, i * 13 + 32, textColour, 0, D_80019A08[i + 1] );
    }
    for ( i = 0; i < 2; i++ ) {
        Menu_Printf( 80, i * 13 + 117, textColour, 0, D_80019A08[i + 7] );
        Menu_Printf( i * 64 + 82, 20, textColour, 0, D_80019A08[i + 11] );
    }
    for ( i = 0; i < 6; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            Menu_Printf( j * 64 + 80, i * 13 + 32, textColour, 0, D_80019A08[9] );
            Menu_Printf( j * 64 + 136, i * 13 + 32, textColour, 0, D_80019A08[10] );
        }
    }
    Menu_SetTPage( 0x3C0, 0x100 );
    for ( i = 0; i < 6; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            if ( D_800DD5D0[i][j] != 0 ) {
                n = D_800DD5D0[i][j] - 1;
                Menu_DrawSprt( j * 64 + 88 + ( 48 - D_800CAD50[n].w ) / 2, i * 13 + 32,
                               D_800CAD50[n].w, D_800CAD50[n].h, D_800CAD50[n].x, D_800CAD50[n].y,
                               0x3D0, 0x10C );
            }
        }
    }
    Menu_SetTPage( 0x380, 0x100 );
    Menu_DrawCursor( D_800CADB0[D_800D2B84].x + D_800D2B80 * 64, D_800CADB0[D_800D2B84].y,
                     D_800CADB0[D_800D2B84].w, D_800CADB0[D_800D2B84].h, 2 );
    Menu_DrawPanel( &screenPanel, ot, buf, 0 );
}

/*
================
func_800AEFA8

The number of the lowest set bit of mask, 1..31; 0 if none of bits 0..30 is set
================
*/
s32 func_800AEFA8( s32 mask )
{
    s32     i;

    for ( i = 0; i < 31; i++ ) {
        if ( ( mask >> i ) & 1 ) {
            return i + 1;
        }
    }
    return 0;
}

/*
================
func_800AEFD8

Opens the panel at screenPanelRect and takes the bit numbers of the padActionMasks masks of the six
entries of D_800CAD14
================
*/
void func_800AEFD8( void )
{
    s32     i;
    s32     j;

    screenPanelRect.x = 48;
    screenPanelRect.y = 40;
    screenPanelRect.w = 224;
    screenPanelRect.h = 160;
    Menu_OpenPanel( &screenPanel, &screenPanelRect, PANELF_INSTANT );
    D_800D2B80 = 0;
    D_800D2B84 = 8;
    for ( i = 0; i < 6; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            D_800DD5D0[i][j] = func_800AEFA8( padActionMasks[D_800CAD14[i]][j] );
        }
    }
}

/*
================
func_800AF0CC
================
*/
void func_800AF0CC( void )
{
    Menu_ClosePanel( &screenPanel );
}

/*
================
func_800AF0F4

The pad input of the panel: moves the cursor (rows 0..7, columns 0..1), binds the pressed
button to the entry under the cursor (pressing its own button again clears it; an entry that had
the button, among rows 0..4 or within row 5, gets the old binding), resets the bindings (row 6)
or applies them to padActionMasks (row 7, refused while an entry has none)
================
*/
void func_800AF0F4( s32 pad )
{
    s32     i;
    s32     j;
    s32     bit;

    if ( D_800D2B84 == 8 ) {
        D_800D2B84 = 7;
        return;
    }
    if ( pad & 0x4000 ) {
        if ( --D_800D2B84 < 0 ) {
            D_800D2B84 = 0;
        } else {
            Snd_Play( 0 );
        }
    }
    if ( pad & 0x8000 ) {
        if ( ++D_800D2B84 >= 8 ) {
            D_800D2B84 = 7;
        } else {
            Snd_Play( 0 );
        }
        if ( D_800D2B84 >= 6 ) {
            D_800D2B80 = 0;
        }
    }
    if ( pad & 0x10000 ) {
        if ( --D_800D2B80 < 0 ) {
            D_800D2B80 = 0;
        } else {
            Snd_Play( 0 );
        }
    }
    if ( ( pad & 0x20000 ) && D_800D2B84 < 6 ) {
        if ( ++D_800D2B80 >= 2 ) {
            D_800D2B80 = 1;
        } else {
            Snd_Play( 0 );
        }
    }
    if ( padPressed != 0 && padPressed < 0x1000 && D_800D2B84 < 6 ) {
        Snd_Play( 1 );
        bit = func_800AEFA8( padPressed );
        if ( D_800DD5D0[D_800D2B84][D_800D2B80] == bit ) {
            D_800DD5D0[D_800D2B84][D_800D2B80] = 0;
            return;
        }
        if ( D_800D2B84 < 5 ) {
            for ( i = 0; i < 5; i++ ) {
                for ( j = 0; j < 2; j++ ) {
                    if ( D_800DD5D0[i][j] == bit ) {
                        D_800DD5D0[i][j] = D_800DD5D0[D_800D2B84][D_800D2B80];
                    }
                }
            }
        } else {
            for ( j = 0; j < 2; j++ ) {
                if ( D_800DD5D0[5][j] == bit ) {
                    D_800DD5D0[5][j] = D_800DD5D0[D_800D2B84][D_800D2B80];
                }
            }
        }
        D_800DD5D0[D_800D2B84][D_800D2B80] = bit;
    }
    if ( ( pad & 0x200000 ) && D_800D2B84 == 6 ) {
        Snd_Play( 1 );
        for ( i = 0; i < 6; i++ ) {
            for ( j = 0; j < 2; j++ ) {
                D_800DD5D0[i][j] = func_800AEFA8( D_800CAD20[i][j] );
            }
        }
    }
    if ( ( pad & 0x280000 ) && D_800D2B84 == 7 ) {
        if ( pad & 0x200000 ) {
            for ( i = 0; i < 6; i++ ) {
                if ( D_800DD5D0[i][0] == 0 && D_800DD5D0[i][1] == 0 ) {
                    Snd_Play( 3 );
                    return;
                }
            }
            Snd_Play( 1 );
            for ( i = 0; i < 6; i++ ) {
                for ( j = 0; j < 2; j++ ) {
                    if ( D_800DD5D0[i][j] != 0 ) {
                        padActionMasks[D_800CAD14[i]][j] = 1 << ( D_800DD5D0[i][j] - 1 );
                    } else {
                        padActionMasks[D_800CAD14[i]][j] = 0;
                    }
                }
            }
        } else {
            Snd_Play( 2 );
        }
        Menu_LeaveScreen();
    }
}

/*
================
func_800AF580

Draws the map panel: the leader's dot (D_80104B88[15], blinking) and a dot for each of the 15
places of teleportPlaces in the current region that is known (flag 460 + i, or sysFlags & 0x22),
at their x, z / scale (32 on region 1, 10 elsewhere, offset -24, -26) in the panel, then the map
image and the panel
================
*/
void func_800AF580( u_long *ot, s32 buf )
{
    TILE    *tile;
    s32     scale;
    s32     dx;
    s32     dy;
    s32     i;

    if ( ( worldMode & WORLD_MAP_MASK ) != 1 ) {
        scale = 10;
        dx = -24;
        dy = -26;
    } else {
        scale = 32;
        dx = 0;
        dy = 0;
    }
    tile = &D_80104B88[15];
    SetSemiTrans( tile, ( D_801322B8.unk_0 >> 5 ) & 1 );
    tile->x0 = screenPanel.rect.x + gameState.leader->body.x / scale + gameSettings.screenX + dx;
    tile->y0 = screenPanel.rect.y + gameState.leader->body.z / scale + gameSettings.screenY + dy;
    AddPrim( ot, tile );
    tile = D_80104B88;
    for ( i = 0; i < 15; i++ ) {
        if ( ( Game_TestFlag( i + 460 ) || ( sysFlags & 0x22 ) )
             && teleportPlaces[i].world == ( worldMode & WORLD_MAP_MASK ) - 1 ) {
            tile->x0 = screenPanel.rect.x + teleportPlaces[i].x / scale
                       + gameSettings.screenX + dx;
            tile->y0 = screenPanel.rect.y + teleportPlaces[i].z / scale
                       + gameSettings.screenY + dy;
            AddPrim( ot, tile );
            tile++;
        }
    }
    Menu_SetDrawTarget( ot, &screenPanel );
    Menu_DrawSprt( 0, 0, 128, 128, 0, 0, 0x1A0, 0x1E6 );
    Menu_SetTPage( 0x180, 0x100 );
    Menu_DrawPanel( &screenPanel, ot, buf, 0 );
}
