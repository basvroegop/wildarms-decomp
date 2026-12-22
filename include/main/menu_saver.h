// menu_saver.h -- what menu_saver.c defines: the menu screens of the Magic Map (opening, closing,
// input), the screen saver and the best runners

#ifndef MAIN_MENU_SAVER_H
#define MAIN_MENU_SAVER_H

#include "common.h"

// Invented names (R7) in this header

/* ===== The Magic Map (MSCREEN_MAGIC_MAP; Menu_DrawMagicMap is menu_controller's) ===== */

// its dots: one per place shown, and the leader's; read by this unit's and menu_controller's C
// (owner open: .bss common)
#define MAPDOT_LEADER   15

extern TILE             mapDots[16];

void Menu_OpenMagicMap( s32 arg0 );
void Menu_CloseMagicMap( void );
void Menu_MagicMapInput( s32 pad );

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

/* ===== The best runners (MSCREEN_BEST_RUNNERS; runnersTitle: "Best 5 Runners!!") ===== */

// the work area of the best runners, in the buffer workBuffer
typedef struct {
    s16     evenX;                  // x of the even rows: slides in by 8 to 0x48
    s16     oddX;                   // x of the odd rows: slides in by 8 from the right
    s16     blink;                  // a blink counter, 0..5
    s16     rank;                   // the row shown highlighted (script variable 9)
} bestRunners_t;

extern bestRunners_t    *bestRunners;   // .sbss

void Menu_DrawBestRunners( u_long *ot );
void Menu_OpenBestRunners( void );
void Menu_CloseBestRunners( void );
void Menu_BestRunnersInput( s32 pad );

#endif /* MAIN_MENU_SAVER_H */
