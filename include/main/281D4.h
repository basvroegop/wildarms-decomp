// 281D4.h -- what 281D4.c defines: the actor records

#ifndef MAIN_281D4_H
#define MAIN_281D4_H

#include "common.h"

// the 0xA0-byte entries of D_80120350 that func_8003ADE8 returns (used by 281D4, 33EE8, 472B0)
typedef struct {
    u8  unk_0[0xA];
    u8  unk_A;
} UnkActorDef_800588A4;

typedef struct {
    u8                      unk_0[0x4];
    UnkActorDef_800588A4    *unk_4;
    u8                      unk_8[0x5C];
    s16                     unk_64;
    u8                      unk_66[0x2A];
    u32                     unk_90;
    u8                      unk_94[0xC];
} UnkActor_8003ADE8;

//
// 281D4.c
//
UnkActor_8003ADE8 *func_8003ADE8( s32 id );

#endif /* MAIN_281D4_H */
