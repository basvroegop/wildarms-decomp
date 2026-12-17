// 6491C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#define D_8012D790_AS_POINTER   /* decision I: see 13CAC.h */
#include "common.h"
#include "main/main.h"

#include <inline_c.h>

// BUG: the original compiled this unit against a pointer declaration of 13CAC's layer counts
// D_8012D790 (decision I): only the unreachable func_800770C4 reads it, as a pointer.
// RULE-EXCEPTION: R2, retail loads it as an s32 * and stores through it; no declaration shared
// with 13CAC gives those bytes (an array of pointers, struct or union: 13 words differ)
extern s32              *D_8012D790;    // RULE-EXCEPTION: R2, decision I (see above)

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
    for ( i = 0; i < ctx->unk_50.unk_0; i++ ) {
        group = &ctx->unk_50.unk_14[ctx->unk_50.unk_4[i]];
        for ( j = 0; j < group->unk_A; j++ ) {
            unit = &group->unk_1C[group->unk_C[j]];
            func_8006CF9C( &unit->unk_194, &D_800D2C3C[unit->unk_1D0].unk_0 );
        }
    }
    return 0;
}

/*
================
func_80075704

Runs the animation of model id for a frame (two with flag 0x8): loads animation unk_17 when it
changed, runs the frame's commands on the parts (1 and 10 set or add to their rotation, scale
and translation, 3 numbers a part, 4 sets its matrix, 8 its unk_3), builds the matrices of
parts 5 on, composes them with their parents' and copies them to ctx, then steps to the next
frame (flag 0x4: stop after the last, 0x1 done)
================
*/
void func_80075704( s32 id, UnkCtx_80071C48 *ctx )
{
    UnkObj_8008E14C     *obj;
    UnkAnim_80075704    *anim;
    SVECTOR             rot;
    VECTOR              scale;
    s32                 passes;
    s32                 pass;
    s32                 n;
    s32                 count;
    s32                 i;
    u32                 size;
    s32                 kind;
    s32                 part;
    s32                 parent;     // the command's s16 argument, as an int: retail loads it
                                    // with lh (an s16 local or a cast gives lhu)

    obj = &D_800D2C3C[id];
    anim = &obj->unk_A38;
    if ( obj->unk_A38.unk_17 != obj->unk_A38.unk_18 ) {
        obj->unk_A38.unk_18 = obj->unk_A38.unk_17;
        if ( id < 3 ) {
            func_80064DA8( (s32 *)func_8006760C( 2, obj->unk_A38.unk_17 + obj->unk_A38.unk_19 ),
                           ctx->unk_5D20[id], 0 );
            obj->unk_A38.unk_0 = ctx->unk_5D20[id];
        } else if ( id == 11 ) {
            obj->unk_A38.unk_0 =
                (u8 *)func_8006760C( 6, obj->unk_A38.unk_17 + obj->unk_A38.unk_19 );
        } else {
            obj->unk_A38.unk_0 =
                (u8 *)func_8006760C( 4, obj->unk_A38.unk_17 + obj->unk_A38.unk_19 );
        }
        anim->unk_14 = 0;
        anim->unk_16 = 0;
        anim->unk_4 = anim->unk_0 + 2;
        anim->unk_8 = anim->unk_4 + 4;
        anim->unk_10 = anim->unk_8 + 2;
        anim->unk_C &= 0xC;
    }
    if ( anim->unk_C & 0x1 ) {
        return;
    }
    passes = 1;
    if ( anim->unk_C & 0x8 ) {
        passes = 2;
    }
    for ( pass = 0; pass < passes; pass++ ) {
        n = 0;
        count = anim->unk_4[1];
        for ( i = 0; i < count; ) {
            kind = anim->unk_8[1] & 0xF;
            if ( kind == 1 ) {
                size = D_800C9024[anim->unk_8[1] >> 5];
            } else if ( kind == 10 ) {
                size = D_800C9044[anim->unk_8[1] >> 5];
            } else {
                size = anim->unk_8[1] >> 5;
                if ( kind == 9 ) {
                    size = 2;
                }
            }
            part = anim->unk_8[0];
            switch ( anim->unk_8[1] & 0xF ) {
            case 1:
                func_80075F38( obj, part, anim->unk_8[1], (s16 *)( anim->unk_8 + 2 ) );
                break;
            case 3:
                obj->unk_B8[part].unk_0 = n;
                n++;
                if ( anim->unk_16 < n ) {
                    anim->unk_16 = n;
                }
                if ( anim->unk_14 == 0 ) {
                    parent = *(s16 *)( anim->unk_8 + 2 );
                    obj->unk_B8[part].unk_1 = parent;
                }
                break;
            case 4:
                obj->unk_B8[part].unk_2C = *(MATRIX *)( anim->unk_8 + 2 );
                break;
            case 8:
                obj->unk_B8[part].unk_3 = ( anim->unk_8[1] >> 4 ) & 1;
                break;
            case 9:
                func_80076104( obj, part, anim->unk_8[1] );
                break;
            case 10:
                func_80075D00( obj, part, anim->unk_8[1], anim );
                break;
            }
            i++;
            anim->unk_8 += size * 2;
        }
        for ( i = 5; i < anim->unk_16 + 5; i++ ) {
            obj->unk_B8[i].unk_2 = 1;
            rot.vx = obj->unk_B8[i].unk_4.vx;
            rot.vy = obj->unk_B8[i].unk_4.vy;
            rot.vz = obj->unk_B8[i].unk_4.vz;
            RotMatrix( &rot, &obj->unk_B8[i].unk_2C );
            TransMatrix( &obj->unk_B8[i].unk_2C, &obj->unk_B8[i].unk_1C );
            scale.vx = obj->unk_B8[i].unk_14.vx;
            scale.vy = obj->unk_B8[i].unk_14.vy;
            scale.vz = obj->unk_B8[i].unk_14.vz;
            ScaleMatrix( &obj->unk_B8[i].unk_2C, &scale );
        }
        for ( i = 5; i < anim->unk_16 + 5; i++ ) {
            if ( obj->unk_B8[i].unk_2 && obj->unk_B8[i].unk_1 >= 5
                 && obj->unk_B8[i].unk_1 < anim->unk_16 + 5 ) {
                func_8007610C( obj, i );
            }
        }
        for ( i = 5; i < anim->unk_16 + 5; i++ ) {
            ctx->unk_2620[id][obj->unk_B8[i].unk_0] = obj->unk_B8[i].unk_2C;
            ctx->unk_5A20[id][obj->unk_B8[i].unk_0] = obj->unk_B8[i].unk_3;
        }
        if ( *(u16 *)( anim->unk_4 + 2 ) < *(u16 *)anim->unk_0 - 1 ) {
            anim->unk_4 += anim->unk_4[0] * 4;
            anim->unk_14++;
        } else {
            anim->unk_4 = anim->unk_0 + 2;
            anim->unk_14 = 0;
            if ( anim->unk_C & 0x4 ) {
                anim->unk_C |= 0x2;
            }
        }
        anim->unk_8 = anim->unk_4 + 4;
        if ( anim->unk_C & 0x2 ) {
            anim->unk_C |= 0x1;
        }
    }
}

