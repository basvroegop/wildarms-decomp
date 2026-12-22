// game_save.h -- what game_save.c defines: the save data put back in place

#ifndef MAIN_GAME_SAVE_H
#define MAIN_GAME_SAVE_H

#include "common.h"

// Invented names (R7) in this header

/* ===== The save data ===== */

// commons: saveBlock this unit's (it reaches it through $gp), the .bss ones' owners open
extern u_long           *saveBlock;         // the save data, in workBuffer (UT0.OVR's SAVE_DATA)
extern u_long           workBuffer[];       // a buffer users share: the save data, UT0.OVR's card
                                            // screen, the work areas of menu_saver and
                                            // menu_runners
extern s16              savedMap;           // in workBuffer: the map of the saved game state
extern s32              gameFlags[40];      // copied from workBuffer by Game_RestoreSave

// RULE-EXCEPTION: R25, Gfx_LoadImage and Gfx_StoreImage (u_long *data, s16 x, s16 y, s16 w, s16 h)
// have no declaration: ut0 passes halfwords and computed ints into their s16 parameters
// unextended, in 12 functions, which is a call with no prototype in scope. game_save's own calls
// follow the definitions. (An empty parameter list cannot stand here: it conflicts with the
// s16 parameters of the definitions.)
void Game_RestoreSave( void );
s32  Game_GetSavedMap( void );

#endif /* MAIN_GAME_SAVE_H */
