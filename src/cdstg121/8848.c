// 8848.c -- the program of map 121, Sweet Candy; BIN\CDSTG.BIN entry 121; placeholder unit name
// (R7). Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg121/8848.h"

/*
================
Map_StartAnimRing

Start handler: takes the first eight free records for handler n, each with its own angle (0x200
apart, in unk_10), radii unk_1A and unk_1C of 0, and its own animation record (resource 400, entry
20)
================
*/
void Map_StartAnimRing( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_10 = count << 9;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 3;
            rec->anim->resId = 400;
            rec->anim->entry = 20;
            rec->anim->pos.vz = 0;
            count++;
        }
    }
}

/*
================
Map_StepAnimRing

Step handler: unless the debug view, a battle, a screen or the menu is on, the record's animation
circles the point of script variables 0 and 1, at radii unk_1A (x) and unk_1C (y), its angle
unk_10 going on by 0x40 a frame. The radii grow by 2 a frame; once the record's id is negative
they shrink by 2, and at 0 the record ends and sets script variable 2 to 1
================
*/
void Map_StepAnimRing( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->anim->pos.vx =
        mainIface->script->vars[0].n + mainIface->rcos( rec->unk_10 ) * rec->unk_1A / 4096;
    rec->anim->pos.vy =
        mainIface->script->vars[1].n + mainIface->rsin( rec->unk_10 ) * rec->unk_1C / 4096;
    rec->unk_10 += 0x40;
    if ( rec->id < 0 ) {
        rec->unk_1A -= 2;
        rec->unk_1C -= 2;
        if ( rec->unk_1A == 0 ) {
            rec->id = 0;
            mainIface->script->vars[2].n = 1;
        }
    } else {
        rec->unk_1A += 2;
        rec->unk_1C += 2;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartAnimRing, Map_StepAnimRing },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc != 0 ) {
        mapHandlers[argc - 1].start( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}

/*
================
Map_HealParty

For a script: gives every character of the party its HP (unless it has Disease) and MP back
================
*/
void Map_HealParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            if ( !( game->chars[id].states & 0x40 ) ) {
                game->chars[id].hp = game->chars[id].maxHp;
            }
            game->chars[id].mp = game->chars[id].maxMp;
        }
    }
}

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F040);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F088);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F08C);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F1A8);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F1AC);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F1B0);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F31C);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F320);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F444);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F448);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F7CC);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F7D0);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8014F834);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153870);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153874);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153878);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8015387C);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_801538F8);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_801538FC);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153924);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153930);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8015393C);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153948);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153954);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153960);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153964);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_80153978);

INCLUDE_RODATA("asm/cdstg121/nonmatchings/8848", D_8015397C);
