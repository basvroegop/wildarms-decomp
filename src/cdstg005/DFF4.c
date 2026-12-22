// DFF4.c -- the program of map 5, Adlehyde; BIN\CDSTG.BIN entry 5; placeholder unit name (R7).
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg005/DFF4.h"

/*
================
func_8015CFF4

Copies the five strings D_801600D8 into main's 18-byte name slots (interface +0x74)

The copy is a goto loop: retail tests at the top and jumps back at the end, which GCC 2.7
gives only for a label (it rotates a while and a for ( ;; ) / break)
================
*/
void func_8015CFF4( void )
{
    char    *src;
    u8      *dst;
    s32     i;

    for ( i = 0; i < 5; i++ ) {
        dst = mainIface->runnerNames + i * 18;
        src = D_801600D8[i];
    copy:
        if ( ( *dst = *src ) != '\0' ) {
            dst++;
            src++;
            goto copy;
        }
    }
}

/*
================
func_8015D054

0 the first time; after that 2 while the party leader's x has not changed since the last
call, else 1 with main's result flag 0x10000000 or 0; keeps the x in D_801600EC
================
*/
s32 func_8015D054( void )
{
    fldPlace_t      *leader;
    s32             ret;

    leader = mainIface->gameState->leader;
    ret = 0;
    if ( D_801600EC == 0 ) {
        D_801600EC = leader->body.x;
    } else {
        if ( mainIface->unk_68 & 0x10000000 ) {
            ret = 1;
        }
        if ( D_801600EC == leader->body.x ) {
            ret = 2;
        } else {
            D_801600EC = leader->body.x;
        }
    }
    return ret;
}

/*
================
func_8015D0C4

0 while the player record's unk_5C is positive, else 1, or 2 while it is knocked back
================
*/
s32 func_8015D0C4( void )
{
    fldPlayer_t *player;
    s32 result;

    player = mainIface->gameState->player;
    result = 0;
    if ( player->dash.speed <= 0 ) {
        result = 1;
        if ( player->knock.state != 0 ) {
            result = 2;
        }
    }
    return result;
}

/*
================
func_8015D10C
================
*/
s32 func_8015D10C( void )
{
    return mainIface->gameState->player->knock.state == 0;
}

/*
================
func_8015D134
================
*/
void func_8015D134( void )
{
    gameState_t *game;
    fldPlace_t *leader;
    fldPlayer_t *player;

    game = mainIface->gameState;
    leader = game->leader;
    player = game->player;
    leader->body.speed = 0;
    leader->body.flags &= ~BODYF_SCRIPTED;
    player->dash.dir = mainIface->gameState->player->dir;
    D_801600EC = 0;
    player->dash.speed = 0x400;
    player->dash.state = 1;
    player->dash.stage = 3;
}

/*
================
func_8015D19C

Which of five 8-wide columns from x 120 on the party leader stands in (0..3, 4 past them)
================
*/
s32 func_8015D19C( void )
{
    s32 x;
    s32 col;

    x = mainIface->gameState->leader->body.x - 120;
    if ( x < 8 ) {
        col = 0;
    } else if ( x < 16 ) {
        col = 1;
    } else if ( x < 24 ) {
        col = 2;
    } else if ( x < 32 ) {
        col = 3;
    } else {
        col = 4;
    }
    return col;
}

/*
================
func_8015D208
================
*/
s32 func_8015D208( void )
{
    return mainIface->gameState->player->jump;
}

/*
================
Map_FindActor

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 Map_FindActor( s32 kind )
{
    s32 n;
    s32 i;

    n = mainIface->actorCount;
    for ( i = 0; i < n; i++ ) {
        if ( mainIface->actors[i].def->kind == kind ) {
            break;
        }
    }
    return i;
}

/*
================
func_8015D28C

The integer square root of n (Newton's method)
================
*/
s32 func_8015D28C( s32 n )
{
    s32 x;
    // RULE-EXCEPTION: R30, t is the halved bound and then the previous estimate: retail keeps
    // both in $a1, and a separate local for the estimate moves the copy (checked)
    s32 t;

    if ( n == 0 ) {
        return 0;
    }
    x = 1;
    t = n;
    while ( x < t ) {
        x <<= 1;
        t >>= 1;
    }
    do {
        t = x;
        x = ( n / t + t ) >> 1;
    } while ( x < t );
    return t;
}

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D310);

