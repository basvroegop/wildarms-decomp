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
    u8      unk_5;          // 0 for the actors func_8003AA14 places; 0xFF ends the list
} unkActorSpawn_t;

// the 0xA0-byte entries of D_80120350 that func_8003ADE8 returns (used by 281D4, 33EE8, 472B0)
typedef struct {
    unk80120280_t           *unk_0;     // the record of its layer pair (func_8003B5F0)
    UnkActorDef_800588A4    *unk_4;
    unkActorSpawn_t         *unk_8;
    unkActorAnim_t          unk_C;
    unkActorBody_t          unk_3C;
    s16                     unk_64;
    u8                      unk_66[0x2];
    s32                     unk_68;
    u8                      *unk_6C;    // script (func_8003B770)
    u8                      *unk_70;
    s16                     unk_74;
    u8                      unk_76[0x2];
    s16                     unk_78;     // added to unk_7C, unk_80 per frame, times D_800D300C
    s16                     unk_7A;     // (func_8003DD70)
    s32                     unk_7C;
    s32                     unk_80;
    s16                     unk_84;
    s16                     unk_86;     // scale, 0x1000 = 1 (func_8003BADC)
    s16                     unk_88;
    u8                      unk_8A[0x2];
    s8                      unk_8C;     // state
    u8                      unk_8D;
    s16                     unk_8E;     // timer
    u32                     unk_90;     // flags: 0x80, 0x1000, 0x20000000, 0x40000000
    s32                     unk_94;     // the step of the frame, x and z (func_80039C84)
    s32                     unk_98;
    s16                     unk_9C;     // func_8003B964: 64..88
    s16                     unk_9E;     // unk_9C - 0xC0
} UnkActor_8003ADE8;

// Provisional views of sections 1..3 of an actor's animation (game_state.h types unkActorAnimRec_t
// and unkActorAnim_t.unk_8/unk_C need them; header request, placeholder names, R7): a 4-byte
// record whose second halfword indexes the next section, and section 3's 0x1A-byte cells
typedef struct {
    u16     unk_0;
    u16     unk_2;
} unkActorAnimPart_t;

typedef struct {
    u8      unk_0;                  // x in the sheet: / 24 the column
    u8      unk_1;                  // bits 5..7: the row
    u8      unk_2[0x18];
} unkActorAnimCell_t;

// this unit's .data (still asm): the leader's animation entry and flags (bit 0 the flip, the
// rest / 2 picks the resource of D_800C7D50) by state, each by the view-relative direction 0..23
// (func_80038DF4)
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
extern u8   D_800C7C9C[12];             // func_8002B6B4's last argument
extern u8   D_800C7CA8[24];
extern u8   D_800C7CC0[24];             // the entry of D_800E1110
extern u8   D_800C7CD8[24];
extern u8   D_800C7CF0[24];
extern u8   D_800C7D08[24];
extern u8   D_800C7D20[24];
extern u8   D_800C7D38[24];
extern u16  D_800C7D50[8];              // the animation resources

// this unit's .data (still asm): the animation entry and its flip, by the view-relative
// direction (func_80039E78): for 2 x 12 directions, by 2 x 2 (body flag 0x40) and 2 x 4 (0x80)
extern u8   D_800C7D60[12];
extern u8   D_800C7D6C[12];
extern u8   D_800C7D78[24];
extern u8   D_800C7D90[24];
extern u8   D_800C7DA8[8];
extern u8   D_800C7DB0[8];

// this unit's .data (still asm): the actor state handlers, by the state (func_8003D060; states
// from 64 on run the map's exec instead)
extern void (*D_800C7DB8[64])( UnkActor_8003ADE8 *actor );

// provisional (the lead block 0x80011420 has no owner yet, AGENTS.md deferred list): the flags a
// map program leaves at +0x60 (cdstg.h's unk80011420_t.unk_60), read only by the parked draft of
// func_8003D060
extern u32  D_80011480;

// this unit's .sdata (D_800D2604 and D_800D2614: 33EE8.h)
extern s16  D_800D2600;                 // frames the leader has stood idle, up to 0x708
                                        // (func_80038DF4)