/*
================
func_80075D00

func_80075F38 for command 10 of the model script at anim->unk_8: the three halfwords after the
command's first two bytes are offsets into anim's file of the rotation, scale and translation
================
*/
void func_80075D00( UnkObj_8008E14C *obj, s32 idx, s32 flags, UnkAnim_80075704 *anim )
{
    u16 *offs;
    s16 *data;

    offs = (u16 *)( anim->unk_8 + 2 );
    if ( flags & 0x10 ) {
        obj->unk_B8[idx].unk_2 = 2;
        if ( flags & 0x20 ) {
            data = (s16 *)( anim->unk_0 + *offs++ );
            obj->unk_B8[idx].unk_4.vx += data[0];
            obj->unk_B8[idx].unk_4.vy += data[1];
            obj->unk_B8[idx].unk_4.vz += data[2];
        }
        if ( flags & 0x40 ) {
            data = (s16 *)( anim->unk_0 + *offs++ );
            obj->unk_B8[idx].unk_14.vx = obj->unk_B8[idx].unk_14.vx * data[0] >> 12;
            obj->unk_B8[idx].unk_14.vy = obj->unk_B8[idx].unk_14.vy * data[1] >> 12;
            obj->unk_B8[idx].unk_14.vz = obj->unk_B8[idx].unk_14.vz * data[2] >> 12;
        }
        if ( flags & 0x80 ) {
            data = (s16 *)( anim->unk_0 + *offs );
            obj->unk_B8[idx].unk_1C.vx += data[0];
            obj->unk_B8[idx].unk_1C.vy += data[1];
            obj->unk_B8[idx].unk_1C.vz += data[2];
        }
    } else {
        obj->unk_B8[idx].unk_2 = 1;
        if ( flags & 0x20 ) {
            data = (s16 *)( anim->unk_0 + *offs++ );
            obj->unk_B8[idx].unk_4.vx = data[0];
            obj->unk_B8[idx].unk_4.vy = data[1];
            obj->unk_B8[idx].unk_4.vz = data[2];
        }
        if ( flags & 0x40 ) {
            data = (s16 *)( anim->unk_0 + *offs++ );
            obj->unk_B8[idx].unk_14.vx = data[0];
            obj->unk_B8[idx].unk_14.vy = data[1];
            obj->unk_B8[idx].unk_14.vz = data[2];
        }
        if ( flags & 0x80 ) {
            data = (s16 *)( anim->unk_0 + *offs );
            obj->unk_B8[idx].unk_1C.vx = data[0];
            obj->unk_B8[idx].unk_1C.vy = data[1];
            obj->unk_B8[idx].unk_1C.vz = data[2];
        }
    }
}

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

/*
================
func_80076104

Empty: command 9 of func_80075704's model script lands here
================
*/
void func_80076104( UnkObj_8008E14C *obj, s32 idx, s32 flags )
{
}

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

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_800761D4);
#ifdef NON_MATCHING
// NON_MATCHING: one instruction: retail has the constant 1 of "--mdl->unk_14 == 1" in a2 from
// the top of the tick block (filled into the delay slot of the D_800D2D78 test); here it is
// loaded at the compare. EU (cdk) holds it in a register too, so it is source: a variable set to
// 1 there whose other uses fold away (a flag "run = 1" gives the a2 but not the CFG). Permuter
// (temps, 600 s): nothing below the base. The two "== 0x8000 ? 0x8000" stores of unk_34 are
// retail's (a no-op store in the set-up) and still want their source form
// Lane near-55 (make why): the only residue is that 1 (temporaries; EU the same, so source).
// Probably a pseudo holding 1, set in the D_800D2D78 block, that cse reuses for the compare;
// the || as a value (local or static inline helper) keeps its 0/1 test (341 words for 336, worse)
// Lane 92: the li is filled from before the D_800D2D78 branch (a2 = 1 on both paths), so its source
// sits between the unk_15 and D_800D2D78 tests. No-change: ctx->unk_5D2C read in the test and
// quad set in the else (EU reloads it there; cdk still merges); worse: run flag set in the
// condition (340), helpers returning the test as if/return (338..341). Decisions V/W need US or
// EU exact first: neither is (EU also 1 word plus the 5D2C reload and the loop's register swap)
/*
================
func_800761D4

Steps the animation of mdl and, on pass 0 when it is drawn (unk_16), queues the quads of its
current part as the next POLY_FT4s of D_800E1140[0] (frame buffer buf), with their corners in
ctx->unk_5D30, up to 256. A new entry (unk_18 differs from unk_1A) loads the file again (6, 8
for flag 0x8, else 1, 1) and starts it. Frames held at 0x8000 do not count down
================
*/
void func_800761D4( UnkMdl_800761D4 *mdl, s32 buf, s32 pass, s32 flags )
{
    UnkCtx_80071C48     *ctx;
    unkActorAnimCell_t  *cell;
    POLY_FT4            *p;
    unk800E1140Entry_t  *entry;
    s16                 (*xy)[2];
    s32                 n;
    s32                 quad;

    ctx = D_800D2DB8;
    if ( mdl->unk_18 != mdl->unk_1A ) {
        if ( flags & 0x8 ) {
            mdl->unk_0 = func_8006760C( 6, 8 );
        } else {
            mdl->unk_0 = func_8006760C( 1, 1 );
        }
        mdl->unk_4 = (unkActorAnimEntry_t *)( (u8 *)mdl->unk_0 + ( mdl->unk_0[0] + 16 ) );
        mdl->unk_8 = (unkActorAnimRec_t *)( (u8 *)mdl->unk_0 + ( mdl->unk_0[1] + 16 ) );
        mdl->unk_C = (unkActorAnimPart_t *)( (u8 *)mdl->unk_0 + ( mdl->unk_0[2] + 16 ) );
        mdl->unk_10 = (unkActorAnimCell_t *)( (u8 *)mdl->unk_0 + ( mdl->unk_0[3] + 16 ) );
        mdl->unk_1A = mdl->unk_18;
        mdl->unk_1C = 0;
        mdl->unk_30 = mdl->unk_4[mdl->unk_18].unk_0;
        mdl->unk_32 = mdl->unk_4[mdl->unk_18].unk_2;
        mdl->unk_34 = mdl->unk_8[mdl->unk_32].unk_0;
        if ( mdl->unk_34 == 0x8000 ) {
            mdl->unk_34 = 0x8000;
        }
        mdl->unk_36 = mdl->unk_8[mdl->unk_32].unk_2;
        if ( mdl->unk_36 != 0xFFFF ) {
            mdl->unk_38 = mdl->unk_C[mdl->unk_36].unk_0;
        }
        mdl->unk_15 = 0;
    }
    if ( mdl->unk_34 != 0x8000 && mdl->unk_15 == 0
         && ( !( D_800D2D78 & 0x80 ) || D_800D2D5C == 4 ) ) {
        if ( mdl->unk_34-- == 0 ) {
            if ( --mdl->unk_30 != 0 ) {
                mdl->unk_32++;
                mdl->unk_1C++;
            } else {
                mdl->unk_30 = mdl->unk_4[mdl->unk_18].unk_0;
                mdl->unk_32 = mdl->unk_4[mdl->unk_18].unk_2;
                mdl->unk_1C = 0;
                if ( mdl->unk_14 != 0 && --mdl->unk_14 == 1 ) {
                    mdl->unk_16 = 0;
                    mdl->unk_15 = 0;
                }
            }
            mdl->unk_34 = mdl->unk_8[mdl->unk_32].unk_0;
            if ( mdl->unk_34 == 0x8000 ) {
                mdl->unk_34 = 0x8000;
            } else {
                mdl->unk_34--;
            }
            mdl->unk_36 = mdl->unk_8[mdl->unk_32].unk_2;
            if ( mdl->unk_36 != 0xFFFF ) {
                mdl->unk_38 = mdl->unk_C[mdl->unk_36].unk_0;
            }
            if ( mdl->unk_34 == 0x8000 ) {
                goto held;
            }
        }
        if ( mdl->unk_36 == 0xFFFF ) {
            return;
        }
    } else {
held:
        if ( mdl->unk_36 == 0xFFFF ) {
            mdl->unk_30 = 1;
            mdl->unk_34 = 0;
            return;
        }
    }
    if ( mdl->unk_16 == 0 || ( pass & 1 ) ) {
        return;
    }
    n = mdl->unk_38;
    mdl->unk_3A = mdl->unk_C[mdl->unk_36].unk_2;
    while ( --n != -1 ) {
        if ( ctx->unk_5D2C >= 256 ) {
            return;
        }
        cell = &mdl->unk_10[mdl->unk_3A];
        if ( cell->unk_19 ) {
            mdl->unk_3A++;
        } else {
            quad = ctx->unk_5D2C;
            entry = &D_800E1140[0].unk_4[quad];
            p = &entry->unk_0[buf];
            p->tpage = cell->unk_6;
            p->clut = cell->unk_2;
            p->code = ( p->code & ~2 ) | cell->unk_18;
            xy = ctx->unk_5D30[quad];
            xy[0][0] = cell->unk_8[0].vx;
            xy[0][1] = cell->unk_8[0].vy;
            xy[1][0] = cell->unk_8[1].vx;
            xy[1][1] = cell->unk_8[1].vy;
            xy[2][0] = cell->unk_8[2].vx;
            xy[2][1] = cell->unk_8[2].vy;
            xy[3][0] = cell->unk_8[3].vx;
            xy[3][1] = cell->unk_8[3].vy;
            setUV4( p, cell->unk_0, cell->unk_1,
                    cell->unk_0 + cell->unk_4, cell->unk_1,
                    cell->unk_0, cell->unk_1 + cell->unk_5,
                    cell->unk_0 + cell->unk_4, cell->unk_1 + cell->unk_5 );
            setRGB0( p, 0x80, 0x80, 0x80 );
            mdl->unk_3A++;
            ctx->unk_5D2C++;
        }
    }
}
#endif

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80076714);