#ifdef NON_MATCHING
/*
================
func_8015D310

How far the actor main's mainIface->map->actor names is from the spot (0x250, 0x48), in
rings: 0 below 4, 1 below 12, 2 below 20, 3 below 36, else 4

Parked, 15 words off: the actor's base loaded first and the index added after (actor =
unk_2C; actor += index) gives retail's first block (42 -> 15). Left: two register pairs, the
z load and dz (v0 / v1 swapped) and dist / ring (retail a0 / v1, here v1 / a0); declaration
orders, dz first, a return chain and a nested default do not swap them. With dz in ring's
local (R30) 3 words: z and 0x48 swap registers (ring = 0x48; ring -= z closes it: not adopted)
================
*/
s32 func_8015D310( void )
{
    fldActor_t          *actor;
    s32                 dx;
    s32                 dz;
    s32                 dist;
    s32                 ring;

    actor = mainIface->actors;
    actor += mainIface->map->actor;
    dx = 0x250 - actor->body.x;
    dz = 0x48 - actor->body.z;
    dist = func_8015D28C( dx * dx + dz * dz );
    if ( dist < 4 ) {
        ring = 0;
    } else if ( dist < 12 ) {
        ring = 1;
    } else if ( dist < 20 ) {
        ring = 2;
    } else if ( dist < 36 ) {
        ring = 3;
    } else {
        ring = 4;
    }
    return ring;
}
#endif

/*
================
func_8015D3C0
================
*/
void func_8015D3C0( u8 *dst, u8 *src )
{
    s32 i;

    for ( i = 0; i < 18; i++ ) {
        dst[i] = src[i];
    }
}

INCLUDE_ASM("asm/cdstg005/nonmatchings/DFF4", func_8015D3E8);

#ifdef NON_MATCHING
/*
================
func_8015D3E8

The time unk_58 of main's record fldMap (frames, rounded down to tenths of a second) into
script variables 0..2 (hours, minutes, tenths); its rank among the five best times unk_130: the
later ones and their names (main's 18-byte name slots, func_8015D3C0) move down one, the time
takes its place, and script variable 9 gets the rank; 1, or 0 and -1 when it is not among them

Parked, byte-exact only with a cast-pun (R4): retail reloads mainIface after the store of script
variable 0 and only there, which GCC 2.7's CSE does after a store that is not into a struct
(MEM_IN_STRUCT_P), here *(s32 *)mainIface->script. Member spellings (unk_0[0].n, unk_0->n) keep
the pointer and are 109 words off. The shift loop is exact with pointer arithmetic on unk_130.
Lane 105: every member or array spelling is MEM_IN_STRUCT in 2.7.2 (COMPONENT_REF / ARRAY_REF), so
only a plain scalar deref gives the reload; without a cast that needs an s32 * view of unk_44 in
the interface (a type decision for the user, not taken)
================
*/
s32 func_8015D3E8( void )
{
    s32 rank;
    s32 i;

    mainIface->map->timer = mainIface->map->timer / 6 * 6;
    *(s32 *)mainIface->script = mainIface->map->timer / 3600;
    mainIface->script->vars[1].n = mainIface->map->timer / 60 % 60;
    mainIface->script->vars[2].n = mainIface->map->timer % 60 / 6;
    for ( rank = 0; rank < 5; rank++ ) {
        if ( mainIface->script->bestTimes[rank] >= mainIface->map->timer ) {
            break;
        }
    }
    if ( rank != 5 ) {
        if ( rank < 4 ) {
            for ( i = 3; i >= rank; i-- ) {
                *( mainIface->script->bestTimes + i + 1 ) = *( mainIface->script->bestTimes + i );
                func_8015D3C0( mainIface->runnerNames + ( i + 1 ) * 18,
                               mainIface->runnerNames + i * 18 );
            }
        }
        mainIface->script->bestTimes[rank] = mainIface->map->timer;
        mainIface->script->vars[9].n = rank;
        return 1;
    }
    mainIface->script->vars[9].n = -1;
    return 0;
}
#endif

