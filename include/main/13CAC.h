// 13CAC.h -- what 13CAC.c defines, and the records only it is known to own

#ifndef MAIN_13CAC_H
#define MAIN_13CAC_H

#include "common.h"
#include "main/btl_local.h"
#include "main/10770.h"

/* The two 0x60-byte records at D_80120280 (D_801202E0 is element 1). The 4F968 page 5 test reads
   element 1 through the table (retail keeps &D_80120280[1] for the call). Two: the loops of
   func_8002775C, func_800272C4 and 1EEF4's func_800365D8 stop at 2, and 0x80120340 is a record
   of halfwords only (D_80120340, game_state.h), never read as unk_0's word (placeholder names,
   R7) */
/* What the unk_38 of a D_80120280 record points at: only its first word is known. A struct:
   func_80026674 keeps its loop bound D_800D2D14 in a register across the store, which GCC does
   only for a member store (placeholder names, R7) */
typedef struct {
    s32 unk_0;                      // set to 1 by func_80026674 and func_80026980
} unk80120280Ref_t;

typedef struct {
    u32             unk_0;          // flags; func_8002A488 sets 0xC000
    unk8012CD38_t   *unk_4;         // the view (func_80027654: D_8012CD38)
    s16             unk_8;          // from resource -7 (func_80027654)
    s16             unk_A;
    u8              unk_C[0x10];
    s16             unk_1C;         // from resource 202
    u8              unk_1E[0x2];
    u16             *unk_20;        // the data of resource -7, after its two halfwords
    u16             *unk_24;        // the data of resource 202, after its two halfwords
    void            *unk_28;        // resource 203
    u8              unk_2C[0xC];
    unk80120280Ref_t *unk_38;
    u8              unk_3C[0x24];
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

/* The screen fade at D_8012D0B0 (func_8002DB64, func_8002DC34; used by 10770, 1EEF4, 33EE8;
   placeholder names, R7) */
typedef struct {
    s16     unk_0;                  // 0: off; low byte < 0x80 while fading (func_8002DCCC)
    s16     unk_2;
    s16     unk_4;
    s16     unk_6;
    s16     unk_8;
    s16     unk_A;
    s16     unk_C;
    s16     unk_E;
    s16     unk_10;
    u8      unk_12[0x2];
    TILE    unk_14[2];              // per frame buffer (func_8002DAC4)
} unk8012D0B0_t;

/* A resource of four sections (func_8002B6B4): their offsets from unk_10, then the data
   (placeholder names, R7) */
typedef struct {
    s32 unk_0[4];
    u8  unk_10[1];
} unkRes4_t;

/* The record func_8002B6B4 sets up from a resource; 281D4's actors hold one at +0xC
   (placeholder names, R7) */
typedef struct {
    u8  *unk_0;                     // the four sections of the resource
    u8  *unk_4;
    u8  *unk_8;
    u8  *unk_C;
    s16 unk_10;                     // the resource id
    u8  unk_12[0x2];
    s16 unk_14;
    u16 unk_16;                     // flags: 0x2000 set up, 0x1000 (1EEF4 clears it)
    s16 unk_18;
    s16 unk_1A;
    u8  unk_1C;
} unk8002B6B4_t;

/* The two records at D_8012D750 (placeholder names, R7) */
typedef struct {
    s32 unk_0;
    s32 unk_4;
} unk8012D750_t;

/* A D_800E1140 entry: one textured quad per frame buffer (placeholder names, R7) */
typedef struct {
    POLY_FT4    unk_0[2];
} unk800E1140Entry_t;

/* The two 0x5404-byte records at D_800E1140 (placeholder names, R7) */
typedef struct {
    s16                 unk_0;
    s16                 unk_2;      // func_8002B510 sets 1
    unk800E1140Entry_t  unk_4[256];
    u8                  unk_5004[0x400];
} unk800E1140_t;

/* A flat polyline of five points: GPU command 0x48, ended by the word 0x50005000
   (func_8002775C). The SDK has no such type: its LINE_F4 has four points */
typedef struct {
    u_long  tag;
    u_char  r0, g0, b0, code;
    short   x0, y0;
    short   x1, y1;
    short   x2, y2;
    short   x3, y3;
    short   x4, y4;
    u_long  unk_1C;                 // the end word 0x50005000
} lineF5_t;

/* The 64 entries of a D_8012FA58 record: a frame list stepped by func_8002F644 (placeholder
   names, R7) */
typedef struct {
    u8  *unk_0;                     // the frame data: two header bytes, then 3 bytes per frame
    u8  unk_4;                      // the colour it changes
    u8  unk_5;                      // frame count
    s16 unk_6;                      // time left in the frame
    s16 unk_8;                      // frame
    u8  unk_A[0x2];
} unk8012FA58Entry_t;

/* The eight 0x50C-byte records at D_8012FA58: a colour table read from VRAM whose colours
   their frame lists change (placeholder names, R7) */
typedef struct {
    u8                  unk_0;      // flags: 0x1 in use, 0x2 or 0x4 (by D_800D2C50 bit 30)
                                    // run, 0x80 held (func_8002F5D0)
    u8                  unk_1[0x3];
    RECT                unk_4;      // where in VRAM
    u8                  unk_C[256][2];  // the colours, as StoreImage reads them
    unk8012FA58Entry_t  unk_20C[64];
} unk8012FA58_t;

extern s32              D_800C7654[][2];    // .data: two masks per entry (9E058)
extern u8               D_800C76F4[6];      // .data: the D_800C7654 entries that repeat
                                            // (func_800256E8)
extern s16              D_800C7700[10];     // .data: their hold counters
extern char             D_800D25AC[];       // .sdata: "UT0" (interim: its user is still asm)
extern void             **D_800D25B0;       // .sdata: the fixed buffers of func_80025208
extern u8               *D_800D25B4;
extern void             **D_800D25B8;
extern u8               *D_800D25BC;
extern u8               *D_800D25C0;
extern u8               *D_800D25C4;
extern u8               *D_800D25C8;
extern void             **D_800D25CC;
extern u8               *D_800D25D0;
extern u8               *D_800D25D4;
extern void             **D_800D25D8;
extern u8               *D_800D25DC;
extern s32              D_800D25E0[2];      // .sdata: only [0] is used yet
extern s32              D_800D25E8;         // .sdata: counter of func_8002F388, modulo 32
extern s16              D_800D2D58;         // .sbss common: entry count for D_800F7EE8
extern u8               D_800D2D14;         // .sbss common: records used in D_80120280
extern s32              D_800D2E58;         // .sbss common: entries in the queue of func_8002EFC0
extern s32              D_800D2EF0;         // .sbss common
extern s32              D_800D2F30;         // .sbss common
extern u8               D_800D2F40;         // .sbss common: the colour func_800268DC keeps
extern u8               D_800D2F50;         // .sbss common
extern u8               D_800D2F70;         // .sbss common
extern unk800E1140_t    D_800E1140[2];
extern LINE_F2          D_800D3070[2][2];   // per frame buffer (func_8002B510)
extern POLY_F4          D_8011FB40[2][2];   // per D_8012D288 window, per frame buffer
extern lineF5_t         D_8012D670[2][2];   // the outline of each D_8012D288 window, per frame
                                            // buffer
extern u8               D_800F7EE8[];
extern DR_AREA          D_8011FE20[2];      // func_8002EBBC
extern void             *D_8011FE38[32];    // the queue of func_8002EFC0: what each entry moves
extern s32              D_8011FDA0[];       // the queue: kind (low 4 bits) and flags
extern RECT             D_8012CDD0[];       // the queue: where
extern unk8012D0B0_t    D_8012D0B0;
extern unk80120280_t    D_80120280[2];      // the .bss of the records is not split yet
extern DR_AREA          D_80120268[2];      // the draw areas of func_8002E9D8, per frame buffer
extern unk8012D288_t    D_8012D288[];
extern unk8012D750_t    D_8012D750[2];
extern unk8012FA58_t    D_8012FA58[8];
extern s16              D_80104A88[64];     // per D_800F7EE8 entry
extern s16              D_80104B08[64];     // per D_800F7EE8 entry: the frame, -1 before the first

// read only by this unit's C so far (owners open)
extern s16              D_800D2D9C[2];      // set by 33EE8's func_8004BD4C; one object: func_80026674
                                            // does not move the load of [1] above its store
extern unk8012CD38_t    D_8012CD38;         // the view main hands to func_80021644 (10770)
extern u16              *D_800D2EDC;        // .sbss common; 11D28 reaches it through $gp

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
s32  func_800256DC( s32 a, s32 b );
s32  func_800256E8( s32 cur, s32 prev );
s32  func_80026520( void );
void func_80026674( unk8012CD38_t *view );
void func_80026770( UnkObj_8008E14C *obj, s32 arg1, s32 arg2, s32 arg3 );
void func_80026798( UnkObj_8008E14C *obj );
void func_800267A8( unk8012CD38_t *view, s32 x, s32 y, s32 z );
void func_800267D0( unk8012CD38_t *view );
s32  func_800267E4( unk8012CD38_t *view );
void func_800268DC( s32 r, s32 g, s32 b );
void func_80026838( s32 flags );
void func_80026938( void );
void func_80026980( s32 arg0 );
void func_80027654( void );
void func_8002A488( unk80120280_t *rec );
void func_8002A6F4( void );
void func_8002AD28( u_long *ot, u_long *ots, s32 buf, s32 i );
void func_8002B510( void );
void func_8002B670( void );
void func_8002B6A4( unk8002B6B4_t *rec );
void func_8002B6B4( unk8002B6B4_t *rec, s32 id, s32 arg2, s32 arg3, s32 flags, s32 arg5 );
void func_8002B7AC( void );
void func_8002DAC4( void );
void func_8002DB64( s32 mode );
void func_8002DC34( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 );
s32  func_8002DCCC( void );
void func_8002E8C0( RECT *r );
void func_8002EBBC( u_long *ot, s32 i );
// data is char *: func_800540F4 (41554) passes a u8 */char * conditional, and only this parameter
// type gives its bytes; kind 2 packs a VRAM position into it instead (func_8002EFC0)
void func_8002EF54( s32 flags, s32 x, s32 y, s32 w, s32 h, char *data );
void func_8002EFC0( void );
void func_8002F2F4( s32 i, s32 state );
s32  func_8002F328( void );
void func_8002F388( void );
void func_8002F5D0( s32 i, s32 set );
s32  func_8002F644( unk8012FA58Entry_t *e );
s32  func_8002F6E8( u8 *data, s16 x, s16 y, s16 w, s16 h );
void func_8002F844( s32 i );
void func_8002F8F4( void );
void func_8002F934( void );

#endif /* MAIN_13CAC_H */
