// fld_contact.h -- what fld_contact.c defines: the field's bodies against the leader and the actors

#ifndef MAIN_FLD_CONTACT_H
#define MAIN_FLD_CONTACT_H

#include "common.h"
#include "main/game_state.h"

// this unit's .sdata
extern s32              pushFrames;         // frames the leader has pushed the actor it touches: at
                                            // 20 it moves (Fld_TouchActors)
extern s32              viewZoomTarget;     // what viewZoom moves towards (Fld_StepViewZoom)

//
// fld_contact.c
//

/* ===== Field: bodies against the party leader and the actors ===== */
void Fld_StopAtLeader( fldBody_t *body, s32 *dx, s32 *dz );
s32  Fld_MoveAgainstActors( fldBody_t *body, s32 mask, s32 *dx, s32 *dz );   // 1 + the actor hit
void Fld_StartViewZoom( void );
void Fld_ClearViewZoom( void );
void Fld_StepViewZoom( fldBody_t *body );
s32  Fld_TouchActors( gameState_t *game, s32 dir, s32 dx, s32 dz, s32 push );
s32  Fld_FindActorAt( fldBody_t *body );     // 1 + the actor at body's place, or 0

#endif /* MAIN_FLD_CONTACT_H */
