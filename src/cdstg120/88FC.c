// 88FC.c -- BIN\CDSTG.BIN entry 120, the program of map 120; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg120/88FC.h"

/*
================
func_801578FC

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_801578FC( void )
{
    fldActor_t *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->leader->touched - 1];
    actor->timer = -1;
    actor->flags |= ACTF_PUSHED;
    actor->body.dir = D_8015F634->unk_18->player->dir;
}

/*
================
func_80157968

Init handler: takes the first free record for handler n, with its own animation record
(resource 400, entry 26) on the screen at the party leader's place
================
*/
void func_80157968( s32 n )
{
    unk800D2D38_t   *rec;
    fldLayer_t      *layer;
    fldPlace_t      *leader;
    s32             i;

    rec = D_80158800;
    layer = D_8015F634->unk_1C[0];
    leader = D_8015F634->unk_18->leader;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = &D_80158C00[i];
            rec->unk_0->flags = 0x1000;
            rec->unk_0->depth = 1;
            rec->unk_0->resId = 400;
            rec->unk_0->entry = 26;
            rec->unk_0->pos.vx = leader->body.x - layer->scrollX - 160;
            rec->unk_0->pos.vy = leader->body.z - layer->scrollY - 104;
            rec->unk_0->pos.vz = 0;
            return;
        }
    }
}

/*
================
func_80157A48

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 func_80157A48( unk800D2D38_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;
    s32 done;

    anim = rec->unk_0;
    done = 0;
    entry = &anim->entries[anim->entry];
    if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count ) || anim->hold == 0x8000 ) {
        done = 1;
    }
    return done;
}

/*
================
func_80157A98

Unless main's flags 0xE0000004 are set: turns the record off (unk_4 0) once its animation is
done
================
*/
void func_80157A98( unk800D2D38_t *rec )
{
    if ( !( D_8015F634->unk_10 & 0xE0000004 ) && func_80157A48( rec ) ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_80157AEC

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_80157AEC( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80158800;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_80157B34
================
*/
void func_80157B34( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

/*
================
func_80157B4C

Every party character's unk_4 down by 92, to 1 at the least
================
*/
void func_80157B4C( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            game->chars[id].hp -= 92;
            if ( game->chars[id].hp <= 0 ) {
                game->chars[id].hp = 1;
            }
        }
    }
}

/*
================
func_80157BC0

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_10 cleared
================
*/
void func_80157BC0( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_80158800;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80157C0C

Update handler: blinks the first character record (body flag 1 every other frame); a record
turned off (unk_4 < 0) is freed with the flag set
================
*/
void func_80157C0C( unk800D2D38_t *rec )
{
    gameState_t *game;

    game = D_8015F634->unk_18;
    if ( rec->unk_4 < 0 ) {
        game->places[0].body.flags |= BODYF_IN_VIEW;
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 & 1 ) {
        game->places[0].body.flags |= BODYF_IN_VIEW;
    } else {
        game->places[0].body.flags &= ~BODYF_IN_VIEW;
    }
    rec->unk_10++;
}

/*
================
func_80157C84
================
*/
s32 func_80157C84( void )
{
    return ( D_8015F634->unk_18->leader->body.flags & ( BODYF_IN_VIEW | BODYF_FALLING ) )
           == BODYF_IN_VIEW;
}

/*
================
func_80157CB8

Behaviour of an actor (main's Fld_UpdateActors runs the program with it): state 0 waits for the
party leader (func_80157C84) inside its extent; state 1 waits 32 frames; state 2 shakes it
about its place for 32 frames (D_80158700), then makes it fall (state 8, scale 1, grey 128,
animation resource 400 + unk_6 / 100) and sets main's flags 0x1040009
================
*/
void func_80157CB8( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = D_8015F634->unk_18->leader;
    switch ( actor->stage ) {
    case 0:
        if ( !( actor->body.flags & BODYF_IN_VIEW ) || !func_80157C84() ) {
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
            actor->unk_84 = 0;
            actor->body.flags |= BODYF_FADE_OUT_BLEND | BODYF_FALLING;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->altAnim / 100 + 400;
            actor->anim.entry = actor->def->altAnim % 100;
            D_8015F634->unk_60 = 0x01040009;
            return;
        }
        actor->body.x = actor->body.fracX + D_80158700[32 - actor->timer];
        break;
    }
}

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F040);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F088);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F3CC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F3D0);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F3D4);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F3D8);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F3DC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F518);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8014F51C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_801500EC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_801500F0);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80150240);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152C40);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152C44);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152C48);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152C4C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152CA8);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152CAC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152D28);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152D4C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152D70);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152D94);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152DB8);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152DDC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80152E00);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_8015303C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80153040);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80153054);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/88FC", D_80153058);

