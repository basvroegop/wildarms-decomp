// fld_ground.h -- what fld_ground.c defines: the ground under a place on the field

#ifndef MAIN_FLD_GROUND_H
#define MAIN_FLD_GROUND_H

#include "common.h"
#include "main/fld_actor.h"

// this unit's .data (still asm)
extern u8               vehicleAttrs[8];        // Fld_GetQuarterAttr: what each attribute counts
                                                // as for vehicle kind 0 (invented name, R7)

// groundAhead: fld_player and fld_script were compiled against another declaration, a larger object
// (decision R in AGENTS.md): they define GROUND_AHEAD_AS_ARRAY and declare it themselves
#ifndef GROUND_AHEAD_AS_ARRAY
extern u16              groundAhead;            // .sbss common this unit reaches through $gp
                                                // (defined here): the ground Fld_ReadTileAhead
                                                // found
#endif

// read only by this unit's C so far (owners open: .bss, .sbss)
extern u16              attrAhead;              // the low half of Fld_ReadTileAhead's
                                                // attribute word
extern u8               quarterAttrs[6][6];     // .bss: the quarter-tile attributes around a
                                                // place (Fld_LoadQuarterAttrs), two rows and
                                                // columns per tile

//
// fld_ground.c
//

/* ===== The ground: quarter tiles, tiles, slopes and steps ===== */
s32  Fld_GetQuarterAttr( fldBody_t *body, s32 dx, s32 dz );    // the quarter tile's attribute
s32  Fld_ReadTileAhead( gameState_t *game, s32 mask, s32 flag );
s32  Fld_GetActorTileWord( fldActor_t *actor );
s32  Fld_GetActorTile( fldActor_t *actor );     // the tile under the actor
void Fld_LoadQuarterAttrs( fldBody_t *body, s32 x, s32 z );
s32  Fld_FindSlope( fldBody_t *body, s32 *dx, s32 *dz );       // the slope direction, -1 none
s32  Fld_BlockStep( fldBody_t *body, s32 *dx, s32 *dz, s32 mode );
s32  Fld_LeaderHitsActor( s32 dx, s32 dz );     // an actor at the leader's place moved by dx, dz

#endif /* MAIN_FLD_GROUND_H */
