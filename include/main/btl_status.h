// btl_status.h -- what btl_status.c defines: the party's status window, the light's and a unit's
// scale, the files of an action, shaking, animated sprites

#ifndef MAIN_BTL_STATUS_H
#define MAIN_BTL_STATUS_H

#include "common.h"
#include "main/btl_local.h"

// what Btl_LoadActionFiles loads for: the kind of action, an index of actionFileLists, and the mode
// (invented names, R7)
#define AFILES_ARM              0
#define AFILES_FAST_DRAW        1
#define AFILES_SPELL            2
#define AFILES_ENEMY_SKILL      3
#define AFILES_FORCE            4
#define AFILES_ITEM             5

#define AFMODE_START            0
#define AFMODE_POLL             1
#define AFMODE_FINISH           2

//
// this unit's .data (still assembly)
//
extern actionFiles_t **actionFileLists[6]; // per AFILES_*, the lists by the action's id
extern s16 statusSlotX[3][3];           // x of each slot of the status window, per party size - 1

//
// this unit's .sdata (still assembly: the 12 zero bytes after the strings have no known user)
//
extern char D_800D2854[];               // "%8s"
extern char D_800D2858[];               // "%4d"

//
// this unit's .sbss (a tentative definition in btl_status.c)
//
extern u8  statusBlink;                 // Btl_DrawPartyStatus's frame counter (bit 0 blinks)

//
// read only by this unit's C so far (owners open: commons)
//
extern s32 effectHostBin;               // for a read of the effect overlay from the development
                                        // kit's host: effectBin (btl_main.h); set, never read
extern u8  statusPanels[4];             // .bss commons, per character: 1 the Force level went up
extern u8  statusPanelTimers[4];        // (Btl_ShowStatusPanel), and the frames it still shows

//
// btl_status.c
//
void Btl_DrawPartyStatus( menuPanel_t *panel, u_long *ot, s32 buf ); // the party's status window
s32  Btl_ValueColour( s32 value, s32 max );                // Menu_ValueColour (menu_list)
void Btl_ScaleUnit( btlUnit_t *unit, s32 keep );
void Btl_ClearStatusPanels( s32 arg0 );                     // the callee does not read arg0
void Btl_ShowStatusPanel( s32 i, u8 arg1 );
s32  Btl_LoadActionFiles( s32 ctx, s32 kind, s32 idx, s32 mode );   // AFILES_*, AFMODE_*
s32  Btl_LoadForceFiles( s32 ctx, s32 slot, s32 force, s32 mode );
void Btl_StartShake( btlCtx_t *ctx, s32 arg1, s16 arg2 );
void Btl_SetAnimEntry( btlAnimObj_t *obj, s32 arg1 );
s32  Btl_SetAnimObj( btlAnimObj_t *obj, s32 flags, s32 arg2, s32 arg3, s32 arg4, s32 scale );
void Btl_ShakeForUnit( btlCtx_t *ctx, btlUnit_t *unit );
// Btl_ResetLightColor: ctx->light's color = colorHome, back = backHome
void Btl_ResetLightColor( btlCtx_t *ctx );

#endif /* MAIN_BTL_STATUS_H */
