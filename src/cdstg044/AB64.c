// AB64.c -- BIN\CDSTG.BIN entry 44, the program of map 44; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg044/AB64.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F040);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F088);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F08C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F260);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F264);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F268);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F35C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F360);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F494);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F498);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014FC68);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014FC6C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152358);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8015235C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152360);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152364);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801523D8);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801523DC);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152420);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152430);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152440);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152450);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152460);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152470);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152480);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8015248C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152498);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524A8);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524B4);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524C0);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524CC);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524D8);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524E4);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524F0);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152500);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152510);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152514);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8015252C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152530);

/*
================
func_80159B64

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80159B64( s32 kind )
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
func_80159BC0

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_80159BC0( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = mainIface->script->vars[0].n;
    kind = mainIface->script->vars[1].n;
    lo = mainIface->script->vars[2].n;
    hi = mainIface->script->vars[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_80159B64( kind + i );
        mainIface->actors[id].flags = hi << 16 | lo;
        mainIface->actors[id].anim.flags |= 2;
    }
}

/*
================
func_80159C78

Init handler: unless a record already runs handler 1, takes the first free record for handler n
(its scroll unk_C at 0) and sets up both buffers' screen sprite, its draw mode and two texture
windows (a 128 x 128 tile, then the whole page again)

The running test counts in a local of its own (j): retail keeps that counter in another
register than the take loop's i
================
*/
void func_80159C78( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;

    rec = D_8015AA38;
    for ( j = 0; j < 32; j++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = D_8015AA38;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's func_80155974
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_8015B458[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 0, 486 );
                setWH( sprt, 320, 242 );
                setStgDrawMode( &D_8015B440[buf], 0, 1, getTPage( 0, 1, 704, 0 ) );
                setStgTexWindow( &D_8015B480[buf][0], &tw[0] );
                setStgTexWindow( &D_8015B480[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
func_80159EB0

Update handler: unless main's flag 0x40000000 is set, adds the screen sprite (its texture's v
the record's scroll unk_C / 16, mod 256, on even lines) inside its texture window and draw mode
to entry 511 of the first ordering table; the scroll follows the player's step in z (8 per
step) unless main's flag 4 is set
================
*/
void func_80159EB0( progRec_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     v;

    ot = arg->unk_0[0];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    v = rec->unk_C / 16 % 256;
    addPrim( &ot[511], &D_8015B480[buf][1] );
    sprt = &D_8015B458[buf];
    setXY0( sprt, x, y - ( v & 1 ) );
    setUV0( sprt, 0, v & 0xFE );
    addPrim( &ot[511], sprt );
    addPrim( &ot[511], &D_8015B440[buf] );
    addPrim( &ot[511], &D_8015B480[buf][0] );
    if ( !( mainIface->runFlags & RUNF_MENU ) ) {
        rec->unk_C += mainIface->gameState->player->stepZ * 8;
    }
}

/*
================
func_8015A074
================
*/
s32 func_8015A074( void )
{
    return ( mainIface->gameState->leader->body.flags & ( BODYF_IN_VIEW | BODYF_FALLING ) )
           == BODYF_IN_VIEW;
}

/*
================
func_8015A0A8

Behaviour of an actor (main's Fld_UpdateActors runs the program with it): state 0 waits for the
party leader (func_8015A074) inside its extent; state 1 waits 32 frames; state 2 shakes it
about its place for 32 frames (D_8015A9D0), then makes it fall (state 8, scale 1, grey 128,
animation resource 400 + unk_6 / 100) and sets main's flags 0x1040003
================
*/
void func_8015A0A8( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = mainIface->gameState->leader;
    switch ( actor->stage ) {
    case 0:
        if ( !( actor->body.flags & BODYF_IN_VIEW ) || !func_8015A074() ) {
            return;
        }
        x = leader->body.x + leader->body.centreX;
        z = leader->body.z + leader->body.centreZ;
        dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
        dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
        if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
            actor->timer = 1;
            actor->stage++;
            return;
        }
        break;
    case 1:
        if ( --actor->timer == 0 ) {
            actor->timer = 32;
            actor->stage++;
            actor->body.fracX = actor->body.x;
            actor->body.fracZ = actor->body.z;
            return;
        }
        break;
    case 2:
        if ( --actor->timer == 0 ) {
            actor->state = 8;
            actor->fallScaleX = 0x1000;
            actor->fallScaleY = 0x1000;
            actor->timer = 60;
            actor->anim.r = actor->anim.g = actor->anim.b = 0x80;
            actor->fallBehind = 0;
            actor->body.flags |= BODYF_FADE_OUT_BLEND | BODYF_FALLING;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->altAnim / 100 + 400;
            actor->anim.entry = actor->def->altAnim % 100;
            mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x3;
            return;
        }
        actor->body.x = actor->body.fracX + D_8015A9D0[32 - actor->timer];
        break;
    }
}

/*
================
func_8015A34C

Puts a record at a random point of the screen (in 16ths) with a random speed of 64..126
================
*/
void func_8015A34C( progRec_t *rec )
{
    rec->unk_14 = ( mainIface->rand() % 320 - 160 ) * 16;
    rec->unk_16 = ( mainIface->rand() % 240 - 120 ) * 16;
    rec->unk_8 = mainIface->rand() % 32 * 2 + 64;
}

/*
================
func_8015A450

Init handler: unless a record already runs handler 3, gives the first 15 free records handler
n at a random point (func_8015A34C), each with its own animation record (resource 400, entry
10)
================
*/
void func_8015A450( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = D_8015AA38;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 3 ) {
            return;
        }
    }
    rec = D_8015AA38;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 15 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            func_8015A34C( rec );
            rec->anim = &D_8015AE38[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 3;
            rec->anim->resId = 400;
            rec->anim->entry = 10;
            rec->anim->pos.vy = -136;
            count++;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
func_8015A570

Update handler of func_8015A450's records: unless main's flags 0xE0000004 are set (a record
turned off is freed, but still drawn), places the animation at the record's point and moves it
left by its speed against the player's step, wrapping round the screen
================
*/
void func_8015A570( progRec_t *rec )
{
    s32 dx;
    s32 dz;

    dx = mainIface->gameState->player->stepX * 16;
    dz = mainIface->gameState->player->stepZ * 16;
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
    }
    rec->anim->pos.vx = rec->unk_14 / 16;
    rec->anim->pos.vy = rec->unk_16 / 16;
    rec->unk_14 -= rec->unk_8 - dx;
    rec->unk_16 += rec->unk_8 - dz;
    if ( rec->unk_14 > 0xB00 ) {
        rec->unk_14 = -0xB00;
    }
    if ( rec->unk_14 < -0xB00 ) {
        rec->unk_14 = 0xB00;
    }
    if ( rec->unk_16 > 0x880 ) {
        rec->unk_16 = -0x880;
    }
    if ( rec->unk_16 < -0x880 ) {
        rec->unk_16 = 0x880;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015A9F0[3] = {
    { func_80159C78, func_80159EB0 },
    { NULL, func_8015A0A8 },
    { func_8015A450, func_8015A570 },
};

/*
================
main

The program's entry, run with argc n: n < 0 runs the update handler of entry -n - 1 with -n;
n > 0 the init handler of entry n - 1; n = 0 the update handler of the entry the record
WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc < 0 ) {
        D_8015A9F0[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015A9F0[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_8015A9F0[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}