/*
================
func_80076908

Draws model id's tex into ot: per group (a part) not hidden by bit 0 of ctx->unk_5A20, its
matrix base times the part's (in ctx->unk_5620), the light matrix and the camera's, then the
group's blocks of kind 0xA (lit by normals unless flag 0x8) and 0xE, unless tex flag 0x2

The three stack arguments are copied into locals at entry (decision P): byte-exact in US (2.7.2)
and in EU (cdk, make eucheck) only so (lane 52). Retail gives them homes of their own (normals
$fp, work $s3, base a new slot at 0x28, frame 0x68); read directly, GCC uses their incoming slots
(frame 0x60). func_80076B88 has the same copies of its two stack arguments.
Other spellings, read directly (lane 53; each is the uncopied build unless noted):
- K&R definition, register on the parameters, const pointers (u8 *const), array parameters
  (MATRIX base[1]): no change
- the body as a static inline the function calls: no change (the inline uses the parameters'
  pseudos, it does not copy them)
- address taken (&base): all three live in their incoming slots, frame 0x58
- narrow or K&R narrow types: a copy, but with sll/sra (retail has plain lw); and the callers
  pass pointers
- a parameter assigned again or stepped in a loop: it gets a register, but needs code retail
  lacks; a struct by value: the caller stores each pointer itself (func_80077D08)
flags is the 8th word: func_80077D08 passes obj->unk_A54 at sp+0x1C, and the body never reads it
================
*/
void func_80076908( UnkTex_8006C95C *tex, s32 id, u_long *ot, s32 flag, u8 *normals, MATRIX *work,
                    MATRIX *base, s32 flags )
{
    UnkCtx_80071C48 *ctx;
    // R36: copies of the stack arguments (decision P); US and EU (cdk) exact only with them,
    // lane 53's eight other spellings give the uncopied frame (see above)
    u8              *n;
    MATRIX          *w;
    MATRIX          *b;
    u32             g;
    u32             i;

    n = normals;
    w = work;
    b = base;
    ctx = D_800D2DB8;
    tex->unk_C = (u_long *)( tex->unk_0 + 0xC );
    tex->unk_2A = *tex->unk_C;
    tex->unk_C++;
    for ( g = 0; g < tex->unk_2A; g++ ) {
        if ( ctx->unk_5A20[id][g] & 0x1 ) {
            tex->unk_28 = *tex->unk_C;
            tex->unk_C += tex->unk_28 + 1;
            continue;
        }
        CompMatrix( b, &ctx->unk_2620[id][g], &ctx->unk_5620[g] );
        MulMatrix0( &ctx->unk_6EE4.unk_58, &ctx->unk_5620[g], w );
        SetLightMatrix( w );
        CompMatrix( &ctx->unk_7024.unk_A4, &ctx->unk_5620[g], w );
        SetRotMatrix( w );
        SetTransMatrix( w );
        tex->unk_28 = *tex->unk_C;
        tex->unk_C++;
        for ( i = 0; i < tex->unk_28; i++ ) {
            tex->unk_10 = (UnkTexHdr_8006C95C *)( tex->unk_0 + *tex->unk_C );
            tex->unk_C++;
            if ( tex->unk_2B & 0x2 ) {
                continue;
            }
            switch ( tex->unk_10->unk_2 & 0xF ) {
            case 0xA:
                if ( tex->unk_2B & 0x8 ) {
                    func_80066DC8( tex->unk_10, tex->unk_4, ot, 14, flag );
                } else {
                    func_80066EC8( tex->unk_10, tex->unk_4, n, &ctx->unk_7538, ot, 14, flag );
                }
                break;
            case 0xE:
                func_80067438( tex->unk_10, tex->unk_4, ot, 14, flag );
                break;
            }
        }
    }
}

