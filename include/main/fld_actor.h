// fld_actor.h -- what fld_actor.c defines: the actors of a map (fldActor_t), setting them up and
// finding them, and what the script does with them

#ifndef MAIN_FLD_ACTOR_H
#define MAIN_FLD_ACTOR_H

#include "common.h"
#include "main/fld_layer.h"

// where an actor starts: the 6-byte records of file 0xCC (invented names, R7)
typedef struct {
    u16     x;              // the tile
    u16     z;
    u8      kind;           // the actor kind (Fld_SetupActorKind)
    u8      set;            // 0 for the actors Fld_PlaceActors places; 0xFF ends the list
} actorSpawn_t;

// The states of a field actor (invented names, R7): the handlers of actorStateFns. Negated while
// a wandering actor stands still
#define ACTS_STAND              0       // Fld_ActorStand
#define ACTS_WANDER             1       // Fld_ActorWander
#define ACTS_MOVES              2       // Fld_ActorMoves: a script's moves
#define ACTS_CHASE              3       // Fld_ActorChase
#define ACTS_BOUNCE             4       // Fld_ActorBounce
#define ACTS_FALL               8       // Fld_ActorFall
#define ACTS_CARRIED            9       // Fld_ActorCarried
#define ACTS_PUSHED             10      // Fld_ActorPushed
#define ACTS_PROGRAM            64      // from here on: the map program's (fldMap.exec)

// The flags of a field actor, from its definition (actorDef_t.flagsLo, flagsHi; invented names,
// R7). The script flags name what starts the actor's script (Fld_StartActorScript) with which
// game flag set
#define ACTF_PASSABLE           0x00000001  // does not stop the leader, does not turn
#define ACTF_PUSHABLE           0x00000002  // the leader pushes it (Fld_PushActor)
#define ACTF_LIFTABLE           0x00000004  // the leader lifts it (Fld_GrabActor)
#define ACTF_ANY_SIDE           0x00000008  // touched wherever the leader faces
                                            // (Fld_TouchActors)
#define ACTF_HOLDS_STILL        0x00000010  // its animation stops while it is held
#define ACTF_PROJECTED          0x00000020  // starts with animation flag 0x2 (the GTE)
#define ACTF_DIRS_8             0x00000040  // drawn for 8 directions (else 4; Fld_FaceActor)
#define ACTF_DIRS_2             0x00000080  // drawn for 2
#define ACTF_AREA_HIDES         0x00000100  // hidden while an area is placed over it
#define ACTF_STOPS_AT_ACTORS    0x00000200  // the other actors stop it (Fld_MoveActor)
#define ACTF_NO_TURN            0x00000400  // does not turn to the leader while held
#define ACTF_PLACE              0x00000800  // a place of the world map (placeActor)
#define ACTF_VEHICLE            0x00001000  // a vehicle; def->altAnim is its id
#define ACTF_WIDE_CULL          0x00002000  // moves in a wider box than the screen
#define ACTF_CHEST              0x00004000  // shows def->altAnim once flag def->showFlag is set,
                                            // and gives def->item: a chest and its like
#define ACTF_RESETS             0x00008000  // set up again when an area is left (Fld_ResetActors)
#define ACTF_ON_TOUCH           0x00010000  // its script starts without a button
#define ACTF_LIFT_SCRIPT        0x00020000  // lifted: 0x1E8
#define ACTF_TOUCH_SCRIPT       0x00040000  // touched: 0x1E5, and left: 0x1E6
#define ACTF_TOOL_SCRIPT        0x00080000  // a tool used on it: 0x1E7
#define ACTF_BREAK_SCRIPT       0x00100000  // broken: 0x1E2
#define ACTF_LAND_SCRIPT        0x00200000  // thrown and landed: 0x1E2, variable 14 what it hit
#define ACTF_DASH_SCRIPT        0x00400000  // the leader dashed into it: 0x1EA
#define ACTF_ITEM_SCRIPT        0x00800000  // an item used at it: 0x1E4
#define ACTF_SLIDES             0x01000000  // once pushed it slides until something stops it
#define ACTF_GRAPPLE            0x02000000  // the Grapple holds on to it
#define ACTF_GRAPPLE_SCRIPT     0x04000000  // the Grapple hit it: 0x1E7
#define ACTF_HANPAN             0x08000000  // Hanpan goes for it
#define ACTF_SLIDING            0x20000000  // sliding (Fld_PushActor)
#define ACTF_PUSHED             0x40000000  // being pushed: the state ACTS_PUSHED
#define ACTF_LOOSE              0x80000000  // bouncing (Fld_StartActorBounce): an item to pick
                                            // up, or a thrown actor until it lands

