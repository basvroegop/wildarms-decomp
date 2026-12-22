// menu_controller.c -- the button configuration screen (MSCREEN_CONTROLLER) and the drawing of the
// Magic Map (MSCREEN_MAGIC_MAP) (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x9E058 of WILDARMS.EXE, formerly 9E058.c; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

// .sdata: screenPanel's placement; the screens rewrite it first
RECT    screenPanelRect = { 48, 40, 224, 160 };

// .sbss: this unit reaches them through $gp
s16     controllerCol;
s16     controllerRow;

/* ===== The button configuration ===== */

/*
================
Menu_DrawController

Draws the button configuration ("Controller Config."): the names of the six actions, the headings
"Option 1" and "Option 2", "Reset" and "Exit", a pair of brackets for each binding with its button's
glyph (buttonGlyphs, by button number) centred in it, and the cursor box of the row
(controllerCursorRects) in its column
================
*/
void Menu_DrawController( u_long *ot, s32 buf )
{
    s32     n;
    s32     i;
    s32     j;

    Menu_SetDrawTarget( ot, &screenPanel );
    textSpacing.advance = -7;
    Menu_Printf( 8, 8, textColour, 0, controllerTexts[CTRLTEXT_TITLE] );
    for ( i = 0; i < CTRLROW_RESET; i++ ) {
        Menu_Printf( 16, i * 13 + 32, textColour, 0, controllerTexts[CTRLTEXT_ACTIONS + i] );
    }
    for ( i = 0; i < 2; i++ ) {
        Menu_Printf( 80, i * 13 + 117, textColour, 0, controllerTexts[CTRLTEXT_RESET + i] );
        Menu_Printf( i * 64 + 82, 20, textColour, 0, controllerTexts[CTRLTEXT_OPTIONS + i] );
    }
    for ( i = 0; i < CTRLROW_RESET; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            Menu_Printf( j * 64 + 80, i * 13 + 32, textColour, 0, controllerTexts[CTRLTEXT_OPEN] );
            Menu_Printf( j * 64 + 136, i * 13 + 32, textColour, 0,
                         controllerTexts[CTRLTEXT_CLOSE] );
        }
    }
    Menu_SetTPage( 0x3C0, 0x100 );
    for ( i = 0; i < CTRLROW_RESET; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            if ( controllerButtons[i][j] != 0 ) {
                n = controllerButtons[i][j] - 1;
                Menu_DrawSprt( j * 64 + 88 + ( 48 - buttonGlyphs[n].w ) / 2, i * 13 + 32,
                               buttonGlyphs[n].w, buttonGlyphs[n].h, buttonGlyphs[n].x,
                               buttonGlyphs[n].y, 0x3D0, 0x10C );
            }
        }
    }
    Menu_SetTPage( 0x380, 0x100 );
    Menu_DrawCursor( controllerCursorRects[controllerRow].x + controllerCol * 64,
                     controllerCursorRects[controllerRow].y, controllerCursorRects[controllerRow].w,
                     controllerCursorRects[controllerRow].h, 2 );
    Menu_DrawPanel( &screenPanel, ot, buf, 0 );
}

/*
================
Menu_GetButtonNumber

The number of the lowest button in mask, its bit + 1 (1..31); 0 for none
================
*/
s32 Menu_GetButtonNumber( s32 mask )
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
Menu_OpenController

Opens the button configuration and takes the button numbers of the two masks padActionMasks has for
each action shown (controllerActions)
================
*/
void Menu_OpenController( void )
{
    s32     i;
    s32     j;

    screenPanelRect.x = 48;
    screenPanelRect.y = 40;
    screenPanelRect.w = 224;
    screenPanelRect.h = 160;
    Menu_OpenPanel( &screenPanel, &screenPanelRect, PANELF_INSTANT );
    controllerCol = 0;
    controllerRow = CTRLROW_COUNT;
    for ( i = 0; i < CTRLROW_RESET; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            controllerButtons[i][j]
                = Menu_GetButtonNumber( padActionMasks[controllerActions[i]][j] );
        }
    }
}

/*
================
Menu_CloseController

Closes the button configuration
================
*/
void Menu_CloseController( void )
{
    Menu_ClosePanel( &screenPanel );
}

