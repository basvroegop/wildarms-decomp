// 281D4.h -- what 281D4.c defines: the actor records

#ifndef MAIN_281D4_H
#define MAIN_281D4_H

#include "common.h"
#include "main/13CAC.h"

// where an actor starts: the 6-byte records of file 0xCC (placeholder names, R7)
typedef struct {
    u16     unk_0;          // x
    u16     unk_2;          // z
    u8      unk_4;          // the kind (func_8003CFCC)
    u8      unk_5;          // 0 for the actors Fld_PlaceActors places; 0xFF ends the list
} unkActorSpawn_t;

// A field actor (invented names, R7): the 0xA0-byte entries of D_80120350 that Fld_GetActor
// returns (used by 281D4, 33EE8, 472B0; D_800D2D1C of them are used)
struct fldActor_s {
    fldLayer_t              *layer;     // the record of its layer pair (Fld_PlaceActor)
    UnkActorDef_800588A4    *def;       // its definition (the map's, by kind)
    unkActorSpawn_t         *spawn;     // where it started (func_8003CFCC)
    fldAnim_t               anim;
    fldBody_t               body;
    s16                     held;       // nonzero: it stops and faces the party leader
                                        // (Fld_ActorWander, func_8003BB38)
    u8                      unk_66[0x2];
    s32                     unk_68;
    u8                      *script;    // its script (func_8003B770)
    u8                      *unk_70;
    s16                     unk_74;
    u8                      unk_76[0x2];
    s16                     unk_78;     // added to unk_7C, unk_80 per frame, times D_800D300C
    s16                     unk_7A;     // (Fld_DrawActors)
    s32                     unk_7C;
    s32                     unk_80;
    s16                     unk_84;
    s16                     unk_86;     // scale, 0x1000 = 1 (func_8003BADC)
    s16                     unk_88;
    u8                      unk_8A[0x2];
    s8                      state;      // its handler in D_800C7DB8 (from 64 on: the map's exec);
                                        // negated while it stands (Fld_ActorWander)
    u8                      unk_8D;
    s16                     timer;      // frames to wait (Fld_ActorWander, func_8003CBCC)
    u32                     flags;      // 0x80, 0x400, 0x1000, 0x2000 (a wider cull box),
                                        // 0x20000000, 0x40000000, 0x80000000
    s32                     stepX;      // the step of the frame, x and z (Fld_MoveActor)
    s32                     stepZ;
    s16                     unk_9C;     // func_8003B964: 64..88
    s16                     unk_9E;     // unk_9C - 0xC0
};

// this unit's .data (still asm): the leader's animation entry and flags (bit 0 the flip, the
// rest / 2 picks the resource of D_800C7D50) by state, each by the view-relative direction 0..23
// (Fld_PickLeaderAnim)
extern u8   D_800C772C[24];             // standing ([12]: the fixed pose of unk_7C state 3)
extern u8   D_800C7744[24];
extern u8   D_800C775C[24];
extern u8   D_800C7774[24];
extern u8   D_800C778C[24];
extern u8   D_800C77A4[24];
extern u8   D_800C77BC[24];
extern u8   D_800C77D4[24];
extern u8   D_800C77EC[24];
extern u8   D_800C7804[24];
extern u8   D_800C781C[24];
extern u8   D_800C7834[24];
extern u8   D_800C784C[24];
extern u8   D_800C7864[24];
extern u8   D_800C787C[24];
extern u8   D_800C7894[24];
extern u8   D_800C78AC[24];
extern u8   D_800C78C4[24];
extern u8   D_800C78DC[24];
extern u8   D_800C78F4[24];
extern u8   D_800C790C[24];
extern u8   D_800C7924[24];
extern u8   D_800C793C[24];
extern u8   D_800C7954[24];
extern u8   D_800C796C[24];
extern u8   D_800C7984[24];
extern u8   D_800C799C[24];
extern u8   D_800C79B4[24];
extern u8   D_800C79CC[24];
extern u8   D_800C79E4[24];
extern u8   D_800C79FC[24];
extern u8   D_800C7A14[24];
extern u8   *D_800C7C3C[12];            // by the action kind (unk_14A.unk_2): entry and flags
extern u8   *D_800C7C6C[12];
extern u8   D_800C7C9C[12];             // Fld_InitAnim's last argument
extern u8   D_800C7CA8[24];
extern u8   D_800C7CC0[24];             // the entry of leaderShadow
extern u8   D_800C7CD8[24];
extern u8   D_800C7CF0[24];
extern u8   D_800C7D08[24];
extern u8   D_800C7D20[24];
extern u8   D_800C7D38[24];
extern u16  D_800C7D50[8];              // the animation resources

