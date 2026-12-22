// fld_effect.h -- what fld_effect.c defines: the field effects and the ground under a place

#ifndef MAIN_FLD_EFFECT_H
#define MAIN_FLD_EFFECT_H

#include "common.h"
#include "main/fld_actor.h"

// The kinds of a field effect (fldEffect_t.kind, effectKinds), named by the tool of toolNames or
// the step that spawns them (invented names, R7). 6..11 are more kinds of FLDFX_SCATTER (the
// player's dust and splashes, Fld_RunPlayer); 13 has the handlers of FLDFX_PGLOVE and no spawner
// in C yet
#define FLDFX_FREE          0       // a free record
#define FLDFX_ANIM          1       // an animation at a place (Fld_StartAnimEffect)
#define FLDFX_SCATTER       2       // scattered at random round a place (Fld_StartScatter)
#define FLDFX_BOMBS         3       // the Bombs (Fld_StartBombs)
#define FLDFX_SHARD         4       // the pieces of a broken actor (Fld_BreakActor)
#define FLDFX_FOOTPRINT     5       // the leader's footprints (Fld_StartFootprint)
#define FLDFX_ORBIT         12      // circles the leader (Fld_StartOrbit)
#define FLDFX_GUITAR        14      // the Guitar (Fld_StartGuitar)
#define FLDFX_SKATES        15      // the Skates' trail (Fld_StartSkates)
#define FLDFX_HANPAN        16      // the Hanpan (Fld_StartHanpan)
#define FLDFX_GRAPPLE       17      // the Grapple (Fld_StartGrapple)
#define FLDFX_TEAR          18      // the Tear Drop (Fld_StartTear)
#define FLDFX_RADAR         19      // the Radar's wave (Fld_StartRadar)
#define FLDFX_RADAR_MARK    20      // the Radar's mark on an actor (Fld_StartAnimEffect)
#define FLDFX_PGLOVE        21      // the P-Glove's pieces when it hits nothing (Fld_StartPGlove)

// The 0x80-byte records of the field effects, fldEffects (invented names, R7; what
// workA..workF hold differs by kind, as in the map programs' progRec_t: the docs of a kind's start
// and update handlers say it): Fld_SpawnEffect fills a free one and runs the start handler of its
// kind (effectKinds), Fld_RunEffects the update handler of each used one
typedef struct fldEffect_s {
    fldAnim_t       anim;       // the handlers pass it to Fld_InitAnim and Fld_RunAnim
    fldPlace_t      place;      // a record like the party's (its touched: 1 + the actor
                                // Fld_EffectHanpan hits): Fld_PlaceAnim takes anim at its body;
                                // body.layer the layer (Fld_EffectGuitar: the leader's)
    s32             kind;       // FLDFX_*, FLDFX_FREE for a free record
    s32             workA;
    s32             workB;
    s32             workC;
    s32             workD;      // workD..workF start as the body's x, z, y (Fld_SpawnEffect)
    s32             workE;
    s32             workF;
    s32             actorId;    // Fld_SpawnEffect's arg8: the actor it is tied to, or -1
                                // (Fld_EffectHanpan counts frames in it)
} fldEffect_t;

// a kind's handlers in effectKinds: start gets Fld_SpawnEffect's arg1, arg2 (the animation's
// resource and entry, passed on to Fld_InitAnim), run runs each frame (Fld_RunEffects)
typedef struct {
    void    (*start)( fldEffect_t *rec, s32 id, s32 arg2 );
    void    (*run)( fldEffect_t *rec );
} fldEffectKind_t;

// this unit's .data (still asm); the tables by direction (fldBody_t.dir, 0..23): an animation
// entry and the mirror flag Fld_InitAnim gets with it
extern u8               footprintAnims[24];     // Fld_StartFootprint
extern u8               footprintFlips[24];
extern s8               footprintDX[24];        // the x offset of a footprint
extern s8               footprintDZ[24];        // and the z offset
extern u8               hanpanAnims[24];        // Fld_StartHanpan (less 5)
extern u8               hanpanFlips[24];
extern u8               grappleAnims[24];       // Fld_StartGrapple
extern u8               grappleFlips[24];
extern fldEffectKind_t  effectKinds[];          // per kind (FLDFX_*); FLDFX_FREE has none
extern s8               shardDX[6];             // Fld_BreakActor: the x and y offsets of the six
extern s8               shardDY[6];             // pieces
extern u8               vehicleAttrs[8];        // Fld_GetQuarterAttr: what each attribute counts
                                                // as for vehicle kind 0 (invented name, R7)

// this unit's .sdata
extern s32              effectFrames;           // frames counted by Fld_RunEffects (also read by
                                                // fld_player)

