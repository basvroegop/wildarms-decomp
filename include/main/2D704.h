// 2D704.h -- what 2D704.c defines

#ifndef MAIN_2D704_H
#define MAIN_2D704_H

#include "common.h"
#include "main/281D4.h"

// the 0x80-byte records at D_8012DEA8 (placeholder names, R7): func_800426A0 fills a free one
// and runs the init handler of its kind (D_800C7EA4), func_800427B8 the update handler of each
// used one. They start with an animation record: the handlers pass the record itself to
// func_8002B6B4 (func_8003E3BC, func_8004039C, func_80040B0C), and a body at +0x30
typedef struct unk8012DEA8_s {
    unkActorAnim_t  unk_0;
    unkActorBody_t  unk_30;     // its place: func_8004088C takes it as a body; unk_26 the layer
                                // (func_800409CC: the leader's), unk_20 set by func_800426A0
    u8              unk_58[0x8];
    s32             unk_60;     // kind, 0 for a free record
    s32             unk_64;
    s32             unk_68;
    s32             unk_6C;
    s32             unk_70;     // unk_70..unk_78 start as unk_30's unk_4..unk_C
    s32             unk_74;
    s32             unk_78;
    s32             unk_7C;
} unk8012DEA8_t;

// a kind's handlers in D_800C7EA4: unk_0 gets func_800426A0's arg1, arg2 (func_8004039C passes
// them on to func_8002B6B4), unk_4 runs each frame (func_800427B8)
typedef struct {
    void    (*unk_0)( unk8012DEA8_t *rec, s32 id, s32 arg2 );
    void    (*unk_4)( unk8012DEA8_t *rec );
} unk8012DEA8Kind_t;

// this unit's .data (still asm); the tables by direction (unkActorBody_t.unk_20, 0..23)
extern u8   D_800C7DE4[24];         // func_80040030: the animation entry
extern u8   D_800C7DFC[24];
extern s8   D_800C7E14[24];         // the x offset
extern s8   D_800C7E2C[24];         // the z offset
extern u8   D_800C7E44[24];         // func_80040C64: the animation entry (less 5)
extern u8   D_800C7E5C[24];
extern u8   D_800C7E74[24];         // func_800419D8: the animation entry
extern u8   D_800C7E8C[24];
extern unk8012DEA8Kind_t D_800C7EA4[];  // per kind; kind 0 (free) has none
extern s8   D_800C7F54[6];          // func_800428E0: the x and y offsets of the six splashes
extern s8   D_800C7F5C[6];
extern u8   D_800C7F64[8];          // func_80042D68: the attribute in mode 0 of D_801341E8

// this unit's .sdata
extern s32  D_800D261C;             // frames counted by func_800427B8 (also read by 1EEF4)

// .sbss commons this unit reaches through $gp (defined here)
extern s32  D_800D2CBC;             // set by func_8003E324
extern s32  D_800D2DCC;
extern s32  D_800D2E20;
extern s32  D_800D2E4C;
extern s32  D_800D2F8C;
extern s32  D_800D305C;             // cleared by func_800419D8; func_80041AE8
extern s32  D_800D3060;

// read only by this unit's C so far (owners open: .bss, .sbss)
extern unk8012DEA8_t D_8012DEA8[40];
extern s32  D_800D2CE0;
extern u16  D_800D304A;             // the low half of func_80043024's attribute word
extern unkActorAnim_t D_800E0590;
extern s16  D_8012D828[];           // a trail (func_80040C64 fills 16 entries): animation entry,
extern s16  D_8012D880[];           // direction,
extern s32  D_8012DAC0[];           // x
extern s32  D_8012DB38[];           // and z
extern RECT D_800D2CA0;             // .sbss common (13CAC reads it too): four halfwords, func_80041AE8
                                    // sets 0, 0, D_800D305C, D_800D3060
extern s32  D_8010E160;
extern u8   D_80134B58[6][6];       // .bss: the quarter-tile attributes around a place
                                    // (func_800437C0), two rows and columns per tile
extern s16  D_800D2DA0;             // .sbss common (1EEF4 counts it up by 0x40)
extern s16  D_800C75EC[];           // 10770's .data (owner header: 10770.h); [3] is the
                                    // D_800D2DA0 threshold of func_800437C0             // in the range of D_8010DFB8 (see 74684's D_8010E14C)

//
// 2D704.c
//
void func_8003E324( s32 keep );    // frees the D_8012DEA8 records (with keep > 0, not kinds
                                    // 12, 13 and 15)
unk8012DEA8_t *func_8003E3A8( s32 i );
void func_8003E3BC( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_8003E4C0( unk8012DEA8_t *rec );
void func_8003E754( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_8003EFF0( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_8003F4B8( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_8003FA70( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_80040030( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_8004039C( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_80040C64( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_8004088C( unkActorAnim_t *anim, unkActorBody_t *body, unk80120280_t *layer );
void func_80040910( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_800409CC( unk8012DEA8_t *rec );
void func_80040B0C( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_80040B5C( unk8012DEA8_t *rec );
void func_80040018( s32 n );       // sets D_800D2DCC
s32  func_80040024( void );
void func_800419D8( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_80042230( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_800422DC( unk8012DEA8_t *rec );
void func_80042400( unk8012DEA8_t *rec, s32 id, s32 arg2 );
void func_80042550( unk8012DEA8_t *rec );
s32  func_800426A0( s32 kind, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7, s32 arg8 );   // index of the record it fills, or -1; arg1,
                                            // arg2 go to the kind's init handler
void func_800427B8( void );        // the records' frame
s32  func_80042870( s32 kind );    // records of kind in D_8012DEA8
void func_800428A8( s32 kind );    // frees them
void func_800428E0( unkActorBody_t *body, UnkActor_8003ADE8 *actor, s32 kind );   // body is
                                                                            // actor's unk_3C
s32  func_80042D68( unkActorBody_t *body, s32 dx, s32 dz );    // the quarter tile's attribute
s32  func_80043024( unkGame_t *game, s32 mask, s32 flag );
s32  func_800434BC( UnkActor_8003ADE8 *actor );
s32  func_80043668( UnkActor_8003ADE8 *actor );   // the tile under the actor
void func_800437C0( unkActorBody_t *body, s32 x, s32 z );
s32  func_80043E34( unkActorBody_t *body, s32 *dx, s32 *dz );   // the slope direction, -1 none
s32  func_80044360( unkActorBody_t *body, s32 *dx, s32 *dz, s32 mode );
s32  func_800449B0( s32 dx, s32 dz );  // tests the actors at the player's place moved by dx, dz

#endif /* MAIN_2D704_H */
