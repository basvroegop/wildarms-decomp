// 8C.h -- what cdef01's 8C.c defines (BIN\CDEF.BIN entry 1; placeholder unit name, R7)

#ifndef CDEF01_8C_H
#define CDEF01_8C_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// min and max in the form the bytes show (func_8017D7F0: a < b ? a : b; cdef03's D4.h has the
// other form)
#define MIN( a, b )             ( ( a ) < ( b ) ? ( a ) : ( b ) )
#define MAX( a, b )             ( ( a ) > ( b ) ? ( a ) : ( b ) )

// .data (still assembly: asm/cdef01/data/4C68.data.s)
extern MATRIX               D_80180C68;     // the colour matrix (func_8017C5B4)
extern CVECTOR              D_80180C88;     // the unit objects' colour of func_80180698
extern CVECTOR              D_80180C8C;     // the unit object's colour of func_8017DBC8
extern CVECTOR              D_80180C90;     // the light colour of func_8017F90C
extern SVECTOR              D_80180C94;     // func_8017C62C
extern SVECTOR              D_80180C9C;
extern SVECTOR              D_80180CA4;     // func_8017C66C
extern SVECTOR              D_80180CAC;
extern s32                  D_80180CB4;     // func_8017C6AC
extern s32                  D_80180CB8;
extern s32                  D_80180CBC;
extern s32                  D_80180CC0;
extern s32                  D_80180CC4;
extern s32                  D_80180CC8;
extern UnkSpawn_8017C070    D_80180CE8;     // the spawn record
extern s32                  D_80180D0C;     // frames run (func_8017F084)
extern s32                  D_80180D10;     // restarts so far (func_8017E3CC)

void func_8017C5B4( s32 r, s32 g, s32 b );
void func_8017C62C( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C66C( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C6AC( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C6F8( UnkMove_8006C250 *move );
void func_8017CDC0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
void func_8017D1D8( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz );
void func_8017D39C( UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz );
void func_8017D178( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017C08C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
// who: a unit, or two VECTORs (from, to) when flags has 0x1000000
void func_8017C7F8( UnkCtx_80071C48 *ctx, void *who, s32 arg2, s32 flags );
void func_8017C8C8( UnkCtx_80071C48 *ctx, void *who, s32 flags, s32 arg3, s32 arg4 );
void func_8017CC50( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_80180490( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target );
s32  func_8017C99C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, VECTOR *pos, s32 arg3, s32 arg4,
                    s32 arg5, s32 arg6, s32 flags );
void func_8017D6DC( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec );
s32  func_8017E80C( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                    UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model );
s32  func_8017ECC4( UnkCtx_80071C48 *ctx, UnkEffect_800877E8 *rec, s32 i,
                    UnkEffectEntry_80087A74 *entry, UnkModel_800789BC *model );
void func_8017D560( UnkEffectEntry_80087A74 *entry, VECTOR pos, s32 mode );

#endif /* CDEF01_8C_H */
