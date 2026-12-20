// AC.h -- what cdef02's AC.c defines (BIN\CDEF.BIN entry 2; placeholder unit name, R7)

#ifndef CDEF02_AC_H
#define CDEF02_AC_H

#define BTL_OVERLAY             // this overlay declares its own functions (btl_local.h)

#include "common.h"
#include "main/main.h"

// min and max in the form the bytes show (func_8017D7F0: a < b ? a : b; cdef03's D4.h has the
// other form)
#define MIN( a, b )             ( ( a ) < ( b ) ? ( a ) : ( b ) )
#define MAX( a, b )             ( ( a ) > ( b ) ? ( a ) : ( b ) )

// .data (still assembly: asm/cdef02/data/4AFC.data.s)
extern UnkSpawn_8017C070    D_80180B7C;     // the spawn record
extern CVECTOR              D_80180B20;     // a colour, (0x40, 0x40, 0x40) (func_8017CC44)
extern MATRIX               D_80180AFC;     // the colour matrix (func_8017C608)
extern CVECTOR              D_80180B1C;     // the unit object's colour of func_8017DCDC
extern SVECTOR              D_80180B24;     // func_8017C680
extern SVECTOR              D_80180B2C;
extern SVECTOR              D_80180B34;     // func_8017C6C0
extern SVECTOR              D_80180B3C;
extern s32                  D_80180B44;     // func_8017C700
extern s32                  D_80180B48;
extern s32                  D_80180B4C;
extern s32                  D_80180B50;
extern s32                  D_80180B54;
extern s32                  D_80180B58;
extern s32                  D_80180B5C;     // a frame counter (func_8017E5C8)
extern s32                  D_80180BA0;     // frames run (func_8017F7E0)

void func_8017C608( s32 r, s32 g, s32 b );
void func_8017C680( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C6C0( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C700( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5 );
void func_8017C910( btlMove_t *move );
void func_8017C74C( btlEffectEntry_t *entry, UnkModel_800789BC *model, s32 rx, s32 ry, s32 rz );
s32  func_8017D2C8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_8017D5FC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CDE4( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_8017C0AC( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
s32  func_8017D554( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017CA10( btlCtx_t *ctx, btlUnit_t *unit, s32 arg2, s32 flags );
void func_8017CAAC( btlCtx_t *ctx, void *who, s32 arg2, s32 arg3, s32 flags );
void func_8017CB80( btlCtx_t *ctx, VECTOR *pos, s32 kind, s32 arg3, s32 arg4, s32 arg5,
                    s32 flags );
s32  func_8017CFC8( btlCtx_t *ctx, btlUnit_t *unit, btlUnit_t *target );
void func_8017D7F0( btlCtx_t *ctx, btlEffect_t *rec );
void func_8017D674( btlEffectEntry_t *entry, VECTOR pos, s32 mode );
s32  func_8017E8B8( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                    btlEffectEntry_t *entry, UnkModel_800789BC *model );
s32  func_8017E9D0( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                    btlEffectEntry_t *entry, UnkModel_800789BC *model );
void func_8017EDCC( btlEffect_t *rec, s32 i, btlEffectEntry_t *entry,
                    UnkModel_800789BC *model );
s32  func_8017EF64( btlCtx_t *ctx, btlEffect_t *rec, s32 i,
                    btlEffectEntry_t *entry, UnkModel_800789BC *model );
void func_8017F198( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    UnkModel_800789BC *model );
void func_8017F718( btlEffect_t *rec, s32 arg1, btlEffectEntry_t *entry,
                    UnkModel_800789BC *model );

#endif /* CDEF02_AC_H */
