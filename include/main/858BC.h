// 858BC.h -- what 858BC.c defines

#ifndef MAIN_858BC_H
#define MAIN_858BC_H

#include "common.h"
#include "main/btl_local.h"

// TMD primitives as func_800974E4 reads them, after their 4-byte header (out, in, flag, mode);
// the member names are those of the PsyQ libgs TMD_P_F3, TMD_P_TF3, TMD_P_G3G and TMD_P_TG3,
// whose layouts these are less that header
typedef struct {
    u8  r0, g0, b0, code;
    u16 n0, v0;
    u16 v1, v2;
} UnkTmdF3_80096FA4;                    /* mode 0x20 */

typedef struct {
    u8  tu0, tv0;
    u16 clut;
    u8  tu1, tv1;
    u16 tpage;
    u8  tu2, tv2;
    u16 p;
    u16 n0, v0;
    u16 v1, v2;
} UnkTmdTF3_8009706C;                   /* mode 0x24 */

typedef struct {
    u8  r0, g0, b0, code;
    u8  r1, g1, b1, dummy1;
    u8  r2, g2, b2, dummy2;
    u16 n0, v0;
    u16 n1, v1;
    u16 n2, v2;
} UnkTmdG3_800971C8;                    /* mode 0x30 */

typedef struct {
    u8  tu0, tv0;
    u16 clut;
    u8  tu1, tv1;
    u16 tpage;
    u8  tu2, tv2;
    u16 p;
    u16 n0, v0;
    u16 n1, v1;
    u16 n2, v2;
} UnkTmdTG3_80097320;                   /* mode 0x34 */

// the header of the model data func_80097728 writes (UnkTex_8006C95C.unk_0)
typedef struct {
    u_long  unk_0;              /* 0x42 */
    u_long  unk_4;              /* offset of the records */
    u_long  unk_8;              /* offset of the vertices */
} UnkTexFile_80097728;

// The work area of func_80097728, which converts a TMD into the battle model data that
// func_8006C95C (712B4) reads through UnkTex_8006C95C; D_800D2F84 points at it
typedef struct {
    u_long              *unk_0;     /* the TMD: a 3-word header, then its object table */
    u8                  *unk_4;     /* the model data being written */
    s16                 unk_8;      /* texture page x for func_80096F0C, -1 keeps the TMD's */
    s16                 unk_A;      /* texture page y */
    s16                 unk_C;      /* CLUT x for func_80096F54, -1 keeps the TMD's */
    s16                 unk_E;      /* CLUT y */
    u_long              *unk_10;    /* the TMD header; word 2: the objects */
    struct TMD_STRUCT   *unk_14;    /* the current object (<libgs.h>) */
    u8                  *unk_18;    /* the current primitive's data, after its header */
    u8                  *unk_1C;    /* the current primitive's header; byte 3: its mode */
    u16                 unk_20;     /* primitives of all objects */
    u16                 unk_22;     /* byte offset of the current object's vertices */
    u16                 unk_24;     /* vertices of all objects */
    u16                 unk_26;     /* normals of all objects */
    UnkTexFile_80097728 *unk_28;    /* the model data's header */
    u_long              *unk_2C;    /* cursor in the block table */
    UnkTexHdr_8006C95C  *unk_30;    /* the current block */
    u8                  *unk_34;    /* cursor in the records */
} UnkTmdConv_80097728;

// the enemy command pickers of D_800CA530, by the unit's unk_8->unk_80[0]: 1 when the picker
// chose the command itself
typedef s32 (*UnkAiFn_80098264)( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );

// this unit's .data
extern RECT             D_800CA518_rects[];     // empty: the rect list of D_800CA518's window
extern unkWindowHandler_t D_800CA518[6];
extern UnkAiFn_80098264 D_800CA530[10];
extern u8   D_800CA558[];           // entry ids in list order, 0xFF ends (func_800987B8)
extern u8   D_800CA564[][3];        // two id columns and the mask bits; 0xFF ends
extern u8   D_800CA5A0[][4];        // spell ids by rows, a column per order; 0xFF ends
extern u8   D_800CA5E8[];           // ids, 0xFF ends; no user found yet
extern s16  D_800CA5F8[6];          // per unit kind: percentage, 0 = never (func_80099810)
extern s16  D_800CA604[5][3];       // per unit kind and party id: percentage, 0 = never
extern u8   D_800CA624[];           // masks (func_8009A078); unsized: GCC puts it in .data
extern s16  D_800CA628[6];          // per unit kind: percentage, 0 = never (func_8009A8E8)
extern s16  D_800CA634[5][3];       // per unit kind and party id: percentage, 0 = never
extern u8   D_800CA654[];           // masks (func_8009B500); unsized, as D_800CA624