/*
================
func_80157F5C

Behaviour of an actor: walks it round a rectangle, 4 a frame, for 216 / 272 / 336 frames a side
(states 1..8, then back to 1)
================
*/
void func_80157F5C( s32 n, fldActor_t *actor )
{
    fldBody_t *body;

    body = &actor->body;
    switch ( actor->stage ) {
    case 0:
        actor->unk_9E = 216;
        actor->stage++;
        break;
    case 1:
        body->z -= 4;
        if ( ( actor->unk_9E -= 4 ) == 0 ) {
            actor->unk_9E = 272;
            actor->stage++;
        }
        break;
    case 2:
        body->x -= 4;
        if ( ( actor->unk_9E -= 4 ) == 0 ) {
            actor->unk_9E = 336;
            actor->stage++;
        }
        break;
    case 3:
        body->z -= 4;
        if ( ( actor->unk_9E -= 4 ) == 0 ) {
            actor->unk_9E = 272;
            actor->stage++;
        }
        break;
    case 4:
        body->x += 4;
        if ( ( actor->unk_9E -= 4 ) == 0 ) {
            actor->unk_9E = 336;
            actor->stage++;
        }
        break;
    case 5:
        body->z += 4;
        if ( ( actor->unk_9E -= 4 ) == 0 ) {
            actor->unk_9E = 272;
            actor->stage++;
        }
        break;
    case 6:
        body->x -= 4;
        if ( ( actor->unk_9E -= 4 ) == 0 ) {
            actor->unk_9E = 216;
            actor->stage++;
        }
        break;
    case 7:
        body->z += 4;
        if ( ( actor->unk_9E -= 4 ) == 0 ) {
            actor->unk_9E = 272;
            actor->stage++;
        }
        break;
    case 8:
        body->x += 4;
        if ( ( actor->unk_9E -= 4 ) == 0 ) {
            actor->unk_9E = 216;
            actor->stage = 1;
        }
        break;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80158720[5] = {
    { func_80157968, func_80157A98 },
    { func_80157AEC, func_80157B34 },
    { func_80157BC0, func_80157C0C },
    { NULL, func_80157CB8 },
    { NULL, func_80157F5C },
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
    unk800D2D38_t *rec;

    if ( argc < 0 ) {
        D_80158720[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_80158720[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80158720[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_80158264
================
*/
void func_80158264( void )
{
    D_8015F634->unk_60 = 0x10040006;
}

/*
================
func_8015827C
================
*/
void func_8015827C( void )
{
    D_8015F634->unk_60 = 0x10000000;
}

/*
================
func_80158290

Keeps the encounters of the map's first 31 rectangles (fldMap.rects) in D_80159208
================
*/
void func_80158290( void )
{
    unk8012D134_t   *tile;
    s32             i;

    for ( i = 0; i < 31; i++ ) {
        tile = &D_8015F634->unk_48->rects[i];
        D_80159208[i] = tile->encounters;
    }
}

/*
================
func_801582E4

Gives the map's first 31 rectangles their kept encounters back (func_80158290), or 0 while script
variable 0 is 0
================
*/
void func_801582E4( void )
{
    unk8012D134_t   *tile;
    s32             i;

    for ( i = 0; i < 31; i++ ) {
        if ( D_8015F634->unk_44->unk_0[0].n == 0 ) {
            tile = &D_8015F634->unk_48->rects[i];
            tile->encounters = 0;
        } else {
            tile = &D_8015F634->unk_48->rects[i];
            tile->encounters = D_80159208[i];
        }
    }
}

/*
================
func_80158364

Finds the party's spot (main's unk_470, unk_474) in spot list script variable 0: the first
script variable 1 party characters face its direction, the map's view takes the layer of that
direction (/ 2), and main's flags get 0x10040006 for direction 0, else 0x10000000

The script variables and the spot are read through D_8015F634; the interface local is taken
after them (retail copies the loaded pointer into a register of its own)
================
*/
void func_80158364( void )
{
    unk80011420_t   *ifc;
    unkStageSpot_t  *spots;
    s32             count;
    s32             list;
    s32             x;
    s32             z;
    s32             i;
    s32             k;

    count = D_8015F634->unk_44->unk_0[1].n;
    x = D_8015F634->unk_18->unk_470;
    z = D_8015F634->unk_18->unk_474;
    list = D_8015F634->unk_44->unk_0[0].n;
    ifc = D_8015F634;
    for ( i = 0; ; i++ ) {
        spots = D_801587B8[list];
        if ( spots[i].unk_4 == -1 ) {
            return;
        }
        if ( x == spots[i].unk_0 && z == spots[i].unk_2 ) {
            for ( k = 0; k < count; k++ ) {
                ifc->unk_18->places[ifc->unk_18->party.ids[k]].body.layer = spots[i].unk_4;
                ifc->unk_18->player->layer = ifc->unk_1C[spots[i].unk_4 / 2];
            }
            if ( spots[i].unk_4 == 0 ) {
                ifc->unk_60 = 0x10040006;
            } else {
                ifc->unk_60 = 0x10000000;
            }
            return;
        }
    }
}
