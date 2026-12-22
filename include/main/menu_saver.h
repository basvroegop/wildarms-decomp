// menu_saver.h -- what menu_saver.c defines: the menu screen of the screen saver

#ifndef MAIN_MENU_SAVER_H
#define MAIN_MENU_SAVER_H

#include "common.h"

// Invented names (R7) in this header

/* ===== The screen saver (MSCREEN_SAVER; the option "Screen Svr") ===== */

#define SAVER_ICONS     48

// one of the icons that fly about: a quad of four corners in model space, placed by three angles,
// with the icon of an item
typedef struct {
    SVECTOR corners[4];         // Menu_PlaceSaverIcon
    s16     angleX;             // angles, 0..0xFFF, each 8 more a frame (Menu_SaverInput): x and y
    s16     angleY;             // go by their rsin, the depth by angleZ's rcos
    s16     angleZ;
    s16     unk_26[4];
    s16     unk_2E;
    u16     item;               // an itemNames id in use (palette not 0xFF)
} saverIcon_t;

// the work area of the screen saver, in the buffer workBuffer
typedef struct {
    SVECTOR rot;                    // RotMatrix
    VECTOR  trans;                  // TransMatrix
    VECTOR  scale;                  // ScaleMatrix
    MATRIX  m;
    POLY_FT4 poly[2][SAVER_ICONS];  // one set per draw buffer
    saverIcon_t icons[SAVER_ICONS];
    s16     z[SAVER_ICONS];         // the icons' depth, sorted with
    s16     order[SAVER_ICONS];     // their numbers, back to front
} saverWork_t;

extern saverWork_t      *saverWork;     // .sbss common

void Menu_DrawSaver( u_long *ot, s32 buf );
void Menu_PlaceSaverIcon( s32 i );
void Menu_OpenSaver( void );
void Menu_CloseSaver( void );
void Menu_SaverInput( s32 pad );

#endif /* MAIN_MENU_SAVER_H */