/*
================
Menu_ControllerInput

The button configuration's input: moves the cursor (CTRLROW_*, two columns), binds the pressed
button to the binding under the cursor (its own button again clears it; an action that had the
button takes the old one: "Dash" shares its buttons with the others, so only its own two are
compared). "Reset" puts the defaults back, "Exit" sets padActionMasks and leaves, but not while an
action has no button; cancel on "Exit" leaves without setting them
================
*/
void Menu_ControllerInput( s32 pad )
{
    s32     i;
    s32     j;
    s32     bit;

    if ( controllerRow == CTRLROW_COUNT ) {
        controllerRow = CTRLROW_EXIT;
        return;
    }
    if ( pad & 0x4000 ) {
        if ( --controllerRow < 0 ) {
            controllerRow = 0;
        } else {
            Snd_Play( 0 );
        }
    }
    if ( pad & 0x8000 ) {
        if ( ++controllerRow >= CTRLROW_COUNT ) {
            controllerRow = CTRLROW_EXIT;
        } else {
            Snd_Play( 0 );
        }
        if ( controllerRow >= CTRLROW_RESET ) {
            controllerCol = 0;
        }
    }
    if ( pad & 0x10000 ) {
        if ( --controllerCol < 0 ) {
            controllerCol = 0;
        } else {
            Snd_Play( 0 );
        }
    }
    if ( ( pad & 0x20000 ) && controllerRow < CTRLROW_RESET ) {
        if ( ++controllerCol >= 2 ) {
            controllerCol = 1;
        } else {
            Snd_Play( 0 );
        }
    }
    if ( padPressed != 0 && padPressed < 0x1000 && controllerRow < CTRLROW_RESET ) {
        Snd_Play( 1 );
        bit = Menu_GetButtonNumber( padPressed );
        if ( controllerButtons[controllerRow][controllerCol] == bit ) {
            controllerButtons[controllerRow][controllerCol] = 0;
            return;
        }
        if ( controllerRow < CTRLROW_DASH ) {
            for ( i = 0; i < CTRLROW_DASH; i++ ) {
                for ( j = 0; j < 2; j++ ) {
                    if ( controllerButtons[i][j] == bit ) {
                        controllerButtons[i][j] = controllerButtons[controllerRow][controllerCol];
                    }
                }
            }
        } else {
            for ( j = 0; j < 2; j++ ) {
                if ( controllerButtons[CTRLROW_DASH][j] == bit ) {
                    controllerButtons[CTRLROW_DASH][j]
                        = controllerButtons[controllerRow][controllerCol];
                }
            }
        }
        controllerButtons[controllerRow][controllerCol] = bit;
    }
    if ( ( pad & 0x200000 ) && controllerRow == CTRLROW_RESET ) {
        Snd_Play( 1 );
        for ( i = 0; i < CTRLROW_RESET; i++ ) {
            for ( j = 0; j < 2; j++ ) {
                controllerButtons[i][j] = Menu_GetButtonNumber( controllerDefaults[i][j] );
            }
        }
    }
    if ( ( pad & 0x280000 ) && controllerRow == CTRLROW_EXIT ) {
        if ( pad & 0x200000 ) {
            for ( i = 0; i < CTRLROW_RESET; i++ ) {
                if ( controllerButtons[i][0] == 0 && controllerButtons[i][1] == 0 ) {
                    Snd_Play( 3 );
                    return;
                }
            }
            Snd_Play( 1 );
            for ( i = 0; i < CTRLROW_RESET; i++ ) {
                for ( j = 0; j < 2; j++ ) {
                    if ( controllerButtons[i][j] != 0 ) {
                        padActionMasks[controllerActions[i]][j]
                            = 1 << ( controllerButtons[i][j] - 1 );
                    } else {
                        padActionMasks[controllerActions[i]][j] = 0;
                    }
                }
            }
        } else {
            Snd_Play( 2 );
        }
        Menu_LeaveScreen();
    }
}

/* ===== The Magic Map ===== */

/*
================
Menu_DrawMagicMap

Draws the Magic Map: the leader's dot (blinking) and a dot for each known place of teleportPlaces on
the current world map (with the debug flags all), at their x, z / scale (32 on world map 1, 10
elsewhere, offset -24, -26) in the panel, then the map's image and the panel
================
*/
void Menu_DrawMagicMap( u_long *ot, s32 buf )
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
    tile = &mapDots[MAPDOT_LEADER];
    SetSemiTrans( tile, ( frameTimer.vsyncs >> 5 ) & 1 );
    tile->x0 = screenPanel.rect.x + gameState.leader->body.x / scale + gameSettings.screenX + dx;
    tile->y0 = screenPanel.rect.y + gameState.leader->body.z / scale + gameSettings.screenY + dy;
    AddPrim( ot, tile );
    tile = mapDots;
    for ( i = 0; i < TELEPORT_PLACES; i++ ) {
        if ( ( Game_TestFlag( FLAG_TELEPORT + i ) || ( sysFlags & SYSF_DEBUG ) )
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
