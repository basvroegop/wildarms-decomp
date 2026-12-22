// menu_map.h -- what menu_map.c defines: the menu screen of the Magic Map (MSCREEN_MAGIC_MAP)

#ifndef MAIN_MENU_MAP_H
#define MAIN_MENU_MAP_H

#include "common.h"

// Invented names (R7) in this header

// its dots: one per place shown, and the leader's (owner open: .bss common; read only by this
// unit's C)
#define MAPDOT_LEADER   15

extern TILE             mapDots[16];

void Menu_DrawMagicMap( u_long *ot, s32 buf );
void Menu_OpenMagicMap( s32 arg0 );
void Menu_CloseMagicMap( void );
void Menu_MagicMapInput( s32 pad );

#endif /* MAIN_MENU_MAP_H */
