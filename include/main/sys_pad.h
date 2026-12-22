// sys_pad.h -- what sys_pad.c defines: the controllers and the mouse

#ifndef MAIN_SYS_PAD_H
#define MAIN_SYS_PAD_H

#include "common.h"

/* Whether bits has either button of action i of padActionMasks (invented name, R7) */
#define PAD_IN( bits, i )   ( ( bits ) & padActionMasks[i][0] || ( bits ) & padActionMasks[i][1] )

/* The mouse cursor's primitives at mouseCursor, one set per frame buffer (invented names, R7) */
typedef struct {
    SPRT                sprt;       // the cursor (Gfx_AddMouseCursor)
    u8                  unk_14[0x17C];
    DR_MODE             mode;       // the cursor's draw mode (Sys_InitMouse)
    u8                  unk_19C[0xC];
} mouseCursor_t;

extern s32              padActionMasks[20][2];  // .data: two button masks per action
                                                // (menu_controller); the mouse's at [16], [17] set
                                                // [18][0], [19][0]
extern u8               repeatActions[6];   // .data: the padActionMasks entries that repeat
                                            // (Sys_PressedButtons)
extern s16              repeatCounts[10];   // .data: their hold counters
extern s32              resetHeld[2];       // .sdata: frames the reset buttons are held (only
                                            // [0] is used)
extern s32              padActions;         // .sbss common: the game's action bits of the frame
                                            // (Sys_ReadPads; -1: reset)
extern s32              padActionsCopy;     // .sbss common: Sys_ReadPads copies padActions

// read only by this unit's C so far (owners open)
extern u32              padHeld;            // the buttons held (Sys_ReadPads)
extern u32              padHeldLast;        // last frame's padHeld
extern s32              padReleased;        // Sys_ReleasedButtons of them
extern s32              padHookResult;      // Sys_PadHook of the buttons pressed
extern s32              padHookHeld;
extern mouseCursor_t    mouseCursor[2];     // .bss: per frame buffer

//
// sys_pad.c
//

/* ===== The controllers and the mouse ===== */
void Sys_InitPads( void );
void Sys_StopPads( void );
void Sys_InitMouse( void );
s32  Sys_ReleasedButtons( s32 a, s32 b );
s32  Sys_PressedButtons( s32 cur, s32 prev );
s32  Sys_PadHook( u32 pressed );
s32  Sys_ReadPads( void );                  // reads the controllers; returns padActions (-1:
                                            // reset), falling off the end (main tests it)
s32  Sys_GetPadActions( void );
s32  Sys_GetPadActionsCopy( void );                 // padActionsCopy
void Gfx_AddMouseCursor( u_long *ot, s32 i );

#endif /* MAIN_SYS_PAD_H */
