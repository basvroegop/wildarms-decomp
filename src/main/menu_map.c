// menu_map.c -- the Magic Map (MSCREEN_MAGIC_MAP) (invented names, R7; reports/units.md section 5)
// Starts at file offset 0x9E960 of WILDARMS.EXE; split from menu_controller.c (formerly 9E058.c;
// its last function) and menu_saver.c (formerly 9EC7C.c; its first three) in lane 140. The first
// cut is a reading choice near a proven boundary, the second a group boundary, see
// reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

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

/*
================
Menu_OpenMagicMap

Opens the Magic Map (MSCREEN_MAGIC_MAP, the item "Magic Map": "Magic map shows known towns.";
invented name, R7): sets up the 16 semi-transparent 2x2 tiles of mapDots (the leader's red, the
others grey) and opens the panel at 96, 56, 48 x 48. arg0, the menu stack's second argument
(Menu_EnterScreen passes it in $a0), is not used
================
*/
void Menu_OpenMagicMap( s32 arg0 )
{
    TILE *tile;
    s32 i;

    for ( i = 0, tile = mapDots; i < 16; i++, tile++ ) {
        SetTile( tile );
        SetSemiTrans( tile, 1 );
        SetShadeTex( tile, 0 );
        tile->w = 2;
        tile->h = 2;
        if ( i == MAPDOT_LEADER ) {
            setRGB0( tile, 0x80, 0, 0 );
        } else {
            setRGB0( tile, 0x80, 0x80, 0x80 );
        }
    }
    screenPanelRect.x = 96;
    screenPanelRect.y = 56;
    screenPanelRect.w = 48;
    screenPanelRect.h = 48;
    Menu_OpenPanel( &screenPanel, &screenPanelRect, PANELF_NO_BODY | PANELF_INSTANT );
}

/*
================
Menu_CloseMagicMap

Closes the Magic Map (invented name, R7): its panel screenPanel
================
*/
void Menu_CloseMagicMap( void )
{
    Menu_ClosePanel( &screenPanel );
}

/*
================
Menu_MagicMapInput

The Magic Map's input (invented name, R7): leaves (Menu_LeaveScreen) on any of the buttons
0x4280000
================
*/
void Menu_MagicMapInput( s32 pad )
{
    if ( pad & 0x4280000 ) {
        Menu_LeaveScreen();
    }
}
