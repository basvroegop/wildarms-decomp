// 5BA18.h -- what 5BA18.c defines: the battle unit and group helpers

#ifndef MAIN_5BA18_H
#define MAIN_5BA18_H

#include "common.h"
#include "main/btl_local.h"

// a TMD primitive packet as func_8006C864 walks it: a header word, then a body whose size the
// mode gives
typedef struct {
    u_char  olen;
    u_char  ilen;
    u_char  flag;
    u_char  mode;               /* 0x34: a lit, gouraud, textured triangle */
} UnkTmdHdr_8006C864;

// the body of a mode 0x34 packet (the fields of libgs's TMD_P_TG3 after its header word)
typedef struct {
    u_char  tu0, tv0;
    u_short clut;
    u_char  tu1, tv1;
    u_short tpage;
    u_char  tu2, tv2;
    u_short p;
    u_short n0, v0;
    u_short n1, v1;
    u_short n2, v2;
} UnkTmdTG3_8006C864;

//
// 5BA18.c
//
// RULE-EXCEPTION: R25, func_8006C6A0 (the angle from 1 to 0) is defined s16 here but has no
// declaration: 6824C uses its result without sign-extending it, as an undeclared (int) call
s16  func_8006C7B8( s32 z0, s32 x0, s32 z1, s32 x1 );  // minus func_8006C6A0
void func_8006C638( s32 mode );     // DrawSync, then D_800D3024 = mode
void func_8006C864( UnkTmd_800789BC *tmd, u_short x, u_long y, u_short cx, u_short cy );
void func_8006CDCC( u_long *ot, u_long *end );     // skips the empty entries of a reverse OT
void func_8006C95C( UnkTex_8006C95C *tex, s32 tx, s32 ty, s32 cx, s32 cy, s32 tp );
void func_8006CBB8( UnkTex_8006C95C *tex, u16 tx, u16 ty, s32 cx, s32 cy, s32 tp );
void func_8006CE70( unk8012CD38_t *view );          // zero rotation and translation, unit scale
void func_8006CE9C( UnkMove_8006C250 *move );
void func_8006CED0( UnkObj_8008E14C *obj, UnkUnit_80071C48 *unit );    // unk_4C.. = unk_168
void func_8006CEF4( VECTOR *pos, VECTOR *add );     // pos += add << 8
void func_8006CF9C( UnkMove_8006C250 *move, unk8012CD38_t *view );   // translation = unk_2C / 256
s32  func_8006CF34( UnkMove_8006C250 *move, VECTOR *pos );   // unk_2C = pos << 8; implicit int
s32  func_8006CF68( UnkMove_8006C250 *move, VECTOR *pos );   // unk_1C = pos << 8; implicit int
s32  func_8006CFF4( UnkMove_8006C250 *move );        // its length in x and z
void func_8006D090( UnkMove_8006C250 *move, s32 scale );
void func_8006D158( UnkMove_8006C250 *move, s32 dist );
void func_8006D1CC( SVECTOR *angle, VECTOR *pos, s32 x, s32 y, s32 z );
void func_8006D258( s32 arg0, s32 id, UnkCtx_80071C48 *ctx );
void func_8006D290( s32 arg0, UnkCtx_80071C48 *ctx );
void func_8006D32C( s32 arg0, UnkCtx_80071C48 *ctx );
void func_8006D420( UnkCtx_80071C48 *ctx );
s32  func_8006D714( UnkUnit_80071C48 *unit );
void func_8006D744( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8006D7B4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8006D880( UnkCtx_80071C48 *ctx, s32 slot );
void func_8006D938( UnkCtx_80071C48 *ctx );
void func_8006DA24( UnkCtx_80071C48 *ctx, s32 slot );
void func_8006DAB8( UnkCtx_80071C48 *ctx );
s32  func_8006DB40( UnkCtx_80071C48 *ctx, s32 idx, UnkEffect_800877E8 *rec, s32 entry );  // 0xFF: none
s32  func_8006DBF8( UnkCtx_80071C48 *ctx, s32 idx, UnkEffect_800877E8 *rec, s32 entry );  // 0xFF: none
void func_8006DCA0( UnkCtx_80071C48 *ctx, s32 id, s32 arg2, s32 arg3 );
void func_8006DCEC( UnkCtx_80071C48 *ctx, s32 id, s32 arg2 );
void func_8006DEFC( s16 arg0, s16 arg1 );
void func_8006DD40( u_long *ot, s32 abr );           // a DR_MODE with semi-transparency abr
void func_8006DDBC( menuWindow_t *win, s32 group, s32 slot, s32 i );
void func_8006DE08( menuWindow_t *win, s32 group, s32 slot );
void func_8006DEA4( menuWindow_t *win, s32 group, s32 slot );
s32  func_8006DF14( void );          // the picture for D_800D2EC4
s32  func_8006E06C( UnkCtx_80071C48 *ctx );     // ctx is not read (func_80073150 passes it)
void func_8006E1AC( void );
s32  func_8006E36C( void );
s32  func_8006E3D0( UnkCtx_80071C48 *ctx, s32 mean );
s32  func_8006E84C( UnkCtx_80071C48 *ctx );
void func_8006E4D8( UnkCtx_80071C48 *ctx );
void func_800711E0( menuPanel_t *panel, u_long *ot, s32 buf ); // the party's status window
s32  func_800716BC( s32 value, s32 max );                // func_8004600C (33EE8)
s32  func_8006EB1C( void );                           // implicit int: $v0 live at the exit
s32  func_8006F0C4( UnkCtx_80071C48 *ctx );
void func_8006F100( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 cmd );  // unkCmd unk_0
s32  func_8006F330( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8006F3B4( UnkUnit_80071C48 *unit );                         // resets the command
void func_8006F464( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8006F638( UnkCtx_80071C48 *ctx, s32 group, s32 slot );     // takes the unit out
s32  func_8006F734( UnkUnit_80071C48 *unit );
s32  func_8006F780( UnkCtx_80071C48 *ctx );
s32  func_8006F804( UnkCtx_80071C48 *ctx, s32 group, s32 slot );
s32  func_8006F554( UnkCtx_80071C48 *ctx );
void func_8006F600( s32 group, s32 slot );           // appends to D_801179E8
void func_8006F880( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8006F900( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkMove_8006C250 *move,
                    s32 group, s32 slot );       // R36: falls off its end (implicit int)
s32  func_8006FF60( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 arg3 );
s32  func_8006FFB4( s32 id );
s32  func_80070088( UnkCtx_80071C48 *ctx, s32 mode );
void func_800700E4( UnkUnit_80071C48 *unit );
void func_8007012C( UnkUnit_80071C48 *unit );
void func_80070160( UnkUnit_80071C48 *unit );
void func_800701A8( UnkUnit_80071C48 *unit );
void func_800701DC( UnkUnit_80071C48 *unit, s32 arg1 );
void func_800703AC( UnkUnit_80071C48 *unit );
void func_80070404( UnkUnit_80071C48 *unit );
void func_8007054C( UnkUnit_80071C48 *unit, s32 arg1 );
s32  func_800705D0( u8 *bits, s32 bit );
void func_800707F4( UnkCtx_80071C48 *ctx, VECTOR *pos );
s32  func_800708E0( UnkCtx_80071C48 *ctx, s32 group, s32 slot, s32 kind );
s32  func_80070600( UnkUnit_80071C48 *unit, u8 *bits, s32 bit );    // sets bit; implicit int
void func_80070670( UnkUnit_80071C48 *unit, u8 *bits, s32 bit );    // clears bit in bits
s32  func_800706E0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot,
                   s32 sure );
s32  func_800709D0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot );
s32  func_80070B78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_80070FEC( UnkUnit_80071C48 *unit, s32 keep );
void func_800716DC( s32 arg0 );                     // the callee does not read arg0
void func_8007171C( s32 i, u8 arg1 );
s32  func_80071740( s32 arg0, s32 kind, s32 idx, s32 mode );
s32  func_80071864( s32 arg0, s32 arg1, s32 arg2, s32 arg3 );
void func_800718C8( UnkCtx_80071C48 *ctx, s32 arg1, s16 arg2 );
void func_800718E0( UnkObj_800A17F0 *obj, s32 arg1 );
s32  func_800718F0( UnkObj_800A17F0 *obj, s32 flags, s32 arg2, s32 arg3, s32 arg4, s32 scale );
void func_8007188C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
void func_8007197C( VECTOR *pos, UnkUnit_80071C48 *unit, s32 dy );   // from unk_178
void func_800719E8( VECTOR *pos, UnkUnit_80071C48 *unit, s32 dy );   // from unk_168
void func_80071A54( void );
// RULE-EXCEPTION: R25, no parameter list: the callee reads only the unit (arg0), nine callers
// (33EE8, 6824C, 6C9EC) pass the unit alone and 62670 passes (unit, group); no one prototype fits
UnkObj_8008E14C *func_80071AAC();
s32  func_80071AE8( UnkUnit_80071C48 *unit );      // unk_104 << 8
s32  func_80071AF4( UnkUnit_80071C48 *unit );      // unk_106 << 8
s32  func_80071B00( UnkUnit_80071C48 *unit );      // unk_108
s32  func_80071B0C( u8 i );
s32  func_80071B7C( u8 kind );
s32  func_80071BEC( UnkUnit_80071C48 *unit );      // unk_2
s16  func_80071BF8( UnkUnit_80071C48 *unit );      // unk_0 (the overlay callers sign-extend it)
s16  func_80071C04( UnkUnit_80071C48 *unit );      // unk_1D0 (the overlay callers sign-extend it)
s32  func_80071C10( UnkCtx_80071C48 *ctx, s32 group, s32 slot );    // the unit's unk_F1
UnkUnit_80071C48 *func_80071C48( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, s32 highest );
s32  func_80071E14( UnkCtx_80071C48 *ctx, UnkGroup_80071C48 *group );    // mean unk_C
UnkGroup_80071C48 *func_80071EAC( UnkCtx_80071C48 *ctx, s16 *group );
UnkUnit_80071C48 *func_80072048( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, u8 min );
s32  func_800721F0( UnkCtx_80071C48 *ctx, s16 value, u8 mask, s32 kind );   // counts units
s32  func_8007240C( UnkCtx_80071C48 *ctx, s32 group );
s32  func_80072438( UnkCtx_80071C48 *ctx, u8 arg1 );
s32  func_80072460( UnkCtx_80071C48 *ctx, s32 mask, s32 arg2 );
s32  func_80072488( UnkCtx_80071C48 *ctx, s16 group, u8 mask );
UnkUnit_80071C48 *func_800724FC( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, u8 mask );
UnkUnit_80071C48 *func_8007281C( UnkCtx_80071C48 *ctx, s16 *group, s16 *slot, s16 mode );
UnkUnit_80071C48 *func_800729F8( s32 id );
void func_80072A6C( UnkCtx_80071C48 *ctx, s32 slot, s32 which, s32 kind, s32 arg4, s32 arg5,
                    s32 group, s32 target, s32 arg8 );
void func_80072AF0( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 group, s32 slot );
void func_80072B28( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
void func_80072B5C( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6 );
void func_80072B9C( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                    s32 arg6, s32 arg7 );
void func_80072BE0( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2, s32 arg3 );
void func_80072C18( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 );
s32  func_80072C58( UnkCtx_80071C48 *ctx );
UnkUnit_80071C48 *func_80072D1C( UnkCtx_80071C48 *ctx, s16 group, s16 *slot );
s32  func_80072E98( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s16  func_80073064( UnkUnit_80071C48 *unit, s16 bit );
s32  func_800730C0( UnkCtx_80071C48 *ctx );
s32  func_80073150( UnkCtx_80071C48 *ctx );     // battle state handler 0 (6491C's D_800C8FD0)
// func_80071184: ctx->unk_6EE4's unk_78 = unk_98, unk_B8 = unk_BC
void func_80071184( UnkCtx_80071C48 *ctx );
void func_8007001C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit );
s32  func_8006FC2C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 group, s32 slot,
                    VECTOR *pos );     // R36: falls off its end (implicit int)
UnkMove_8006C250 *func_80071A8C( UnkUnit_80071C48 *unit );     // &unit->unk_194
VECTOR           *func_80071A94( UnkUnit_80071C48 *unit );     // &unit->unk_168
VECTOR           *func_80071A9C( UnkUnit_80071C48 *unit );     // &unit->unk_158
VECTOR           *func_80071AA4( UnkUnit_80071C48 *unit );     // &unit->unk_178

//
// this unit's .data (still assembly)
//
extern s32 D_800C8E04[5];               // per VSync mode of D_800D3024: the battle's frame step
                                        // (func_8006C638 puts it in ctx->unk_7520)
extern UnkEntry_8001C8D8 **D_800C8FAC[6];  // per kind, the entry lists by index (func_80071740)
extern s32 D_800C8E18[6];               // level differences: func_8006E4D8 takes the first above
extern s32 D_800C8E30[7];               // added to the rank, by that difference
extern s32 D_800C8E4C[5];               // percent chance per rank (func_8006E4D8)
extern s32 D_800C8E60[10];              // speed differences: func_8006EB1C takes the first above
extern s32 D_800C8E88[11];              // percent chance of a swap, by that difference
extern u8  D_800C8EB4[5][16];           // a row of D_800C8F08 per unit unk_DE[8], 16 to draw
extern u8  D_800C8F04[4];               // entries used in each row of D_800C8F08
extern u8  D_800C8F08[4][20];           // command ids (func_8006F100)
extern s16 D_800C8F58[3][7];            // state bits per kind of func_800708E0, -1 ends
extern s32 D_800C8F84[5];               // percent chance per unk_DE[8] (func_800709D0)
extern s16 D_800C8F98[3][3];            // x of each slot of the status window, per party size - 1

//
// this unit's .sdata (still assembly: the 12 zero bytes after the strings have no known user)
//
extern char D_800D2854[];               // "%8s"
extern char D_800D2858[];               // "%4d"

//
// this unit's .sbss (a tentative definition in 5BA18.c)
//
extern u8  D_800D2A50;                  // func_800711E0's frame counter (bit 0 blinks)

//
// read only by this unit's C so far (owners open: .sbss commons)
//
extern s16 D_800D2EA8;
extern s32 D_800D2D60;                  // .sbss: func_80071740's last entry index (mode 2)
extern s16 D_800D2EB6;
extern u8  D_80114CFC[4];               // .bss commons: set by func_8007171C, the next object
extern u8  D_80114D00[4];               // after D_80114CD0; 0x40 when D_80114CFC is set

#endif /* MAIN_5BA18_H */
