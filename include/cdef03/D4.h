// D4.h -- what cdef03's D4.c defines (BIN\CDEF.BIN entry 3; placeholder unit name, R7)

#ifndef CDEF03_D4_H
#define CDEF03_D4_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// min and max in the form the bytes show: MAX( MIN( x, 7 ), 0 ) evaluates x again after the
// first test, as only a macro does (func_8017CE8C)
#define MIN( a, b )             ( ( a ) > ( b ) ? ( b ) : ( a ) )
#define MAX( a, b )             ( ( a ) < ( b ) ? ( b ) : ( a ) )

// .data (still assembly: asm/cdef03/data/634C.data.s)
extern MATRIX               D_8018234C;     // the colour matrix (func_8017C630)
extern CVECTOR              D_8018236C;     // the unit object's colour of func_8017E4CC
extern CVECTOR              D_80182370;     // the light colour of func_80180FC0: (0x40, 0x40, 0x40)
extern SVECTOR              D_80182374;     // func_8017C6A8
extern SVECTOR              D_8018237C;
extern SVECTOR              D_80182384;     // the spawner's turn (func_8017C0D4; nothing sets it)
extern VECTOR               D_801823AC[3];  // the places of func_8017E128
extern u8                   D_801823DC[8];  // kinds by D_800D28D8 (func_8017E264)
extern u8                   D_801823E4[8];
extern s32                  D_801823EC;     // a frame counter (func_8017EDD8)
extern s16                  D_801823F0[12]; // the turns of func_8017FC78's entries
extern s16                  D_80182408[12]; // their pitches
extern s32                  D_80182420[8];  // model ids, by the record word (func_8017FFE8)
extern UnkSpawn_8017C070    D_80182458;     // the spawn record
extern s32                  D_8018247C;     // frames run (func_80180FC0)

void func_8017C630( s32 r, s32 g, s32 b );
void func_8017C6A8( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_8017CA70( UnkMove_8006C250 *move );
void func_8017C6E8( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz );
void func_8017C8AC( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz );
void func_8017D21C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017DBF0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017DEBC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017DF38( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017DFB4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D3C4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017C0D4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017CB70( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 arg2, s32 arg3, s32 flags );
void func_8017CC44( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 kind, s32 arg3, s32 arg4, s32 arg5,
                    s32 flags );
void func_8017D924( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017DA54( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017DC6C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017DD94( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017EB3C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, UnkEffectEntry_80087A74 *entry,
                   s32 i );
void func_8017DB58( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017F158( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                    UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model );
s32  func_80180C04( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                    UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model );

#endif /* CDEF03_D4_H */
