// 6491C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

s16 D_800D2E68;                     /* .sbss common: this unit reaches it through $gp */

/*
================
func_8007553C

Runs battle state handler state of D_800C8FD0, then moves the view of every party unit and of
every unit in the groups in use along with the unit (func_8006CF9C)
================
*/
s32 func_8007553C( s32 state, UnkCtx_80071C48 *ctx )
{
    UnkGroup_80071C48   *group;
    UnkUnit_80071C48    *unit;
    s32                 i;
    s32                 j;

    D_800C8FD0[state]( ctx );
    for ( i = 0; i < D_800D2E68; i++ ) {
        unit = &ctx->unk_25E8->unk_1C[D_80134BD8.unk_0[i]];
        func_8006CF9C( &unit->unk_194, &D_800D2C3C[unit->unk_1D0].unk_0 );
    }
    for ( i = 0; i < ctx->unk_50; i++ ) {
        group = &ctx->unk_64[ctx->unk_54[i]];
        for ( j = 0; j < group->unk_A; j++ ) {
            unit = &group->unk_1C[group->unk_C[j]];
            func_8006CF9C( &unit->unk_194, &D_800D2C3C[unit->unk_1D0].unk_0 );
        }
    }
    return 0;
}

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80075704);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80075D00);

#ifdef NON_MATCHING
// NON_MATCHING: exact (checked) with the part array of UnkObj_8008E14C (header request:
// UnkBone_8007610C unk_B8[32] in place of unk_88[0x30..0x9BC]).
/*
================
func_80075F38

Sets part idx of obj's model from data by flags (0x10: add to it instead): 0x20 its rotation,
0x40 its scale (multiplied, 4096 = 1), 0x80 its translation, three halfwords each
================
*/
void func_80075F38( UnkObj_8008E14C *obj, s32 idx, s32 flags, s16 *data )
{
    if ( flags & 0x10 ) {
        obj->unk_B8[idx].unk_2 = 2;
        if ( flags & 0x20 ) {
            obj->unk_B8[idx].unk_4.vx += data[0];
            obj->unk_B8[idx].unk_4.vy += data[1];
            obj->unk_B8[idx].unk_4.vz += data[2];
            data += 3;
        }
        if ( flags & 0x40 ) {
            obj->unk_B8[idx].unk_14.vx = obj->unk_B8[idx].unk_14.vx * data[0] >> 12;
            obj->unk_B8[idx].unk_14.vy = obj->unk_B8[idx].unk_14.vy * data[1] >> 12;
            obj->unk_B8[idx].unk_14.vz = obj->unk_B8[idx].unk_14.vz * data[2] >> 12;
            data += 3;
        }
        if ( flags & 0x80 ) {
            obj->unk_B8[idx].unk_1C.vx += data[0];
            obj->unk_B8[idx].unk_1C.vy += data[1];
            obj->unk_B8[idx].unk_1C.vz += data[2];
        }
    } else {
        obj->unk_B8[idx].unk_2 = 1;
        if ( flags & 0x20 ) {
            obj->unk_B8[idx].unk_4.vx = data[0];
            obj->unk_B8[idx].unk_4.vy = data[1];
            obj->unk_B8[idx].unk_4.vz = data[2];
            data += 3;
        }
        if ( flags & 0x40 ) {
            obj->unk_B8[idx].unk_14.vx = data[0];
            obj->unk_B8[idx].unk_14.vy = data[1];
            obj->unk_B8[idx].unk_14.vz = data[2];
            data += 3;
        }
        if ( flags & 0x80 ) {
            obj->unk_B8[idx].unk_1C.vx = data[0];
            obj->unk_B8[idx].unk_1C.vy = data[1];
            obj->unk_B8[idx].unk_1C.vz = data[2];
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80075F38);
#endif

/*
================
func_80076104

Empty: command 9 of func_80075704's model script lands here
================
*/
void func_80076104( void )
{
}

#ifdef NON_MATCHING
// NON_MATCHING: exact (checked) with the part array of UnkObj_8008E14C (see
// func_80075F38).
/*
================
func_8007610C

Composes the matrix of part idx with its parent's, the parent's first when it is still to do
================
*/
void func_8007610C( UnkObj_8008E14C *obj, s32 idx )
{
    s32 parent;

    parent = obj->unk_B8[idx].unk_1;
    if ( parent != 0 ) {
        if ( obj->unk_B8[parent].unk_2 ) {
            func_8007610C( obj, parent );
        }
        CompMatrix( &obj->unk_B8[parent].unk_2C, &obj->unk_B8[idx].unk_2C,
                    &obj->unk_B8[idx].unk_2C );
    }
    obj->unk_B8[idx].unk_2 = 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6491C", func_8007610C);
#endif

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800761D4);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076714);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076908);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076B88);

