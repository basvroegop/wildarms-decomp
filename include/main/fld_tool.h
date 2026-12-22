// fld_tool.h -- what fld_tool.c defines: the player's tools on the field

#ifndef MAIN_FLD_TOOL_H
#define MAIN_FLD_TOOL_H

#include "common.h"
#include "main/game_state.h"

// this unit's .data (still asm)
extern s16              radarOffsetX[20];   // x and z offsets of the 20
extern s16              radarOffsetZ[20];   // effects Fld_RunTool starts around the leader

// .sbss commons this unit reaches through $gp (fld_effect reaches some of them absolutely); cleared
// together by Fld_ResetTools: the counters of Fld_RunTool's actions, after the tools of toolNames
// (invented names, R7)
extern s16              gloveTouched;       // also fld_leaderanim: 1 + the actor the leader
                                            // touched as the P-Glove struck
extern s16              watchTime;          // frames until the Watch starts its script
extern s16              tearDropCount;      // the FLDFX_TEAR drops still falling (fld_effect)
extern s16              radarRunning;       // the FLDFX_RADAR sparks still run (fld_effect)
extern s16              skatesIndex;        // the number of the effect being started, for its
                                            // start handler (fld_effect): of the Skates,
extern s16              gloveTime;          // frames the P-Glove swings; it strikes at 16
extern s16              grappleIndex;       // of the Grapple,
extern s16              lighterTime;        // frames of the Lighter
extern s16              tearTime;           // frames the Tear Drop goes on
extern s16              hanpanIndex;        // of the Hanpan
extern s16              vaseTime;           // cleared as the Vase starts, never read
extern s16              wandTime;           // frames of the Wand; it works at 20

// .sbss common defined here
extern s16              grappleState;       // the Grapple's line: 1 flies out, 2 hooked, the
                                            // leader is pulled, 3 there, 0 none (fld_effect,
                                            // fld_player, fld_leaderanim; invented name, R7)

//
// fld_tool.c
//

/* ===== Field: the tools ===== */
void Fld_ResetTools( void );
s32  Fld_StartToolScript( fldPlace_t *rec );
void Fld_StartTool( gameState_t *game, s32 kind );
s32  Fld_RunTool( gameState_t *game, s32 v, s32 *p ); // a step of Fld_RunPlayer's chain

#endif /* MAIN_FLD_TOOL_H */
