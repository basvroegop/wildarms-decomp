// 2D704.h -- what 2D704.c defines

#ifndef MAIN_2D704_H
#define MAIN_2D704_H

#include "common.h"
#include "main/281D4.h"

// the 0x80-byte records at D_8012DEA8 (placeholder names, R7): func_800426A0 fills a free one
// and runs the handler of its kind (D_800C7EA4)
typedef struct {
    u8  unk_0[0x26];
    s16 unk_26;
    s16 unk_28;
    s16 unk_2A;
    u8  unk_2C[0x4];
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    u8  unk_40[0x10];
    s16 unk_50;
    u8  unk_52[0x4];
    s16 unk_56;
    u8  unk_58[0x8];
    s32 unk_60;                 // kind, 0 for a free record
    u8  unk_64[0xC];
    s32 unk_70;                 // unk_70..unk_78 start as unk_34..unk_3C
    s32 unk_74;
    s32 unk_78;
    s32 unk_7C;
} unk8012DEA8_t;

// .sbss common this unit reaches through $gp
extern s32  D_800D2DCC;

// no C reads it yet (owner open: .bss)
extern unk8012DEA8_t D_8012DEA8[40];

//
// 2D704.c
//
void func_8003E324( s32 keep );    // frees the D_8012DEA8 records (with keep > 0, not kinds
                                    // 12, 13 and 15)
unk8012DEA8_t *func_8003E3A8( s32 i );
void func_80040018( s32 n );       // sets D_800D2DCC
s32  func_80040024( void );
s32  func_800426A0( s32 kind, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7, s32 arg8 );   // index of the record it fills, or -1; reads no
                                            // arg1, arg2
s32  func_80042870( s32 kind );    // records of kind in D_8012DEA8
void func_800428A8( s32 kind );    // frees them
void func_800428E0( unkActorBody_t *body, UnkActor_8003ADE8 *actor, s32 kind );   // body is
                                                                            // actor's unk_3C
s32  func_80043024( unkGame_t *game, s32 mask, s32 flag );
s32  func_800434BC( UnkActor_8003ADE8 *actor );
s32  func_80044360( unkActorBody_t *body, s32 *dx, s32 *dz, s32 mode );
s32  func_800449B0( s32 dx, s32 dz );  // tests the actors at the player's place moved by dx, dz

#endif /* MAIN_2D704_H */
