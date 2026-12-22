// 79A4.c -- BIN\CDSTG.BIN entry 96, the program of map 96; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg096/79A4.h"

/*
================
func_801569A4

Init handler: takes the first free record for handler n, at 160, 208, with unk_10 cleared
================
*/
void func_801569A4( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = D_80157A60;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_8 = 160;
            rec->unk_C = 208;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80156A00

Update handler of func_801569A4's record: now and then sets main's flags 0x1040002, and every
fourth frame starts a record of handler 2 at a random place around its own, with its own
animation record (resource 401, entry 17)
================
*/
void func_80156A00( progRec_t *rec )
{
    s32             i;
    progRec_t   *spark;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( ( mainIface->rand() & 0x1F ) == 0 ) {
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x2;
    }
    if ( ( rec->unk_10 & 3 ) == 0 ) {
        spark = D_80157A60;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 2;
                spark->unk_8 = rec->unk_8 + ( mainIface->rand() % 80 - 40 );
                spark->unk_C = rec->unk_C + ( mainIface->rand() % 224 - 112 );
                spark->unk_10 = 0;
                spark->anim = &D_80157E60[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 2;
                spark->anim->resId = 401;
                spark->anim->entry = 17;
                spark->anim->pos.vx = spark->unk_8 - mainIface->layers[0]->scrollX - 160;
                spark->anim->pos.vy = spark->unk_C - mainIface->layers[0]->scrollY - 120;
                spark->anim->pos.vz = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_80156C24

Update handler of func_80156A00's records: keeps the animation at the record's place on the
screen, and ends the record after 32 frames
================
*/
void func_80156C24( progRec_t *rec )
{
    rec->anim->pos.vx = rec->unk_8 - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->unk_C - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 32 ) {
        rec->id = 0;
    }
}

/*
================
func_80156C9C

Init handler: takes the first free record for handler n with unk_10 cleared, and sets up both
buffers' two textured quads
================
*/
void func_80156C9C( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             j;

    rec = D_80157A60;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 2; j++ ) {
                    poly = &D_801579C0[buf][j];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 512, 0 );
                    poly->clut = getClut( 0, 483 );
                    setUV4( poly, 0, 15, 160, 15, 0, 255, 160, 255 );
                }
            }
            return;
        }
    }
}

/*
================
func_80156D70

Update handler of func_80156C9C's record: unless main's flags 0x40000000, adds both quads of the
buffer to ordering table 2 (entry 1) at the screen offset, the second one mirrored next to the
first, with the colour table moving on every second frame of a 10-frame cycle
================
*/
void func_80156D70( progRec_t *rec, unkStageArg_t *arg, s32 buf )
{
    POLY_FT4    *poly;
    u_long      *ot;
    s32         x;
    s32         y;

    ot = arg->unk_0[2];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( ( mainIface->runFlags & RUNF_BATTLE ) == 0 ) {
        poly = &D_801579C0[buf][0];
        setXY4( poly, x, y, x + 160, y, x, y + 240, x + 160, y + 240 );
        // RULE-EXCEPTION: R31, getClut masks x >> 4 with 0x3F; retail ors the colour table's x
        // into the word unmasked
        poly->clut = 483 << 6 | rec->unk_10 / 2 * 16 >> 4;
        addPrim( &ot[1], poly );
        poly = &D_801579C0[buf][1];
        setXY4( poly, x + 320, y, x + 159, y, x + 320, y + 240, x + 159, y + 240 );
        poly->clut = 483 << 6 | rec->unk_10 / 2 * 16 >> 4;
        addPrim( &ot[1], poly );
        rec->unk_10 = ( rec->unk_10 + 1 ) % 10;
    }
}

/*
================
func_80156EF4

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80156EF4( s32 kind )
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
func_80156F50

Takes the first free one of the 32 actor slots D_80158468: its index, or -1 when all are taken
================
*/
s32 func_80156F50( void )
{
    s32 i;

    for ( i = 0; i < 32; i++ ) {
        if ( D_80158468[i] == 0 ) {
            D_80158468[i] = 1;
            return i;
        }
    }
    return -1;
}

