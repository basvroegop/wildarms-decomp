// btl_anim.c -- the dispatch of the battle's states (Btl_RunState), the models' animation scripts
// (part poses and matrices) and the animated sprites
// Starts at file offset 0x6491C of WILDARMS.EXE; split from btl_draw.c (formerly 6491C.c) in lane
// 137. Its own start is a proven unit boundary of uncertain position; the cut behind it is a group
// boundary, see reports/units.md, section 11. The file name is invented (R7).

#include "common.h"
#include <inline_c.h>
#include "main/main.h"

s16 partySize;                      /* .sbss common: this unit reaches it through $gp */

/* ===== The battle states ===== */

/*
================
Btl_RunState

Runs battle state handler state of btlStateHandlers, then moves the view of every party unit and of
every unit in the groups in use along with the unit (Btl_PlaceView)
================
*/
s32 Btl_RunState( s32 state, btlCtx_t *ctx )
{
    btlGroup_t          *group;
    btlUnit_t           *unit;
    s32                 i;
    s32                 j;

    btlStateHandlers[state]( ctx );
    for ( i = 0; i < partySize; i++ ) {
        unit = &ctx->party->unit[partyList.ids[i]];
        Btl_PlaceView( &unit->move, &btlObjs[unit->objId].view );
    }
    for ( i = 0; i < ctx->groups.count; i++ ) {
        group = &ctx->groups.group[ctx->groups.ids[i]];
        for ( j = 0; j < group->count; j++ ) {
            unit = &group->unit[group->ids[j]];
            Btl_PlaceView( &unit->move, &btlObjs[unit->objId].view );
        }
    }
    return 0;
}

/* ===== The models' animation scripts ===== */

