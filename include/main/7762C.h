// 7762C.h -- what 7762C.c defines

#ifndef MAIN_7762C_H
#define MAIN_7762C_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm): the command handlers by unkCmd unk_1 (func_8008E064)
extern s32 (*D_800C98AC[])( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );

// this unit's .data (still asm): the effect handlers by kind (func_800885C8)
extern void (*D_800C9614[])( btlCtx_t *ctx, btlEffect_t *rec );

// the effect commands of func_8008A670 and func_8008BB90: a driver, its flags and three
// callbacks, which the drivers call on a target with a fourth argument (0, or 4)
typedef void (*UnkFxActFn_800C966C)( btlCtx_t *ctx, btlUnit_t *unit,
                                     btlUnit_t *target, s32 arg3 );
typedef s32 (*UnkFxFn_800C966C)( btlCtx_t *ctx, btlUnit_t *unit,
                                 UnkObj_8008E14C *obj, s32 flags, UnkFxActFn_800C966C act,
                                 UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );

typedef struct {
    UnkFxFn_800C966C    unk_0;
    s32                 unk_4;      /* flags, e.g. 0x800, 0x2000 */
    UnkFxActFn_800C966C unk_8;
    UnkFxActFn_800C966C unk_C;
    UnkFxActFn_800C966C unk_10;
} UnkFx_800C966C;

// this unit's .data (still asm): by unkCmd unk_1
extern s32            D_800C965C[4];      // the record's frames for the steps of func_8008A320
extern UnkFx_800C966C D_800C966C[];
extern UnkFx_800C966C D_800C976C[];
extern s32            D_800C9724[3][6];   // the frames of func_8008B468's steps (-1: none)

// this unit's .sdata
extern CVECTOR D_800D2880;              // the colour of func_800891F4 and func_800892C4
extern s32  D_800D2884;
extern s32  D_800D2888;
extern s32  D_800D288C[2];
extern s32  D_800D2894[2];

// this unit's .sbss
extern s16  D_800D2AD0;
extern s16  D_800D2AD4;
extern s32  D_800D2CC4;             // cleared by func_8008B468
extern u8   D_800D2AD8;             // func_8008C438's count of group 4's targets for flags 8
extern u8   D_800D2ADC[8];          // func_8008C438: bit 32 of each target (guess: 8, $gp reaches [0])

// this unit's .bss (still asm)
extern s32  D_800DCCC8[8];          // the target slots of func_8008B468's act, -1 for none
extern s16  D_800D3050;             // a .sbss common this unit reaches through $gp (8CCB8 reads it)
extern s16  D_800D303C;             // the same

// a CLUT entry: a 15-bit colour, and a CLUT row with its VRAM rect (func_80088C70)
typedef union {
    u16 raw;
    struct {
        u16 r : 5;
        u16 g : 5;
        u16 b : 5;
        u16 stp : 1;
    } c;
} UnkClut_80088C70;

typedef struct {
    RECT                rect;
    UnkClut_80088C70    clut[256];
} UnkImage_80088C70;

// an offset and radius by kind (func_800893A8)
typedef struct {
    s16 unk_0;                      /* x */
    s16 unk_2;                      /* y */
    s16 unk_4;                      /* z */
    s16 unk_6;                      /* radius of the pitch */
} UnkOfs_800C963C;

// this unit's .data (still asm): func_800893A8's result and its offsets
extern VECTOR           D_800C962C;
extern UnkOfs_800C963C  D_800C963C[2];
extern u8               D_800C964C[2][8];   // frames by pitch (func_80089688, func_80089A50)

// read only by this unit's C so far (owners open)
typedef struct {
    btlUnit_t           *unk_0;     /* the unit */
    btlUnit_t           *unk_4;     /* its target */
} UnkPair_80104458;

extern s32  D_800C970C[3];          // frames of func_8008A738's attack (this unit's .data, asm)
extern s32  D_800C9718[3];          // frames of func_8008AA74's attack (this unit's .data, asm)
extern UnkPair_80104458 D_80104458[20];     // cleared by func_8008BC58, set by the drivers
extern s32  D_8012D860[4];          // hits per unit of a group (func_80089A50), for func_8009DD08

