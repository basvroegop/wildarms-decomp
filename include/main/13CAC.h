// 13CAC.h -- what 13CAC.c defines, and the records only it is known to own

#ifndef MAIN_13CAC_H
#define MAIN_13CAC_H

#include "common.h"
#include "main/game_state.h"
#include "main/btl_local.h"

/* Whether bits has either button of action i of D_800C7654 (invented name, R7) */
#define PAD_IN( bits, i )   ( ( bits ) & D_800C7654[i][0] || ( bits ) & D_800C7654[i][1] )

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
    s16 unk_0;                      // 0x2E, 0x19 (func_8002775C); the tile the window centres
    s16 unk_2;                      // 0x17, 0x2B; on (func_8003AA14)
    s16 unk_4;                      // width in 16-pixel units (func_80022BB8)
    s16 unk_6;                      // height in 16-pixel units
    s16 unk_8;                      // x, 0..223 on page 5
    s16 unk_A;                      // y, 8..167 on page 5
    s16 unk_C;                      // the view's offset into it (func_8003DD70)
    s16 unk_E;
    u8  unk_10[0x4];
} unk8012D288_t;

/* Move cur one step toward target, without passing it (invented names, R7): the fades of
   func_8002DCFC step each colour component this way (41554's func_80055D04 open-codes the same
   steps). The test on the assignment's value is what retail shows: with the assignment as a
   statement of its own, func_8002DCFC loses 0x40 bytes of its (unused) stack temporaries and
   reaches the targets through the current values' addresses */
#define STEP_UP( cur, target, step ) \
    if ( ( cur ) < ( target ) ) { \
        if ( ( ( cur ) += ( step ) ) > ( target ) ) { \
            ( cur ) = ( target ); \
        } \
    }
#define STEP_DOWN( cur, target, step ) \
    if ( ( cur ) > ( target ) ) { \
        if ( ( ( cur ) -= ( step ) ) < ( target ) ) { \
            ( cur ) = ( target ); \
        } \
    }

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
    DR_MODE unk_34[2];              // its blend mode unk_2, per frame buffer (func_8002DCFC)
} unk8012D0B0_t;

/* A resource of four sections (func_8002B6B4): their offsets from unk_10, then the data
   (placeholder names, R7) */
typedef struct {
    s32 unk_0[4];
    u8  unk_10[1];
} unkRes4_t;

/* A D_800E1140 entry: one textured quad per frame buffer (placeholder names, R7) */
typedef struct {
    POLY_FT4    unk_0[2];
} unk800E1140Entry_t;

