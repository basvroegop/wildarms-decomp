// menu_runners.c -- "Best 5 Runners!!", a menu screen (MSCREEN_BEST_RUNNERS) (invented names, R7;
// reports/units.md section 5)
// Starts at file offset 0x9F680 of WILDARMS.EXE; split from menu_saver.c (formerly 9EC7C.c) in lane
// 140. The cut is shown by EU's object layout (the static bestRunners follows menu_saver's common
// saverWork), see reports/units.md, section 11; the file name is invented (R7).

#include "common.h"
#include "main/main.h"

bestRunners_t   *bestRunners;       /* .sbss: this unit reaches it through $gp */

/* ===== "Best 5 Runners!!" ===== */

/*
================
Menu_DrawBestRunners

Draws the best runners (MSCREEN_BEST_RUNNERS; invented name, R7): the title runnersTitle ("Best 5
Runners!!"), then five rows of a name (runnerNames, 18 bytes each) and "No%d  %02d:%02d.%d", a
rank (equal times share it) and a time in frames as minutes, seconds and tenths; the row of the
new time blinks
================
*/
void Menu_DrawBestRunners( u_long *ot )
{
    s32 colour;
    s32 rank;
    s32 min;
    s32 sec;
    s32 tenth;
    s32 x;
    s32 y;
    s32 i;

    Menu_SetDrawTarget( ot, &screenPanel );
    textSpacing.advance = 8;
    Menu_Printf( 96, 8, 3, 0, runnersTitle );
    rank = 1;
    for ( i = 0, y = 32; i < 5; y += 16, i++ ) {
        min = scriptBlock.bestTimes[i] / 60 / 60;
        sec = scriptBlock.bestTimes[i] / 60 % 60;
        tenth = scriptBlock.bestTimes[i] % 60 / 6;
        if ( i == bestRunners->rank ) {
            colour = bestRunners->blink + 1;
        } else {
            colour = textColour;
        }
        if ( i != 0 && scriptBlock.bestTimes[i] != scriptBlock.bestTimes[i - 1] ) {
            rank++;
        }
        if ( !( i & 1 ) ) {
            x = bestRunners->evenX;
        } else {
            x = bestRunners->oddX;
        }
        textSpacing.advance = -8;
        Menu_Printf( x + 0x70, y, colour, 0, "%s", &runnerNames[i * 18] );
        textSpacing.advance = 8;
        Menu_Printf( x, y, colour, 0, "No%d  %02d:%02d.%d", rank, min, sec, tenth );
    }
    Menu_SetTPage( 0x3C0, 0x100 );
}

/*
================
Menu_OpenBestRunners

Opens the best runners (invented name, R7): the work area in workBuffer (the rows start at x -0xB0
and 0x140; the highlight on script variable 9, the rank a map program gave the new time) and the
panel at 0, 56, 32 x 32
================
*/
void Menu_OpenBestRunners( void )
{
    bestRunners_t *work;

    work = (bestRunners_t *)workBuffer;
    bestRunners = work;
    work->evenX = -0xB0;
    work->oddX = 0x140;
    work->blink = 0;
    work->rank = scriptBlock.vars[9].n;
    screenPanelRect.x = 0;
    screenPanelRect.y = 56;
    screenPanelRect.w = 32;
    screenPanelRect.h = 32;
    Menu_OpenPanel( &screenPanel, &screenPanelRect, PANELF_INSTANT );
}

/*
================
Menu_CloseBestRunners

Closes the best runners (invented name, R7): the panel screenPanel
================
*/
void Menu_CloseBestRunners( void )
{
    Menu_ClosePanel( &screenPanel );
}

/*
================
Menu_BestRunnersInput

The best runners' frame (invented name, R7): slides the rows in (8 a frame, until the even ones are
at x 0x48) and then leaves on the buttons 0x280000; the highlight blinks (blink counts 0..5)
================
*/
void Menu_BestRunnersInput( s32 pad )
{
    bestRunners_t *work;

    work = bestRunners;
    mapTint.frames = 0x7D00;
    work->blink = ( work->blink + 1 ) % 6;
    if ( work->evenX < 0x48 ) {
        work->evenX += 8;
        work->oddX -= 8;
    } else if ( pad & 0x280000 ) {
        Menu_LeaveScreen();
    }
}