/*
================
func_8015D61C

Start handler: takes the first 22 free records for handler n, each spreading from (0x180, 0x290)
in its own direction (the count times 0xBA) at a random speed of 0..28 (twice that in x), 20
frames, with its own animation record (resource 400, entry 15) at that place on the screen
================
*/
void func_8015D61C( s32 n )
{
    progRec_t       *rec;
    fldLayer_t          *layer;
    s32                 count;
    s32                 speed;
    s32                 i;

    layer = mainIface->layers[0];
    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 22 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            speed = ( mainIface->rand() & 7 ) * 4;
            rec->unk_8 = speed * 2 * mainIface->rcos( count * 0xBA ) / 4096;
            rec->unk_C = speed * mainIface->rsin( count * 0xBA ) / 4096;
            rec->unk_10 = 20;
            rec->unk_1A = 0x180;
            rec->unk_1C = 0x290;
            rec->unk_14 = 0;
            rec->unk_16 = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 0;
            rec->anim->resId = 400;
            rec->anim->entry = 15;
            rec->anim->pos.vx = rec->unk_1A + rec->unk_14 / 16 - layer->scrollX - 160;
            rec->anim->pos.vy = rec->unk_1C + rec->unk_16 / 16 - layer->scrollY - 120;
            count++;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
func_8015D838

Step handler: unless the debug view, a battle, a screen or the menu is on, ends the record once
its frames unk_10 have run out; else keeps the animation at the record's place (unk_1A, unk_1C)
plus its offset (unk_14, unk_16, in 16ths) on the screen and moves the offset by the step (unk_8,
unk_C; as cdstg076's func_801558B4)
================
*/
void func_8015D838( progRec_t *rec )
{
    fldLayer_t *layer;

    layer = mainIface->layers[0];
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( --rec->unk_10 == 0 ) {
        rec->id = 0;
        return;
    }
    rec->anim->pos.vx = rec->unk_1A + rec->unk_14 / 16 - layer->scrollX - 160;
    rec->anim->pos.vy = rec->unk_1C + rec->unk_16 / 16 - layer->scrollY - 120;
    rec->unk_14 += rec->unk_8;
    rec->unk_16 += rec->unk_C;
}

/*
================
Map_StartDrifters

Starts up to 8 free records of the map's 32 with id: random unk_14 and unk_16 (rsin( 0x600 ) times
1..4, / 1024, times 16), the slot in unk_18 and a random delay of 1..64 frames in unk_1E
================
*/
void Map_StartDrifters( s32 id )
{
    progRec_t *rec;
    s32 n;
    s32 i;

    rec = mapRecs;
    n = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( n >= 8 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->unk_14 = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_16 = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_18 = i;
            n++;
            rec->unk_1E = ( mainIface->rand() & 0x3F ) + 1;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StepDrifters

A drifting particle: after its delay unk_1E it takes animation record unk_18 at a random place;
then it moves by unk_14 / unk_16 (in 1/64) against the player's step, and starts again at the top
(or the record ends, when id is negative) once it leaves the screen (cdstg027's Map_StepDrifters
with entry 9)
================
*/
void Map_StepDrifters( progRec_t *rec )
{
    fldAnim_t *anim;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            anim = &mapRecAnims[rec->unk_18];
            rec->anim = anim;
            anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = 9;
            rec->anim->pos.vx = mainIface->rand() % 320 - 320;
            rec->anim->pos.vy = ( mainIface->rand() & 0x7F ) + 120;
            rec->anim->pos.vz = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        rec->unk_1C += rec->unk_16;
        rec->anim->pos.vx += rec->unk_1A >> 6;
        rec->anim->pos.vy -= rec->unk_1C >> 6;
        rec->anim->pos.vx -= mainIface->gameState->player->stepX;
        rec->anim->pos.vy -= mainIface->gameState->player->stepZ;
        rec->unk_1A &= 0x3F;
        rec->unk_1C &= 0x3F;
        if ( rec->anim->pos.vy < -120 || rec->anim->pos.vx > 160 ) {
            if ( rec->id < 0 ) {
                rec->id = 0;
                return;
            }
            rec->anim->pos.vx = mainIface->rand() % 320 - 320;
            rec->anim->pos.vy = 104;
        }
    }
}

/*
================
Map_StartRedFlicker

Start handler: takes the first free record for handler n, brightness 128 moving by 1 (turning by
-1), and starts the map's tint (mapTint) at (160, 128, 128) (as cdstg068's Map_StartTintFlicker)
================
*/
void Map_StartRedFlicker( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_14 = 128;
            rec->unk_16 = -1;
            rec->unk_18 = 1;
            mainIface->tint->on = 1;
            mainIface->tint->frames = 0x7FFF;
            mainIface->tint->r = mainIface->tint->rTo = 160;
            mainIface->tint->g = mainIface->tint->gTo = 128;
            mainIface->tint->b = mainIface->tint->bTo = 128;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepRedFlicker

Step handler: moves the brightness unk_14 by unk_18 and turns back (at once or twice unk_16, at
random) once it leaves 104..128; the last two components of the map's tint (mapTint) get it (as
cdstg081's Map_StepRedFlicker)
================
*/
void Map_StepRedFlicker( progRec_t *rec )
{
    mapTint_t *fade;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->unk_14 += rec->unk_18;
    if ( rec->unk_14 < 104 || rec->unk_14 > 128 ) {
        rec->unk_16 = -rec->unk_16;
        rec->unk_18 = rec->unk_16 << ( mainIface->rand() & 1 );
    }
    if ( rec->unk_14 > 128 ) {
        rec->unk_14 = 128;
    }
    if ( rec->unk_14 < 104 ) {
        rec->unk_14 = 104;
    }
    mainIface->tint->frames = 0x7FFF;
    fade = mainIface->tint;
    fade->g = fade->gTo = fade->b = fade->bTo = rec->unk_14;
    mainIface->layers[0]->flags |= 3;
}

/*
================
func_8015DF10

Puts the actor on a random tile of the 6 x 4 from (0x38, 0x3E0), 16 per tile
================
*/
void func_8015DF10( fldActor_t *actor )
{
    actor->body.x = mainIface->rand() % 6 * 16 + 0x38;
    actor->body.z = mainIface->rand() % 4 * 16 + 0x3E0;
}

/*
================
Map_IsActorAnimDone

1 once the actor's animation has played its entry to the end, or is stopped; else 0
================
*/
s32 Map_IsActorAnimDone( fldActor_t *actor )
{
    fldAnimEntry_t *entry;
    s32 done;

    done = 0;
    entry = &actor->anim.entries[actor->anim.entry];
    if ( ( actor->anim.hold == 0 && actor->anim.frame + 1 >= entry->count )
         || actor->anim.hold == 0x8000 ) {
        done = 1;
    }
    return done;
}

/*
================
func_8015E008

Actor behaviour (state unk_8D, timer unk_8E, resource 400): waits for script variable 36 to be 1,
then plays entry 13; puts itself on a random tile (func_8015DF10) with entry 11 and the map's
sound 2, plays entry 12 on its own layer 0 for 16..64 frames, comes back on layer 1 with entry 13
and plays it out, then waits 8..64 frames and starts over at the random tile. State 0x45 (main's)
restarts it at the come-back, in a loop of its own (10..11) while script variable 36 is 3; state
12 puts it at x (kind * 16 - 0x3F8), z 0x3AC with entry 11, and state 13 back to 0 with entry 14
================
*/
void func_8015E008( s32 n, fldActor_t *actor )
{
    if ( actor->state == 0x45 ) {
        actor->state = 0x44;
        actor->timer = 1;
        if ( mainIface->script->vars[36].n == 3 ) {
            actor->stage = 10;
        } else {
            actor->stage = 4;
        }
    }
    switch ( actor->stage ) {
    case 0:
        if ( mainIface->script->vars[36].n == 1 ) {
            actor->anim.resId = 400;
            actor->anim.entry = 13;
            actor->anim.flags |= 0x1000;
            actor->stage++;
        }
        break;
    case 1:
        if ( Map_IsActorAnimDone( actor ) ) {
            actor->stage++;
        }
        break;
    case 2:
        func_8015DF10( actor );
        actor->anim.resId = 400;
        actor->anim.entry = 11;
        actor->stage++;
        actor->anim.flags |= 0x1000;
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x2;
        break;
    case 3:
        if ( Map_IsActorAnimDone( actor ) ) {
            actor->anim.resId = 400;
            actor->anim.entry = 12;
            actor->body.flags |= BODYF_PASSES_LEADER;
            actor->anim.flags |= 0x1000;
            actor->timer = ( mainIface->rand() % 7 + 2 ) * 8;
            actor->body.layer = 0;
            actor->stage++;
        }
        break;
    case 4:
    case 10:
        if ( --actor->timer == 0 ) {
            actor->anim.resId = 400;
            actor->anim.entry = 13;
            actor->body.layer = 1;
            actor->anim.flags |= 0x1000;
            actor->stage++;
        }
        break;
    case 5:
    case 11:
        if ( Map_IsActorAnimDone( actor ) ) {
            if ( mainIface->script->vars[36].n != 3 || actor->stage == 11 ) {
                actor->timer = ( mainIface->rand() % 8 + 1 ) * 8;
                actor->stage++;
            } else {
                actor->timer = 1;
                actor->stage = 10;
            }
        }
        break;
    case 6:
        if ( --actor->timer == 0 ) {
            actor->stage = 2;
        }
        break;
    case 12:
        actor->body.x = actor->def->kind * 16 - 0x3F8;
        actor->body.z = 0x3AC;
        actor->anim.flags |= 0x1000;
        actor->anim.resId = 400;
        actor->anim.entry = 11;
        actor->stage++;
        break;
    case 13:
        if ( Map_IsActorAnimDone( actor ) ) {
            actor->anim.resId = 400;
            actor->anim.entry = 14;
            actor->stage = 0;
            actor->anim.flags |= 0x1000;
        }
        break;
    }
}

/*
================
func_8015E358

Start handler: takes the first free record for handler n (unk_C 0x800, the rest cleared) and sets
up both buffers' two semi-transparent textured quads side by side (96 and 56 texels wide)
================
*/
void func_8015E358( s32 n )
{
    s32             i;
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_8 = 0;
            rec->unk_C = 0x800;
            rec->unk_10 = 0;
            rec->unk_14 = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, and code
            // 0x2E once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_801601A8[buf];
                poly->tag = 9 << 24;
                setcode( poly, 0x2E );
                setRGB0( poly, 128, 128, 128 );
                poly->tpage = getTPage( 0, 1, 704, 256 );
                poly->clut = getClut( 160, 497 );
                setUV4( poly, 0, 48, 96, 48, 0, 80, 96, 80 );
                poly = &D_80160C20[buf];
                poly->tag = 9 << 24;
                setcode( poly, 0x2E );
                setRGB0( poly, 128, 128, 128 );
                poly->tpage = getTPage( 0, 1, 704, 256 );
                poly->clut = getClut( 160, 497 );
                setUV4( poly, 96, 48, 152, 48, 96, 80, 152, 80 );
            }
            return;
        }
    }
}

/*
================
func_8015E480

Step handler of func_8015E358's record (state unk_10): the left quad turns (unk_C, 256 per frame)
about the screen's middle and opens (half size 48 / 4096 and 1 / 256 of the sine of unk_8, 16 per
frame) until unk_8 passes 0x400; its corners stay in D_80160BFC..D_80160C18. Then it fades out by
2 from 128 there; then the right quad fades out by 2 from (132, 74), its place (unk_14, unk_16)
moving by the view's origin every frame, and the record ends
================
*/
void func_8015E480( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         cx;
    s32         cy;
    // RULE-EXCEPTION: R30, x and y are the corner offsets (state 0) and the quad's place (state
    // 2): retail keeps both in the same saved registers ($s3, $s2), which state 2 alone (no
    // calls) would not use
    s32         x;
    s32         y;
    s32         c;

    ot = &arg->ot[3][1];
    cx = mainIface->settings->screenX;
    cy = mainIface->settings->screenY;
    switch ( rec->unk_10 ) {
    case 0:
        x = mainIface->rsin( rec->unk_8 ) * 48 / 4096;
        y = mainIface->rsin( rec->unk_8 ) / 256;
        D_80160BFC = cx + 160 - ( ( -x ) * mainIface->rcos( rec->unk_C )
                                  - ( -y ) * mainIface->rsin( rec->unk_C ) ) / 4096;
        D_80160C04 = cy + 90 - ( ( -x ) * mainIface->rsin( rec->unk_C )
                                 + ( -y ) * mainIface->rcos( rec->unk_C ) ) / 4096;
        D_80160C00 = cx + 160 - ( x * mainIface->rcos( rec->unk_C )
                                  - ( -y ) * mainIface->rsin( rec->unk_C ) ) / 4096;
        D_80160C0C = cy + 90 - ( x * mainIface->rsin( rec->unk_C )
                                 + ( -y ) * mainIface->rcos( rec->unk_C ) ) / 4096;
        D_80160C08 = cx + 160 - ( ( -x ) * mainIface->rcos( rec->unk_C )
                                  - y * mainIface->rsin( rec->unk_C ) ) / 4096;
        D_80160C14 = cy + 90 - ( ( -x ) * mainIface->rsin( rec->unk_C )
                                 + y * mainIface->rcos( rec->unk_C ) ) / 4096;
        D_80160C10 = cx + 160 - ( x * mainIface->rcos( rec->unk_C )
                                  - y * mainIface->rsin( rec->unk_C ) ) / 4096;
        D_80160C18 = cy + 90 - ( x * mainIface->rsin( rec->unk_C )
                                 + y * mainIface->rcos( rec->unk_C ) ) / 4096;
        poly = &D_801601A8[buf];
        setXY4( poly, D_80160BFC, D_80160C04, D_80160C00, D_80160C0C, D_80160C08, D_80160C14,
                D_80160C10, D_80160C18 );
        addPrim( ot, poly );
        rec->unk_8 = ( rec->unk_8 + 16 ) & 0xFFF;
        rec->unk_C = ( rec->unk_C + 256 ) & 0xFFF;
        if ( rec->unk_8 > 0x400 ) {
            rec->unk_8 = 128;
            rec->unk_10++;
        }
        break;
    case 1:
        poly = &D_801601A8[buf];
        c = rec->unk_8;
        setRGB0( poly, c, c, c );
        setXY4( poly, D_80160BFC, D_80160C04, D_80160C00, D_80160C0C, D_80160C08, D_80160C14,
                D_80160C10, D_80160C18 );
        addPrim( ot, poly );
        rec->unk_8 -= 2;
        if ( rec->unk_8 == 0 ) {
            rec->unk_8 = 128;
            rec->unk_14 = 132;
            rec->unk_16 = 74;
            rec->unk_10++;
        }
        break;
    case 2:
        poly = &D_80160C20[buf];
        x = rec->unk_14 + cx;
        y = rec->unk_16 + cy;
        c = rec->unk_8;
        setRGB0( poly, c, c, c );
        setXY4( poly, x, y, x + 56, y, x, y + 32, x + 56, y + 32 );
        addPrim( ot, poly );
        rec->unk_14 = x;
        rec->unk_16 = y;
        rec->unk_8 -= 2;
        if ( rec->unk_8 == 0 ) {
            rec->id = 0;
        }
        break;
    }
}

/*
================
func_8015EBB8

Step handler of func_8015E358's record (state unk_10): the left quad slides in from the right edge
over 32 frames (104 / 16 per frame, its x in D_80160BFC), then fades out by 2 from 128 where it
came to rest; then the right quad the same (94 / 16 per frame), and the record ends
================
*/
void func_8015EBB8( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         c;

    ot = &arg->ot[3][1];
    switch ( rec->unk_10 ) {
    case 0:
        D_80160BFC = 320 - rec->unk_14 * 104 / 16;
        poly = &D_801601A8[buf];
        setXY4( poly, D_80160BFC, 74, D_80160BFC + 96, 74, D_80160BFC, 106,
                D_80160BFC + 96, 106 );
        addPrim( ot, poly );
        if ( ++rec->unk_14 >= 32 ) {
            rec->unk_8 = 128;
            rec->unk_10++;
        }
        break;
    case 1:
        poly = &D_801601A8[buf];
        c = rec->unk_8;
        setRGB0( poly, c, c, c );
        setXY4( poly, D_80160BFC, 74, D_80160BFC + 96, 74, D_80160BFC, 106,
                D_80160BFC + 96, 106 );
        addPrim( ot, poly );
        rec->unk_8 -= 2;
        if ( rec->unk_8 == 0 ) {
            rec->unk_8 = 128;
            rec->unk_14 = 0;
            rec->unk_10++;
        }
        break;
    case 2:
        D_80160BFC = 320 - rec->unk_14 * 94 / 16;
        poly = &D_80160C20[buf];
        setXY4( poly, D_80160BFC, 74, D_80160BFC + 56, 74, D_80160BFC, 106,
                D_80160BFC + 56, 106 );
        addPrim( ot, poly );
        if ( ++rec->unk_14 >= 32 ) {
            rec->unk_8 = 128;
            rec->unk_10++;
        }
        break;
    case 3:
        poly = &D_80160C20[buf];
        c = rec->unk_8;
        setRGB0( poly, c, c, c );
        setXY4( poly, D_80160BFC, 74, D_80160BFC + 56, 74, D_80160BFC, 106,
                D_80160BFC + 56, 106 );
        addPrim( ot, poly );
        rec->unk_8 -= 2;
        if ( rec->unk_8 == 0 ) {
            rec->id = 0;
        }
        break;
    }
}

/*
================
func_8015EEC0

Step handler of func_8015E358's record (state unk_10): the left quad rises out of the line y = 106
over 32 frames, its texture following (its height in D_80160C04), then fades out by 2 from 128;
then the right quad the same, and the record ends
================
*/
void func_8015EEC0( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         c;

    ot = &arg->ot[3][1];
    switch ( rec->unk_10 ) {
    case 0:
        poly = &D_801601A8[buf];
        D_80160C04 = rec->unk_14;
        setXY4( poly, 112, 106 - D_80160C04, 208, 106 - D_80160C04, 112, 106, 208, 106 );
        setUV4( poly, 0, 48, 96, 48, 0, D_80160C04 + 48, 96, D_80160C04 + 48 );
        addPrim( ot, poly );
        if ( ++rec->unk_14 > 32 ) {
            rec->unk_8 = 128;
            rec->unk_10++;
        }
        break;
    case 1:
        poly = &D_801601A8[buf];
        c = rec->unk_8;
        setRGB0( poly, c, c, c );
        setXY4( poly, 112, 106 - D_80160C04, 208, 106 - D_80160C04, 112, 106, 208, 106 );
        setUV4( poly, 0, 48, 96, 48, 0, D_80160C04 + 48, 96, D_80160C04 + 48 );
        addPrim( ot, poly );
        rec->unk_8 -= 2;
        if ( rec->unk_8 == 0 ) {
            rec->unk_8 = 128;
            rec->unk_14 = 0;
            rec->unk_10++;
        }
        break;
    case 2:
        poly = &D_80160C20[buf];
        D_80160C04 = rec->unk_14;
        setXY4( poly, 132, 106 - D_80160C04, 188, 106 - D_80160C04, 132, 106, 188, 106 );
        setUV4( poly, 96, 48, 152, 48, 96, D_80160C04 + 48, 152, D_80160C04 + 48 );
        addPrim( ot, poly );
        if ( ++rec->unk_14 > 32 ) {
            rec->unk_8 = 128;
            rec->unk_10++;
        }
        break;
    case 3:
        poly = &D_80160C20[buf];
        c = rec->unk_8;
        setRGB0( poly, c, c, c );
        setXY4( poly, 132, 106 - D_80160C04, 188, 106 - D_80160C04, 132, 106, 188, 106 );
        setUV4( poly, 96, 48, 152, 48, 96, D_80160C04 + 48, 152, D_80160C04 + 48 );
        addPrim( ot, poly );
        rec->unk_8 -= 2;
        if ( rec->unk_8 == 0 ) {
            rec->id = 0;
        }
        break;
    }
}

/*
================
Map_RollQuadStep

Gives quad i a random step: 1..3 in x and y, none in z
================
*/
void Map_RollQuadStep( s32 i )
{
    D_80160FC8[i].vx = mainIface->rand() % 3 + 1;
    D_80160FC8[i].vy = mainIface->rand() % 3 + 1;
    D_80160FC8[i].vz = 0;
}

/*
================
Map_ResetQuad

Starts quad i again: at a random point of the screen (x -160..159, y -120..119), 512 deep, with
a new step (Map_RollQuadStep)
================
*/
void Map_ResetQuad( s32 i )
{
    D_80160D78[i].vx = mainIface->rand() % 320 - 160;
    D_80160D78[i].vy = mainIface->rand() % 240 - 120;
    D_80160D78[i].vz = 512;
    Map_RollQuadStep( i );
}

/*
================
Map_StartTumblingQuads

Start handler: unless a record already runs handler 9, takes the first free record for handler n,
clears the three turns and sets up the 32 quads: started by Map_ResetQuad, at scale 1, unturned,
each with a random colour of D_801600F0 and a semi-transparent quad per buffer, and both buffers'
draw mode
================
*/
void Map_StartTumblingQuads( s32 n )
{
    progRec_t   *rec;
    POLY_F4         *poly;
    s32             i;
    s32             buf;
    s32             k;
    s32             c;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 9 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            D_801610C8.vx = D_801610C8.vy = D_801610C8.vz = 0;
            D_80160C70.vx = D_80160C70.vy = D_80160C70.vz = 0;
            D_80160FA0.vx = D_80160FA0.vy = D_80160FA0.vz = 0;
            // RULE-EXCEPTION: R31, setPolyF4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 5 and no link,
            // and code 0x2A once
            for ( k = 0; k < 32; k++ ) {
                c = mainIface->rand() % 7;
                for ( buf = 0; buf < 2; buf++ ) {
                    Map_ResetQuad( k );
                    D_80160C78[k].vx = 0x1000;
                    D_80160C78[k].vy = 0x1000;
                    D_80160C78[k].vz = 0x1000;
                    D_80160E98[k].vx = D_80160E98[k].vy = D_80160E98[k].vz = 0;
                    poly = &D_80161118[buf][k];
                    poly->tag = 5 << 24;
                    setcode( poly, 0x2A );
                    setRGB0( poly, D_801600F0[c].r, D_801600F0[c].g, D_801600F0[c].b );
                    setStgDrawMode( &D_80161100[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepTumblingQuads

Step handler: the 32 quads. Each one is placed in the view: its point turned by D_801610C8, then
the turn D_80160C70, its own turn D_80160E98 and scale D_80160C78 about it (as cdstg098's
Map_StepFlakes); its quad goes into entry 1 of the fourth ordering table. Unless the menu is on,
it moves by its step against the player's, its turn moves on by a random 0..56 about x and y, and
past x +-176 or y +-136 it comes in again from the other side with a new step. The draw mode goes
in last
================
*/
void Map_StepTumblingQuads( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_F4 *poly;
    s32     dx;
    s32     dz;
    s32     i;

    ot = &arg->ot[3][1];
    dx = mainIface->gameState->player->stepX;
    dz = mainIface->gameState->player->stepZ;
    mainIface->RotMatrix( &D_801610C8, &D_801610E0 );
    for ( i = 0; i < 32; i++ ) {
        gte_SetRotMatrix( &D_801610E0 );
        gte_SetTransMatrix( &D_801610E0 );
        gte_ApplyRotMatrix( &D_80160D78[i], &D_801610D0 );
        mainIface->TransMatrix( &D_80160E78, &D_801610D0 );
        mainIface->RotMatrix( &D_80160C70, &D_80160E78 );
        gte_ldclmv( &D_80160E78 );
        gte_rtir();
        gte_stclmv( &D_80160E78 );
        gte_ldclmv( (char *)&D_80160E78 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80160E78 + 2 );
        gte_ldclmv( (char *)&D_80160E78 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80160E78 + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and D_80160FA0 are
        // SVECTORs
        mainIface->ScaleMatrix( &D_80160E78, &D_80160C78[i] );
        mainIface->RotMatrix( &D_80160E98[i], &D_80160FA8 );
        mainIface->TransMatrix( &D_80160FA8, &D_80160FA0 );
        gte_SetRotMatrix( &D_80160FA8 );
        gte_SetTransMatrix( &D_80160FA8 );
        gte_ldclmv( &D_80160E78 );
        gte_rtir();
        gte_stclmv( &D_80160E78 );
        gte_ldclmv( (char *)&D_80160E78 + 2 );
        gte_rtir();
        gte_stclmv( (char *)&D_80160E78 + 2 );
        gte_ldclmv( (char *)&D_80160E78 + 4 );
        gte_rtir();
        gte_stclmv( (char *)&D_80160E78 + 4 );
        gte_SetRotMatrix( &D_80160E78 );
        gte_SetTransMatrix( &D_80160E78 );
        poly = &D_80161118[buf][i];
        gte_ldv0( &D_8016010C[0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &D_8016010C[1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &D_8016010C[2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        gte_ldv0( &D_8016010C[3] );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        addPrim( ot, poly );
        if ( mainIface->runFlags & RUNF_MENU ) {
            continue;
        }
        D_80160D78[i].vx += D_80160FC8[i].vx - dx;
        D_80160D78[i].vy += D_80160FC8[i].vy - dz;
        D_80160E98[i].vx += mainIface->rand() % 8 * 8;
        D_80160E98[i].vy += mainIface->rand() % 8 * 8;
        if ( D_80160D78[i].vx > 176 ) {
            D_80160D78[i].vx = -176;
            Map_RollQuadStep( i );
        }
        if ( D_80160D78[i].vx < -176 ) {
            D_80160D78[i].vx = 176;
            Map_RollQuadStep( i );
        }
        if ( D_80160D78[i].vy > 136 ) {
            D_80160D78[i].vy = -136;
            Map_RollQuadStep( i );
        }
        if ( D_80160D78[i].vy < -136 ) {
            D_80160D78[i].vy = 136;
            Map_RollQuadStep( i );
        }
    }
    addPrim( ot, &D_80161100[buf] );
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[9] = {
    { func_8015D61C, func_8015D838 },
    { Map_StartDrifters, Map_StepDrifters },
    { Map_StartRedFlicker, Map_StepRedFlicker },
    { NULL, func_8015E008 },
    { NULL, func_8015E008 },
    { func_8015E358, func_8015E480 },
    { func_8015E358, func_8015EBB8 },
    { func_8015E358, func_8015EEC0 },
    { Map_StartTumblingQuads, Map_StepTumblingQuads },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for; n < 0 runs behaviour -n for the actor argv
points to
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc < 0 ) {
        mapHandlers[-argc - 1].step( -argc, argv );
    } else if ( argc != 0 ) {
        mapHandlers[argc - 1].start( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}
