// btl_draw.c -- the battle's drawing: the state dispatch (Btl_RunState), the models' animation
// scripts (part poses and matrices), the animated sprites, the meshes (model, shadow, field), the
// TMD models and the lines, the camera and the draw passes of Btl_Draw, the model and line-set
// records (invented names, R7; boundary evidence in reports/units.md section 5)
// Starts at file offset 0x6491C of WILDARMS.EXE, formerly 6491C.c; the file name is invented (R7).

#define LAYER_GLOW_COUNTS_AS_POINTER  /* decision I: see fld_layer.h */
#include "common.h"
#include "main/main.h"

#include <inline_c.h>

// BUG: the original compiled this unit against a pointer declaration of fld_layer's layer counts
// layerGlowCounts (decision I): only the unreachable Btl_AddLayer reads it, as a pointer.
// RULE-EXCEPTION: R2, retail loads it as an s32 * and stores through it; no declaration shared
// with fld_layer gives those bytes (an array of pointers, struct or union: 13 words differ)
extern s32              *layerGlowCounts;  // RULE-EXCEPTION: R2, decision I (see above)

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

INCLUDE_ASM("asm/main/nonmatchings/btl_draw", Btl_StepQuadAnim);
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

INCLUDE_ASM("asm/main/nonmatchings/btl_draw", Btl_DrawQuadAnim);

/* ===== The meshes: model, shadow and field ===== */

/*
================
Btl_DrawMesh

Draws model id's tex into ot: per group (a part) not hidden by bit 0 of ctx->partFlags, its
matrix base times the part's (in ctx->drawMatrices), the light matrix and the camera's, then the
group's blocks of kind 0xA (lit by normals unless flag 0x8) and 0xE, unless tex flag 0x2

The three stack arguments are copied into locals at entry (decision P): byte-exact in US (2.7.2)
and in EU (cdk, make eucheck) only so (lane 52). Retail gives them homes of their own (normals
$fp, work $s3, base a new slot at 0x28, frame 0x68); read directly, GCC uses their incoming slots
(frame 0x60). Btl_DrawShadow has the same copies of its two stack arguments.
Other spellings, read directly (lane 53; each is the uncopied build unless noted):
- K&R definition, register on the parameters, const pointers (u8 *const), array parameters
  (MATRIX base[1]): no change
- the body as a static inline the function calls: no change (the inline uses the parameters'
  pseudos, it does not copy them)
- address taken (&base): all three live in their incoming slots, frame 0x58
- narrow or K&R narrow types: a copy, but with sll/sra (retail has plain lw); and the callers
  pass pointers
- a parameter assigned again or stepped in a loop: it gets a register, but needs code retail
  lacks; a struct by value: the caller stores each pointer itself (Btl_DrawObjs)
flags is the 8th word: Btl_DrawObjs passes obj->flags at sp+0x1C, and the body never reads it
================
*/
void Btl_DrawMesh( btlMesh_t *tex, s32 id, u_long *ot, s32 flag, u8 *normals, MATRIX *work,
                    MATRIX *base, s32 flags )
{
    btlCtx_t *ctx;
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
    ctx = btlCtx;
    tex->cursor = (u_long *)( tex->data + 0xC );
    tex->groups = *tex->cursor;
    tex->cursor++;
    for ( g = 0; g < tex->groups; g++ ) {
        if ( ctx->partFlags[id][g] & 0x1 ) {
            tex->blocksLeft = *tex->cursor;
            tex->cursor += tex->blocksLeft + 1;
            continue;
        }
        CompMatrix( b, &ctx->partMatrices[id][g], &ctx->drawMatrices[g] );
        MulMatrix0( &ctx->light.matrix, &ctx->drawMatrices[g], w );
        SetLightMatrix( w );
        CompMatrix( &ctx->cam.matrix, &ctx->drawMatrices[g], w );
        SetRotMatrix( w );
        SetTransMatrix( w );
        tex->blocksLeft = *tex->cursor;
        tex->cursor++;
        for ( i = 0; i < tex->blocksLeft; i++ ) {
            tex->block = (btlMeshBlock_t *)( tex->data + *tex->cursor );
            tex->cursor++;
            if ( tex->flags & OBJF_HIDDEN ) {
                continue;
            }
            switch ( tex->block->kind & 0xF ) {
            case 0xA:
                if ( tex->flags & OBJF_UNLIT ) {
                    Btl_DrawBlockGT3( tex->block, tex->verts, ot, 14, flag );
                } else {
                    Btl_DrawBlockGT3Lit( tex->block, tex->verts, n, &ctx->colorGT3, ot, 14, flag );
                }
                break;
            case 0xE:
                Btl_DrawBlockG3( tex->block, tex->verts, ot, 14, flag );
                break;
            }
        }
    }
}