#ifdef NON_MATCHING
// NON_MATCHING: the group walk is exact; loop wall in the record loop: retail keeps two
// pointers, to unk_40[0] and unk_40[2] (unk_40[1] at -4), stepped by 0x4C held in a register;
// here GCC keeps one record pointer. Tried: rec++ and rec[i].
/*
================
func_80076DF0

Marks (bit 15 of its first vertex offset) every record of the first block of each group of tex's
model whose three vertices all lie at a height of -10 or more
================
*/
void func_80076DF0( UnkTex_8006C95C *tex )
{
    UnkTexFT3_8006C95C  *rec;
    SVECTOR             *v[3];
    u32                 g;
    s32                 i;

    tex->unk_C = (u_long *)( tex->unk_0 + 0xC );
    tex->unk_2A = *tex->unk_C;
    tex->unk_C++;
    for ( g = 0; g < tex->unk_2A; g++ ) {
        tex->unk_28 = *tex->unk_C;
        tex->unk_C++;
        tex->unk_10 = (UnkTexHdr_8006C95C *)( tex->unk_0 + *tex->unk_C );
        tex->unk_C++;
        rec = (UnkTexFT3_8006C95C *)( tex->unk_10 + 1 );
        for ( i = 0; i < tex->unk_10->unk_0; i++ ) {
            v[0] = (SVECTOR *)( tex->unk_4 + ( rec[i].unk_40[0] & 0x7FFF ) );
            v[1] = (SVECTOR *)( tex->unk_4 + ( rec[i].unk_40[1] & 0x7FFF ) );
            v[2] = (SVECTOR *)( tex->unk_4 + ( rec[i].unk_40[2] & 0x7FFF ) );
            if ( v[0]->vy >= -10 && v[1]->vy >= -10 && v[2]->vy >= -10 ) {
                rec[i].unk_40[0] |= 0x8000;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076DF0);
#endif

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076F40);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800770C4);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80077180);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800776F0);