/*
================
Btl_AnimateObj

Runs the animation of model id for a frame (two with flag 0x8): loads animation next when it
changed, runs the frame's commands on the parts (1 and 10 set or add to their rotation, scale
and translation, 3 numbers a part, 4 sets its matrix, 8 its flag), builds the matrices of
parts 5 on, composes them with their parents' and copies them to ctx, then steps to the next
frame (flag 0x4: stop after the last, 0x1 done)
================
*/
void Btl_AnimateObj( s32 id, btlCtx_t *ctx )
{
    btlObj_t            *obj;
    btlObjAnim_t        *anim;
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

    obj = &btlObjs[id];
    anim = &obj->anim;
    if ( obj->anim.next != obj->anim.loaded ) {
        obj->anim.loaded = obj->anim.next;
        if ( id < 3 ) {
            Sys_LzExpand( (s32 *)Btl_GetFile( 2, obj->anim.next + obj->anim.firstFile ),
                           ctx->animBufs[id], 0 );
            obj->anim.file = ctx->animBufs[id];
        } else if ( id == 11 ) {
            obj->anim.file =
                (u8 *)Btl_GetFile( 6, obj->anim.next + obj->anim.firstFile );
        } else {
            obj->anim.file =
                (u8 *)Btl_GetFile( 4, obj->anim.next + obj->anim.firstFile );
        }
        anim->frame = 0;
        anim->partCount = 0;
        anim->frameData = anim->file + 2;
        anim->cursor = anim->frameData + 4;
        anim->unk_10 = anim->cursor + 2;
        anim->flags &= 0xC;
    }
    if ( anim->flags & 0x1 ) {
        return;
    }
    passes = 1;
    if ( anim->flags & 0x8 ) {
        passes = 2;
    }
    for ( pass = 0; pass < passes; pass++ ) {
        n = 0;
        count = anim->frameData[1];
        for ( i = 0; i < count; ) {
            kind = anim->cursor[1] & 0xF;
            if ( kind == 1 ) {
                size = poseCmdSizes[anim->cursor[1] >> 5];
            } else if ( kind == 10 ) {
                size = poseAtCmdSizes[anim->cursor[1] >> 5];
            } else {
                size = anim->cursor[1] >> 5;
                if ( kind == 9 ) {
                    size = 2;
                }
            }
            part = anim->cursor[0];
            switch ( anim->cursor[1] & 0xF ) {
            case 1:
                Btl_PosePart( obj, part, anim->cursor[1], (s16 *)( anim->cursor + 2 ) );
                break;
            case 3:
                obj->parts[part].id = n;
                n++;
                if ( anim->partCount < n ) {
                    anim->partCount = n;
                }
                if ( anim->frame == 0 ) {
                    parent = *(s16 *)( anim->cursor + 2 );
                    obj->parts[part].parent = parent;
                }
                break;
            case 4:
                obj->parts[part].matrix = *(MATRIX *)( anim->cursor + 2 );
                break;
            case 8:
                obj->parts[part].flags = ( anim->cursor[1] >> 4 ) & 1;
                break;
            case 9:
                func_80076104( obj, part, anim->cursor[1] );
                break;
            case 10:
                Btl_PosePartAt( obj, part, anim->cursor[1], anim );
                break;
            }
            i++;
            anim->cursor += size * 2;
        }
        for ( i = 5; i < anim->partCount + 5; i++ ) {
            obj->parts[i].dirty = 1;
            rot.vx = obj->parts[i].rot.vx;
            rot.vy = obj->parts[i].rot.vy;
            rot.vz = obj->parts[i].rot.vz;
            RotMatrix( &rot, &obj->parts[i].matrix );
            TransMatrix( &obj->parts[i].matrix, &obj->parts[i].trans );
            scale.vx = obj->parts[i].scale.vx;
            scale.vy = obj->parts[i].scale.vy;
            scale.vz = obj->parts[i].scale.vz;
            ScaleMatrix( &obj->parts[i].matrix, &scale );
        }
        for ( i = 5; i < anim->partCount + 5; i++ ) {
            if ( obj->parts[i].dirty && obj->parts[i].parent >= 5
                 && obj->parts[i].parent < anim->partCount + 5 ) {
                Btl_ComposePart( obj, i );
            }
        }
        for ( i = 5; i < anim->partCount + 5; i++ ) {
            ctx->partMatrices[id][obj->parts[i].id] = obj->parts[i].matrix;
            ctx->partFlags[id][obj->parts[i].id] = obj->parts[i].flags;
        }
        if ( *(u16 *)( anim->frameData + 2 ) < *(u16 *)anim->file - 1 ) {
            anim->frameData += anim->frameData[0] * 4;
            anim->frame++;
        } else {
            anim->frameData = anim->file + 2;
            anim->frame = 0;
            if ( anim->flags & 0x4 ) {
                anim->flags |= 0x2;
            }
        }
        anim->cursor = anim->frameData + 4;
        if ( anim->flags & 0x2 ) {
            anim->flags |= 0x1;
        }
    }
}

/*
================
Btl_PosePartAt

Btl_PosePart for command 10 of the model script at anim->cursor: the three halfwords after the
command's first two bytes are offsets into anim's file of the rotation, scale and translation
================
*/
void Btl_PosePartAt( btlObj_t *obj, s32 idx, s32 flags, btlObjAnim_t *anim )
{
    u16 *offs;
    s16 *data;

    offs = (u16 *)( anim->cursor + 2 );
    if ( flags & 0x10 ) {
        obj->parts[idx].dirty = 2;
        if ( flags & 0x20 ) {
            data = (s16 *)( anim->file + *offs++ );
            obj->parts[idx].rot.vx += data[0];
            obj->parts[idx].rot.vy += data[1];
            obj->parts[idx].rot.vz += data[2];
        }
        if ( flags & 0x40 ) {
            data = (s16 *)( anim->file + *offs++ );
            obj->parts[idx].scale.vx = obj->parts[idx].scale.vx * data[0] >> 12;
            obj->parts[idx].scale.vy = obj->parts[idx].scale.vy * data[1] >> 12;
            obj->parts[idx].scale.vz = obj->parts[idx].scale.vz * data[2] >> 12;
        }
        if ( flags & 0x80 ) {
            data = (s16 *)( anim->file + *offs );
            obj->parts[idx].trans.vx += data[0];
            obj->parts[idx].trans.vy += data[1];
            obj->parts[idx].trans.vz += data[2];
        }
    } else {
        obj->parts[idx].dirty = 1;
        if ( flags & 0x20 ) {
            data = (s16 *)( anim->file + *offs++ );
            obj->parts[idx].rot.vx = data[0];
            obj->parts[idx].rot.vy = data[1];
            obj->parts[idx].rot.vz = data[2];
        }
        if ( flags & 0x40 ) {
            data = (s16 *)( anim->file + *offs++ );
            obj->parts[idx].scale.vx = data[0];
            obj->parts[idx].scale.vy = data[1];
            obj->parts[idx].scale.vz = data[2];
        }
        if ( flags & 0x80 ) {
            data = (s16 *)( anim->file + *offs );
            obj->parts[idx].trans.vx = data[0];
            obj->parts[idx].trans.vy = data[1];
            obj->parts[idx].trans.vz = data[2];
        }
    }
}