/*
================
func_80156F94

Init handler: frees all 32 actor slots, then takes the first free record for handler n with
unk_10 cleared
================
*/
void func_80156F94( s32 n )
{
    progRec_t   *rec;
    s32             slot;
    s32             i;

    for ( slot = 31; slot >= 0; slot-- ) {
        D_80158468[slot] = 0;
    }
    rec = D_80157A60;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_80156FFC

Update handler of func_80156F94's record: every script variable 2 frames, a record of handler 5
for a free actor slot, at script variables 3 / 4 (in tiles) and with a step of length variable 5
in a random direction; the actor of kind variable 0 + its slot is shown at scale 0
================
*/
void func_80156FFC( progRec_t *rec )
{
    progRec_t   *spawn;
    s32             i;
    s32             slot;
    s32             angle;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->unk_10 % mainIface->script->vars[2].n == 0 ) {
        spawn = D_80157A60;
        for ( i = 0; i < 32; i++, spawn++ ) {
            if ( spawn->id == 0 ) {
                slot = spawn->unk_10 = func_80156F50();
                if ( slot == -1 ) {
                    break;
                }
                spawn->id = 5;
                spawn->unk_8 = mainIface->script->vars[3].n * 16;
                spawn->unk_C = mainIface->script->vars[4].n * 16;
                spawn->unk_18 = 0;
                angle = mainIface->rand() & 0xFFF;
                spawn->unk_14 = mainIface->script->vars[5].n * mainIface->rsin( angle ) / 4096;
                spawn->unk_16 = mainIface->script->vars[5].n * mainIface->rcos( angle ) / 4096;
                spawn->anim = NULL;
                i = func_80156EF4( spawn->unk_10 + mainIface->script->vars[0].n );
                mainIface->actors[i].body.flags |= BODYF_SCALED;
                mainIface->actors[i].scaleX = 0;
                mainIface->actors[i].scaleY = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_8015724C

Update handler of func_80156FFC's records: moves the actor of kind script variable 0 + the slot
by the record's step, grows it by variable 1 a frame, and frees the slot and the record after
variable 6 frames
================
*/
void func_8015724C( progRec_t *rec )
{
    s32 i;

    i = func_80156EF4( rec->unk_10 + mainIface->script->vars[0].n );
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
    mainIface->actors[i].body.x = rec->unk_8 / 16;
    mainIface->actors[i].body.z = rec->unk_C / 16;
    mainIface->actors[i].scaleX += mainIface->script->vars[1].n;
    mainIface->actors[i].scaleY += mainIface->script->vars[1].n;
    if ( ++rec->unk_18 >= mainIface->script->vars[6].n ) {
        D_80158468[rec->unk_10] = 0;
        rec->id = 0;
    }
}

/*
================
func_80157384

Init handler: takes the first free record for handler n, at 160, 224, with unk_10 cleared
================
*/
void func_80157384( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = D_80157A60;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_8 = 160;
            rec->unk_C = 224;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_801573E0

Update handler of func_80157384's record: every 32 frames starts a record of handler 7 at a
random place around its own, with its own animation record (resource 402, entry 6)
================
*/
void func_801573E0( progRec_t *rec )
{
    s32             i;
    progRec_t   *spark;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( ( rec->unk_10 & 0x1F ) == 0 ) {
        spark = D_80157A60;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 7;
                spark->unk_8 = rec->unk_8 + ( mainIface->rand() % 80 - 40 );
                spark->unk_C = rec->unk_C + ( mainIface->rand() % 192 - 96 );
                spark->unk_10 = 0;
                spark->anim = &D_80157E60[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 2;
                spark->anim->resId = 402;
                spark->anim->entry = 6;
                spark->anim->pos.vx = spark->unk_8 - mainIface->layers[0]->scrollX - 160;
                spark->anim->pos.vy = spark->unk_C - mainIface->layers[0]->scrollY - 120;
                spark->anim->pos.vz = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_801575C8

Update handler of func_801573E0's records: keeps the animation at the record's place on the
screen, and ends the record after 16 frames
================
*/
void func_801575C8( progRec_t *rec )
{
    rec->anim->pos.vx = rec->unk_8 - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->unk_C - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 16 ) {
        rec->id = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80157958[7] = {
    { func_801569A4, func_80156A00 },
    { NULL, func_80156C24 },
    { func_80156C9C, func_80156D70 },
    { func_80156F94, func_80156FFC },
    { NULL, func_8015724C },
    { func_80157384, func_801573E0 },
    { NULL, func_801575C8 },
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
        D_80157958[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_80157958[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F040);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F088);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F500);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F504);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509F0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509F4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509F8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509FC);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A50);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A54);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A58);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A6C);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A70);