//
// 7762C.c
//
s32  func_800877E8( btlCtx_t *ctx, s32 kind, s32 n, btlEffectEntry_t *entries );
void func_80087A74( btlCtx_t *ctx, btlEffect_t *rec, s32 flag );                 // ctx unused
void func_80087DA8( btlCtx_t *ctx, btlEffect_t *rec );
void func_80087DC8( btlCtx_t *ctx, btlEffect_t *rec );
void func_80087DE8( btlCtx_t *ctx, btlEffect_t *rec );
void func_80087ED0( btlCtx_t *ctx, btlEffect_t *rec );
s32  func_80088044( s32 n );
void func_800880A4( btlCtx_t *ctx, btlEffect_t *rec );
void func_8008824C( btlCtx_t *ctx, btlEffect_t *rec );                 // ctx unused
s32  func_8008850C( btlCtx_t *ctx, btlEffect_t *rec, btlEffectEntry_t *src,
                   s32 n );
s32  func_800885C8( btlCtx_t *ctx );            // falls off its end
s32  func_80088680( btlCtx_t *ctx, btlUnit_t *unit );                  // falls off its end
void func_80088728( btlCtx_t *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative );
void func_800887AC( btlCtx_t *ctx, s32 frames );
void func_80088804( btlCtx_t *ctx );
void func_80088870( btlCtx_t *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative,
                    s32 kind );
void func_800889E8( btlCtx_t *ctx, s32 frames, s32 kinds );
void func_80088AD4( btlCtx_t *ctx );
void func_80088B88( btlCtx_t *ctx, s32 id, s32 mode, s32 n );          // ctx unused
void func_80088C70( btlCtx_t *ctx );          // guess: ctx unused; func_80069128 passes it
void func_80088EF4( UnkObj_8008E14C *obj );
void func_800890F8( UnkObj_8008E14C *obj, MATRIX colours, CVECTOR colour );
void func_800891F4( UnkObj_8008E14C *obj );
void func_800892C4( UnkObj_8008E14C *obj );
void func_80089394( UnkObj_8008E14C *obj );
void func_800893A8( btlCtx_t *ctx, btlUnit_t *unit, s32 kind );
s32  func_80089688( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_80089A50( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_80089F54( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008A158( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008A320( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008A668( s32 arg0, s32 arg1, s32 arg2, s32 arg3 );
s32  func_8008A670( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008A738( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008AA74( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008AE00( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008AF94( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008B468( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008BB90( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
void func_8008BC58( void );
s32  func_8008BC8C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   btlUnitFn_t start, btlActFn_t act, btlActFn_t actAll,
                   btlSlotFn_t slotFn );
void func_8008C35C( btlCtx_t *ctx );
void func_8008C3B0( btlCtx_t *ctx );
s32  func_8008C438( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   btlUnitFn_t start, btlActFn_t act, btlActFn_t actAll,
                   btlActFn_t act2, s32 flags );
s32  func_8008CC7C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   btlUnitFn_t start, btlActFn_t act, btlSlotFn_t slotFn );
s32  func_8008D10C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj,
                   btlUnitFn_t start, btlActFn_t act, s32 all );
s32  func_8008D3C8( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D400( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D438( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D470( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D574( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D5AC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D5E4( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D618( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D64C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D66C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D6A4( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D6DC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D714( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D74C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D794( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D7D0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D80C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D85C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D87C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D8C4( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D908( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D928( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D9AC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008D9EC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DA34( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DA7C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DA9C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DADC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DB24( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DB6C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DBA4( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DBDC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DC14( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DC4C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DC84( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DCBC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DCF0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DD28( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DD68( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DDA0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DDD8( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DE10( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DE58( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DE94( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DEDC( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DF24( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DF6C( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DFA0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DFE8( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DFF0( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008DFF8( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008E000( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008E008( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008E010( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008E018( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008E020( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008E028( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008E064( btlCtx_t *ctx, btlUnit_t *unit, UnkObj_8008E14C *obj );
s32  func_8008E11C( UnkObj_8008E14C *obj, s32 arg1 );

#endif /* MAIN_7762C_H */
