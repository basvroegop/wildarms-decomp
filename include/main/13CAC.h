// 13CAC.h -- what 13CAC.c defines, and the records only it is known to own

#ifndef MAIN_13CAC_H
#define MAIN_13CAC_H

#include "common.h"
#include "main/btl_local.h"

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

/* The two 0x60-byte records at D_80120280 (D_801202E0 is element 1). The 4F968 page 5 test reads
   element 1 through the table (retail keeps &D_80120280[1] for the call). Two: the loops of
   func_8002775C, func_800272C4 and 1EEF4's func_800365D8 stop at 2, and 0x80120340 is a record
   of halfwords only (D_80120340, game_state.h), never read as unk_0's word (placeholder names,
   R7) */
typedef struct {
    u32 unk_0;                      // flags; func_8002A488 sets 0xC000
    u8  unk_4[0x34];
    s32 *unk_38;                    // func_80026980 sets *unk_38 to 1
    u8  unk_3C[0x24];
} unk80120280_t;

/* 0x14-byte records at D_8012D288; 4F968's page 5 moves the x/y of entries 1 and 2 through
   D_8012D288[unk_24 - 1] (placeholder names, R7) */
typedef struct {
    u8  unk_0[0x4];
    s16 unk_4;                      // width in 16-pixel units (func_80022BB8)
    s16 unk_6;                      // height in 16-pixel units
    s16 unk_8;                      // x, 0..223 on page 5
    s16 unk_A;                      // y, 8..167 on page 5
    u8  unk_C[0x8];
} unk8012D288_t;

extern s32              D_800C7654[][2];    // .data: two masks per entry (9E058)
extern s16              D_800D2D58;         // .sbss common: entry count for D_800F7EE8
extern u8               D_800F7EE8[];
extern unk80120280_t    D_80120280[2];      // the .bss of the records is not split yet
extern DR_AREA          D_80120268[2];      // the draw areas of func_8002E9D8, per frame buffer
extern unk8012D288_t    D_8012D288[];

//
// 13CAC.c
//
void func_800248CC( void );
void func_80025130( s32 arg0, s32 arg1, s32 arg2 );
void *func_80025208( s32 id );
void *func_80025440( s32 id );
void func_80025504( void );
void func_80025584( void );
void func_800255C0( void );
s32  func_80026520( void );
void func_80026770( UnkObj_8008E14C *obj, s32 arg1, s32 arg2, s32 arg3 );
void func_80026798( UnkObj_8008E14C *obj );
s32  func_800267E4( UnkStruct_800267E4 *rec );
void func_80026938( void );
void func_80026980( s32 arg0 );
void func_8002A488( unk80120280_t *rec );
void func_8002A6F4( void );
void func_8002B510( void );
void func_8002DAC4( void );
void func_8002DB64( s32 arg0 );
s32  func_8002DCCC( void );
void func_8002EF54( s32 flags, s32 x, s32 y, s32 max, s32 stop, char *str );
s32  func_8002F328( void );

#endif /* MAIN_13CAC_H */