/*
================
Btl_PosePart

Sets part idx of obj's model from data by flags (0x10: add to it instead): 0x20 its rotation,
0x40 its scale (multiplied, 4096 = 1), 0x80 its translation, three halfwords each
================
*/
void Btl_PosePart( btlObj_t *obj, s32 idx, s32 flags, s16 *data )
{
    if ( flags & 0x10 ) {
        obj->parts[idx].dirty = 2;
        if ( flags & 0x20 ) {
            obj->parts[idx].rot.vx += data[0];
            obj->parts[idx].rot.vy += data[1];
            obj->parts[idx].rot.vz += data[2];
            data += 3;
        }
        if ( flags & 0x40 ) {
            obj->parts[idx].scale.vx = obj->parts[idx].scale.vx * data[0] >> 12;
            obj->parts[idx].scale.vy = obj->parts[idx].scale.vy * data[1] >> 12;
            obj->parts[idx].scale.vz = obj->parts[idx].scale.vz * data[2] >> 12;
            data += 3;
        }
        if ( flags & 0x80 ) {
            obj->parts[idx].trans.vx += data[0];
            obj->parts[idx].trans.vy += data[1];
            obj->parts[idx].trans.vz += data[2];
        }
    } else {
        obj->parts[idx].dirty = 1;
        if ( flags & 0x20 ) {
            obj->parts[idx].rot.vx = data[0];
            obj->parts[idx].rot.vy = data[1];
            obj->parts[idx].rot.vz = data[2];
            data += 3;
        }
        if ( flags & 0x40 ) {
            obj->parts[idx].scale.vx = data[0];
            obj->parts[idx].scale.vy = data[1];
            obj->parts[idx].scale.vz = data[2];
            data += 3;
        }
        if ( flags & 0x80 ) {
            obj->parts[idx].trans.vx = data[0];
            obj->parts[idx].trans.vy = data[1];
            obj->parts[idx].trans.vz = data[2];
        }
    }
}

/*
================
func_80076104

Empty: command 9 of Btl_AnimateObj's model script lands here
================
*/
void func_80076104( btlObj_t *obj, s32 idx, s32 flags )
{
}

/*
================
Btl_ComposePart

Composes the matrix of part idx with its parent's, the parent's first when it is still to do
================
*/
void Btl_ComposePart( btlObj_t *obj, s32 idx )
{
    s32 parent;

    parent = obj->parts[idx].parent;
    if ( parent != 0 ) {
        if ( obj->parts[parent].dirty ) {
            Btl_ComposePart( obj, parent );
        }
        CompMatrix( &obj->parts[parent].matrix, &obj->parts[idx].matrix,
                    &obj->parts[idx].matrix );
    }
    obj->parts[idx].dirty = 0;
}

/* ===== The animated sprites (quad animations) ===== */