/* The two 0x5404-byte records at D_800E1140 (placeholder names, R7) */
typedef struct {
    s16                 unk_0;
    s16                 unk_2;      // func_8002B510 sets 1
    unk800E1140Entry_t  unk_4[256];
    u32                 unk_5004[256];  // each quad's depth (func_8002BE88)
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

/* The mouse cursor's primitives at D_8010E7C0, one set per frame buffer (placeholder names,
   R7) */
typedef struct {
    SPRT                unk_0;      // the cursor (func_80026538)
    u8                  unk_14[0x17C];
    DR_MODE             unk_190;    // the cursor's draw mode (func_800255C0)
    u8                  unk_19C[0xC];
} unk8010E7C0_t;

extern s32              D_800C7654[20][2];  // .data: two button masks per action (9E058); the
                                            // mouse's at [16], [17] set [18][0], [19][0]
extern u8               D_800C76F4[6];      // .data: the D_800C7654 entries that repeat
                                            // (func_800256E8)
extern s16              D_800C7700[10];     // .data: their hold counters
extern DVECTOR          D_800C7714[4];      // .data: the corners of an anim's icon (func_8002BE88)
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
extern u8               D_800D2F48;         // .sbss common: 15 while the view moves, else 16
                                            // (func_8002A83C)
extern u8               D_800D2F50;         // .sbss common
extern u8               D_800D2F70;         // .sbss common
extern u8               D_800D2E9C;         // .sbss common: the rise of the actor name (func_8002EC48)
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
extern unk80104748_t    D_80104748[2];      // per D_80120280 record
// per D_80120280 record and frame buffer ([layer][buf]): counts of the layer drawing
// (func_80027B58, func_800286F4, func_80029854); func_8002A49C clears layer 1's (placeholder
// names, R7; owners open: rest_bss)
extern s32              D_8012D750[2][2];
extern s32              D_8012D780[2][2];
extern s32              D_8012D790[2][2];   // also 55710, 6824C
extern s32              D_8012DAA8[2][2];
// per layer and frame buffer: where the layer's primitives start in the pools; [i + 1] is
// layer i's D_8012D780, D_8012DAA8, D_8012D790 after its last full draw (func_8002A83C)
extern s32              D_8012D800[3][2];
extern s32              D_8012DB00[3][2];
extern s32              D_8012D848[3][2];
extern unk8012FA58_t    D_8012FA58[8];
extern unkTileAnim_t    *D_80104648[64];    // per D_800F7EE8 entry: the animation
extern s16              D_80104A88[64];     // per D_800F7EE8 entry: frames left in the frame
extern s16              D_80104B08[64];     // per D_800F7EE8 entry: the frame, -1 before the first

// read only by this unit's C so far (owners open)
extern u32              D_800D3018;         // the buttons held (func_800258F4)
extern u32              D_800D2FC8;         // last frame's D_800D3018
extern s32              D_800D2FEC;         // func_800256DC of them
extern s32              D_800D2F64;         // func_800258EC of the buttons pressed
extern s32              D_800D2F68;
extern s16              D_800D2EBC;         // the actor name's width (func_8002EC48)
extern SPRT             D_8012D088[2];      // the actor name, per frame buffer
extern DR_MODE          D_8012CED0[2];
// the layers' primitive pools, per frame buffer and layer, and their flags (also 55710, 6824C)
extern POLY_FT4         D_800EB9D8[2][2][315];
extern u8               D_80104F70[2][2][315];
extern POLY_FT4         D_800F7F28[2][2][315];  // semi-transparent
extern u8               D_8010E1B8[2][2][315];
extern POLY_FT4         D_80106538[2][2][196];
extern u8               D_8010EB20[2][2][196];
extern unk80120280Ref_t D_801136C0[2];      // the layers' grid points (unk80120280_t.unk_38)
extern DVECTOR          D_800E05F0[2][353]; // their screen points (unk80120280_t.unk_3C)
extern unk8010E7C0_t    D_8010E7C0[2];      // .bss: per frame buffer
extern unk8012CD38_t    D_8012CD38;         // the view main hands to func_80021644 (10770)
extern u16              *D_800D2EDC;        // .sbss common; 11D28 reaches it through $gp
extern s16              D_800D2C70;         // .sbss commons: the layer grid's columns,
extern s16              D_800D2C78;         // its rows - 1
extern s16              D_800D3058;         // and the period of func_8002A0EC's wave

//
// 13CAC.c
//
void func_800248CC( void );
void func_80024950( s32 flag, s32 which );
void func_80024C40( s32 flag );    // flag: 0x40000000 or 0x20000000 (a D_800D2C50 bit)
void func_80024F48( void );        // starts with ResetGraph and StopRCnt (main, 33EE8, 48D0C)
void func_80025130( s32 arg0, s32 arg1, s32 arg2 );
void *func_80025208( s32 id );
void *func_80025440( s32 id );
void func_80025504( void );
void func_80025584( void );
void func_800255C0( void );
s32  func_800256DC( s32 a, s32 b );
s32  func_800256E8( s32 cur, s32 prev );
s32  func_800258EC( u32 pressed );
s32  func_80026520( void );
void func_80026538( u_long *ot, s32 i );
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
void func_800272C4( void );
void func_80027654( void );
void func_8002775C( void );
void func_80027A94( unk80120280_t *rec, s32 x, s32 y );
void func_80027B58( unk80120280_t *rec, s32 buf, s32 n );   // n: the layer, or 1, 2 for the
                                                            // D_8012D288 windows
void func_800286F4( unk80120280_t *rec, s32 buf, s32 n );
void func_80029854( unk80120280_t *rec, s32 buf, s32 n );
void func_8002A0EC( unk80120280_t *rec, s32 i );    // i: the record's index (unused)
void func_8002A488( unk80120280_t *rec );
void func_8002A49C( unk80120280_t *rec, s32 buf );
s32  func_8002A83C( s32 arg0 );
void func_8002A6F4( void );
void func_8002AD28( u_long *ot, u_long *ots, s32 buf, s32 i );
void func_8002B510( void );
void func_8002B670( void );
void func_8002B6A4( unkActorAnim_t *rec );
void func_8002B6B4( unkActorAnim_t *rec, s32 id, s32 arg2, s32 arg3, s32 flags, s32 arg5 );
void func_8002B7AC( void );
s32  func_8002B7E8( POLY_FT4 *p, DVECTOR *xy, s32 x, s32 y, s32 z, s32 dy, s32 project,
                    unk8012CD38_t *view );
s32  func_8002BBAC( LINE_F2 *p, DVECTOR *xy, s32 x, s32 y, s32 z, s32 dy, s32 project,
                    unk8012CD38_t *view );
void func_8002BE88( unkActorAnim_t *anim, s32 n, s32 dy, s32 project, unk8012CD38_t *view );
void func_8002C0F8( unkActorAnim_t *anim, s32 y, s32 id, unk8012CD38_t *view );
void func_8002DAC4( void );
void func_8002DB64( s32 mode );
void func_8002DCFC( u_long *ot, s32 buf );
void func_8002DC34( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 );
s32  func_8002DCCC( void );
void func_8002E8C0( RECT *r );
void func_8002E9D8( u_long *ot, s32 i );
void func_8002EBBC( u_long *ot, s32 i );
void func_8002EC48( u_long *ot, s32 buf );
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
void func_8002FAA8( void );

#endif /* MAIN_13CAC_H */
