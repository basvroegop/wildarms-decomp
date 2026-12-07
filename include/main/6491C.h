// 6491C.h -- what 6491C.c defines

#ifndef MAIN_6491C_H
#define MAIN_6491C_H

#include "common.h"
#include "main/btl_local.h"

// this unit's .data (still asm): the battle state handlers, by ctx->unk_2 (62670's, and 5BA18's
// func_80073150 first)
extern s32 (*D_800C8FD0[21])( UnkCtx_80071C48 *ctx );

// the bodies of the TMD packets func_80077180 draws, after their header word
// (UnkTmdHdr_8006C864); the member names are those of the PsyQ libgs TMD_P_TNF3 and TMD_P_NF3
typedef struct {
    u_char  tu0, tv0;
    u_short clut;
    u_char  tu1, tv1;
    u_short tpage;
    u_char  tu2, tv2;
    u_short p;
    u_char  r0, g0, b0, p0;
    u_short v0, v1;
    u_short v2, p1;
} UnkTmdTNF3_80077180;                  /* mode 0x25: textured, flat, not lit */

typedef struct {
    u_char  r0, g0, b0, code;
    u_short v0, v1;
    u_short v2, p;
} UnkTmdNF3_80077180;                   /* mode 0x21: flat, not lit */

//
// 6491C.c
//
s32  func_8007553C( s32 state, UnkCtx_80071C48 *ctx );
void func_80075704( s32 id, UnkCtx_80071C48 *ctx );
void func_80075D00( UnkObj_8008E14C *obj, s32 idx, s32 flags, UnkAnim_80075704 *anim );
void func_80075F38( UnkObj_8008E14C *obj, s32 idx, s32 flags, s16 *data );
void func_80076104( UnkObj_8008E14C *obj, s32 idx, s32 flags );   // empty: command 9
void func_8007610C( UnkObj_8008E14C *obj, s32 idx );
// a D_800D2C60 record's model (its unk_50): its quads, in two passes (func_800784E4)
void func_800761D4( UnkMdl_800761D4 *mdl, s32 buf, s32 pass, s32 flags );
void func_80076714( unk800E1140_t *dst, UnkMdl_800761D4 *mdl, u_long *ot, s32 buf, s32 layer );
void func_80076908( UnkTex_8006C95C *tex, s32 id, u_long *ot, s32 flag, u8 *normals, MATRIX *work,
                    MATRIX *base, s32 flags );
void func_80076B88( UnkTex_8006C95C *tex, s32 id, u_long *ot, s32 flag, VECTOR *out,
                    unk8012CD38_t *view );
void func_80077180( UnkModel_800789BC *rec, POLY_FT3 **ft3, POLY_F3 **f3, u_long *ot, s32 layer );
void func_800776F0( UnkPart_80078DB0 *part, LINE_G2 **cursor, UnkPartData_80078DB0 *data,
                    u_long *ot, MATRIX *m );     // draws part's lines
s32  func_80077A98( UnkCtx_80071C48 *ctx );     // runs the models' animations
void func_8007790C( UnkCtx_80071C48 *ctx, SVECTOR *v, VECTOR *out, SVECTOR *rot );
// the battle's draw functions (func_80069128): main()'s OTs, the buffer and the camera of
// func_8007790C
void func_80077D08( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out );
void func_80078280( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out );
void func_800784E4( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out );
void func_800787E0( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out );
void func_80078B18( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out );
void func_80076DF0( UnkTex_8006C95C *tex );
void func_80076F40( UnkCtx_80071C48 *ctx, UnkTex_8006C95C *tex, u_long **ot, s32 buf, VECTOR *pos );
void func_800789BC( UnkModel_800789BC *rec, s32 id );
void func_80078A7C( s32 idx, s32 id );
void func_80078AC0( s32 idx, s32 id, s32 flags );
void func_80078D84( void );
UnkPart_80078DB0 *func_80078DB0( s32 idx, s16 count, u8 flags, s16 arg3 );

// this unit's .data (still asm): the argument sizes of the model script's commands 1 and 10, in
// halfwords, by bits 5-7 of their second byte (func_80075704)
extern u32 D_800C9024[8];
extern u32 D_800C9044[8];
// this unit's .data (still asm): per background of D_800C8BCC, whether models draw into the
// first OT (func_80076F40)
extern u8 D_800C9064[67];

// read only by this unit's C so far (owners open: .sbss commons)
extern s32 D_800D2EB0;              // D_800D2CEC records the parts use

#endif /* MAIN_6491C_H */