// .sbss commons this unit reaches through $gp (defined here)
extern s32              footprintSide;          // 1 or -1, flipped by each footprint (set by
                                                // Fld_ClearEffects)
extern s32              footprintTime;          // the footprints' grey, counted down (0: none)
extern s32              bombCount;              // FLDFX_BOMBS records running
extern s32              footprintCount;         // FLDFX_FOOTPRINT records running
extern s32              effectsMade;            // records made, modulo 40
extern s32              grappleReachX;          // how far the Grapple has flown, x and z
                                                // (Fld_EffectGrapple; invented names, R7)
extern s32              grappleReachZ;

// read only by this unit's C so far (owners open: .bss, .sbss)
extern fldEffect_t      fldEffects[40];
extern s32              fldRunning;
extern u16              attrAhead;              // the low half of Fld_ReadTileAhead's
                                                // attribute word
extern fldAnim_t        effectShadow;           // the shadow drawn under a bouncing effect
// the Hanpan's trail (Fld_StartHanpan fills 16 entries): animation entry, direction, x and z
extern s16              hanpanTrailAnims[];
extern s16              hanpanTrailDirs[];
extern s32              hanpanTrailX[];
extern s32              hanpanTrailZ[];
extern s32              breakScriptForced;      // script variable 106: a broken actor's script
                                                // starts even while another runs
                                                // (Fld_StartAnimEffect; invented name, R7)
extern u8               quarterAttrs[6][6];     // .bss: the quarter-tile attributes around a
                                                // place (Fld_LoadQuarterAttrs), two rows and
                                                // columns per tile

//
// fld_effect.c
//

/* ===== The effect records ===== */
void         Fld_ClearEffects( s32 keep );      // frees the fldEffects records (with keep > 0,
                                                // not FLDFX_ORBIT, 13 and FLDFX_SKATES)
fldEffect_t *Fld_GetEffect( s32 i );

/* ===== The effects' handlers, by kind ===== */
void Fld_StartAnimEffect( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectAnim( fldEffect_t *rec );
void Fld_StartScatter( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectScatter( fldEffect_t *rec );
void Fld_StartBombs( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectBombs( fldEffect_t *rec );
void Fld_StartShard( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectShard( fldEffect_t *rec );
void Fld_StartPGlove( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectPGlove( fldEffect_t *rec );
void Fld_SetFootprints( s32 n );                // sets footprintTime
s32  Fld_GetFootprints( void );
void Fld_StartFootprint( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectFootprint( fldEffect_t *rec );
void Fld_StartOrbit( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectOrbit( fldEffect_t *rec );
void Fld_PlaceAnim( fldAnim_t *anim, fldBody_t *body, fldLayer_t *layer );
void Fld_StartGuitar( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectGuitar( fldEffect_t *rec );
void Fld_StartSkates( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectSkates( fldEffect_t *rec );
void Fld_StartHanpan( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectHanpan( fldEffect_t *rec );
void Fld_StartGrapple( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectGrapple( fldEffect_t *rec );
void Fld_StartTear( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectTear( fldEffect_t *rec );
void Fld_StartRadar( fldEffect_t *rec, s32 id, s32 arg2 );
void Fld_EffectRadar( fldEffect_t *rec );

/* ===== Spawning and running the effects ===== */
s32  Fld_SpawnEffect( s32 kind, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                      s32 arg7, s32 arg8 );     // index of the record it fills, or -1; arg1,
                                                // arg2 go to the kind's start handler
void Fld_RunEffects( void );                    // the records' frame
s32  Fld_CountEffects( s32 kind );              // records of kind in fldEffects
void Fld_FreeEffects( s32 kind );               // frees them
void Fld_BreakActor( fldBody_t *body, fldActor_t *actor, s32 kind );   // body: actor's

/* ===== The ground: quarter tiles, tiles, slopes and steps ===== */
s32  Fld_GetQuarterAttr( fldBody_t *body, s32 dx, s32 dz );    // the quarter tile's attribute
s32  Fld_ReadTileAhead( gameState_t *game, s32 mask, s32 flag );
s32  Fld_GetActorTileWord( fldActor_t *actor );
s32  Fld_GetActorTile( fldActor_t *actor );     // the tile under the actor
void Fld_LoadQuarterAttrs( fldBody_t *body, s32 x, s32 z );
s32  Fld_FindSlope( fldBody_t *body, s32 *dx, s32 *dz );       // the slope direction, -1 none
s32  Fld_BlockStep( fldBody_t *body, s32 *dx, s32 *dz, s32 mode );
s32  Fld_LeaderHitsActor( s32 dx, s32 dz );     // an actor at the leader's place moved by dx, dz

#endif /* MAIN_FLD_EFFECT_H */
