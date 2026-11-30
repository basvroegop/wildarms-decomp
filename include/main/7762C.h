// 7762C.h -- what 7762C.c defines

#ifndef MAIN_7762C_H
#define MAIN_7762C_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm): the command handlers by unkCmd unk_1 (func_8008E064)
extern s32 (*D_800C98AC[])( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );

// this unit's .data (still asm): the effect handlers by kind (func_800885C8)
extern void (*D_800C9614[])( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );

// the effect commands of func_8008A670 and func_8008BB90: a driver, its flags and three
// callbacks, which the drivers call on a target with a fourth argument (0, or 4)
typedef void (*UnkFxActFn_800C966C)( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit,
                                     UnkUnit_80071C48 *target, s32 arg3 );
typedef s32 (*UnkFxFn_800C966C)( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit,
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
    UnkUnit_80071C48    *unk_0;     /* the unit */
    UnkUnit_80071C48    *unk_4;     /* its target */
} UnkPair_80104458;

extern s32  D_800C970C[3];          // frames of func_8008A738's attack (this unit's .data, asm)
extern s32  D_800C9718[3];          // frames of func_8008AA74's attack (this unit's .data, asm)
extern UnkPair_80104458 D_80104458[20];     // cleared by func_8008BC58, set by the drivers
extern s32  D_8012D860[4];          // hits per unit of a group (func_80089A50), for func_8009DD08

//
// 7762C.c
//
s32  func_800877E8( UnkCtx_80071C48 *ctx, s16 kind, s16 n, UnkEffectEntry_80087A74 *entries );
void func_80087A74( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 flag );   // ctx unused
void func_80087DA8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80087DC8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80087DE8( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_80087ED0( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
s32  func_80088044( s32 n );
void func_800880A4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
void func_8008824C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );   // ctx unused
s32  func_8008850C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, UnkEffectEntry_80087A74 *src,
                   s32 n );
s32  func_800885C8( UnkCtx_80071C48 *ctx );     // falls off its end
s32  func_80088680( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );    // falls off its end
void func_80088728( UnkCtx_80071C48 *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative );
void func_800887AC( UnkCtx_80071C48 *ctx, s32 frames );
void func_80088804( UnkCtx_80071C48 *ctx );
void func_80088870( UnkCtx_80071C48 *ctx, s32 r, s32 g, s32 b, s32 frames, s32 relative,
                    s32 kind );
void func_800889E8( UnkCtx_80071C48 *ctx, s32 frames, s32 kinds );
void func_80088AD4( UnkCtx_80071C48 *ctx );
void func_80088B88( UnkCtx_80071C48 *ctx, s32 id, s32 mode, s32 n );   // ctx unused
void func_80088C70( UnkCtx_80071C48 *ctx );   // guess: ctx unused; func_80069128 passes it
void func_80088EF4( UnkObj_8008E14C *obj );
void func_800890F8( UnkObj_8008E14C *obj, MATRIX colours, CVECTOR colour );
void func_800891F4( UnkObj_8008E14C *obj );
void func_800892C4( UnkObj_8008E14C *obj );
void func_80089394( UnkObj_8008E14C *obj );
void func_800893A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 kind );
s32  func_80089688( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_80089A50( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_80089F54( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008A158( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008A320( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008A668( s32 arg0, s32 arg1, s32 arg2, s32 arg3 );
s32  func_8008A670( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008A738( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008AA74( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008AE00( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008AF94( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008B468( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj, s32 flags,
                   UnkFxActFn_800C966C act, UnkFxActFn_800C966C act2, UnkFxActFn_800C966C act3 );
s32  func_8008BB90( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
void func_8008BC58( void );
s32  func_8008BC8C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkUnitFn_8008D10C start, UnkActFn_8008E25C act, UnkActFn_8008E25C actAll,
                   UnkSlotFn_8008E25C slotFn );
void func_8008C35C( UnkCtx_80071C48 *ctx );
void func_8008C3B0( UnkCtx_80071C48 *ctx );
s32  func_8008C438( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkUnitFn_8008D10C start, UnkActFn_8008E25C act, UnkActFn_8008E25C actAll,
                   UnkActFn_8008E25C act2, s32 flags );
s32  func_8008CC7C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkUnitFn_8008D10C start, UnkActFn_8008E25C act, UnkSlotFn_8008E25C slotFn );
s32  func_8008D10C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj,
                   UnkUnitFn_8008D10C start, UnkActFn_8008E25C act, s32 all );
s32  func_8008D3C8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D400( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D438( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D470( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D574( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D5AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D5E4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D618( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D64C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D66C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D6A4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D6DC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D714( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D74C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D794( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D7D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D80C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D85C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D87C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D8C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D908( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D928( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D9AC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008D9EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DA34( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DA7C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DA9C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DADC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DB24( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DB6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DBA4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DBDC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DC14( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DC4C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DC84( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DCBC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DCF0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DD28( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DD68( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DDA0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DDD8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DE10( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DE58( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DE94( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DEDC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DF24( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DF6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DFA0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DFE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DFF0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008DFF8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008E000( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008E008( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008E010( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008E018( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008E020( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008E028( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008E064( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkObj_8008E14C *obj );
s32  func_8008E11C( UnkObj_8008E14C *obj, s32 arg1 );

#endif /* MAIN_7762C_H */