extern s16  D_800D2602;                 // 1EEF4 clears it (func_80033300)
extern s16  D_800D2608;                 // steps counted for D_800D2604's sound (func_80038DF4)
extern s32  D_800D260C;                 // a sound id (1EEF4: func_800346DC)
extern s16  D_800D2610;                 // 1 while it plays
extern s32  D_800D2618;                 // a sound id (1EEF4: func_8003301C)

// .sbss common this unit reaches through $gp (defined here)
extern s32  D_800D2D1C;                 // actors in D_80120350

// read only by this unit's C so far (owner open: .bss)
extern UnkActor_8003ADE8 D_80120350[];
extern unkActorAnim_t   D_80104610;         // set up by func_8003B964 (resource 602)
extern unk8012CD38_t    D_80117998;         // the view an actor is drawn with (func_8003DD70)

//
// 281D4.c
//
// arg1 and arg2 are whole words: the callee does not extend them (it tests arg1 against the mask
// 0x1000000F, arg2 only for zero), and 1EEF4's func_800374A0 passes func_80035238's s32 and a
// word it loads from its frame; their signedness and meaning are open
void func_80038DF4( unkGame_t *game, s32 arg1, s32 arg2 );
void func_80039C84( UnkActor_8003ADE8 *actor );
void func_80039E78( UnkActor_8003ADE8 *actor, s32 arg1 );
s32  func_80039FEC( unkActorBody_t *body, s32 dx, s32 dz, s32 mask );
s32  func_8003A130( unkActorBody_t *body, s32 i );
s32  func_8003A290( UnkActor_8003ADE8 *actor, s32 x, s32 z, unkActorKind_t *kind,
                    UnkActorDef_800588A4 *def );
s32  func_8003A754( UnkActor_8003ADE8 *actor, s32 x, s32 z, s32 kind );
s32  func_8003A7D8( s32 id );
void func_8003A850( s32 c );
void func_8003A998( s32 id );
void func_8003AA14( void );
UnkActor_8003ADE8 *func_8003ADE8( s32 id );
s32  func_8003AE04( s32 kind, s32 mask );
s32  func_8003AE7C( s32 kind );
void func_8003AEB4( s32 area, s32 mark );
void func_8003B068( UnkActor_8003ADE8 *actor, s32 area );
void func_8003B11C( s32 arg0 );
void func_8003B1B0( s32 area );
void func_8003B270( UnkActor_8003ADE8 *actor, s32 id, u32 flags );
void func_8003B418( s32 id, s32 flags );
void func_8003B330( s32 id, s32 anim, u32 flags );
s32  func_8003B3A0( s32 id );
void func_8003B528( s32 id, s32 flags );
void func_8003B5F0( s32 id, s32 x, s32 z, s16 dir, s16 layer, s16 arg5, s16 state );
void func_8003B770( s32 id, u8 *script );
s32  func_8003B7B4( s32 id );
void func_8003B83C( s32 id, s32 mode, s32 flag, u8 r, u8 g, u8 b );
s32  func_8003B8A0( s32 id );
void func_8003B964( UnkActor_8003ADE8 *actor, s32 x, s32 z, s32 y, s32 layer, s32 fall );
void func_8003B8DC( s32 id, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5 );
void func_8003BADC( UnkActor_8003ADE8 *actor );
void func_8003BB38( UnkActor_8003ADE8 *actor );
s32  func_8003C320( s32 dx, s32 dz );
void func_8003C6E0( UnkActor_8003ADE8 *actor );
void func_8003CAD8( UnkActor_8003ADE8 *actor );
void func_8003CB6C( UnkActor_8003ADE8 *actor, s32 time );
void func_8003CFCC( void );
void func_8003D060( void );
s32  func_8003DCF4( s32 arg0 );
void func_8003DD70( s32 arg0, s32 arg1 );
void func_8003E2AC( s32 arg0, s32 arg1 );

#endif /* MAIN_281D4_H */