/*
================
func_80076B88

Draws the shadow of model id's tex into ot: per group (a part) not hidden by bit 0 of
ctx->unk_5A20, the shadow blocks (kind 0xC) in the part's matrix (ctx->unk_5620), their vertices
cast along the light ctx->unk_6D30 onto the ground (func_8006751C) and drawn in the camera turned
by ctx->unk_7558 (func_80067354, depth 9)

Out and view are copied into locals at entry (decision P, as func_80076908's stack arguments),
and an unused MATRIX sits among the locals (B3: EU keeps the same 0x20): byte-exact in US (2.7.2)
and in EU (cdk, make eucheck) only so. Read directly, GCC uses their incoming slots and the
frame is 0x30 smaller. The same other spellings as func_80076908 (lane 53) give
the uncopied build
================
*/
void func_80076B88( UnkTex_8006C95C *tex, s32 id, u_long *ot, s32 flag, VECTOR *out,
                    unk8012CD38_t *view )
{
    UnkCtx_80071C48 *ctx;
    s32             dx;
    s32             dz;
    u32             g;
    s32             i;
    // R36: declared, unused; EU (cdk) keeps the same 0x20 (make eucheck: source)
    MATRIX          m;
    // R36: copies of the stack arguments (decision P); US and EU (cdk) exact only with them,
    // lane 53's eight other spellings give the uncopied frame (see func_80076908)
    VECTOR          *o;
    unk8012CD38_t   *w;

    o = out;
    w = view;
    ctx = D_800D2DB8;
    tex->unk_C = (u_long *)( tex->unk_0 + 0xC );
    tex->unk_2A = *tex->unk_C;
    tex->unk_C++;
    for ( g = 0; g < tex->unk_2A; g++ ) {
        if ( ctx->unk_5A20[id][g] & 0x1 ) {
            tex->unk_28 = *tex->unk_C;
            tex->unk_C += tex->unk_28 + 1;
            continue;
        }
        dx = ( ctx->unk_6D30.vx << 12 ) / ctx->unk_6D30.vy;
        dz = ( ctx->unk_6D30.vz << 12 ) / ctx->unk_6D30.vy;
        MulMatrix0( &ctx->unk_7024.unk_A4, &ctx->unk_7558, &ctx->unk_6D40 );
        tex->unk_28 = *tex->unk_C;
        tex->unk_C++;
        for ( i = 0; i < tex->unk_28; i++ ) {
            SetRotMatrix( &ctx->unk_5620[g] );
            SetTransMatrix( &ctx->unk_5620[g] );
            tex->unk_10 = (UnkTexHdr_8006C95C *)( tex->unk_0 + *tex->unk_C );
            tex->unk_C++;
            if ( ( tex->unk_10->unk_2 & 0xF ) == 0xC ) {
                func_8006751C( tex, o, w, dx, dz );
                SetRotMatrix( &ctx->unk_6D40 );
                SetTransMatrix( &ctx->unk_7024.unk_A4 );
                func_80067354( tex->unk_10, tex->unk_24, ot, 9, flag );
            }
        }
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: the group walk is exact; loop wall in the record loop: retail keeps two
// pointers, to unk_40[0] and unk_40[2] (unk_40[1] at -4), stepped by 0x4C held in a register;
// here GCC keeps one record pointer. Tried: rec++ and rec[i].
// Lane 99: EU (cdk) has the same two pointers and the same 0x4C register (make why: source, 23
// words in both). Also tried: a u_long * to unk_40 for [0] (load and mark) with [1], [2] via
// rec[i] (no change), an inner j loop over the three offsets (53), i as s16/u16/u8/u32 (none
// closer), rec++ (23 words; GCC rebases rec to &unk_40[0] but keeps one pointer). Permuter
// default 15 min: 965 -> 795, only by reusing g as a temp (not source). Open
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

/*
================
func_80076F40

Draws the first block of each group of tex's model (kind 0x8, func_80067158) at the depth of pos,
into ot[0] at 11 when D_800C9064 flags the background D_800D2EC4, else into ot[2] at 14, in the
colour ctx->unk_6DE4
================
*/
void func_80076F40( UnkCtx_80071C48 *ctx, UnkTex_8006C95C *tex, u_long **ot, s32 buf, VECTOR *pos )
{
    SVECTOR v;
    long    sxy;
    long    p;
    long    flag;
    long    otz;
    u32     g;

    tex->unk_C = (u_long *)( tex->unk_0 + 0xC );
    tex->unk_2A = *tex->unk_C;
    tex->unk_C++;
    for ( g = 0; g < tex->unk_2A; g++ ) {
        tex->unk_28 = *tex->unk_C;
        tex->unk_C++;
        tex->unk_10 = (UnkTexHdr_8006C95C *)( tex->unk_0 + *tex->unk_C );
        tex->unk_C++;
        v.vx = pos->vx;
        v.vy = pos->vy;
        v.vz = pos->vz;
        otz = RotTransPers( &v, &sxy, &p, &flag );
        if ( D_800C9064[D_800D2EC4] ) {
            func_80067158( tex->unk_10, tex->unk_4, ot[0], 11, ot[0], 11, buf, &ctx->unk_6DE4,
                           otz );
        } else {
            func_80067158( tex->unk_10, tex->unk_4, ot[2], 14, ot[0], 11, buf, &ctx->unk_6DE4,
                           otz );
        }
    }
}

/*
================
func_800770C4

When ctx's grey unk_6E96 is set and its flags 0xC0000000 are, adds the first *D_8012D790 quads
of buffer buf of D_800F7F28 (set up by 55710's func_80067714) to entry 0x7FF of ot

BUG: dereferences 13CAC's layer count D_8012D790 as a pointer (this unit's declaration, decision
I). Referenced nowhere (no jal, data word or address pair in main or any overlay)
================
*/
void func_800770C4( u_long *ot, s32 buf, UnkCtx_80071C48 *ctx )
{
    POLY_FT4        *prim;
    s32             i;

    if ( ctx->unk_6E96 == 0 ) {
        return;
    }
    if ( ( ctx->unk_6E78 & 0xC0000000 ) != 0xC0000000 ) {
        return;
    }
    prim = &D_800F7F28[buf][0][0];
    for ( i = 0; i < *D_8012D790; i++, prim++ ) {
        addPrim( &ot[0x7FF], prim );
    }
}

INCLUDE_ASM("asm/main/nonmatchings/6491C", func_80077180);
#ifdef NON_MATCHING
/*
================
func_80077180

Draws the first object of rec's TMD model (its matrix set on the GTE) from the primitives at
*ft3 and *f3: first its run of mode 0x25 packets (textured, flat, not lit) as POLY_FT3s, then
its run of mode 0x21 (flat, not lit) as POLY_F3s, each one facing the camera (or two-sided,
mode bit 0x2) and in front (depth below 0x800) into ot at its depth (layer 2) or its depth / 32.
rec's flag 0x8 takes the colour from unk_6C, 0x10 makes the textured ones opaque, 0x4 puts them
on CLUT row unk_2 (8: black and opaque); *ft3 and *f3 are left at the next free primitives

NON_MATCHING: same size, CFG and instructions; 30 of 348 words differ, all register numbers
(retail: tmd $a2, i $t8, ctx $t7; here $t9, $t7, $t6). Declaration order does not move them;
without the tmd local 339 words differ. Open as well: the guard before each run. Retail tests
the mode, then the count, then the mode again at the loop top; only an if around the loop gives
that (while ( mode && i < n ), for with a break, while ( mode ) with the count inside: the
mode test at the bottom or no entry test)
Lane 70 (make why): retail gives the first run's hoisted addPrim mask (0xFF000000, reg 287, 1391)
$t6 ahead of ctx ($t7, 1778) and i ($t8, 1704), the second run's mask $t9 and tmd $a2; so the mask
must outrank ctx and i (or both drop below 1391), and tmd's $a2 is a conflict, not an order
Lane 92: by the conflict lists (-dg) reg 191 is the first run's mask (9 refs over 276 insns, 978)
and reg 287 the second's (1391). EU (cdk) has the same rotation (the first mask $t6 ahead of rec,
ctx, i), so the masks outrank them in the source: more weighted uses or shorter lives, not a
2.7.2 artefact. No change: ctx or i set first; worse: one addPrim with a ?: slot (366 words).
Permuter (decl, 900 s): 1365 -> 1315 only with fake code (else if ( i ), a temp)
================
*/
void func_80077180( UnkModel_800789BC *rec, POLY_FT3 **ft3, POLY_F3 **f3, u_long *ot, s32 layer )
{
    UnkCtx_80071C48     *ctx;
    UnkTmd_800789BC     *tmd;
    UnkTmdHdr_8006C864  *hdr;
    UnkTmdTNF3_80077180 *tnf3;
    UnkTmdNF3_80077180  *nf3;
    POLY_FT3            *pft3;
    POLY_F3             *pf3;
    long                opz;
    u_long              otz;
    u_long              i;

    tmd = &rec->unk_54;
    tmd->unk_8 = (u_long *)tmd->unk_4;
    tmd->unk_C = tmd->unk_4 + tmd->unk_8[0];
    tmd->unk_10 = tmd->unk_4 + tmd->unk_8[2];
    tmd->unk_14 = tmd->unk_4 + tmd->unk_8[4];
    i = 0;
    ctx = D_800D2DB8;
    hdr = (UnkTmdHdr_8006C864 *)tmd->unk_14;
    pft3 = *ft3;
    pf3 = *f3;
    if ( ( hdr->mode & 0x25 ) == 0x25 ) {
        for ( ; i < tmd->unk_8[5]; i++ ) {
            if ( ( hdr->mode & 0x25 ) != 0x25 ) {
                break;
            }
            ctx->unk_7534.cd = hdr->mode;
            hdr++;
            tnf3 = (UnkTmdTNF3_80077180 *)hdr;
            gte_ldv3( (SVECTOR *)tmd->unk_C + tnf3->v0, (SVECTOR *)tmd->unk_C + tnf3->v1,
                      (SVECTOR *)tmd->unk_C + tnf3->v2 );
            gte_rtpt();
            gte_nclip();
            gte_stopz( &opz );
            gte_avsz3();
            if ( ( ctx->unk_7534.cd & 0x2 ) || opz > 0 ) {
                gte_stsxy3( &pft3->x0, &pft3->x1, &pft3->x2 );
                gte_stotz( &otz );
                if ( otz < 0x800 ) {
                    if ( rec->unk_1 & 0x10 ) {
                        pft3->code = ctx->unk_7534.cd & 0xFC;
                    } else {
                        pft3->code = ctx->unk_7534.cd & 0xFE;
                    }
                    if ( rec->unk_1 & 0x8 ) {
                        setRGB0( pft3, rec->unk_6C[0], rec->unk_6C[1], rec->unk_6C[2] );
                    } else {
                        setRGB0( pft3, tnf3->r0, tnf3->g0, tnf3->b0 );
                    }
                    setUV3( pft3, tnf3->tu0, tnf3->tv0, tnf3->tu1, tnf3->tv1, tnf3->tu2,
                            tnf3->tv2 );
                    pft3->tpage = tnf3->tpage;
                    pft3->clut = tnf3->clut;
                    if ( rec->unk_1 & 0x4 ) {
                        pft3->clut &= 0xFFC0;
                        if ( rec->unk_2 == 8 ) {
                            setRGB0( pft3, 0, 0, 0 );
                            setSemiTrans( pft3, 0 );
                        } else {
                            pft3->clut |= rec->unk_2;
                        }
                    }
                    if ( layer == 2 ) {
                        addPrim( ot + otz, pft3 );
                    } else {
                        addPrim( ot + ( otz >> 5 ), pft3 );
                    }
                    pft3++;
                }
            }
            hdr = (UnkTmdHdr_8006C864 *)( tnf3 + 1 );
        }
    }
    if ( ( hdr->mode & 0x25 ) == 0x21 ) {
        for ( ; i < tmd->unk_8[5]; i++ ) {
            if ( ( hdr->mode & 0x25 ) != 0x21 ) {
                break;
            }
            ctx->unk_7534.cd = hdr->mode;
            hdr++;
            nf3 = (UnkTmdNF3_80077180 *)hdr;
            gte_ldv3( (SVECTOR *)tmd->unk_C + nf3->v0, (SVECTOR *)tmd->unk_C + nf3->v1,
                      (SVECTOR *)tmd->unk_C + nf3->v2 );
            gte_rtpt();
            gte_nclip();
            gte_stopz( &opz );
            gte_avsz3();
            if ( ( ctx->unk_7534.cd & 0x2 ) || opz > 0 ) {
                gte_stsxy3( &pf3->x0, &pf3->x1, &pf3->x2 );
                gte_stotz( &otz );
                if ( otz < 0x800 ) {
                    pf3->code = ctx->unk_7534.cd & 0xF0;
                    if ( rec->unk_1 & 0x8 ) {
                        setRGB0( pf3, rec->unk_6C[0], rec->unk_6C[1], rec->unk_6C[2] );
                    } else {
                        setRGB0( pf3, nf3->r0, nf3->g0, nf3->b0 );
                    }
                    if ( layer == 2 ) {
                        addPrim( ot + otz, pf3 );
                    } else {
                        addPrim( ot + ( otz >> 5 ), pf3 );
                    }
                    pf3++;
                }
            }
            hdr = (UnkTmdHdr_8006C864 *)( nf3 + 1 );
        }
    }
    *ft3 = pft3;
    *f3 = pf3;
}
#endif

/*
================
func_800776F0

Draws part's lines (its records at data) into ot from the LINE_G2s at *cursor: each one in front
(depth below 0x800) at its depth (flag 0x4), at its depth / 32 (flag 0x2) or at the back,
semi-transparent with flag 0x8, which also adds the DR_MODE of mode unk_2 at the back; *cursor is
left at the next free LINE_G2. m, the part's matrix that its only caller func_80078B18 passes,
is not read
================
*/
void func_800776F0( UnkPart_80078DB0 *part, LINE_G2 **cursor, UnkPartData_80078DB0 *data,
                    u_long *ot, MATRIX *m )
{
    LINE_G2 *prim;
    long    p;
    long    flag;
    u32     z;          // the sum of the two depths
    u32     i;

    prim = *cursor;
    for ( i = 0; i < part->unk_52; i++, prim++, data++ ) {
        z = RotTransPers( &data->unk_4, (long *)&prim->x0, &p, &flag )
            + RotTransPers( &data->unk_10, (long *)&prim->x1, &p, &flag );
        if ( z / 2 < 0x800 ) {
            setRGB0( prim, data->unk_0.r, data->unk_0.g, data->unk_0.b );
            setRGB1( prim, data->unk_C.r, data->unk_C.g, data->unk_C.b );
            setSemiTrans( prim, 0 );
            if ( part->unk_1 & 0x4 ) {
                addPrim( ot + z / 2, prim );
            } else {
                if ( part->unk_1 & 0x8 ) {
                    setSemiTrans( prim, 1 );
                }
                if ( part->unk_1 & 0x2 ) {
                    addPrim( ot + z / 64, prim );
                } else {
                    addPrim( ot + 0x1FE, prim );
                }
            }
        }
    }
    if ( ( part->unk_1 & 0x8 ) && !( part->unk_1 & 0x4 ) ) {
        func_8006DD40( ot + 0x1FE, part->unk_2 );
    }
    *cursor = prim;
}

/*
================
func_8007790C

Sets the GTE up for the camera of ctx->unk_7024 (move 0 looking at move 1): offset and screen from
ctx->unk_7514, rot the turn towards move 1, out its offset turned by it, then ctx->unk_7024.unk_A4
the camera's rotation and ctx->unk_7024.unk_C4 that times the turn of ctx->unk_7550; v is scratch
================
*/
void func_8007790C( UnkCtx_80071C48 *ctx, SVECTOR *v, VECTOR *out, SVECTOR *rot )
{
    MATRIX m;
    // EU (cdk) keeps the same 0x20 (make eucheck: source); one MATRIX, the type of m.
    // R36: declared, unused
    MATRIX lm;

    SetGeomOffset( ctx->unk_7514, ctx->unk_7518 );
    SetGeomScreen( ctx->unk_751C );
    rot->vx = 0;
    rot->vy = -ratan2( ctx->unk_7024.unk_24[1].unk_2C.vx - ctx->unk_7024.unk_24[0].unk_2C.vx,
                       ctx->unk_7024.unk_24[1].unk_2C.vz - ctx->unk_7024.unk_24[0].unk_2C.vz )
              & 0xFFF;
    rot->vz = 0;
    RotMatrix( rot, &m );
    SetRotMatrix( &m );
    v->vx = ctx->unk_7024.unk_24[1].unk_2C.vx - ctx->unk_7024.unk_24[0].unk_2C.vx;
    v->vy = ctx->unk_7024.unk_24[1].unk_2C.vy - ctx->unk_7024.unk_24[0].unk_2C.vy;
    v->vz = ctx->unk_7024.unk_24[1].unk_2C.vz - ctx->unk_7024.unk_24[0].unk_2C.vz;
    ApplyRotMatrix( v, out );
    rot->vx = ( 0x400 - ratan2( out->vz, ctx->unk_7024.unk_24[1].unk_2C.vy
                                         - ctx->unk_7024.unk_24[0].unk_2C.vy ) )
              & 0xFFF;
    ctx->unk_7024.unk_9C.vx = rot->vx;
    ctx->unk_7024.unk_9C.vy = rot->vy;
    *v = ctx->unk_7024.unk_9C;
    v->vz = 0;
    RotMatrix( v, &ctx->unk_7024.unk_A4 );
    *v = ctx->unk_7550;
    v->vz = ctx->unk_7024.unk_9C.vz;
    RotMatrix( v, &ctx->unk_7024.unk_C4 );
    MulMatrix2( &ctx->unk_7024.unk_C4, &ctx->unk_7024.unk_A4 );
}

/*
================
func_80077A98

Advances the animation clock ctx->unk_7524 by unk_7520 (unless system flag 0x4 is set) and runs
the animations of the models in use (D_800D2C3C records with flag 0x1): every one each frame in
mode 1 of D_800D3024, else two of each three at the clock's steps 0x200, 0x400 and 0x600
================
*/
s32 func_80077A98( UnkCtx_80071C48 *ctx )
{
    UnkObj_8008E14C *obj;
    s32             i;

    if ( !( D_800D2C50 & 0x4 ) ) {
        ctx->unk_7524 += ctx->unk_7520;
        if ( D_800D3024 & 0x1 ) {
            obj = D_800D2C3C;
            for ( i = 0; i < 12; i++, obj++ ) {
                if ( obj->unk_A54 & 0x1 ) {
                    func_80075704( i, ctx );
                }
            }
            ctx->unk_7524 &= 0x1FF;
        } else {
            switch ( ctx->unk_7524 ) {
            case 0x200:
                obj = &D_800D2C3C[1];
                for ( i = 1; i < 12; i += 3, obj += 3 ) {
                    if ( obj->unk_A54 & 0x1 ) {
                        func_80075704( i, ctx );
                    }
                }
                obj = &D_800D2C3C[2];
                for ( i = 2; i < 12; i += 3, obj += 3 ) {
                    if ( obj->unk_A54 & 0x1 ) {
                        func_80075704( i, ctx );
                    }
                }
                break;
            case 0x400:
                obj = &D_800D2C3C[0];
                for ( i = 0; i < 12; i += 3, obj += 3 ) {
                    if ( obj->unk_A54 & 0x1 ) {
                        func_80075704( i, ctx );
                    }
                }
                obj = &D_800D2C3C[2];
                for ( i = 2; i < 12; i += 3, obj += 3 ) {
                    if ( obj->unk_A54 & 0x1 ) {
                        func_80075704( i, ctx );
                    }
                }
                break;
            case 0x600:
                obj = &D_800D2C3C[0];
                for ( i = 0; i < 12; i += 3, obj += 3 ) {
                    if ( obj->unk_A54 & 0x1 ) {
                        func_80075704( i, ctx );
                    }
                }
                obj = &D_800D2C3C[1];
                for ( i = 1; i < 12; i += 3, obj += 3 ) {
                    if ( obj->unk_A54 & 0x1 ) {
                        func_80075704( i, ctx );
                    }
                }
                break;
            }
            if ( ctx->unk_7524 >= 0x600 ) {
                ctx->unk_7524 -= 0x600;
            }
        }
    }
    return 0;
}

/*
================
func_80077D08

Draws the 12 D_800D2C3C records in use (flag 0x1): the record's matrix in the camera (kept in
D_8012DBA8), its screen position and depth (0 off screen, and then it is not drawn), the light
(the record's own colour with flag 0x10, else the field's light turned towards it), its model
(func_80076908; flag 0x4 blinks flag 0x2), and with unk_A55 flag 0x1 its shadow
(func_80076B88) when the light is high enough

US and EU (cdk) are exact only with this spelling (make why): tex set twice keeps &obj->unk_8C
from being the loop's last giv, so the record's address givs are reduced to &obj->unk_A55; layerOt
and normals load ot[2], ot[1] and unk_88 before the unk_2B store and the vertex loop; light is
EU's hoisted pointer; otz gives the sign extension before the flag test
================
*/
void func_80077D08( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out )
{
    UnkCtx_80071C48 *ctx;
    UnkObj_8008E14C *obj;
    unk8012CD38_t   *view;
    UnkTex_8006C95C *tex;
    u_long          *layerOt;
    u8              *normals;
    VECTOR          *light;
    MATRIX          m;
    VECTOR          pos[3];
    SVECTOR         rot;
    MATRIX          lm;
    MATRIX          m2;
    long            p;
    long            flag;
    s32             otz;
    s32             i;
    s32             k;

    ctx = D_800D2DB8;
    obj = D_800D2C3C;
    for ( i = 0; i < 12; i++, obj++ ) {
        if ( !( obj->unk_A54 & 0x1 ) ) {
            continue;
        }
        view = &obj->unk_0;
        SetRotMatrix( &ctx->unk_7024.unk_A4 );
        RotMatrixYXZ( &view->unk_4, &m );
        ScaleMatrix( &m, &view->unk_1C );
        TransMatrix( &m, &ctx->unk_7540 );
        v->vx = view->unk_C.vx - ctx->unk_7024.unk_24[0].unk_2C.vx;
        v->vy = view->unk_C.vy - ctx->unk_7024.unk_24[0].unk_2C.vy;
        v->vz = view->unk_C.vz - ctx->unk_7024.unk_24[0].unk_2C.vz;
        ApplyRotMatrix( v, out );
        TransMatrix( &ctx->unk_7024.unk_A4, out );
        SetTransMatrix( &ctx->unk_7024.unk_A4 );
        MulMatrix0( &ctx->unk_7024.unk_A4, &m, &m2 );
        SetRotMatrix( &m2 );
        D_8012DBA8[i].unk_0 = ctx->unk_7024.unk_A4;
        D_8012DBA8[i].unk_20 = m2;
        otz = obj->unk_58 = RotTransPers( &obj->unk_4C, &obj->unk_54.sxy, &p, &flag );
        if ( flag <= 0 || otz >= 0x800 ) {
            obj->unk_58 = 0;
            continue;
        }
        if ( obj->unk_A54 & 0x10 ) {
            SetColorMatrix( &obj->unk_A70 );
            SetBackColor( obj->unk_A90.r, obj->unk_A90.g, obj->unk_A90.b );
            ctx->unk_6EE4.unk_50 = obj->unk_A68;
            obj->unk_A68.vx += 0x80;
            obj->unk_A68.vy += 0x80;
            obj->unk_A68.vz += 0x80;
        } else {
            light = &ctx->unk_6EE4.unk_14.unk_2C;
            SetColorMatrix( &ctx->unk_6EE4.unk_78 );
            SetBackColor( ctx->unk_6EE4.unk_B8.r, ctx->unk_6EE4.unk_B8.g, ctx->unk_6EE4.unk_B8.b );
            rot.vx = 0;
            rot.vy = -ratan2( light->vx - view->unk_C.vx,
                              light->vz - view->unk_C.vz ) & 0xFFF;
            rot.vz = 0;
            RotMatrix( &rot, &lm );
            SetRotMatrix( &lm );
            v->vx = light->vx - view->unk_C.vx;
            v->vy = light->vy - view->unk_C.vy;
            v->vz = light->vz - view->unk_C.vz;
            ApplyRotMatrix( v, out );
            rot.vx = ( 0x400 - ratan2( out->vz, light->vy
                                                - view->unk_C.vy ) ) & 0xFFF;
            ctx->unk_6EE4.unk_50.vx = rot.vx;
            ctx->unk_6EE4.unk_50.vy = rot.vy;
            ctx->unk_6EE4.unk_50.vz = 0;
        }
        *v = ctx->unk_6EE4.unk_50;
        v->vz = 0;
        RotMatrix( v, &ctx->unk_6EE4.unk_58 );
        *v = ctx->unk_7550;
        v->vz = ctx->unk_6EE4.unk_50.vz;
        RotMatrix( v, &m2 );
        MulMatrix( &m2, &ctx->unk_6EE4.unk_58 );
        SetRotMatrix( &m2 );
        MulMatrix0( &ctx->unk_6EE4.unk_58, &m, &m2 );
        SetLightMatrix( &m2 );
        out->vx = view->unk_C.vx - ctx->unk_6EE4.unk_14.unk_2C.vx;
        out->vy = view->unk_C.vy + ( ( ctx->unk_6EE4.unk_14.unk_2C.vy < 0 )
                                     ? 70 - ctx->unk_6EE4.unk_14.unk_2C.vy
                                     : 70 + ctx->unk_6EE4.unk_14.unk_2C.vy );
        out->vz = view->unk_C.vz - ctx->unk_6EE4.unk_14.unk_2C.vz;
        VectorNormal( out, &ctx->unk_6D30 );
        tex = &obj->unk_5C;
        layerOt = ot[2];
        tex->unk_2B = obj->unk_A54;
        normals = (u8 *)obj->unk_88;
        if ( ( obj->unk_A54 & 0x4 ) && ( D_801322B8.unk_0 & 0x2 ) ) {
            obj->unk_A54 ^= 0x2;
        }
        func_80076908( tex, i, layerOt, buf, normals, &m2, &m, obj->unk_A54 );
        if ( ctx->unk_6D30.vy > 0x200 && ( obj->unk_A55 & 0x1 )
             && ( ctx->unk_7024.unk_9C.vx < 0x800 || ctx->unk_7024.unk_24[0].unk_2C.vy < 0 ) ) {
            layerOt = ot[1];
            for ( k = 0; k < 1200; k++ ) {
                if ( ctx->unk_6D60[k].pad == 0 ) {
                    break;
                }
                ctx->unk_6D60[k].pad = 0;
            }
            tex = &obj->unk_8C;
            func_80076B88( tex, i, layerOt, buf, pos, view );
        }
    }
}

// Decision B2: pos, rot and lm are declared and unused. They are func_80077D08's locals between
// its m and its m2, in the same slots among the locals (that function's sp offsets are 8 higher:
// its outgoing area is 0x20, this one's 0x18): this function's declarations look copied from
// it. The chained colour stores (store, reload, store again) need u_char arms in the clamp
/*
================
func_80078280

Draws the battle's field model ctx->unk_6D68 (func_80076F40), then the backdrop D_800EB948 of
buffer buf at the back of ot[0], in ctx->unk_6DE4 times the field's colour ctx->unk_6DE8
================
*/
void func_80078280( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out )
{
    UnkCtx_80071C48 *ctx;
    POLY_G4         *prim;
    u_long          *back;
    MATRIX          m;
    // R36: declared, unused; func_80077D08 uses it at sp+0x40, the same slot among its locals
    VECTOR          pos[3];
    // R36: declared, unused; func_80077D08 uses it at sp+0x70, the same slot among its locals
    SVECTOR         rot;
    // R36: declared, unused; func_80077D08 uses it at sp+0x78, the same slot among its locals
    MATRIX          lm;
    MATRIX          m2;
    s32             r;
    s32             g;
    s32             b;

    ctx = D_800D2DB8;
    SetRotMatrix( &ctx->unk_7024.unk_A4 );
    RotMatrix( &ctx->unk_6D68.unk_4, &m );
    ScaleMatrix( &m, &ctx->unk_6D68.unk_1C );
    TransMatrix( &m, &ctx->unk_6D68.unk_C );
    v->vx = ctx->unk_6D68.unk_C.vx - ctx->unk_7024.unk_24[0].unk_2C.vx;
    v->vy = ctx->unk_6D68.unk_C.vy - ctx->unk_7024.unk_24[0].unk_2C.vy;
    v->vz = ctx->unk_6D68.unk_C.vz - ctx->unk_7024.unk_24[0].unk_2C.vz;
    ApplyRotMatrix( v, out );
    TransMatrix( &ctx->unk_7024.unk_A4, out );
    SetTransMatrix( &ctx->unk_7024.unk_A4 );
    MulMatrix0( &ctx->unk_7024.unk_A4, &m, &m2 );
    SetRotMatrix( &m2 );
    func_80076F40( ctx, &ctx->unk_6DB4, ot, buf, &ctx->unk_6D68.unk_C );
    back = ot[0];
    prim = &D_800EB948[buf][0];
    r = ctx->unk_6DE8.r * ctx->unk_6DE4.r / 128;
    g = ctx->unk_6DE8.g * ctx->unk_6DE4.g / 128;
    b = ctx->unk_6DE8.b * ctx->unk_6DE4.b / 128;
    prim->r0 = prim->r1 = prim->r2 = prim->r3 = ( r < 0x100 ) ? (u_char)r : (u_char)0xFF;
    prim->g0 = prim->g1 = prim->g2 = prim->g3 = ( g < 0x100 ) ? (u_char)g : (u_char)0xFF;
    prim->b0 = prim->b1 = prim->b2 = prim->b3 = ( b < 0x100 ) ? (u_char)b : (u_char)0xFF;
    addPrim( back + 0x7FF, prim );
}

/*
================
Btl_DrawModelLayer

Draws a D_800D2C60 record's model into one OT layer through func_80076714 (invented name, R7).
Decision W: only this forwarding inline gives retail's call tails (each branch loads a0..a3 and
shares only the stack store and the jal); without it US is 10 words off and EU (cdk) 9, with it
US and EU are both exact
================
*/
static inline void Btl_DrawModelLayer( unk800E1140_t *dst, UnkMdl_800761D4 *mdl, u_long *ot,
                                       s32 buf, s32 layer )
{
    func_80076714( dst, mdl, ot, buf, layer );
}

/*
================
func_800784E4

Draws the 72 D_800D2C60 objects in use (flag 0x1 of unk_0): first their quads (func_800761D4,
two passes), then each in the camera (flag 0x4: in the world, shifted back by ctx->unk_751C)
into ot[3] (flag 0x2) or ot[2] (func_80076714). p is set only inside the wait loop on D_800D3024
(volatile, decision H), as retail: s4 is not set when the loop does not run. obj = &rec->unk_4
is EU's pointer in s0 (it spills &m2, EU's 8 extra frame bytes)
================
*/
void func_800784E4( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out )
{
    UnkCtx_80071C48     *ctx;
    UnkObj_800A17F0     *rec;
    UnkMdl_800761D4     *mdl;
    unk8012CD38_t       *obj;
    MATRIX              m;
    // R36: declared, unused; func_80077D08 uses it at sp+0x40, the same slot among its locals
    VECTOR              pos[3];
    // R36: declared, unused; func_80077D08 uses it at sp+0x70, the same slot among its locals
    SVECTOR             rot;
    // R36: declared, unused; func_80077D08 uses it at sp+0x78, the same slot among its locals
    MATRIX              lm;
    MATRIX              m2;
    UnkMdl_800761D4     *p;
    s32                 i;
    u32                 j;

    rec = D_800D2C60;
    ctx = D_800D2DB8;
    ctx->unk_5D2C = 0;
    for ( i = 0; i < 72; i++, rec++ ) {
        if ( !( rec->unk_0 & 0x1 ) ) {
            continue;
        }
        mdl = &rec->unk_50;
        for ( j = 0; j < D_800D3024 - 1; j++ ) {
            p = &D_800D2C60[i].unk_50;
        }
        func_800761D4( p, buf, 1, rec->unk_0 );
        func_800761D4( p, buf, 0, rec->unk_0 );
        mdl->unk_1E = ctx->unk_5D2C;
    }
    rec = D_800D2C60;
    ctx->unk_5D2C = 0;
    for ( i = 0; i < 72; i++, rec++ ) {
        if ( !( rec->unk_0 & 0x1 ) ) {
            continue;
        }
        mdl = &rec->unk_50;
        obj = &rec->unk_4;
        if ( rec->unk_0 & 0x4 ) {
            RotMatrix( &obj->unk_4, &m );
            *out = obj->unk_C;
            setVector( out, out->vx, out->vy, out->vz + ctx->unk_751C );
            TransMatrix( &m, out );
            ScaleMatrix( &m, &rec->unk_50.unk_20 );
            SetRotMatrix( &m );
            SetTransMatrix( &m );
        } else {
            SetRotMatrix( &ctx->unk_7024.unk_A4 );
            RotMatrix( &obj->unk_4, &m );
            TransMatrix( &m, &obj->unk_C );
            v->vx = obj->unk_C.vx - ctx->unk_7024.unk_24[0].unk_2C.vx;
            v->vy = obj->unk_C.vy - ctx->unk_7024.unk_24[0].unk_2C.vy;
            v->vz = obj->unk_C.vz - ctx->unk_7024.unk_24[0].unk_2C.vz;
            ApplyRotMatrix( v, out );
            TransMatrix( &ctx->unk_7024.unk_A4, out );
            SetTransMatrix( &ctx->unk_7024.unk_A4 );
            ScaleMatrix( &m, &rec->unk_50.unk_20 );
            MulMatrix0( &ctx->unk_7024.unk_C4, &m, &m2 );
            SetRotMatrix( &m2 );
        }
        if ( rec->unk_0 & 0x2 ) {
            Btl_DrawModelLayer( D_800E1140, mdl, ot[3], buf, 3 );
        } else {
            Btl_DrawModelLayer( D_800E1140, mdl, ot[2], buf, 2 );
        }
    }
}

/*
================
Btl_DrawModelPolys

Draws a D_800D2C54 model's polygons into one OT layer through func_80077180 (invented name, R7).
Decision W, as Btl_DrawModelLayer: only this forwarding inline gives retail's call tails (each
branch loads a1..a3 and the 5th argument, and shares only the stack store and the jal)
================
*/
static inline void Btl_DrawModelPolys( UnkModel_800789BC *rec, POLY_FT3 **ft3, POLY_F3 **f3,
                                       u_long *ot, s32 layer )
{
    func_80077180( rec, ft3, f3, ot, layer );
}

/*
================
func_800787E0

Draws the 72 D_800D2C54 models in use (unk_0 set, flag 0x1 of unk_1): the model's matrix in
the camera (flag 0x20: the camera turned by ctx->unk_7550), its screen position, and its
polygons into ot[3] (flag 0x2) or ot[2] from buffer buf's primitives (func_80077180)
================
*/
void func_800787E0( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out )
{
    UnkCtx_80071C48     *ctx;
    UnkModel_800789BC   *rec;
    MATRIX              m;
    // R36: declared, unused; func_80077D08 uses it at sp+0x40, the same slot among its locals
    VECTOR              pos[3];
    // R36: declared, unused; func_80077D08 uses it at sp+0x70, the same slot among its locals
    SVECTOR             rot;
    // R36: declared, unused; func_80077D08 uses it at sp+0x78, the same slot among its locals
    MATRIX              lm;
    MATRIX              m2;
    long                p;
    long                flag;
    POLY_FT3            *ft3;
    POLY_F3             *f3;
    s32                 i;

    ctx = D_800D2DB8;
    rec = D_800D2C54;
    ft3 = D_800D2D70[buf];
    f3 = D_800D2DD8[buf];
    for ( i = 0; i < 72; i++, rec++ ) {
        if ( rec->unk_0 == 0 || !( rec->unk_1 & 0x1 ) ) {
            continue;
        }
        SetRotMatrix( &ctx->unk_7024.unk_A4 );
        RotMatrixYXZ( &rec->unk_4.unk_4, &m );
        ScaleMatrix( &m, &rec->unk_4.unk_1C );
        TransMatrix( &m, &rec->unk_4.unk_C );
        v->vx = rec->unk_4.unk_C.vx - ctx->unk_7024.unk_24[0].unk_2C.vx;
        v->vy = rec->unk_4.unk_C.vy - ctx->unk_7024.unk_24[0].unk_2C.vy;
        v->vz = rec->unk_4.unk_C.vz - ctx->unk_7024.unk_24[0].unk_2C.vz;
        ApplyRotMatrix( v, out );
        TransMatrix( &ctx->unk_7024.unk_A4, out );
        SetTransMatrix( &ctx->unk_7024.unk_A4 );
        if ( rec->unk_1 & 0x20 ) {
            MulMatrix0( &ctx->unk_7024.unk_C4, &m, &m2 );
        } else {
            MulMatrix0( &ctx->unk_7024.unk_A4, &m, &m2 );
        }
        SetRotMatrix( &m2 );
        RotTransPers( &ctx->unk_7550, &rec->unk_50, &p, &flag );
        if ( rec->unk_1 & 0x2 ) {
            Btl_DrawModelPolys( rec, &ft3, &f3, ot[3], 3 );
        } else {
            Btl_DrawModelPolys( rec, &ft3, &f3, ot[2], 2 );
        }
    }
}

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

/*
================
func_80078B18

Draws the 16 D_800D2C44 parts in use (unk_0 set, flag 0x1 of unk_1): the part's matrix in the
camera (flag 0x2) or in the world, shifted back by ctx->unk_751C, and its lines into ot[2]
(flag 0x4) or ot[3] from buffer buf's LINE_G2s (func_800776F0)
================
*/
void func_80078B18( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out )
{
    UnkCtx_80071C48     *ctx;
    UnkPart_80078DB0    *part;
    MATRIX              m;
    // R36: declared, unused; func_80077D08 uses it at sp+0x40, the same slot among its locals
    VECTOR              pos[3];
    // R36: declared, unused; func_80077D08 uses it at sp+0x70, the same slot among its locals
    SVECTOR             rot;
    // R36: declared, unused; func_80077D08 uses it at sp+0x78, the same slot among its locals
    MATRIX              lm;
    MATRIX              m2;
    LINE_G2             *line;
    u_long              *o;
    s32                 i;

    ctx = D_800D2DB8;
    part = D_800D2C44;
    line = D_800D2DE8[buf];
    for ( i = 0; i < 16; i++, part++ ) {
        if ( part->unk_0 == 0 || !( part->unk_1 & 0x1 ) ) {
            continue;
        }
        if ( part->unk_1 & 0x2 ) {
            SetRotMatrix( &ctx->unk_7024.unk_A4 );
            RotMatrixYXZ( &part->unk_4.unk_4, &m );
            ScaleMatrix( &m, &part->unk_4.unk_1C );
            TransMatrix( &m, &part->unk_4.unk_C );
            v->vx = part->unk_4.unk_C.vx - ctx->unk_7024.unk_24[0].unk_2C.vx;
            v->vy = part->unk_4.unk_C.vy - ctx->unk_7024.unk_24[0].unk_2C.vy;
            v->vz = part->unk_4.unk_C.vz - ctx->unk_7024.unk_24[0].unk_2C.vz;
            ApplyRotMatrix( v, out );
            TransMatrix( &ctx->unk_7024.unk_A4, out );
            SetTransMatrix( &ctx->unk_7024.unk_A4 );
            MulMatrix0( &ctx->unk_7024.unk_A4, &m, &m2 );
            SetRotMatrix( &m2 );
        } else {
            RotMatrixYXZ( &part->unk_4.unk_4, &m );
            ScaleMatrix( &m, &part->unk_4.unk_1C );
            *out = part->unk_4.unk_C;
            setVector( out, out->vx, out->vy, out->vz + ctx->unk_751C );
            TransMatrix( &m, out );
            SetRotMatrix( &m );
            SetTransMatrix( &m );
        }
        if ( part->unk_1 & 0x4 ) {
            o = ot[2];
        } else {
            o = ot[3];
        }
        func_800776F0( part, &line, &D_800D2CEC[part->unk_50], o, &m );
    }
}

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
