// 13CAC.h -- what 13CAC.c defines, and the records only it is known to own

#ifndef MAIN_13CAC_H
#define MAIN_13CAC_H

#include "common.h"
#include "main/game_state.h"
#include "main/btl_local.h"

/* An animated tile of the map (64 at most): the map data at the byte offsets D_8012D108.unk_34
   (func_8002F250). func_8002F42C steps its frames, func_8002F130 copies the frame's tile over
   the animated one (placeholder names, R7) */
typedef struct {
    s16     unk_0;                  // the tile shown
    u16     unk_2;                  // frames it is shown
} unkTileFrame_t;

typedef struct {
    u16             unk_0;          // the starting state (D_800F7EE8)
    s16             unk_2;          // the tile it animates
    s16             unk_4;          // frames in unk_6
    unkTileFrame_t  unk_6[1];       // extent: unk_4 frames
} unkTileAnim_t;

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

/* one entry of an actor's animation table (placeholder names, R7) */
typedef struct {
    u16     unk_0;                  // frames
    u8      unk_2[0x2];
} unkActorAnimEntry_t;

/* The animation record func_8002B6B4 sets up from a resource of four sections; 281D4's actors
   hold one at +0xC (placeholder names, R7) */
typedef struct {
    unkActorAnimEntry_t *unk_0;     // section 0: the animation table
    u8      *unk_4;                 // sections 1..3
    u8      *unk_8;
    u8      *unk_C;
    s16     unk_10;                 // the resource id
    s16     unk_12;                 // the base entry (func_8003B270: id % 100)
    s16     unk_14;                 // the entry of unk_0 playing
    u16     unk_16;                 // flags: bit 0 the direction (func_80039E78), 0x1000 (1EEF4
                                    // clears it), 0x2000 set up
    u16     unk_18;                 // 0x8000: stopped
    s16     unk_1A;                 // the frame
    u8      unk_1C;
    u8      unk_1D;
    u8      unk_1E;                 // colour r, g, b (0x80 by default, func_8003BADC)
    u8      unk_1F;
    u8      unk_20;
    u8      unk_21[0xF];
} unkActorAnim_t;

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
extern char             D_800D25AC[];       // .sdata: "UT0", func_80025130's directory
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
extern s16              D_800D2E88[4];      // .sbss common: the bounds of func_80026B9C's
                                            // rectangle, x0, z0, x1, z1 ([1].. absolute)
extern void             *D_800D2E60;        // .sbss commons: the last result of func_80025208,
extern s32              D_800D2C98;         // the image records loaded + 6 (12B34 sets it),
extern s32              D_800D2EF8;         // and the last 400..499 resource and its entry
extern s32              D_800D2F00;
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
extern unkTileAnim_t    *D_80104648[64];    // per D_800F7EE8 entry: the animation
extern s16              D_80104A88[64];     // per D_800F7EE8 entry: frames left in the frame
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
void func_80026770( unk8012CD38_t *view, s32 x, s32 y, s32 z );
void func_80026798( unk8012CD38_t *view );
void func_800267A8( unk8012CD38_t *view, s32 x, s32 y, s32 z );
void func_800267D0( unk8012CD38_t *view );
s32  func_800267E4( unk8012CD38_t *view );
void func_800268DC( s32 r, s32 g, s32 b );
void func_80026838( s32 flags );
void func_80026938( void );
void func_80026980( s32 arg0 );
s32  func_80026A40( s32 x, s32 z, s16 *bounds );
s32  func_80026B9C( s32 x, s32 z );
void func_80026CBC( unk80120280_t *rec, s32 layer, s32 i );
void func_80026EF0( unk80120280_t *rec );
void func_80027654( void );
void func_8002A488( unk80120280_t *rec );
void func_8002A6F4( void );
void func_8002AD28( u_long *ot, u_long *ots, s32 buf, s32 i );
void func_8002B510( void );
void func_8002B670( void );
void func_8002B6A4( unkActorAnim_t *rec );
void func_8002B6B4( unkActorAnim_t *rec, s32 id, s32 arg2, s32 arg3, s32 flags, s32 arg5 );
void func_8002B7AC( void );
void func_8002DAC4( void );
void func_8002DB64( s32 mode );
void func_8002DC34( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 );
s32  func_8002DCCC( void );
void func_8002E8C0( RECT *r );
void func_8002E9D8( u_long *ot, s32 i );
void func_8002EBBC( u_long *ot, s32 i );
// data is char *: func_800540F4 (41554) passes a u8 */char * conditional, and only this parameter
// type gives its bytes; kind 2 packs a VRAM position into it instead (func_8002EFC0)
void func_8002EF54( s32 flags, s32 x, s32 y, s32 w, s32 h, char *data );
void func_8002EFC0( void );
void func_8002F130( unk80120280_t *rec, s16 dst, s16 src );
void func_8002F200( unk80120280_t *rec, s32 i );
void func_8002F250( void );
void func_8002F2F4( s32 i, s32 state );
s32  func_8002F328( void );
void func_8002F388( void );
void func_8002F42C( void );
void func_8002F5D0( s32 i, s32 set );
s32  func_8002F644( unk8012FA58Entry_t *e );
s32  func_8002F6E8( u8 *data, s16 x, s16 y, s16 w, s16 h );
void func_8002F844( s32 i );
void func_8002F878( void );
void func_8002F8F4( void );
void func_8002F934( void );

#endif /* MAIN_13CAC_H */