INCLUDE_ASM("asm/main/nonmatchings/btl_anim", Btl_StepQuadAnim);
#ifdef NON_MATCHING
// NON_MATCHING: one instruction: retail has the constant 1 of "--mdl->loops == 1" in a2 from
// the top of the tick block (filled into the delay slot of the btlFrameMode test); here it is
// loaded at the compare. EU (cdk) holds it in a register too, so it is source: a variable set to
// 1 there whose other uses fold away (a flag "run = 1" gives the a2 but not the CFG). Permuter
// (temps, 600 s): nothing below the base. The two "== 0x8000 ? 0x8000" stores of frameLeft are
// retail's (a no-op store in the set-up) and still want their source form
// Lane near-55 (make why): the only residue is that 1 (temporaries; EU the same, so source).
// Probably a pseudo holding 1, set in the btlFrameMode block, that cse reuses for the compare;
// the || as a value (local or static inline helper) keeps its 0/1 test (341 words for 336, worse)
// Lane 92: the li is filled from before the btlFrameMode branch (a2 = 1 on both paths), so its
// source sits between the paused and btlFrameMode tests. No-change: ctx->quadCount read in the test
// and quad set in the else (EU reloads it there; cdk still merges); worse: run flag set in the
// condition (340), helpers returning the test as if/return (338..341). Decisions V/W need US or
// EU exact first: neither is (EU also 1 word plus the 5D2C reload and the loop's register swap)
/*
================
Btl_StepQuadAnim

Steps the animation of mdl and, on pass 0 when it is drawn (shown), queues the quads of its
current part as the next POLY_FT4s of quadLists[0] (frame buffer buf), with their corners in
ctx->quads, up to 256. A new entry (entry differs from entrySet) loads the file again (6, 8
for flag 0x8, else 1, 1) and starts it. Frames held at 0x8000 do not count down
================
*/
void Btl_StepQuadAnim( btlQuadAnim_t *mdl, s32 buf, s32 pass, s32 flags )
{
    btlCtx_t            *ctx;
    fldAnimCell_t       *cell;
    POLY_FT4            *p;
    quadPair_t  *entry;
    s16                 (*xy)[2];
    s32                 n;
    s32                 quad;

    ctx = btlCtx;
    if ( mdl->entry != mdl->entrySet ) {
        if ( flags & 0x8 ) {
            mdl->file = Btl_GetFile( 6, 8 );
        } else {
            mdl->file = Btl_GetFile( 1, 1 );
        }
        mdl->entries = (fldAnimEntry_t *)( (u8 *)mdl->file + ( mdl->file[0] + 16 ) );
        mdl->frames = (fldAnimFrame_t *)( (u8 *)mdl->file + ( mdl->file[1] + 16 ) );
        mdl->parts = (fldAnimPart_t *)( (u8 *)mdl->file + ( mdl->file[2] + 16 ) );
        mdl->cells = (fldAnimCell_t *)( (u8 *)mdl->file + ( mdl->file[3] + 16 ) );
        mdl->entrySet = mdl->entry;
        mdl->stepped = 0;
        mdl->entryLeft = mdl->entries[mdl->entry].count;
        mdl->frame = mdl->entries[mdl->entry].first;
        mdl->frameLeft = mdl->frames[mdl->frame].hold;
        if ( mdl->frameLeft == 0x8000 ) {
            mdl->frameLeft = 0x8000;
        }
        mdl->part = mdl->frames[mdl->frame].part;
        if ( mdl->part != 0xFFFF ) {
            mdl->partCells = mdl->parts[mdl->part].firstCell;
        }
        mdl->paused = 0;
    }
    if ( mdl->frameLeft != 0x8000 && mdl->paused == 0
         && ( !( btlFrameMode & BTLMODE_CAMERA ) || D_800D2D5C == 4 ) ) {
        if ( mdl->frameLeft-- == 0 ) {
            if ( --mdl->entryLeft != 0 ) {
                mdl->frame++;
                mdl->stepped++;
            } else {
                mdl->entryLeft = mdl->entries[mdl->entry].count;
                mdl->frame = mdl->entries[mdl->entry].first;
                mdl->stepped = 0;
                if ( mdl->loops != 0 && --mdl->loops == 1 ) {
                    mdl->shown = 0;
                    mdl->paused = 0;
                }
            }
            mdl->frameLeft = mdl->frames[mdl->frame].hold;
            if ( mdl->frameLeft == 0x8000 ) {
                mdl->frameLeft = 0x8000;
            } else {
                mdl->frameLeft--;
            }
            mdl->part = mdl->frames[mdl->frame].part;
            if ( mdl->part != 0xFFFF ) {
                mdl->partCells = mdl->parts[mdl->part].firstCell;
            }
            if ( mdl->frameLeft == 0x8000 ) {
                goto held;
            }
        }
        if ( mdl->part == 0xFFFF ) {
            return;
        }
    } else {
held:
        if ( mdl->part == 0xFFFF ) {
            mdl->entryLeft = 1;
            mdl->frameLeft = 0;
            return;
        }
    }
    if ( mdl->shown == 0 || ( pass & 1 ) ) {
        return;
    }
    n = mdl->partCells;
    mdl->cell = mdl->parts[mdl->part].cell;
    while ( --n != -1 ) {
        if ( ctx->quadCount >= 256 ) {
            return;
        }
        cell = &mdl->cells[mdl->cell];
        if ( cell->hidden ) {
            mdl->cell++;
        } else {
            quad = ctx->quadCount;
            entry = &quadLists[0].quads[quad];
            p = &entry->poly[buf];
            p->tpage = cell->tpage;
            p->clut = cell->clut;
            p->code = ( p->code & ~2 ) | cell->flags;
            xy = ctx->quads[quad];
            xy[0][0] = cell->corners[0].vx;
            xy[0][1] = cell->corners[0].vy;
            xy[1][0] = cell->corners[1].vx;
            xy[1][1] = cell->corners[1].vy;
            xy[2][0] = cell->corners[2].vx;
            xy[2][1] = cell->corners[2].vy;
            xy[3][0] = cell->corners[3].vx;
            xy[3][1] = cell->corners[3].vy;
            setUV4( p, cell->u, cell->v,
                    cell->u + cell->w, cell->v,
                    cell->u, cell->v + cell->h,
                    cell->u + cell->w, cell->v + cell->h );
            setRGB0( p, 0x80, 0x80, 0x80 );
            mdl->cell++;
            ctx->quadCount++;
        }
    }
}
#endif

