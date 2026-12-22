// map_005_adlehyde.c -- the program of map 5, Adlehyde; BIN\CDSTG.BIN entry 5. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xDFF4 of the program, formerly DFF4.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg005/map_005_adlehyde.h"

/*
================
Map_InitRunnerNames

For a script: the first five names of "Best 5 Runners!!" (firstRunners) into main's 18-byte name
slots (interface +0x74)

The copy is a goto loop: retail tests at the top and jumps back at the end, which GCC 2.7
gives only for a label (it rotates a while and a for ( ;; ) / break)
================
*/
void Map_InitRunnerNames( void )
{
    char    *src;
    u8      *dst;
    s32     i;

    for ( i = 0; i < 5; i++ ) {
        dst = mainIface->runnerNames + i * 18;
        src = firstRunners[i];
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
Map_GetChickenRun

For the script of the Ultimate Chicken: how the run stands. 0 on the first call; after that 2
once the leader no longer moves (x unchanged since the last call: at the wall), else 1 when the
Dash button (0x10000000) was pressed: the brake, or 0: still running. Keeps the x in chickenX
================
*/
s32 Map_GetChickenRun( void )
{
    fldPlace_t      *leader;
    s32             ret;

    leader = mainIface->gameState->leader;
    ret = 0;
    if ( chickenX == 0 ) {
        chickenX = leader->body.x;
    } else {
        if ( mainIface->padActions & 0x10000000 ) {
            ret = 1;
        }
        if ( chickenX == leader->body.x ) {
            ret = 2;
        } else {
            chickenX = leader->body.x;
        }
    }
    return ret;
}

/*
================
Map_GetChickenStop

For the script of the Ultimate Chicken, after Map_StartChickenBrake: 0 while the leader still
slides (dash.speed above 0), 1 once it stands, 2 when it was knocked back by the wall
================
*/
s32 Map_GetChickenStop( void )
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
Map_IsKnockDone

For the script of the Ultimate Chicken: 1 once the leader is no longer knocked back
================
*/
s32 Map_IsKnockDone( void )
{
    return mainIface->gameState->player->knock.state == 0;
}

/*
================
Map_StartChickenBrake

For the script of the Ultimate Chicken: the leader brakes. Its scripted walk ends and it slides
on in the last stage of a dash (stage 3, speed 0x400) the way the player faces
================
*/
void Map_StartChickenBrake( void )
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
    chickenX = 0;
    player->dash.speed = 0x400;
    player->dash.state = 1;
    player->dash.stage = 3;
}

/*
================
Map_GetChickenColumn

For the script of the Ultimate Chicken: which of five 8-wide columns from x 120 on the leader
stopped in (0..3, 4 past them): the prize
================
*/
s32 Map_GetChickenColumn( void )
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
Map_GetJumpState

For a script: the player's jump (fldPlayer_t.jump), 0 while there is none
================
*/
s32 Map_GetJumpState( void )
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
Map_Sqrt

The integer square root of n (Newton's method)
================
*/
s32 Map_Sqrt( s32 n )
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

INCLUDE_ASM("asm/cdstg005/nonmatchings/map_005_adlehyde", Map_GetTargetRing);

#ifdef NON_MATCHING
/*
================
Map_GetTargetRing

For the script of a prize game: how far the script's actor (map->actor) is from the target at
(0x250, 0x48), in rings: 0 below 4, 1 below 12, 2 below 20, 3 below 36, else 4

Parked, byte-exact, but with two meanings in one local (lane 142; for the user, R30): retail loads
the z into v0 and builds 0x48 - z in v1, which only global-alloc gives, so that value lives in a
local used in another block too; ring is the one in v1. The actor's base is loaded first and the
index added after (actor = actors; actor += index). A dz of its own: 2 words at best (dist summed
in two steps, dz = z; dz = 0x48 - dz), ring = 0x48 - z in one step 3 words
================
*/
s32 Map_GetTargetRing( void )
{
    fldActor_t          *actor;
    s32                 dx;
    s32                 dist;
    s32                 ring;           // first 0x48 - z, then the ring

    actor = mainIface->actors;
    actor += mainIface->map->actor;
    dx = 0x250;
    dx -= actor->body.x;
    ring = 0x48;
    ring -= actor->body.z;
    dist = Map_Sqrt( dx * dx + ring * ring );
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
Map_CopyRunnerName

Copies one 18-byte name of the best runners
================
*/
void Map_CopyRunnerName( u8 *dst, u8 *src )
{
    s32 i;

    for ( i = 0; i < 18; i++ ) {
        dst[i] = src[i];
    }
}

INCLUDE_ASM("asm/cdstg005/nonmatchings/map_005_adlehyde", Map_EnterBestTime);

#ifdef NON_MATCHING
/*
================
Map_EnterBestTime

For the script of the race: enters the time in "Best 5 Runners!!". The time fldMap.timer
(frames, rounded down to tenths of a second) into script variables 0..2 (hours, minutes, tenths);
its rank among the five best times (bestTimes): the later ones and their names (main's 18-byte
name slots, Map_CopyRunnerName) move down one, the time takes its place, and script variable 9
gets the rank; 1, or 0 and -1 when it is not among them

Parked, byte-exact only with a cast-pun (R4): retail reloads mainIface after the store of script
variable 0 and only there, which GCC 2.7's CSE does after a store that is not into a struct
(MEM_IN_STRUCT_P), here *(s32 *)mainIface->script. Member spellings (unk_0[0].n, unk_0->n) keep
the pointer and are 109 words off. The shift loop is exact with pointer arithmetic on unk_130.
Lane 105: every member or array spelling is MEM_IN_STRUCT in 2.7.2 (COMPONENT_REF / ARRAY_REF), so
only a plain scalar deref gives the reload; without a cast that needs an s32 * view of unk_44 in
the interface (a type decision for the user, not taken)
================
*/
s32 Map_EnterBestTime( void )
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
                Map_CopyRunnerName( mainIface->runnerNames + ( i + 1 ) * 18,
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
Map_StartOvalBurst

A burst of 22 that spreads twice as wide as high. Start handler: takes the first 22 free records
for handler n, each spreading from (0x180, 0x290) in its own direction (the count times 0xBA) at a
random speed of 0..28 (twice that in x), 20 frames, with its own animation record (resource 400,
entry 15) at that place on the screen
================
*/
void Map_StartOvalBurst( s32 n )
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
            rec->workA = speed * 2 * mainIface->rcos( count * 0xBA ) / 4096;
            rec->y = speed * mainIface->rsin( count * 0xBA ) / 4096;
            rec->workB = 20;
            rec->workF = 0x180;
            rec->workG = 0x290;
            rec->workC = 0;
            rec->workD = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 0;
            rec->anim->resId = 400;
            rec->anim->entry = 15;
            rec->anim->pos.vx = rec->workF + rec->workC / 16 - layer->scrollX - 160;
            rec->anim->pos.vy = rec->workG + rec->workD / 16 - layer->scrollY - 120;
            count++;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepOvalBurst

Step handler: unless the debug view, a battle, a screen or the menu is on, ends the record once
its frames workB have run out; else keeps the animation at the record's place (workF, workG)
plus its offset (workC, workD, in 16ths) on the screen and moves the offset by the step (workA,
y; as cdstg076's Map_StepPlaceBurst)
================
*/
void Map_StepOvalBurst( progRec_t *rec )
{
    fldLayer_t *layer;

    layer = mainIface->layers[0];
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( --rec->workB == 0 ) {
        rec->id = 0;
        return;
    }
    rec->anim->pos.vx = rec->workF + rec->workC / 16 - layer->scrollX - 160;
    rec->anim->pos.vy = rec->workG + rec->workD / 16 - layer->scrollY - 120;
    rec->workC += rec->workA;
    rec->workD += rec->y;
}

/*
================
Map_StartDrifters

Starts up to 8 free records of the map's 32 with id: random workC and workD (rsin( 0x600 ) times
1..4, / 1024, times 16), the slot in workE and a random delay of 1..64 frames in workH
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
            rec->workC = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workD = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workE = i;
            n++;
            rec->workH = ( mainIface->rand() & 0x3F ) + 1;
            rec->workF = 0;
            rec->workG = 0;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StepDrifters

A drifting particle: after its delay workH it takes animation record workE at a random place; then
it moves by workC / workD (in 1/64) against the player's step, and starts again at the top (or the
record ends, when id is negative) once it leaves the screen (cdstg027's Map_StepDrifters with
entry 9). The part of the way not yet moved is kept in workF / workG
================
*/
void Map_StepDrifters( progRec_t *rec )
{
    fldAnim_t *anim;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->workH != 0 ) {
        if ( --rec->workH == 0 ) {
            anim = &mapRecAnims[rec->workE];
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
        rec->workF += rec->workC;
        rec->workG += rec->workD;
        rec->anim->pos.vx += rec->workF >> 6;
        rec->anim->pos.vy -= rec->workG >> 6;
        rec->anim->pos.vx -= mainIface->gameState->player->stepX;
        rec->anim->pos.vy -= mainIface->gameState->player->stepZ;
        rec->workF &= 0x3F;
        rec->workG &= 0x3F;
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
            rec->workC = 128;
            rec->workD = -1;
            rec->workE = 1;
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

Step handler: moves the brightness workC by workE and turns back (at once or twice workD, at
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
    rec->workC += rec->workE;
    if ( rec->workC < 104 || rec->workC > 128 ) {
        rec->workD = -rec->workD;
        rec->workE = rec->workD << ( mainIface->rand() & 1 );
    }
    if ( rec->workC > 128 ) {
        rec->workC = 128;
    }
    if ( rec->workC < 104 ) {
        rec->workC = 104;
    }
    mainIface->tint->frames = 0x7FFF;
    fade = mainIface->tint;
    fade->g = fade->gTo = fade->b = fade->bTo = rec->workC;
    mainIface->layers[0]->flags |= 3;
}

/*
================
Map_PutMoleOnTile

Puts the mole on a random tile of the 6 x 4 from (0x38, 0x3E0), 16 per tile
================
*/
void Map_PutMoleOnTile( fldActor_t *actor )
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
Map_ActorMole

A mole of the game "Lucky Mole Catching". Actor behaviour (its stage and timer, resource
400): waits for script variable 36 to be 1, then plays entry 13; puts itself on a random tile
(Map_PutMoleOnTile) with entry 11 and the map's sound 2, plays entry 12 on layer 0 for
16..64 frames, comes back on layer 1 with entry 13 and plays it out, then waits 8..64 frames and
starts over at the random tile. State 0x45 (main's) restarts it at the come-back, in a loop of its
own (10..11) while script variable 36 is 3; state 12 puts it at x (kind * 16 - 0x3F8), z 0x3AC
with entry 11, and state 13 back to 0 with entry 14
================
*/
void Map_ActorMole( s32 n, fldActor_t *actor )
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
        Map_PutMoleOnTile( actor );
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
Map_StartReadyGo

Two words on the screen before a game starts ("OK, you look ready!"), one after the other; three
handlers move them in three ways (Map_StepReadyGoSpin, Slide, Rise). Start handler: takes the
first free record for handler n (y 0x800, the rest cleared) and sets up both buffers' two
semi-transparent textured quads side by side (96 and 56 texels wide). workA is the angle or the
brightness and workB the state of the handler that runs, workC its frame count or place
================
*/
void Map_StartReadyGo( s32 n )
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
            rec->workA = 0;
            rec->y = 0x800;
            rec->workB = 0;
            rec->workC = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, and code
            // 0x2E once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &readyQuads[buf];
                poly->tag = 9 << 24;
                setcode( poly, 0x2E );
                setRGB0( poly, 128, 128, 128 );
                poly->tpage = getTPage( 0, 1, 704, 256 );
                poly->clut = getClut( 160, 497 );
                setUV4( poly, 0, 48, 96, 48, 0, 80, 96, 80 );
                poly = &goQuads[buf];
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
Map_StepReadyGoSpin

Step handler of Map_StartReadyGo's record (state workB): the left quad turns (y, 256 per frame)
about the screen's middle and opens (half size 48 / 4096 and 1 / 256 of the sine of workA, 16 per
frame) until workA passes 0x400; its corners stay in readyX0..readyY3. Then it fades out by
2 from 128 there; then the right quad fades out by 2 from (132, 74), its place (workC, workD)
moving by the view's origin every frame, and the record ends
================
*/
void Map_StepReadyGoSpin( progRec_t *rec, mapOts_t *arg, s32 buf )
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
    switch ( rec->workB ) {
    case 0:
        x = mainIface->rsin( rec->workA ) * 48 / 4096;
        y = mainIface->rsin( rec->workA ) / 256;
        readyX0 = cx + 160 - ( ( -x ) * mainIface->rcos( rec->y )
                                  - ( -y ) * mainIface->rsin( rec->y ) ) / 4096;
        readyY0 = cy + 90 - ( ( -x ) * mainIface->rsin( rec->y )
                                 + ( -y ) * mainIface->rcos( rec->y ) ) / 4096;
        readyX1 = cx + 160 - ( x * mainIface->rcos( rec->y )
                                  - ( -y ) * mainIface->rsin( rec->y ) ) / 4096;
        readyY1 = cy + 90 - ( x * mainIface->rsin( rec->y )
                                 + ( -y ) * mainIface->rcos( rec->y ) ) / 4096;
        readyX2 = cx + 160 - ( ( -x ) * mainIface->rcos( rec->y )
                                  - y * mainIface->rsin( rec->y ) ) / 4096;
        readyY2 = cy + 90 - ( ( -x ) * mainIface->rsin( rec->y )
                                 + y * mainIface->rcos( rec->y ) ) / 4096;
        readyX3 = cx + 160 - ( x * mainIface->rcos( rec->y )
                                  - y * mainIface->rsin( rec->y ) ) / 4096;
        readyY3 = cy + 90 - ( x * mainIface->rsin( rec->y )
                                 + y * mainIface->rcos( rec->y ) ) / 4096;
        poly = &readyQuads[buf];
        setXY4( poly, readyX0, readyY0, readyX1, readyY1, readyX2, readyY2,
                readyX3, readyY3 );
        addPrim( ot, poly );
        rec->workA = ( rec->workA + 16 ) & 0xFFF;
        rec->y = ( rec->y + 256 ) & 0xFFF;
        if ( rec->workA > 0x400 ) {
            rec->workA = 128;
            rec->workB++;
        }
        break;
    case 1:
        poly = &readyQuads[buf];
        c = rec->workA;
        setRGB0( poly, c, c, c );
        setXY4( poly, readyX0, readyY0, readyX1, readyY1, readyX2, readyY2,
                readyX3, readyY3 );
        addPrim( ot, poly );
        rec->workA -= 2;
        if ( rec->workA == 0 ) {
            rec->workA = 128;
            rec->workC = 132;
            rec->workD = 74;
            rec->workB++;
        }
        break;
    case 2:
        poly = &goQuads[buf];
        x = rec->workC + cx;
        y = rec->workD + cy;
        c = rec->workA;
        setRGB0( poly, c, c, c );
        setXY4( poly, x, y, x + 56, y, x, y + 32, x + 56, y + 32 );
        addPrim( ot, poly );
        rec->workC = x;
        rec->workD = y;
        rec->workA -= 2;
        if ( rec->workA == 0 ) {
            rec->id = 0;
        }
        break;
    }
}

/*
================
Map_StepReadyGoSlide

Step handler of Map_StartReadyGo's record (state workB): the left quad slides in from the right
edge over 32 frames (104 / 16 per frame, its x in readyX0), then fades out by 2 from 128 where it
came to rest; then the right quad the same (94 / 16 per frame), and the record ends. The
brightness is workA, the frame count of a slide workC
================
*/
void Map_StepReadyGoSlide( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         c;

    ot = &arg->ot[3][1];
    switch ( rec->workB ) {
    case 0:
        readyX0 = 320 - rec->workC * 104 / 16;
        poly = &readyQuads[buf];
        setXY4( poly, readyX0, 74, readyX0 + 96, 74, readyX0, 106,
                readyX0 + 96, 106 );
        addPrim( ot, poly );
        if ( ++rec->workC >= 32 ) {
            rec->workA = 128;
            rec->workB++;
        }
        break;
    case 1:
        poly = &readyQuads[buf];
        c = rec->workA;
        setRGB0( poly, c, c, c );
        setXY4( poly, readyX0, 74, readyX0 + 96, 74, readyX0, 106,
                readyX0 + 96, 106 );
        addPrim( ot, poly );
        rec->workA -= 2;
        if ( rec->workA == 0 ) {
            rec->workA = 128;
            rec->workC = 0;
            rec->workB++;
        }
        break;
    case 2:
        readyX0 = 320 - rec->workC * 94 / 16;
        poly = &goQuads[buf];
        setXY4( poly, readyX0, 74, readyX0 + 56, 74, readyX0, 106,
                readyX0 + 56, 106 );
        addPrim( ot, poly );
        if ( ++rec->workC >= 32 ) {
            rec->workA = 128;
            rec->workB++;
        }
        break;
    case 3:
        poly = &goQuads[buf];
        c = rec->workA;
        setRGB0( poly, c, c, c );
        setXY4( poly, readyX0, 74, readyX0 + 56, 74, readyX0, 106,
                readyX0 + 56, 106 );
        addPrim( ot, poly );
        rec->workA -= 2;
        if ( rec->workA == 0 ) {
            rec->id = 0;
        }
        break;
    }
}

/*
================
Map_StepReadyGoRise

Step handler of Map_StartReadyGo's record (state workB): the left quad rises out of the line y =
106 over 32 frames, its texture following (its height in readyY0), then fades out by 2 from 128;
then the right quad the same, and the record ends. The brightness is workA, the height workC
================
*/
void Map_StepReadyGoRise( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         c;

    ot = &arg->ot[3][1];
    switch ( rec->workB ) {
    case 0:
        poly = &readyQuads[buf];
        readyY0 = rec->workC;
        setXY4( poly, 112, 106 - readyY0, 208, 106 - readyY0, 112, 106, 208, 106 );
        setUV4( poly, 0, 48, 96, 48, 0, readyY0 + 48, 96, readyY0 + 48 );
        addPrim( ot, poly );
        if ( ++rec->workC > 32 ) {
            rec->workA = 128;
            rec->workB++;
        }
        break;
    case 1:
        poly = &readyQuads[buf];
        c = rec->workA;
        setRGB0( poly, c, c, c );
        setXY4( poly, 112, 106 - readyY0, 208, 106 - readyY0, 112, 106, 208, 106 );
        setUV4( poly, 0, 48, 96, 48, 0, readyY0 + 48, 96, readyY0 + 48 );
        addPrim( ot, poly );
        rec->workA -= 2;
        if ( rec->workA == 0 ) {
            rec->workA = 128;
            rec->workC = 0;
            rec->workB++;
        }
        break;
    case 2:
        poly = &goQuads[buf];
        readyY0 = rec->workC;
        setXY4( poly, 132, 106 - readyY0, 188, 106 - readyY0, 132, 106, 188, 106 );
        setUV4( poly, 96, 48, 152, 48, 96, readyY0 + 48, 152, readyY0 + 48 );
        addPrim( ot, poly );
        if ( ++rec->workC > 32 ) {
            rec->workA = 128;
            rec->workB++;
        }
        break;
    case 3:
        poly = &goQuads[buf];
        c = rec->workA;
        setRGB0( poly, c, c, c );
        setXY4( poly, 132, 106 - readyY0, 188, 106 - readyY0, 132, 106, 188, 106 );
        setUV4( poly, 96, 48, 152, 48, 96, readyY0 + 48, 152, readyY0 + 48 );
        addPrim( ot, poly );
        rec->workA -= 2;
        if ( rec->workA == 0 ) {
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
    tumbleSteps[i].vx = mainIface->rand() % 3 + 1;
    tumbleSteps[i].vy = mainIface->rand() % 3 + 1;
    tumbleSteps[i].vz = 0;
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
    tumblePoints[i].vx = mainIface->rand() % 320 - 160;
    tumblePoints[i].vy = mainIface->rand() % 240 - 120;
    tumblePoints[i].vz = 512;
    Map_RollQuadStep( i );
}

/*
================
Map_StartTumblingQuads

Start handler: unless a record already runs handler 9, takes the first free record for handler n,
clears the three turns and sets up the 32 quads: started by Map_ResetQuad, at scale 1, unturned,
each with a random colour of tumbleColours and a semi-transparent quad per buffer, and both buffers'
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
            tumbleFieldTurn.vx = tumbleFieldTurn.vy = tumbleFieldTurn.vz = 0;
            tumbleCommonTurn.vx = tumbleCommonTurn.vy = tumbleCommonTurn.vz = 0;
            tumbleTrans.vx = tumbleTrans.vy = tumbleTrans.vz = 0;
            // RULE-EXCEPTION: R31, setPolyF4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 5 and no link,
            // and code 0x2A once
            for ( k = 0; k < 32; k++ ) {
                c = mainIface->rand() % 7;
                for ( buf = 0; buf < 2; buf++ ) {
                    Map_ResetQuad( k );
                    tumbleScales[k].vx = 0x1000;
                    tumbleScales[k].vy = 0x1000;
                    tumbleScales[k].vz = 0x1000;
                    tumbleTurns[k].vx = tumbleTurns[k].vy = tumbleTurns[k].vz = 0;
                    poly = &tumbleQuads[buf][k];
                    poly->tag = 5 << 24;
                    setcode( poly, 0x2A );
                    setRGB0( poly, tumbleColours[c].r, tumbleColours[c].g, tumbleColours[c].b );
                    setStgDrawMode( &tumbleModes[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepTumblingQuads

Step handler: the 32 quads. Each one is placed in the view: its point turned by tumbleFieldTurn,
then the turn tumbleCommonTurn, its own turn tumbleTurns and scale tumbleScales about it (as
cdstg098's Map_StepFlakes); its quad goes into entry 1 of the fourth ordering table. Unless the
menu is on, it moves by its step against the player's, its turn moves on by a random 0..56 about x
and y, and past x +-176 or y +-136 it comes in again from the other side with a new step. The draw
mode goes in last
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
    mainIface->RotMatrix( &tumbleFieldTurn, &tumbleFieldMatrix );
    for ( i = 0; i < 32; i++ ) {
        gte_SetRotMatrix( &tumbleFieldMatrix );
        gte_SetTransMatrix( &tumbleFieldMatrix );
        gte_ApplyRotMatrix( &tumblePoints[i], &tumblePlace );
        mainIface->TransMatrix( &tumbleMatrix, &tumblePlace );
        mainIface->RotMatrix( &tumbleCommonTurn, &tumbleMatrix );
        gte_ldclmv( &tumbleMatrix );
        gte_rtir();
        gte_stclmv( &tumbleMatrix );
        gte_ldclmv( (char *)&tumbleMatrix + 2 );
        gte_rtir();
        gte_stclmv( (char *)&tumbleMatrix + 2 );
        gte_ldclmv( (char *)&tumbleMatrix + 4 );
        gte_rtir();
        gte_stclmv( (char *)&tumbleMatrix + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and tumbleTrans are
        // SVECTORs
        mainIface->ScaleMatrix( &tumbleMatrix, &tumbleScales[i] );
        mainIface->RotMatrix( &tumbleTurns[i], &tumbleTurnMatrix );
        mainIface->TransMatrix( &tumbleTurnMatrix, &tumbleTrans );
        gte_SetRotMatrix( &tumbleTurnMatrix );
        gte_SetTransMatrix( &tumbleTurnMatrix );
        gte_ldclmv( &tumbleMatrix );
        gte_rtir();
        gte_stclmv( &tumbleMatrix );
        gte_ldclmv( (char *)&tumbleMatrix + 2 );
        gte_rtir();
        gte_stclmv( (char *)&tumbleMatrix + 2 );
        gte_ldclmv( (char *)&tumbleMatrix + 4 );
        gte_rtir();
        gte_stclmv( (char *)&tumbleMatrix + 4 );
        gte_SetRotMatrix( &tumbleMatrix );
        gte_SetTransMatrix( &tumbleMatrix );
        poly = &tumbleQuads[buf][i];
        gte_ldv0( &tumbleCorners[0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &tumbleCorners[1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &tumbleCorners[2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        gte_ldv0( &tumbleCorners[3] );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        addPrim( ot, poly );
        if ( mainIface->runFlags & RUNF_MENU ) {
            continue;
        }
        tumblePoints[i].vx += tumbleSteps[i].vx - dx;
        tumblePoints[i].vy += tumbleSteps[i].vy - dz;
        tumbleTurns[i].vx += mainIface->rand() % 8 * 8;
        tumbleTurns[i].vy += mainIface->rand() % 8 * 8;
        if ( tumblePoints[i].vx > 176 ) {
            tumblePoints[i].vx = -176;
            Map_RollQuadStep( i );
        }
        if ( tumblePoints[i].vx < -176 ) {
            tumblePoints[i].vx = 176;
            Map_RollQuadStep( i );
        }
        if ( tumblePoints[i].vy > 136 ) {
            tumblePoints[i].vy = -136;
            Map_RollQuadStep( i );
        }
        if ( tumblePoints[i].vy < -136 ) {
            tumblePoints[i].vy = 136;
            Map_RollQuadStep( i );
        }
    }
    addPrim( ot, &tumbleModes[buf] );
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[9] = {
    { Map_StartOvalBurst, Map_StepOvalBurst },
    { Map_StartDrifters, Map_StepDrifters },
    { Map_StartRedFlicker, Map_StepRedFlicker },
    { NULL, Map_ActorMole },
    { NULL, Map_ActorMole },
    { Map_StartReadyGo, Map_StepReadyGoSpin },
    { Map_StartReadyGo, Map_StepReadyGoSlide },
    { Map_StartReadyGo, Map_StepReadyGoRise },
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