/*
================
Btl_DrawShadow

Draws the shadow of model id's tex into ot: per group (a part) not hidden by bit 0 of
ctx->partFlags, the shadow blocks (kind 0xC) in the part's matrix (ctx->drawMatrices), their
vertices cast along the light ctx->lightDir onto the ground (Btl_CastShadow) and drawn in the
camera turned by ctx->shadowMatrix (Btl_DrawShadowBlock, depth 9)

Out and view are copied into locals at entry (decision P, as Btl_DrawMesh's stack arguments),
and an unused MATRIX sits among the locals (B3: EU keeps the same 0x20): byte-exact in US (2.7.2)
and in EU (cdk, make eucheck) only so. Read directly, GCC uses their incoming slots and the
frame is 0x30 smaller. The same other spellings as Btl_DrawMesh (lane 53) give
the uncopied build
================
*/
void Btl_DrawShadow( btlMesh_t *tex, s32 id, u_long *ot, s32 flag, VECTOR *out,
                    view_t *view )
{
    btlCtx_t *ctx;
    s32             dx;
    s32             dz;
    u32             g;
    s32             i;
    // R36: declared, unused; EU (cdk) keeps the same 0x20 (make eucheck: source)
    MATRIX          m;
    // R36: copies of the stack arguments (decision P); US and EU (cdk) exact only with them,
    // lane 53's eight other spellings give the uncopied frame (see Btl_DrawMesh)
    VECTOR          *o;
    view_t   *w;

    o = out;
    w = view;
    ctx = btlCtx;
    tex->cursor = (u_long *)( tex->data + 0xC );
    tex->groups = *tex->cursor;
    tex->cursor++;
    for ( g = 0; g < tex->groups; g++ ) {
        if ( ctx->partFlags[id][g] & 0x1 ) {
            tex->blocksLeft = *tex->cursor;
            tex->cursor += tex->blocksLeft + 1;
            continue;
        }
        dx = ( ctx->lightDir.vx << 12 ) / ctx->lightDir.vy;
        dz = ( ctx->lightDir.vz << 12 ) / ctx->lightDir.vy;
        MulMatrix0( &ctx->cam.matrix, &ctx->shadowMatrix, &ctx->shadowCamMatrix );
        tex->blocksLeft = *tex->cursor;
        tex->cursor++;
        for ( i = 0; i < tex->blocksLeft; i++ ) {
            SetRotMatrix( &ctx->drawMatrices[g] );
            SetTransMatrix( &ctx->drawMatrices[g] );
            tex->block = (btlMeshBlock_t *)( tex->data + *tex->cursor );
            tex->cursor++;
            if ( ( tex->block->kind & 0xF ) == 0xC ) {
                Btl_CastShadow( tex, o, w, dx, dz );
                SetRotMatrix( &ctx->shadowCamMatrix );
                SetTransMatrix( &ctx->cam.matrix );
                Btl_DrawShadowBlock( tex->block, tex->shadowVerts, ot, 9, flag );
            }
        }
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: the group walk is exact; loop wall in the record loop: retail keeps two
// pointers, to poly[0] and poly[2] (poly[1] at -4), stepped by 0x4C held in a register;
// here GCC keeps one record pointer. Tried: rec++ and rec[i].
// Lane 99: EU (cdk) has the same two pointers and the same 0x4C register (make why: source, 23
// words in both). Also tried: a u_long * to poly for [0] (load and mark) with [1], [2] via
// rec[i] (no change), an inner j loop over the three offsets (53), i as s16/u16/u8/u32 (none
// closer), rec++ (23 words; GCC rebases rec to &poly[0] but keeps one pointer). Permuter
// default 15 min: 965 -> 795, only by reusing g as a temp (not source). Open
/*
================
Btl_MarkGroundFaces

Marks (bit 15 of its first vertex offset) every record of the first block of each group of tex's
model whose three vertices all lie at a height of -10 or more
================
*/
void Btl_MarkGroundFaces( btlMesh_t *tex )
{
    btlMeshFT3_t        *rec;
    SVECTOR             *v[3];
    u32                 g;
    s32                 i;

    tex->cursor = (u_long *)( tex->data + 0xC );
    tex->groups = *tex->cursor;
    tex->cursor++;
    for ( g = 0; g < tex->groups; g++ ) {
        tex->blocksLeft = *tex->cursor;
        tex->cursor++;
        tex->block = (btlMeshBlock_t *)( tex->data + *tex->cursor );
        tex->cursor++;
        rec = (btlMeshFT3_t *)( tex->block + 1 );
        for ( i = 0; i < tex->block->count; i++ ) {
            v[0] = (SVECTOR *)( tex->verts + ( rec[i].vertOffsets[0] & 0x7FFF ) );
            v[1] = (SVECTOR *)( tex->verts + ( rec[i].vertOffsets[1] & 0x7FFF ) );
            v[2] = (SVECTOR *)( tex->verts + ( rec[i].vertOffsets[2] & 0x7FFF ) );
            if ( v[0]->vy >= -10 && v[1]->vy >= -10 && v[2]->vy >= -10 ) {
                rec[i].vertOffsets[0] |= 0x8000;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/btl_draw", Btl_MarkGroundFaces);
#endif

/*
================
Btl_DrawFieldMesh

Draws the first block of each group of tex's model (kind 0x8, Btl_DrawFieldBlock) at the depth of
pos, into ot[0] at 11 when fieldInBack flags the background btlBackdropId, else into ot[2] at 14, in
the colour ctx->fieldColor
================
*/
void Btl_DrawFieldMesh( btlCtx_t *ctx, btlMesh_t *tex, u_long **ot, s32 buf, VECTOR *pos )
{
    SVECTOR v;
    long    sxy;
    long    p;
    long    flag;
    long    otz;
    u32     g;

    tex->cursor = (u_long *)( tex->data + 0xC );
    tex->groups = *tex->cursor;
    tex->cursor++;
    for ( g = 0; g < tex->groups; g++ ) {
        tex->blocksLeft = *tex->cursor;
        tex->cursor++;
        tex->block = (btlMeshBlock_t *)( tex->data + *tex->cursor );
        tex->cursor++;
        v.vx = pos->vx;
        v.vy = pos->vy;
        v.vz = pos->vz;
        otz = RotTransPers( &v, &sxy, &p, &flag );
        if ( fieldInBack[btlBackdropId] ) {
            Btl_DrawFieldBlock( tex->block, tex->verts, ot[0], 11, ot[0], 11, buf, &ctx->fieldColor,
                           otz );
        } else {
            Btl_DrawFieldBlock( tex->block, tex->verts, ot[2], 14, ot[0], 11, buf, &ctx->fieldColor,
                           otz );
        }
    }
}

/*
================
Btl_AddLayer

When ctx's layer is not black and is drawn (LAYERF_DRAWN), adds the first *layerGlowCounts quads
of buffer buf of layerGlowPrims (set up by btl_main's Btl_InitLayerPrims) to entry 0x7FF of ot

BUG: dereferences fld_layer's layer count layerGlowCounts as a pointer (this unit's declaration,
decision I). Referenced nowhere (no jal, data word or address pair in main or any overlay)
================
*/
void Btl_AddLayer( u_long *ot, s32 buf, btlCtx_t *ctx )
{
    POLY_FT4        *prim;
    s32             i;

    if ( ctx->layer.bright == 0 ) {
        return;
    }
    if ( ( ctx->layer.flags & LAYERF_DRAWN ) != LAYERF_DRAWN ) {
        return;
    }
    prim = &layerGlowPrims[buf][0][0];
    for ( i = 0; i < *layerGlowCounts; i++, prim++ ) {
        addPrim( &ot[BTL_OT_LEN - 1], prim );
    }
}

/* ===== The TMD models and the lines ===== */

INCLUDE_ASM("asm/main/nonmatchings/btl_draw", Btl_DrawTmd);
#ifdef NON_MATCHING
/*
================
Btl_DrawTmd

Draws the first object of rec's TMD model (its matrix set on the GTE) from the primitives at
*ft3 and *f3: first its run of mode 0x25 packets (textured, flat, not lit) as POLY_FT3s, then
its run of mode 0x21 (flat, not lit) as POLY_F3s, each one facing the camera (or two-sided,
mode bit 0x2) and in front (depth below BTL_OT_LEN) into ot at its depth (layer 2) or its
depth / 32. MDLF_COLOR takes the colour from rec's color, MDLF_OPAQUE makes the textured ones
opaque, MDLF_CLUT puts them on CLUT row clutRow (8: black and opaque); *ft3 and *f3 are left at the
next free primitives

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
void Btl_DrawTmd( btlModel_t *rec, POLY_FT3 **ft3, POLY_F3 **f3, u_long *ot, s32 layer )
{
    btlCtx_t            *ctx;
    btlTmd_t            *tmd;
    tmdHeader_t         *hdr;
    tmdTNF3_t           *tnf3;
    tmdNF3_t            *nf3;
    POLY_FT3            *pft3;
    POLY_F3             *pf3;
    long                opz;
    u_long              otz;
    u_long              i;

    tmd = &rec->tmd;
    tmd->obj = (u_long *)tmd->top;
    tmd->vertTop = tmd->top + tmd->obj[0];
    tmd->normalTop = tmd->top + tmd->obj[2];
    tmd->primTop = tmd->top + tmd->obj[4];
    i = 0;
    ctx = btlCtx;
    hdr = (tmdHeader_t *)tmd->primTop;
    pft3 = *ft3;
    pf3 = *f3;
    if ( ( hdr->mode & 0x25 ) == 0x25 ) {
        for ( ; i < tmd->obj[5]; i++ ) {
            if ( ( hdr->mode & 0x25 ) != 0x25 ) {
                break;
            }
            ctx->tmdColor.cd = hdr->mode;
            hdr++;
            tnf3 = (tmdTNF3_t *)hdr;
            gte_ldv3( (SVECTOR *)tmd->vertTop + tnf3->v0, (SVECTOR *)tmd->vertTop + tnf3->v1,
                      (SVECTOR *)tmd->vertTop + tnf3->v2 );
            gte_rtpt();
            gte_nclip();
            gte_stopz( &opz );
            gte_avsz3();
            if ( ( ctx->tmdColor.cd & 0x2 ) || opz > 0 ) {
                gte_stsxy3( &pft3->x0, &pft3->x1, &pft3->x2 );
                gte_stotz( &otz );
                if ( otz < BTL_OT_LEN ) {
                    if ( rec->flags & MDLF_OPAQUE ) {
                        pft3->code = ctx->tmdColor.cd & 0xFC;
                    } else {
                        pft3->code = ctx->tmdColor.cd & 0xFE;
                    }
                    if ( rec->flags & MDLF_COLOR ) {
                        setRGB0( pft3, rec->color[0], rec->color[1], rec->color[2] );
                    } else {
                        setRGB0( pft3, tnf3->r0, tnf3->g0, tnf3->b0 );
                    }
                    setUV3( pft3, tnf3->tu0, tnf3->tv0, tnf3->tu1, tnf3->tv1, tnf3->tu2,
                            tnf3->tv2 );
                    pft3->tpage = tnf3->tpage;
                    pft3->clut = tnf3->clut;
                    if ( rec->flags & MDLF_CLUT ) {
                        pft3->clut &= 0xFFC0;
                        if ( rec->clutRow == 8 ) {
                            setRGB0( pft3, 0, 0, 0 );
                            setSemiTrans( pft3, 0 );
                        } else {
                            pft3->clut |= rec->clutRow;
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
            hdr = (tmdHeader_t *)( tnf3 + 1 );
        }
    }
    if ( ( hdr->mode & 0x25 ) == 0x21 ) {
        for ( ; i < tmd->obj[5]; i++ ) {
            if ( ( hdr->mode & 0x25 ) != 0x21 ) {
                break;
            }
            ctx->tmdColor.cd = hdr->mode;
            hdr++;
            nf3 = (tmdNF3_t *)hdr;
            gte_ldv3( (SVECTOR *)tmd->vertTop + nf3->v0, (SVECTOR *)tmd->vertTop + nf3->v1,
                      (SVECTOR *)tmd->vertTop + nf3->v2 );
            gte_rtpt();
            gte_nclip();
            gte_stopz( &opz );
            gte_avsz3();
            if ( ( ctx->tmdColor.cd & 0x2 ) || opz > 0 ) {
                gte_stsxy3( &pf3->x0, &pf3->x1, &pf3->x2 );
                gte_stotz( &otz );
                if ( otz < BTL_OT_LEN ) {
                    pf3->code = ctx->tmdColor.cd & 0xF0;
                    if ( rec->flags & MDLF_COLOR ) {
                        setRGB0( pf3, rec->color[0], rec->color[1], rec->color[2] );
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
            hdr = (tmdHeader_t *)( nf3 + 1 );
        }
    }
    *ft3 = pft3;
    *f3 = pf3;
}
#endif

/*
================
Btl_DrawLines

Draws part's lines (its records at data) into ot from the LINE_G2s at *cursor: each one in front
(depth below BTL_OT_LEN) at its depth (LSF_SORTED), at its depth / 32 (LSF_WORLD) or at the back,
semi-transparent with LSF_SEMI, which also adds the DR_MODE of mode at the back; *cursor is
left at the next free LINE_G2. m, the part's matrix that its only caller Btl_DrawLineSets passes,
is not read
================
*/
void Btl_DrawLines( btlLineSet_t *part, LINE_G2 **cursor, btlLine_t *data,
                    u_long *ot, MATRIX *m )
{
    LINE_G2 *prim;
    long    p;
    long    flag;
    u32     z;          // the sum of the two depths
    u32     i;

    prim = *cursor;
    for ( i = 0; i < part->count; i++, prim++, data++ ) {
        z = RotTransPers( &data->p0, (long *)&prim->x0, &p, &flag )
            + RotTransPers( &data->p1, (long *)&prim->x1, &p, &flag );
        if ( z / 2 < BTL_OT_LEN ) {
            setRGB0( prim, data->color0.r, data->color0.g, data->color0.b );
            setRGB1( prim, data->color1.r, data->color1.g, data->color1.b );
            setSemiTrans( prim, 0 );
            if ( part->flags & LSF_SORTED ) {
                addPrim( ot + z / 2, prim );
            } else {
                if ( part->flags & LSF_SEMI ) {
                    setSemiTrans( prim, 1 );
                }
                if ( part->flags & LSF_WORLD ) {
                    addPrim( ot + z / 64, prim );
                } else {
                    addPrim( ot + ( BTL_OT_SHORT_LEN - 2 ), prim );
                }
            }
        }
    }
    if ( ( part->flags & LSF_SEMI ) && !( part->flags & LSF_SORTED ) ) {
        Btl_AddDrMode( ot + ( BTL_OT_SHORT_LEN - 2 ), part->mode );
    }
    *cursor = prim;
}

/* ===== The camera, the frame's animation and the draw passes ===== */

/*
================
Btl_SetCamera

Sets the GTE up for the camera of ctx->cam (move 0 looking at move 1): offset and screen from
ctx->offsetX, rot the turn towards move 1, out its offset turned by it, then ctx->cam.matrix
the camera's rotation and ctx->cam.turnMatrix that times the turn of ctx->turn; v is scratch
================
*/
void Btl_SetCamera( btlCtx_t *ctx, SVECTOR *v, VECTOR *out, SVECTOR *rot )
{
    MATRIX m;
    // EU (cdk) keeps the same 0x20 (make eucheck: source); one MATRIX, the type of m.
    // R36: declared, unused
    MATRIX lm;

    SetGeomOffset( ctx->offsetX, ctx->offsetY );
    SetGeomScreen( ctx->projDist );
    rot->vx = 0;
    rot->vy = -ratan2( ctx->cam.moves[CAM_AT].pos.vx - ctx->cam.moves[CAM_EYE].pos.vx,
                       ctx->cam.moves[CAM_AT].pos.vz - ctx->cam.moves[CAM_EYE].pos.vz )
              & 0xFFF;
    rot->vz = 0;
    RotMatrix( rot, &m );
    SetRotMatrix( &m );
    v->vx = ctx->cam.moves[CAM_AT].pos.vx - ctx->cam.moves[CAM_EYE].pos.vx;
    v->vy = ctx->cam.moves[CAM_AT].pos.vy - ctx->cam.moves[CAM_EYE].pos.vy;
    v->vz = ctx->cam.moves[CAM_AT].pos.vz - ctx->cam.moves[CAM_EYE].pos.vz;
    ApplyRotMatrix( v, out );
    rot->vx = ( 0x400 - ratan2( out->vz, ctx->cam.moves[CAM_AT].pos.vy
                                         - ctx->cam.moves[CAM_EYE].pos.vy ) )
              & 0xFFF;
    ctx->cam.angles.vx = rot->vx;
    ctx->cam.angles.vy = rot->vy;
    *v = ctx->cam.angles;
    v->vz = 0;
    RotMatrix( v, &ctx->cam.matrix );
    *v = ctx->turn;
    v->vz = ctx->cam.angles.vz;
    RotMatrix( v, &ctx->cam.turnMatrix );
    MulMatrix2( &ctx->cam.turnMatrix, &ctx->cam.matrix );
}

/*
================
Btl_AnimateObjs

Advances the animation clock ctx->clock by clockStep (unless system flag 0x4 is set) and runs
the animations of the models in use (btlObjs records with flag 0x1): every one each frame in
mode 1 of vsyncMode, else two of each three at the clock's steps 0x200, 0x400 and 0x600
================
*/
s32 Btl_AnimateObjs( btlCtx_t *ctx )
{
    btlObj_t *obj;
    s32             i;

    if ( !( runFlags & RUNF_MENU ) ) {
        ctx->clock += ctx->clockStep;
        if ( vsyncMode & 0x1 ) {
            obj = btlObjs;
            for ( i = 0; i < 12; i++, obj++ ) {
                if ( obj->flags & OBJF_LIVE ) {
                    Btl_AnimateObj( i, ctx );
                }
            }
            ctx->clock &= 0x1FF;
        } else {
            switch ( ctx->clock ) {
            case 0x200:
                obj = &btlObjs[1];
                for ( i = 1; i < 12; i += 3, obj += 3 ) {
                    if ( obj->flags & OBJF_LIVE ) {
                        Btl_AnimateObj( i, ctx );
                    }
                }
                obj = &btlObjs[2];
                for ( i = 2; i < 12; i += 3, obj += 3 ) {
                    if ( obj->flags & OBJF_LIVE ) {
                        Btl_AnimateObj( i, ctx );
                    }
                }
                break;
            case 0x400:
                obj = &btlObjs[0];
                for ( i = 0; i < 12; i += 3, obj += 3 ) {
                    if ( obj->flags & OBJF_LIVE ) {
                        Btl_AnimateObj( i, ctx );
                    }
                }
                obj = &btlObjs[2];
                for ( i = 2; i < 12; i += 3, obj += 3 ) {
                    if ( obj->flags & OBJF_LIVE ) {
                        Btl_AnimateObj( i, ctx );
                    }
                }
                break;
            case 0x600:
                obj = &btlObjs[0];
                for ( i = 0; i < 12; i += 3, obj += 3 ) {
                    if ( obj->flags & OBJF_LIVE ) {
                        Btl_AnimateObj( i, ctx );
                    }
                }
                obj = &btlObjs[1];
                for ( i = 1; i < 12; i += 3, obj += 3 ) {
                    if ( obj->flags & OBJF_LIVE ) {
                        Btl_AnimateObj( i, ctx );
                    }
                }
                break;
            }
            if ( ctx->clock >= 0x600 ) {
                ctx->clock -= 0x600;
            }
        }
    }
    return 0;
}

/*
================
Btl_DrawObjs

Draws the 12 btlObjs records in use (OBJF_LIVE): the record's matrix in the camera (kept in
btlObjViews), its screen position and depth (0 when off screen or at BTL_OT_LEN and beyond, and
then it is not drawn), the light (the record's own colour with OBJF_OWN_LIGHT, else the field's
light turned towards it), its model (Btl_DrawMesh; OBJF_BLINK flips OBJF_HIDDEN), and with shadow
flag 0x1 its shadow (Btl_DrawShadow) when the light is high enough

US and EU (cdk) are exact only with this spelling (make why): tex set twice keeps &obj->shadowMesh
from being the loop's last giv, so the record's address givs are reduced to &obj->shadow; layerOt
and normals load ot[2], ot[1] and normals before the flags store and the vertex loop; light is
EU's hoisted pointer; otz gives the sign extension before the flag test
================
*/
void Btl_DrawObjs( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out )
{
    btlCtx_t *ctx;
    btlObj_t *obj;
    view_t   *view;
    btlMesh_t *tex;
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

    ctx = btlCtx;
    obj = btlObjs;
    for ( i = 0; i < 12; i++, obj++ ) {
        if ( !( obj->flags & OBJF_LIVE ) ) {
            continue;
        }
        view = &obj->view;
        SetRotMatrix( &ctx->cam.matrix );
        RotMatrixYXZ( &view->rot, &m );
        ScaleMatrix( &m, &view->scale );
        TransMatrix( &m, &ctx->centre );
        v->vx = view->trans.vx - ctx->cam.moves[CAM_EYE].pos.vx;
        v->vy = view->trans.vy - ctx->cam.moves[CAM_EYE].pos.vy;
        v->vz = view->trans.vz - ctx->cam.moves[CAM_EYE].pos.vz;
        ApplyRotMatrix( v, out );
        TransMatrix( &ctx->cam.matrix, out );
        SetTransMatrix( &ctx->cam.matrix );
        MulMatrix0( &ctx->cam.matrix, &m, &m2 );
        SetRotMatrix( &m2 );
        btlObjViews[i].cam = ctx->cam.matrix;
        btlObjViews[i].matrix = m2;
        otz = obj->depth = RotTransPers( &obj->anchor, &obj->screen.sxy, &p, &flag );
        if ( flag <= 0 || otz >= BTL_OT_LEN ) {
            obj->depth = 0;
            continue;
        }
        if ( obj->flags & OBJF_OWN_LIGHT ) {
            SetColorMatrix( &obj->colorMatrix );
            SetBackColor( obj->backColor.r, obj->backColor.g, obj->backColor.b );
            ctx->light.angles = obj->lightAngles;
            obj->lightAngles.vx += 0x80;
            obj->lightAngles.vy += 0x80;
            obj->lightAngles.vz += 0x80;
        } else {
            light = &ctx->light.move.pos;
            SetColorMatrix( &ctx->light.color );
            SetBackColor( ctx->light.back.r, ctx->light.back.g, ctx->light.back.b );
            rot.vx = 0;
            rot.vy = -ratan2( light->vx - view->trans.vx,
                              light->vz - view->trans.vz ) & 0xFFF;
            rot.vz = 0;
            RotMatrix( &rot, &lm );
            SetRotMatrix( &lm );
            v->vx = light->vx - view->trans.vx;
            v->vy = light->vy - view->trans.vy;
            v->vz = light->vz - view->trans.vz;
            ApplyRotMatrix( v, out );
            rot.vx = ( 0x400 - ratan2( out->vz, light->vy
                                                - view->trans.vy ) ) & 0xFFF;
            ctx->light.angles.vx = rot.vx;
            ctx->light.angles.vy = rot.vy;
            ctx->light.angles.vz = 0;
        }
        *v = ctx->light.angles;
        v->vz = 0;
        RotMatrix( v, &ctx->light.matrix );
        *v = ctx->turn;
        v->vz = ctx->light.angles.vz;
        RotMatrix( v, &m2 );
        MulMatrix( &m2, &ctx->light.matrix );
        SetRotMatrix( &m2 );
        MulMatrix0( &ctx->light.matrix, &m, &m2 );
        SetLightMatrix( &m2 );
        out->vx = view->trans.vx - ctx->light.move.pos.vx;
        out->vy = view->trans.vy + ( ( ctx->light.move.pos.vy < 0 )
                                     ? 70 - ctx->light.move.pos.vy
                                     : 70 + ctx->light.move.pos.vy );
        out->vz = view->trans.vz - ctx->light.move.pos.vz;
        VectorNormal( out, &ctx->lightDir );
        tex = &obj->mesh;
        layerOt = ot[2];
        tex->flags = obj->flags;
        normals = (u8 *)obj->normals;
        if ( ( obj->flags & OBJF_BLINK ) && ( frameTimer.vsyncs & 0x2 ) ) {
            obj->flags ^= OBJF_HIDDEN;
        }
        Btl_DrawMesh( tex, i, layerOt, buf, normals, &m2, &m, obj->flags );
        if ( ctx->lightDir.vy > 0x200 && ( obj->shadow & 0x1 )
             && ( ctx->cam.angles.vx < 0x800 || ctx->cam.moves[CAM_EYE].pos.vy < 0 ) ) {
            layerOt = ot[1];
            for ( k = 0; k < 1200; k++ ) {
                if ( ctx->shadowVerts[k].pad == 0 ) {
                    break;
                }
                ctx->shadowVerts[k].pad = 0;
            }
            tex = &obj->shadowMesh;
            Btl_DrawShadow( tex, i, layerOt, buf, pos, view );
        }
    }
}

// Decision B2: pos, rot and lm are declared and unused. They are Btl_DrawObjs's locals between
// its m and its m2, in the same slots among the locals (that function's sp offsets are 8 higher:
// its outgoing area is 0x20, this one's 0x18): this function's declarations look copied from
// it. The chained colour stores (store, reload, store again) need u_char arms in the clamp
/*
================
Btl_DrawField

Draws the battle's field model ctx->fieldView (Btl_DrawFieldMesh), then the backdrop btlBackdrops of
buffer buf at the back of ot[0], in ctx->fieldColor times the field's colour ctx->backdropColor
================
*/
void Btl_DrawField( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out )
{
    btlCtx_t *ctx;
    POLY_G4         *prim;
    u_long          *back;
    MATRIX          m;
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x40, the same slot among its locals
    VECTOR          pos[3];
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x70, the same slot among its locals
    SVECTOR         rot;
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x78, the same slot among its locals
    MATRIX          lm;
    MATRIX          m2;
    s32             r;
    s32             g;
    s32             b;

    ctx = btlCtx;
    SetRotMatrix( &ctx->cam.matrix );
    RotMatrix( &ctx->fieldView.rot, &m );
    ScaleMatrix( &m, &ctx->fieldView.scale );
    TransMatrix( &m, &ctx->fieldView.trans );
    v->vx = ctx->fieldView.trans.vx - ctx->cam.moves[CAM_EYE].pos.vx;
    v->vy = ctx->fieldView.trans.vy - ctx->cam.moves[CAM_EYE].pos.vy;
    v->vz = ctx->fieldView.trans.vz - ctx->cam.moves[CAM_EYE].pos.vz;
    ApplyRotMatrix( v, out );
    TransMatrix( &ctx->cam.matrix, out );
    SetTransMatrix( &ctx->cam.matrix );
    MulMatrix0( &ctx->cam.matrix, &m, &m2 );
    SetRotMatrix( &m2 );
    Btl_DrawFieldMesh( ctx, &ctx->fieldTex, ot, buf, &ctx->fieldView.trans );
    back = ot[0];
    prim = &btlBackdrops[buf][0];
    r = ctx->backdropColor.r * ctx->fieldColor.r / 128;
    g = ctx->backdropColor.g * ctx->fieldColor.g / 128;
    b = ctx->backdropColor.b * ctx->fieldColor.b / 128;
    prim->r0 = prim->r1 = prim->r2 = prim->r3 = ( r < 0x100 ) ? (u_char)r : (u_char)0xFF;
    prim->g0 = prim->g1 = prim->g2 = prim->g3 = ( g < 0x100 ) ? (u_char)g : (u_char)0xFF;
    prim->b0 = prim->b1 = prim->b2 = prim->b3 = ( b < 0x100 ) ? (u_char)b : (u_char)0xFF;
    addPrim( back + ( BTL_OT_LEN - 1 ), prim );
}

/*
================
Btl_DrawModelLayer

Draws a btlAnimObjs record's model into one OT layer through Btl_DrawQuadAnim (invented name, R7).
Decision W: only this forwarding inline gives retail's call tails (each branch loads a0..a3 and
shares only the stack store and the jal); without it US is 10 words off and EU (cdk) 9, with it
US and EU are both exact
================
*/
static inline void Btl_DrawModelLayer( quadList_t *dst, btlQuadAnim_t *mdl, u_long *ot,
                                       s32 buf, s32 layer )
{
    Btl_DrawQuadAnim( dst, mdl, ot, buf, layer );
}

/*
================
Btl_DrawAnimObjs

Draws the 72 btlAnimObjs objects in use (AOF_USED): first their quads (Btl_StepQuadAnim,
two passes), then each in the camera (flag 0x4: in the world, shifted back by ctx->projDist)
into ot[3] (flag 0x2) or ot[2] (Btl_DrawQuadAnim). p is set only inside the wait loop on vsyncMode
(volatile, decision H), as retail: s4 is not set when the loop does not run. obj = &rec->view
is EU's pointer in s0 (it spills &m2, EU's 8 extra frame bytes)
================
*/
void Btl_DrawAnimObjs( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out )
{
    btlCtx_t            *ctx;
    btlAnimObj_t        *rec;
    btlQuadAnim_t       *mdl;
    view_t       *obj;
    MATRIX              m;
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x40, the same slot among its locals
    VECTOR              pos[3];
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x70, the same slot among its locals
    SVECTOR             rot;
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x78, the same slot among its locals
    MATRIX              lm;
    MATRIX              m2;
    btlQuadAnim_t       *p;
    s32                 i;
    u32                 j;

    rec = btlAnimObjs;
    ctx = btlCtx;
    ctx->quadCount = 0;
    for ( i = 0; i < 72; i++, rec++ ) {
        if ( !( rec->flags & AOF_USED ) ) {
            continue;
        }
        mdl = &rec->anim;
        for ( j = 0; j < vsyncMode - 1; j++ ) {
            p = &btlAnimObjs[i].anim;
        }
        Btl_StepQuadAnim( p, buf, 1, rec->flags );
        Btl_StepQuadAnim( p, buf, 0, rec->flags );
        mdl->quadEnd = ctx->quadCount;
    }
    rec = btlAnimObjs;
    ctx->quadCount = 0;
    for ( i = 0; i < 72; i++, rec++ ) {
        if ( !( rec->flags & AOF_USED ) ) {
            continue;
        }
        mdl = &rec->anim;
        obj = &rec->view;
        if ( rec->flags & AOF_SCREEN ) {
            RotMatrix( &obj->rot, &m );
            *out = obj->trans;
            setVector( out, out->vx, out->vy, out->vz + ctx->projDist );
            TransMatrix( &m, out );
            ScaleMatrix( &m, &rec->anim.scale );
            SetRotMatrix( &m );
            SetTransMatrix( &m );
        } else {
            SetRotMatrix( &ctx->cam.matrix );
            RotMatrix( &obj->rot, &m );
            TransMatrix( &m, &obj->trans );
            v->vx = obj->trans.vx - ctx->cam.moves[CAM_EYE].pos.vx;
            v->vy = obj->trans.vy - ctx->cam.moves[CAM_EYE].pos.vy;
            v->vz = obj->trans.vz - ctx->cam.moves[CAM_EYE].pos.vz;
            ApplyRotMatrix( v, out );
            TransMatrix( &ctx->cam.matrix, out );
            SetTransMatrix( &ctx->cam.matrix );
            ScaleMatrix( &m, &rec->anim.scale );
            MulMatrix0( &ctx->cam.turnMatrix, &m, &m2 );
            SetRotMatrix( &m2 );
        }
        if ( rec->flags & AOF_SHORT_OT ) {
            Btl_DrawModelLayer( quadLists, mdl, ot[3], buf, 3 );
        } else {
            Btl_DrawModelLayer( quadLists, mdl, ot[2], buf, 2 );
        }
    }
}

/*
================
Btl_DrawModelPolys

Draws a btlModels model's polygons into one OT layer through Btl_DrawTmd (invented name, R7).
Decision W, as Btl_DrawModelLayer: only this forwarding inline gives retail's call tails (each
branch loads a1..a3 and the 5th argument, and shares only the stack store and the jal)
================
*/
static inline void Btl_DrawModelPolys( btlModel_t *rec, POLY_FT3 **ft3, POLY_F3 **f3,
                                       u_long *ot, s32 layer )
{
    Btl_DrawTmd( rec, ft3, f3, ot, layer );
}

/*
================
Btl_DrawModels

Draws the 72 btlModels models in use (used set, MDLF_SHOWN): the model's matrix in
the camera (flag 0x20: the camera turned by ctx->turn), its screen position, and its
polygons into ot[3] (flag 0x2) or ot[2] from buffer buf's primitives (Btl_DrawTmd)
================
*/
void Btl_DrawModels( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out )
{
    btlCtx_t            *ctx;
    btlModel_t          *rec;
    MATRIX              m;
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x40, the same slot among its locals
    VECTOR              pos[3];
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x70, the same slot among its locals
    SVECTOR             rot;
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x78, the same slot among its locals
    MATRIX              lm;
    MATRIX              m2;
    long                p;
    long                flag;
    POLY_FT3            *ft3;
    POLY_F3             *f3;
    s32                 i;

    ctx = btlCtx;
    rec = btlModels;
    ft3 = btlModelFT3s[buf];
    f3 = btlModelF3s[buf];
    for ( i = 0; i < 72; i++, rec++ ) {
        if ( rec->used == 0 || !( rec->flags & MDLF_SHOWN ) ) {
            continue;
        }
        SetRotMatrix( &ctx->cam.matrix );
        RotMatrixYXZ( &rec->view.rot, &m );
        ScaleMatrix( &m, &rec->view.scale );
        TransMatrix( &m, &rec->view.trans );
        v->vx = rec->view.trans.vx - ctx->cam.moves[CAM_EYE].pos.vx;
        v->vy = rec->view.trans.vy - ctx->cam.moves[CAM_EYE].pos.vy;
        v->vz = rec->view.trans.vz - ctx->cam.moves[CAM_EYE].pos.vz;
        ApplyRotMatrix( v, out );
        TransMatrix( &ctx->cam.matrix, out );
        SetTransMatrix( &ctx->cam.matrix );
        if ( rec->flags & MDLF_TURNED ) {
            MulMatrix0( &ctx->cam.turnMatrix, &m, &m2 );
        } else {
            MulMatrix0( &ctx->cam.matrix, &m, &m2 );
        }
        SetRotMatrix( &m2 );
        RotTransPers( &ctx->turn, &rec->screen, &p, &flag );
        if ( rec->flags & MDLF_SHORT_OT ) {
            Btl_DrawModelPolys( rec, &ft3, &f3, ot[3], 3 );
        } else {
            Btl_DrawModelPolys( rec, &ft3, &f3, ot[2], 2 );
        }
    }
}

/* ===== The models and the line sets ===== */

/*
================
Btl_OpenModel

Opens model id for rec: ids below 64 are kind 6 from 9, the others kind 1 from 2
================
*/
void Btl_OpenModel( btlModel_t *rec, s32 id )
{
    btlTmd_t *tmd;
    u_long          *top;

    tmd = &rec->tmd;
    if ( id >= 64 ) {
        rec->tmd.file = Btl_GetFile( 1, id - 62 );
    } else {
        rec->tmd.file = Btl_GetFile( 6, id + 9 );
    }
    top = tmd->file + 3;
    tmd->top = (u_long)top;
    tmd->obj = top;
    tmd->vertTop = tmd->top + top[0];
    tmd->normalTop = tmd->top + tmd->obj[2];
    tmd->primTop = tmd->top + tmd->obj[4];
    rec->modelId = id;
}

/*
================
Btl_SetModel

Opens model id for btlModels record idx and clears its flags
================
*/
void Btl_SetModel( s32 idx, s32 id )
{
    btlModel_t *rec;

    rec = &btlModels[idx];
    Btl_OpenModel( rec, id );
    rec->flags = 0;
}

/*
================
Btl_SetModelFlags

Btl_SetModel, but sets flags to flags unless they are negative
================
*/
void Btl_SetModelFlags( s32 idx, s32 id, s32 flags )
{
    btlModel_t *rec;

    rec = &btlModels[idx];
    Btl_OpenModel( rec, id );
    if ( flags >= 0 ) {
        rec->flags = flags;
    }
}

/*
================
Btl_DrawLineSets

Draws the 16 btlLineSets parts in use (used set, LSF_SHOWN): the part's matrix in the
camera (flag 0x2) or in the world, shifted back by ctx->projDist, and its lines into ot[2]
(flag 0x4) or ot[3] from buffer buf's LINE_G2s (Btl_DrawLines)
================
*/
void Btl_DrawLineSets( u_long **ot, s32 buf, SVECTOR *v, VECTOR *out )
{
    btlCtx_t            *ctx;
    btlLineSet_t        *part;
    MATRIX              m;
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x40, the same slot among its locals
    VECTOR              pos[3];
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x70, the same slot among its locals
    SVECTOR             rot;
    // R36: declared, unused; Btl_DrawObjs uses it at sp+0x78, the same slot among its locals
    MATRIX              lm;
    MATRIX              m2;
    LINE_G2             *line;
    u_long              *o;
    s32                 i;

    ctx = btlCtx;
    part = btlLineSets;
    line = btlLinePrims[buf];
    for ( i = 0; i < 16; i++, part++ ) {
        if ( part->used == 0 || !( part->flags & LSF_SHOWN ) ) {
            continue;
        }
        if ( part->flags & LSF_WORLD ) {
            SetRotMatrix( &ctx->cam.matrix );
            RotMatrixYXZ( &part->view.rot, &m );
            ScaleMatrix( &m, &part->view.scale );
            TransMatrix( &m, &part->view.trans );
            v->vx = part->view.trans.vx - ctx->cam.moves[CAM_EYE].pos.vx;
            v->vy = part->view.trans.vy - ctx->cam.moves[CAM_EYE].pos.vy;
            v->vz = part->view.trans.vz - ctx->cam.moves[CAM_EYE].pos.vz;
            ApplyRotMatrix( v, out );
            TransMatrix( &ctx->cam.matrix, out );
            SetTransMatrix( &ctx->cam.matrix );
            MulMatrix0( &ctx->cam.matrix, &m, &m2 );
            SetRotMatrix( &m2 );
        } else {
            RotMatrixYXZ( &part->view.rot, &m );
            ScaleMatrix( &m, &part->view.scale );
            *out = part->view.trans;
            setVector( out, out->vx, out->vy, out->vz + ctx->projDist );
            TransMatrix( &m, out );
            SetRotMatrix( &m );
            SetTransMatrix( &m );
        }
        if ( part->flags & LSF_SORTED ) {
            o = ot[2];
        } else {
            o = ot[3];
        }
        Btl_DrawLines( part, &line, &btlLines[part->first], o, &m );
    }
}

/*
================
Btl_FreeLineSets

Frees the 16 parts and their btlLines records
================
*/
void Btl_FreeLineSets( void )
{
    btlLineSet_t        *part;
    s32                 i;

    part = btlLineSets;
    for ( i = 0; i < 16; i++ ) {
        part->used = 0;
        part++;
    }
    btlLinesUsed = 0;
}

/*
================
Btl_NewLineSet

Sets up part idx with count records of btlLines, taken after the ones in use
================
*/
btlLineSet_t *Btl_NewLineSet( s32 idx, s16 count, u8 flags, s16 arg3 )
{
    btlLineSet_t *part;

    part = &btlLineSets[idx];
    part->used = 1;
    part->flags = flags;
    Btl_ResetView( &part->view );
    part->count = count;
    part->mode = arg3;
    part->first = btlLinesUsed;
    btlLinesUsed += count;
    part->lines = &btlLines[part->first];
    return part;
}
