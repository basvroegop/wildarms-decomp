#ifndef MAIN_MAIN_H
#define MAIN_MAIN_H

#include "common.h"

/* Unknown 0x18-byte record tested by func_800267E4 (names are open work, R7). */
typedef struct {
    s32 unk_0;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    s16 unk_A;
    s32 unk_C;
    s32 unk_10;
    s32 unk_14;
} UnkStruct_800267E4;

extern s16 D_800D2D58;              /* entry count for D_800F7EE8 */
extern u8  D_800F7EE8[];

//
// 13CAC.c
//
s32 func_800267E4( UnkStruct_800267E4 *rec );
s32 func_8002F328( void );

#endif /* MAIN_MAIN_H */