/*
================
Btl_DrawQuadAnim

Projects the quads of mdl that Btl_StepQuadAnim queued (ctx->quads, up to mdl->quadEnd) at z 0
with the matrix the caller set, into the corners of their POLY_FT4s of dst (frame buffer buf), and
adds each to ot at its depth, or at 1/32 of it for the layers with a short table (layer other than
2). A quad is left out when the GTE raised its error flag or no flag at all, or from depth 0x800
on. ctx->quadCount ends past them, where the next model's quads start
================
*/
void Btl_DrawQuadAnim( quadList_t *dst, btlQuadAnim_t *mdl, u_long *ot, s32 buf, s32 layer )
{
    SVECTOR     v[4];
    long        flag;
    long        otz;
    btlCtx_t    *ctx;
    quadPair_t  *entry;
    POLY_FT4    *p;
    s16         (*xy)[4][2];
    s32         i;
    s32         depth;

    ctx = btlCtx;
    entry = &dst->quads[ctx->quadCount];
    xy = &ctx->quads[ctx->quadCount];
    v[0].vz = v[1].vz = v[2].vz = v[3].vz = 0;
    for ( i = ctx->quadCount; i < mdl->quadEnd; i++, entry++, xy++ ) {
        p = &entry->poly[buf];
        v[0].vx = ( *xy )[0][0];
        v[0].vy = ( *xy )[0][1];
        v[1].vx = ( *xy )[1][0];
        v[1].vy = ( *xy )[1][1];
        v[2].vx = ( *xy )[2][0];
        v[2].vy = ( *xy )[2][1];
        v[3].vx = ( *xy )[3][0];
        v[3].vy = ( *xy )[3][1];
        gte_ldv3( &v[0], &v[1], &v[2] );
        gte_rtpt();
        gte_stsxy3( &p->x0, &p->x1, &p->x2 );
        gte_ldv0( &v[3] );
        gte_rtps();
        gte_stsxy( &p->x3 );
        gte_stflg( &flag );
        gte_stszotz( &otz );
        if ( flag > 0 ) {
            depth = otz;
            if ( depth < 0x800 ) {
                if ( layer == 2 ) {
                    addPrim( &ot[depth], p );
                } else {
                    depth >>= 5;
                    addPrim( &ot[depth], p );
                }
            }
        }
    }
    ctx->quadCount = i;
}
