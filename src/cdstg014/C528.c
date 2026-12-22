// C528.c -- BIN\CDSTG.BIN entry 14, the program of map 14; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg014/C528.h"

/*
================
func_8015B528

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015B528( void )
{
    fldActor_t *actor;

    actor = &mainIface->actors[mainIface->gameState->leader->touched - 1];
    actor->timer = -1;
    actor->flags |= ACTF_PUSHED;
    actor->body.dir = mainIface->gameState->player->dir;
}

/*
================
func_8015B594
================
*/
void func_8015B594( void )
{
    mainIface->gameState->forces[0].known |= 4;
}

/*
================
func_8015B5BC
================
*/
void func_8015B5BC( void )
{
    mainIface->requests = MAPREQ_FOOTPRINT_SOUND | SND_MAP | 0x1;
}

/*
================
func_8015B5D4

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015B5D4( void )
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

/*
================
func_8015B654
================
*/
void func_8015B654( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        kind = mainIface->actors[i].def->kind;
        if ( kind >= 0x2F ) {
            mainIface->actors[i].body.centreX = 0;
            mainIface->actors[i].body.centreZ = -4;
            mainIface->actors[i].body.width = 16;
            mainIface->actors[i].body.depth = 16;
        }
    }
}

/*
================
func_8015B704

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_14 cleared
================
*/
void func_8015B704( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = D_8015BDA8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->unk_14 = 0;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
func_8015B750
================
*/
void func_8015B750( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( mainIface->rand() & 0xFF ) ) {
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0xA;
    }
}

/*
================
func_8015B7B8

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_14 cleared
================
*/
void func_8015B7B8( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = D_8015BDA8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->unk_14 = 0;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
func_8015B804
================
*/
void func_8015B804( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( mainIface->rand() & 0xFF ) ) {
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0xB;
    }
}

/*
================
func_8015B86C

Init handler: takes the first free record for handler n, at brightness 0x200 (unk_14) with
unk_18 cleared and no animation, and starts main's colour fade from dark (32, 32, 128)
================
*/
void func_8015B86C( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = D_8015BDA8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_14 = 0x200;
            rec->unk_18 = 0;
            mainIface->tint->on = 1;
            mainIface->tint->frames = 0x7FFF;
            mainIface->tint->r = mainIface->tint->rTo = 32;
            mainIface->tint->g = mainIface->tint->gTo = 32;
            mainIface->tint->b = mainIface->tint->bTo = 128;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
func_8015B920

Update handler of func_8015B86C's record: unless main's flags 0xE0000004, the brightness unk_14
goes up by 3 a frame, and the first two components of main's colour fade follow it (/ 16); at
0x600 main's flags word unk_60 is set to 0x01060008 once (unk_18). At 0x800 the record ends and
the fade stops at grey 128. Layer record 0 gets flags 0x3
================
*/
void func_8015B920( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->unk_14 >= 0x800 ) {
        rec->id = 0;
        mainIface->tint->on = 0;
        mainIface->tint->frames = 0;
        mainIface->tint->r = mainIface->tint->rTo = 128;
        mainIface->tint->g = mainIface->tint->gTo = 128;
        mainIface->tint->b = mainIface->tint->bTo = 128;
        mainIface->layers[0]->flags |= 3;
        return;
    }
    rec->unk_14 += 3;
    if ( rec->unk_14 >= 0x600 && rec->unk_18 == 0 ) {
        rec->unk_18 = 1;
        mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x8;
    }
    mainIface->tint->frames = 0x7FFF;
    mainIface->tint->r = mainIface->tint->rTo = mainIface->tint->g =
        mainIface->tint->gTo = rec->unk_14 / 16;
    mainIface->layers[0]->flags |= 3;
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015BD5C[3] = {
    { func_8015B704, func_8015B750 },
    { func_8015B7B8, func_8015B804 },
    { func_8015B86C, func_8015B920 },
};

/*
================
main

The program's entry, run by main's Exec with argc n: n > 0 runs the init handler of entry n - 1;
n = 0 the update handler of the entry the record WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc != 0 ) {
        D_8015BD5C[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_8015BD5C[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F040);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F088);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F08C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F160);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F164);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F318);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F31C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F450);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F454);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F9E4);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8014F9E8);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8015591C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155920);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155924);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155928);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_8015598C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155990);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_80155994);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_801559AC);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/C528", D_801559B0);
