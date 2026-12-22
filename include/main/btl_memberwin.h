// btl_memberwin.h -- what btl_memberwin.c defines: the battle menu's unit formation, status, item
// and skill windows, and the item checks

#ifndef MAIN_BTL_MEMBERWIN_H
#define MAIN_BTL_MEMBERWIN_H

#include "common.h"
#include "main/menu_window.h"
#include "main/game_tables.h"

/* ===== Data ===== */

// this unit's .sbss: the empty panel list of its window without panels (a zero-length list at the
// address of the .sbss variable after it), and its .sbss variables
extern menuPanel_t   btlItemWinPanels[];
extern s32          formationLeft;
extern s32          formationLastStep;  // the step Btl_FormationWinUpdate left on
extern s32          statusOrderPlace;   // the shown member's place in the order (Btl_StatusWinOpen)
extern u8           skillTargetBits;    // the target bits of the picked skill (Btl_SkillWinUpdate)

// this unit's .bss: the panels of its windows and the party order lists of Btl_FormationWinUpdate
extern menuPanel_t   btlFormationWinPanels[2];
extern s32          formationOld[3];      // party, in the old order
extern s32          formationNew[3];      // party, in the new order (-1: not placed yet)
extern s32          formationCursors[4]; // the cursor of each step
extern menuPanel_t   btlStatusWinPanels[2];
extern POLY_G4      statusGaugePolys[2][2]; // per buffer: the status gauge's two quads
extern menuPanel_t   btlSkillWinPanels[2];

// this unit's .data: the rect lists and the handler tables of its windows
extern RECT                 btlFormationWinRects[2];
extern menuWindowHandler_t   btlFormationWinHandlers[6];
extern RECT                 btlStatusWinRects[2];
extern menuWindowHandler_t   btlStatusWinHandlers[6];
extern RECT                 btlItemWinRects[];
extern menuWindowHandler_t   btlItemWinHandlers[6];
extern RECT                 btlSkillWinRects[2];
extern menuWindowHandler_t   btlSkillWinHandlers[6];

extern s32  dualCastPicked;             // .sdata: Cecilia picked the first spell of Dual Cast
                                        // (Btl_SkillWinUpdate; btl_unit reads it)

// .sbss commons this unit reaches through $gp
extern s32  D_800D2EAC;
extern s32  D_800D2EC0;

/* ===== Item checks ===== */

itemDef_t *Menu_GetItemDef( s32 id );
s32  Menu_CanUseItem( s32 id );
s32  Menu_GetItemTarget( s32 id );
s32  Menu_SetItemBright( s32 slot, s32 value, menuPanel_t *panel );

// window handlers of this unit that its handler tables list ahead of their C definitions
s32  Btl_FormationWinUpdate( menuWindow_t *win );
void Btl_FormationWinDraw( menuWindow_t *win, u_long *ot );
void Btl_StatusWinSetup( menuPanel_t *base );
void Btl_StatusWinDraw( menuWindow_t *win, u_long *ot, s32 buf );
s32  Btl_ItemWinUpdate( menuWindow_t *win );
s32  Btl_SkillWinUpdate( menuWindow_t *win );

#endif /* MAIN_BTL_MEMBERWIN_H */