// this unit's .sdata
extern s16  D_800D28C0[4];
extern s16  D_800D28C8[4];

// this unit's .bss
extern s32  D_800DD430[8];          // the unit's unk_8->unk_74 flags (func_80097AC8)
extern u8   D_800DD450[2];          // its unk_8->unk_6A bytes

// the empty panel list of its window (a zero-length list at the address of 8CCB8's first .sbss
// variable, the colour D_800D2B20)
extern unkPanel_t   D_800D2B20_panels[];

// .sbss common this unit reaches through $gp
extern UnkTmdConv_80097728 *D_800D2F84;

// read only by this unit's C so far (owners open)
extern s16  D_800D2D34;
extern char *D_8001D5C0[];          // per party id, the help texts of its four commands
                                    // (func_80096504); in the shared game tables             // an entry id, set by func_80030058 (1EEF4); < 0 for none

//
// 858BC.c
//
void func_8009648C( unkWindow_t *win );
void func_800964DC( unkWindow_t *win );
s32  func_80096504( unkWindow_t *win );
void func_8009693C( unkWindow_t *win, u_long *ot );
void func_80096BE8( s32 msg, unkWindow_t *win, s32 arg2, s32 arg3 );
void func_80096C44( void );
void func_80096C78( void );
u16  func_80096F0C( u16 tpage, s16 x, s16 y );
u16  func_80096F54( u16 tpage, u16 clut, s16 x, s16 y );
void func_80096FA4( s32 code );
void func_8009706C( s32 code );
void func_800971C8( s32 code );
void func_80097320( s32 code );
void func_800974E4( void );
s32  func_80097728( u8 **arg0, u_long *tmd, u8 *out, UnkTmdConv_80097728 *conv, s16 tpx, s16 tpy,
                    s16 clutx, s16 cluty );
s32  func_80097814( UnkUnit_80071C48 *unit, s32 id );
void func_80097844( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80097AC8( UnkUnit_80071C48 *unit );
s32  func_80097B30( u8 arg0, u8 arg1 );
s32  func_80097BD0( UnkUnit_80071C48 *unit, s32 slot, s32 chance );
s32  func_80097C98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_80097CA0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_80097CEC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_80097D48( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_80097FDC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_80098010( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800980C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_80098138( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_800981C8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_80098224( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80098264( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800982E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8009856C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );    // no return of its
                                                                        // own (R36)
s32  func_800987B8( s32 mask );
s32  func_80098998( s32 id );
s32  func_800989F0( s32 mask );
s32  func_80098B30( s32 id );
s32  func_80098BBC( s32 arg0 );
s32  func_80098D48( s32 id );
s32  func_80098DEC( UnkUnit_80071C48 *unit );
s32  func_80098E9C( s32 arg0 );
s32  func_80098F48( UnkUnit_80071C48 *unit, s32 arg1, s32 arg2 );
s32  func_80098F78( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 id, s32 entry );
s32  func_8009901C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  func_800990E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  func_8009920C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  func_800992A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *target, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  func_80099324( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  func_80099430( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
s32  func_8009953C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 id, s32 arg4,
                    s32 kind, s32 ret );
void func_800995D0( void );
s32  func_800995E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );    // no return of its own
                                                                        // (R36)
s32  func_800996D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );    // has no return of its
                                                                        // own (R36)
s32  func_80099810( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  func_80099954( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  func_80099BF4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  func_8009A078( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  func_8009A490( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  func_8009A534( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  func_8009A620( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009A6B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8009A784( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8009A8E8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  func_8009AA2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s16  func_8009AE34( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s16 id );
s32  func_8009AF2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
s32  func_8009B500( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );
void func_8009B868( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 arg4 );

#endif /* MAIN_858BC_H */