// A field actor (invented names, R7): the 0xA0-byte entries of fldActors that Fld_GetActor
// returns (used by fld_actor, fld_actorstate, fld_contact, game_item, fld_tool, fld_script,
// fld_expr, menu_main; actorCount of them are used)
struct fldActor_s {
    fldLayer_t              *layer;     // the record of its layer pair (Fld_PlaceActor)
    actorDef_t              *def;       // its definition (the map's, by kind)
    actorSpawn_t            *spawn;     // where it started (Fld_ResetActors)
    fldAnim_t               anim;
    fldBody_t               body;
    s16                     held;       // nonzero: it stops and faces the party leader
                                        // (Fld_ActorWander, Fld_ActorStand)
    u8                      unk_66[0x2];
    s32                     touched;    // 1 + the actor it was pushed onto (Fld_ActorPushed)
    u8                      *script;    // its moves (Fld_StartActorMoves), and the step it is
    u8                      *step;      // at (Fld_ActorMoves)
    s16                     frames;     // frames left of the step
    u8                      unk_76[0x2];
    s16                     scaleSpeedX; // added to scaleX, scaleY per frame, times frameStep
    s16                     scaleSpeedY; // (Fld_DrawActors)
    s32                     scaleX;     // the sprite's scale with BODYF_SCALED, 0x1000 = 1;
    s32                     scaleY;     // Fld_ActorBounce keeps the parts of its steps below a
                                        // pixel here instead
    s16                     fallBehind; // set over ground kind 3 (Fld_ActorFall): the other
                                        // depth, as fldLeaderMove_t.fallBehind
    s16                     fallScaleX; // the scale of a falling actor, 0x1000 = 1
    s16                     fallScaleY; // (Fld_StartActorFall); of a bouncing one, its direction
                                        // (0..23) and its speed
    u8                      unk_8A[0x2];
    s8                      state;      // ACTS_*: its handler in actorStateFns (from
                                        // ACTS_PROGRAM on: the map's exec); negated while it
                                        // stands (Fld_ActorWander)
    u8                      stage;      // the handler's own: 0 rising, 1 falling, 2 landed
                                        // (Fld_ActorBounce); the map programs count steps
    s16                     timer;      // frames to wait (Fld_ActorWander, Fld_ActorPushed)
    u32                     flags;      // ACTF_*
    s32                     stepX;      // the step of the frame, x and z (Fld_MoveActor)
    s32                     stepZ;
    s16                     workA;      // the handler's own: the bounce's speed up or down, 64..88
    s16                     workB;      // at its start (Fld_StartActorBounce), and the speed of
                                        // the next bounce, workA - 0xC0; the map programs keep
                                        // offsets and frames in them
};

// this unit's .data (still asm): the animation entry and its flip, by the view-relative
// direction (Fld_FaceActor), of an actor drawn for 4 directions (3 x 4 poses), for 8
// (ACTF_DIRS_8) and for 2 (ACTF_DIRS_2)
extern u8   faceAnims4[12];
extern u8   faceFlips4[12];
extern u8   faceAnims8[24];
extern u8   faceFlips8[24];
extern u8   faceAnims2[8];
extern u8   faceFlips2[8];

// .sbss common this unit and fld_actorstate reach through $gp (defined in both)
extern s32  actorCount;                 // actors in fldActors

// owner open (.bss): this unit, fld_actorstate, fld_effect and fld_contact read them
extern fldActor_t   fldActors[];

//
// fld_actor.c
//
// an actor's step and facing, touching another
void Fld_MoveActor( fldActor_t *actor );
void Fld_FaceActor( fldActor_t *actor, s32 pose );
s32  Fld_FindHitActor( fldBody_t *body, s32 dx, s32 dz, s32 mask );
s32  Fld_FindBreakable( fldBody_t *body, s32 first );

// setting them up and finding them
s32  Fld_SetupActor( fldActor_t *actor, s32 x, s32 z, actorKind_t *kind, actorDef_t *def );
s32  Fld_SetupActorKind( fldActor_t *actor, s32 x, s32 z, s32 kind );
s32  Fld_FindVehicle( s32 id );
void Fld_PlaceVehicle( s32 v );
void Fld_HideVehicle( s32 id );
void Fld_PlaceActors( void );
fldActor_t *Fld_GetActor( s32 id );
s32  Fld_FindActor( s32 kind, s32 mask );
s32  Fld_FindActorDef( s32 kind );

// the actors of a map area (mapArea_t) that is placed over the map
void Fld_MoveActorsToArea( s32 area, s32 mark );
void Fld_MarkActorInArea( fldActor_t *actor, s32 area );
void Fld_MarkActorsLeaving( s32 area );
void Fld_MoveActorsBack( s32 area );

// what the script does with an actor
void Fld_SetActorAnim( fldActor_t *actor, s32 id, u32 flags );
void Fld_StartActorAnim( s32 id, s32 anim, u32 flags );
s32  Fld_IsActorAnimDone( s32 id );
void Fld_ShowActor( s32 id, s32 flags );
void Fld_HideActor( s32 id, s32 flags );
void Fld_PlaceActor( s32 id, s32 x, s32 z, s16 dir, s16 layer, s16 speed, s16 state );
void Fld_StartActorMoves( s32 id, u8 *script );
s32  Fld_IsActorMoving( s32 id );
void Fld_SetActorTint( s32 id, s32 mode, s32 flag, u8 r, u8 g, u8 b );
s32  Fld_IsActorTintDone( s32 id );
void Fld_SetActorScale( s32 id, s16 mode, s16 x, s16 y, s16 speedX, s16 speedY );

#endif /* MAIN_FLD_ACTOR_H */