// this unit's .data (still asm): the animation entry and its flip, by the view-relative
// direction (Fld_FaceActor): for 2 x 12 directions, by 2 x 2 (body flag 0x40) and 2 x 4 (0x80)
extern u8   D_800C7D60[12];
extern u8   D_800C7D6C[12];
extern u8   D_800C7D78[24];
extern u8   D_800C7D90[24];
extern u8   D_800C7DA8[8];
extern u8   D_800C7DB0[8];

// this unit's .data (still asm): the actor state handlers, by the state (Fld_UpdateActors; states
// from 64 on run the map's exec instead)
extern void (*D_800C7DB8[64])( fldActor_t *actor );

// this unit's .sdata
extern s16  D_800D2600;                 // frames the leader has stood idle, up to 0x708
                                        // (Fld_PickLeaderAnim)
extern s16  D_800D2602;                 // 1EEF4 clears it (Fld_EndKnock)
extern s32  D_800D2604;                 // the step sound (Fld_PickLeaderAnim); 33EE8 sets and
                                        // clears it
extern s16  D_800D2608;                 // steps counted for D_800D2604's sound (Fld_PickLeaderAnim)
extern s32  D_800D260C;                 // a sound id (1EEF4: Fld_StepPushFloor)
extern s16  D_800D2610;                 // 1 while it plays
extern s32  D_800D2614;                 // the step sound of mode 1 (Fld_PickLeaderAnim)
extern s32  D_800D2618;                 // a sound id (1EEF4: Fld_HurtParty)

// .sbss common this unit reaches through $gp (defined here)
extern s32  D_800D2D1C;                 // actors in D_80120350

// read only by this unit's C so far (owner open: .bss)
extern fldActor_t D_80120350[];
extern fldAnim_t        D_80104610;         // set up by func_8003B964 (resource 602)
extern view_t           D_80117998;         // the view an actor is drawn with (Fld_DrawActors)

//
// 281D4.c
//
// arg1 and arg2 are whole words: the callee does not extend them (it tests arg1 against the mask
// 0x1000000F, arg2 only for zero), and 1EEF4's Fld_RunPlayer passes Fld_StepStrips's s32 and a
// word it loads from its frame; their signedness and meaning are open
void Fld_PickLeaderAnim( gameState_t *game, s32 arg1, s32 arg2 );
void Fld_MoveActor( fldActor_t *actor );
void Fld_FaceActor( fldActor_t *actor, s32 arg1 );
s32  func_80039FEC( fldBody_t *body, s32 dx, s32 dz, s32 mask );
s32  func_8003A130( fldBody_t *body, s32 first );
s32  Fld_SetupActor( fldActor_t *actor, s32 x, s32 z, unkActorKind_t *kind,
                    UnkActorDef_800588A4 *def );
s32  Fld_SetupActorKind( fldActor_t *actor, s32 x, s32 z, s32 kind );
s32  Fld_FindVehicle( s32 id );
void Fld_PlaceVehicle( s32 v );
void func_8003A998( s32 id );
void Fld_PlaceActors( void );
fldActor_t *Fld_GetActor( s32 id );
s32  func_8003AE04( s32 kind, s32 mask );
s32  func_8003AE7C( s32 kind );
void func_8003AEB4( s32 area, s32 mark );
void func_8003B068( fldActor_t *actor, s32 area );
void func_8003B11C( s32 arg0 );
void func_8003B1B0( s32 area );
void Fld_SetActorAnim( fldActor_t *actor, s32 id, u32 flags );
void func_8003B418( s32 id, s32 flags );
void func_8003B330( s32 id, s32 anim, u32 flags );
s32  func_8003B3A0( s32 id );
void func_8003B528( s32 id, s32 flags );
void Fld_PlaceActor( s32 id, s32 x, s32 z, s16 dir, s16 layer, s16 arg5, s16 state );
void func_8003B770( s32 id, u8 *script );
s32  func_8003B7B4( s32 id );
void func_8003B83C( s32 id, s32 mode, s32 flag, u8 r, u8 g, u8 b );
s32  func_8003B8A0( s32 id );
void func_8003B964( fldActor_t *actor, s32 x, s32 z, s32 y, s32 layer, s32 fall );
void func_8003B8DC( s32 id, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5 );
void func_8003BADC( fldActor_t *actor );
void func_8003BB38( fldActor_t *actor );
s32  Fld_Direction8( s32 dx, s32 dz );
void func_8003C6E0( fldActor_t *actor );
void func_8003CAD8( fldActor_t *actor );
void func_8003CB6C( fldActor_t *actor, s32 time );
void func_8003CFCC( void );
void Fld_UpdateActors( void );
s32  Fld_RunActors( s32 arg0 );
// guess: ot and buf unread (neither body reads $a0, $a1); main passes ot[1] and the buffer
void Fld_DrawActors( u_long *ot, s32 buf );
void Fld_RunDrawActors( u_long *ot, s32 buf );

#endif /* MAIN_281D4_H */