#ifdef NON_MATCHING
// NON_MATCHING: exact (checked) once ctx->unk_70C8 and unk_70E8 are MATRIX and unk_7550 an
// SVECTOR (header request; the lwl/lwr copy is SVECTOR's 2-byte alignment) and with an unused
// MATRIX local: retail's frame has an untouched 0x20-byte area (deferred: unused stack areas).
/*
================
func_8007790C

Sets the GTE up for the camera of ctx->unk_7024 (move 0 looking at move 1): offset and screen
from ctx->unk_7514, rot the turn towards move 1, out its offset turned by it, then ctx->unk_70C8
the camera's rotation and ctx->unk_70E8 that times the turn of ctx->unk_7550; v is scratch
================
*/
void func_8007790C( UnkCtx_80071C48 *ctx, SVECTOR *v, VECTOR *out, SVECTOR *rot )
{
    MATRIX m;

    SetGeomOffset( ctx->unk_7514, ctx->unk_7518 );
    SetGeomScreen( ctx->unk_751C );
    rot->vx = 0;
    rot->vy = -ratan2( ctx->unk_7084.unk_2C.unk_0 - ctx->unk_7048.unk_2C.unk_0,
                       ctx->unk_7084.unk_2C.unk_8 - ctx->unk_7048.unk_2C.unk_8 ) & 0xFFF;
    rot->vz = 0;
    RotMatrix( rot, &m );
    SetRotMatrix( &m );
    v->vx = ctx->unk_7084.unk_2C.unk_0 - ctx->unk_7048.unk_2C.unk_0;
    v->vy = ctx->unk_7084.unk_2C.unk_4 - ctx->unk_7048.unk_2C.unk_4;
    v->vz = ctx->unk_7084.unk_2C.unk_8 - ctx->unk_7048.unk_2C.unk_8;
    ApplyRotMatrix( v, out );
    rot->vx = ( 0x400 - ratan2( out->vz, ctx->unk_7084.unk_2C.unk_4 - ctx->unk_7048.unk_2C.unk_4 ) )
              & 0xFFF;
    ctx->unk_70C0.vx = rot->vx;
    ctx->unk_70C0.vy = rot->vy;
    *v = ctx->unk_70C0;
    v->vz = 0;
    RotMatrix( v, &ctx->unk_70C8 );
    *v = ctx->unk_7550;
    v->vz = ctx->unk_70C0.vz;
    RotMatrix( v, &ctx->unk_70E8 );
    MulMatrix2( &ctx->unk_70E8, &ctx->unk_70C8 );
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6491C", func_8007790C);
#endif

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80077A98);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80077D08);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80078280);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800784E4);

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800787E0);

/*
================
func_800789BC

Opens model id for rec: ids below 64 are kind 6 from 9, the others kind 1 from 2
================
*/
void func_800789BC( UnkModel_800789BC *rec, s32 id )
{
    UnkTmd_800789BC *tmd;
    u_long          *top;

    tmd = &rec->unk_54;
    if ( id >= 64 ) {
        rec->unk_54.unk_0 = func_8006760C( 1, id - 62 );
    } else {
        rec->unk_54.unk_0 = func_8006760C( 6, id + 9 );
    }
    top = tmd->unk_0 + 3;
    tmd->unk_4 = (u_long)top;
    tmd->unk_8 = top;
    tmd->unk_C = tmd->unk_4 + top[0];
    tmd->unk_10 = tmd->unk_4 + tmd->unk_8[2];
    tmd->unk_14 = tmd->unk_4 + tmd->unk_8[4];
    rec->unk_3 = id;
}

/*
================
func_80078A7C
================
*/
void func_80078A7C( s32 idx, s32 id )
{
    UnkModel_800789BC *rec;

    rec = &D_800D2C54[idx];
    func_800789BC( rec, id );
    rec->unk_1 = 0;
}

/*
================
func_80078AC0

func_80078A7C, but sets unk_1 to flags unless they are negative
================
*/
void func_80078AC0( s32 idx, s32 id, s32 flags )
{
    UnkModel_800789BC *rec;

    rec = &D_800D2C54[idx];
    func_800789BC( rec, id );
    if ( flags >= 0 ) {
        rec->unk_1 = flags;
    }
}

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80078B18);

/*
================
func_80078D84

Frees the 16 parts and their D_800D2CEC records
================
*/
void func_80078D84( void )
{
    UnkPart_80078DB0    *part;
    s32                 i;

    part = D_800D2C44;
    for ( i = 0; i < 16; i++ ) {
        part->unk_0 = 0;
        part++;
    }
    D_800D2EB0 = 0;
}

/*
================
func_80078DB0

Sets up part idx with count records of D_800D2CEC, taken after the ones in use
================
*/
UnkPart_80078DB0 *func_80078DB0( s32 idx, s16 count, u8 flags, s16 arg3 )
{
    UnkPart_80078DB0 *part;

    part = &D_800D2C44[idx];
    part->unk_0 = 1;
    part->unk_1 = flags;
    func_8006CE70( &part->unk_4 );
    part->unk_52 = count;
    part->unk_2 = arg3;
    part->unk_50 = D_800D2EB0;
    D_800D2EB0 += count;
    part->unk_54 = &D_800D2CEC[part->unk_50];
    return part;
}
