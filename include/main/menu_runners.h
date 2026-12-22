// menu_runners.h -- what menu_runners.c defines: the menu screen of the best runners

#ifndef MAIN_MENU_RUNNERS_H
#define MAIN_MENU_RUNNERS_H

#include "common.h"

// Invented names (R7) in this header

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

#endif /* MAIN_MENU_RUNNERS_H */
