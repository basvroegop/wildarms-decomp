// 281D4.h -- what 281D4.c defines: the actor records

#ifndef MAIN_281D4_H
#define MAIN_281D4_H

#include "common.h"
#include "main/13CAC.h"

// An actor definition (0x12 bytes): the map's records at D_8012D108.unk_3C, one per actor kind;
// an actor's unk_4 points at its own (used by 281D4, 33EE8, 472B0, 10770; placeholder names, R7)
typedef struct {
    u8      unk_0[0x6];
    s16     unk_6;          // the id func_8003A7D8 and func_8003A998 look for
    u8      unk_8[0x2];
    u8      unk_A;          // the kind (func_8003AE04, func_8003AE7C)
    u8      unk_B;          // 0: not touched (func_8003A130)
    u8      unk_C[0x6];
} UnkActorDef_800588A4;

// where an actor starts (placeholder names, R7; its extent is open)
typedef struct {
    u16     unk_0;          // x
    u16     unk_2;          // z
    u8      unk_4;          // the kind (func_8003CFCC)
} unkActorSpawn_t;

// a 0xC-byte area record of the map, at D_8012D108.unk_30 (placeholder names, R7): the tile
// rectangle unk_0..unk_4, unk_2..unk_6 and where it is placed, unk_8, unk_A
typedef struct {
    s16     unk_0;
    s16     unk_2;
    s16     unk_4;
    s16     unk_6;
    s16     unk_8;
    s16     unk_A;
} UnkArea_8012D138;

// one entry of an actor's animation table (placeholder names, R7)
typedef struct {
    u16     unk_0;          // frames
    u8      unk_2[0x2];
} unkActorAnimEntry_t;

// an actor's animation state (0x30 bytes at +0xC; placeholder names, R7)
typedef struct {
    unkActorAnimEntry_t *unk_0;
    u8      unk_4[0x10];
    s16     unk_14;         // the entry of unk_0 playing
    u8      unk_16[0x2];
    u16     unk_18;         // 0x8000: stopped
    s16     unk_1A;         // the frame
    u8      unk_1C;
    u8      unk_1D;
    u8      unk_1E;         // colour r, g, b (0x80 by default, func_8003BADC)
    u8      unk_1F;
    u8      unk_20;
    u8      unk_21[0xF];
} unkActorAnim_t;

// an actor's body (at +0x3C; placeholder names, R7): its place and extent. One record: the
// collision test func_80039FEC takes it by address and compares it with each actor's, and
// func_80034214 / func_80034330 (1EEF4) take it with the animation. Its extent past unk_26 is
// open
typedef struct {
    s32     unk_0;          // flags: 0x2, 0x40, 0x100 (0x102: func_8003B7B4), 0x20000000
                            // (func_8003B1B0), 0x80000000 (func_8003B068)
    s32     unk_4;          // x, 16 per tile
    s32     unk_8;          // z
    s32     unk_C;
    s32     unk_10;
    s32     unk_14;
    s16     unk_18;         // offsets of the extent's centre (func_80039FEC)
    s16     unk_1A;
    s16     unk_1C;         // width and depth
    s16     unk_1E;
    s16     unk_20;         // direction (func_8003C6E0)
    s16     unk_22;
    s16     unk_24;
    s16     unk_26;         // layer: actors on other layers do not collide
} unkActorBody_t;

// the 0xA0-byte entries of D_80120350 that func_8003ADE8 returns (used by 281D4, 33EE8, 472B0)
typedef struct {
    unk80120280_t           *unk_0;     // the record of its layer pair (func_8003B5F0)
    UnkActorDef_800588A4    *unk_4;
    unkActorSpawn_t         *unk_8;
    unkActorAnim_t          unk_C;
    unkActorBody_t          unk_3C;
    s16                     unk_64;
    u8                      unk_66[0x6];
    u8                      *unk_6C;    // script (func_8003B770)
    u8                      *unk_70;
    s16                     unk_74;
    u8                      unk_76[0x2];
    u16                     unk_78;
    u16                     unk_7A;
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
    u8                      unk_94[0xC];
} UnkActor_8003ADE8;

// .sbss common this unit reaches through $gp (defined here)
extern s32  D_800D2D1C;                 // actors in D_80120350

// read only by this unit's C so far (owner open: .bss)
extern UnkActor_8003ADE8 D_80120350[];

//
// 281D4.c
//
void func_80039C84( UnkActor_8003ADE8 *actor );
void func_80039E78( UnkActor_8003ADE8 *actor, s32 arg1 );
s32  func_80039FEC( unkActorBody_t *body, s32 dx, s32 dz, s32 mask );
s32  func_8003A130( unkActorBody_t *body, s32 i );
s32  func_8003A290( UnkActor_8003ADE8 *actor, s32 x, s32 z, u8 *arg3, UnkActorDef_800588A4 *def );
s32  func_8003A754( UnkActor_8003ADE8 *actor, s32 x, s32 z, s32 kind );
s32  func_8003A7D8( s32 id );
void func_8003A998( s32 id );
UnkActor_8003ADE8 *func_8003ADE8( s32 id );
s32  func_8003AE04( s32 kind, s32 mask );
s32  func_8003AE7C( s32 kind );
void func_8003AEB4( s32 area, s32 mark );
void func_8003B068( UnkActor_8003ADE8 *actor, s32 area );
void func_8003B1B0( s32 area );
void func_8003B270( UnkActor_8003ADE8 *actor );
void func_8003B418( s32 id, s32 flags );
void func_8003B330( s32 id );
s32  func_8003B3A0( s32 id );
void func_8003B528( s32 id, s32 flags );
void func_8003B5F0( s32 id, s32 x, s32 z, s16 dir, s16 layer, s16 arg5, s16 state );
void func_8003B770( s32 id, u8 *script );
s32  func_8003B7B4( s32 id );
void func_8003B8DC( s32 id, s16 arg1, s16 arg2, s16 arg3, u16 arg4, u16 arg5 );
void func_8003BADC( UnkActor_8003ADE8 *actor );
void func_8003BB38( UnkActor_8003ADE8 *actor );
s32  func_8003C320( s32 dx, s32 dz );
void func_8003C6E0( UnkActor_8003ADE8 *actor );
void func_8003CB6C( UnkActor_8003ADE8 *actor, s32 time );
void func_8003CFCC( void );
void func_8003D060( void );
s32  func_8003DCF4( s32 arg0 );
void func_8003DD70( s32 arg0, s32 arg1 );
void func_8003E2AC( s32 arg0, s32 arg1 );

#endif /* MAIN_281D4_H */
