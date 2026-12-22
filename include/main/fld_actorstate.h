// fld_actorstate.h -- what fld_actorstate.c defines: the states of a map's actors (their handlers
// actorStateFns, by ACTS_* of fld_actor.h), updating and drawing them

#ifndef MAIN_FLD_ACTORSTATE_H
#define MAIN_FLD_ACTORSTATE_H

#include "common.h"
#include "main/fld_actor.h"

// this unit's .data (still asm): the actor state handlers, by the state, ACTS_*
// (Fld_UpdateActors; states from ACTS_PROGRAM on run the map's exec instead). Eleven of them:
// footprintAnims follows
extern void (*actorStateFns[11])( fldActor_t *actor );

// read only by this unit's C so far (owner open: .bss)
extern fldAnim_t    actorShadow;        // the shadow under a bouncing actor (resource 602, set
                                        // up by Fld_StartActorBounce)
extern view_t       actorView;          // the view a scaled actor is drawn with (Fld_DrawActors)

//
// fld_actorstate.c
//
// starting a bounce or a fall
void Fld_StartActorBounce( fldActor_t *actor, s32 x, s32 z, s32 y, s32 layer, s32 thrown );
void Fld_StartActorFall( fldActor_t *actor );

// the state handlers (actorStateFns)
void Fld_ActorStand( fldActor_t *actor );
s32  Fld_Direction8( s32 dx, s32 dz );
void Fld_ActorChase( fldActor_t *actor );
void Fld_ActorFall( fldActor_t *actor );
void Fld_PushActor( fldActor_t *actor, s32 time );
void Fld_ResetActors( void );

// each frame
void Fld_UpdateActors( void );
s32  Fld_RunActors( s32 pad );
// guess: ot and buf unread (neither body reads $a0, $a1); main passes ot[1] and the buffer
void Fld_DrawActors( u_long *ot, s32 buf );
void Fld_RunDrawActors( u_long *ot, s32 buf );

#endif /* MAIN_FLD_ACTORSTATE_H */
