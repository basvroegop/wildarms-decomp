// 5BA18.h -- what 5BA18.c defines: the battle unit and group helpers

#ifndef MAIN_5BA18_H
#define MAIN_5BA18_H

#include "common.h"
#include "main/btl_local.h"

//
// 5BA18.c
//
s32  func_8006C6A0( s32 z0, s32 x0, s32 z1, s32 x1 );  // the angle from 0 to 1
void func_8006C95C( UnkTex_8006C95C *tex, u16 tx, u16 ty, s32 cx, s32 cy, s32 arg5 );
void func_8006CE70( unk8012CD38_t *view );          // zero rotation and translation, unit scale
void func_8006CEF4( UnkVec_8006C250 *pos, UnkVec_8006C250 *add );     // pos += add << 8
void func_8006CF9C( UnkMove_8006C250 *move, unk8012CD38_t *view );   // translation = unk_2C / 256
void func_8006CF34( UnkMove_8006C250 *move, UnkVec_8006C250 *pos );   // unk_2C = pos << 8
void func_8006CF68( UnkMove_8006C250 *move, UnkVec_8006C250 *pos );   // unk_1C = pos << 8
void func_8006D158( UnkMove_8006C250 *move, s32 arg1 );
void func_8006D258( s32 arg0, s32 id, UnkCtx_80071C48 *ctx );
void func_8006D290( s32 arg0, UnkCtx_80071C48 *ctx );
void func_8006D420( UnkCtx_80071C48 *ctx );
void func_8006D880( UnkCtx_80071C48 *ctx, s32 slot );
void func_8006D938( UnkCtx_80071C48 *ctx );
void func_8006DAB8( void );
s32  func_8006DBF8( UnkCtx_80071C48 *ctx, s32 idx, UnkEffect_800877E8 *rec, s32 entry );  // 0xFF: none
void func_8006DCA0( UnkCtx_80071C48 *ctx, s16 arg1, s32 arg2, s32 arg3 );
void func_8006DCEC( UnkCtx_80071C48 *ctx, s16 arg1, s32 arg2 );
s32  func_8006E36C( void );
s32  func_8006E84C( UnkCtx_80071C48 *ctx );
void func_8006EB1C( void );
s32  func_8006F0C4( UnkCtx_80071C48 *ctx );
void func_8006F100( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 cmd );  // unkCmd unk_0
void func_8006F330( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8006F464( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8006F638( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
s32  func_8006F734( UnkUnit_80071C48 *unit );
s32  func_8006F804( UnkCtx_80071C48 *ctx, s32 arg1, s32 id );
void func_8006F600( s32 group, s32 slot );           // appends to D_801179E8
void func_8006F880( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8006F900( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkMove_8006C250 *move,
                    s32 group, s32 slot );
s32  func_8006FF60( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 arg3 );
void func_8007012C( UnkUnit_80071C48 *unit );
void func_800701DC( UnkUnit_80071C48 *unit, s32 arg1 );
s32  func_800705D0( u8 *bits, s32 bit );
void func_80070600( UnkUnit_80071C48 *unit, u8 *bits, s32 bit );    // sets bit in bits
void func_80070670( UnkUnit_80071C48 *unit, u8 *bits, s32 bit );    // clears bit in bits
s32  func_800706E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot,
                   s32 arg4 );
void func_800709D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot );
s32  func_80070B78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_800716DC( s32 arg0 );
void func_800718F0( UnkObj_800A17F0 *obj, s32 flags, s32 arg2, s32 arg3, s32 arg4, s32 scale );
void func_8007188C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007197C( UnkVec_8006C250 *pos, UnkUnit_80071C48 *unit, s32 dy );   // from unk_178
void func_800719E8( UnkVec_8006C250 *pos, UnkUnit_80071C48 *unit, s32 dy );   // from unk_168
void func_80071A54( void );
UnkObj_8008E14C *func_80071AAC( UnkUnit_80071C48 *unit, UnkGroup_80071C48 *group );
s32  func_80071B7C( u8 kind );
UnkUnit_80071C48 *func_80071C48( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, s32 arg3 );
void func_80071EAC( UnkCtx_80071C48 *ctx, s16 *group );
s32  func_80072048( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, u8 arg3 );
s32  func_80072438( UnkCtx_80071C48 *ctx, u8 arg1 );
s32  func_80072460( UnkCtx_80071C48 *ctx, s32 mask, s32 arg2 );
s32  func_80072488( UnkCtx_80071C48 *ctx, s16 group, u8 mask );
s32  func_800724FC( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, u8 mask );
s32  func_8007281C( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, s32 mask );
UnkUnit_80071C48 *func_800729F8( s32 id );
void func_80072AF0( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s16 group, s16 slot );
void func_80072B28( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
void func_80072B5C( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6 );
void func_80072BE0( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3 );
void func_80072C18( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
s32  func_80072C58( void );
void func_80072D1C( UnkCtx_80071C48 *ctx, s16 group, s16 *slot );
s32  func_80072E98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s16  func_80073064( UnkUnit_80071C48 *unit, s16 bit );
s32  func_800730C0( UnkCtx_80071C48 *ctx );
void func_8007001C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8006FC2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot,
                    UnkVec_8006C250 *pos );
UnkMove_8006C250 *func_80071A8C( UnkUnit_80071C48 *unit );     // &unit->unk_194
UnkVec_8006C250  *func_80071A94( UnkUnit_80071C48 *unit );     // &unit->unk_168

#endif /* MAIN_5BA18_H */
