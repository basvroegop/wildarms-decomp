// 5B7C.c -- BIN\CDSTG.BIN entry 108, the program of map 108; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg108/5B7C.h"

/*
================
func_80154B7C

Init handler: takes the first free record for handler n, brightness 128 moving by 2 (turning
by -1), and starts main's colour fade (mapTint) at 240, 128, 128
================
*/
void func_80154B7C( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = D_80155698;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_14 = 128;
            rec->unk_16 = -1;
            rec->unk_18 = 2;
            mainIface->tint->on = 1;
            mainIface->tint->frames = 0x7FFF;
            mainIface->tint->r = mainIface->tint->rTo = 240;
            mainIface->tint->g = mainIface->tint->gTo = 128;
            mainIface->tint->b = mainIface->tint->bTo = 128;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
func_80154C38

Update handler of func_80154B7C's record: moves the brightness unk_14 by unk_18 and turns back
(at twice unk_16) once it leaves 88..128; the last two components of main's colour fade get it
================
*/
void func_80154C38( progRec_t *rec )
{
    mapTint_t *fade;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->unk_14 += rec->unk_18;
    if ( rec->unk_14 < 88 || rec->unk_14 > 128 ) {
        rec->unk_16 = -rec->unk_16;
        rec->unk_18 = rec->unk_16 * 2;
    }
    if ( rec->unk_14 > 128 ) {
        rec->unk_14 = 128;
    }
    if ( rec->unk_14 < 88 ) {
        rec->unk_14 = 88;
    }
    mainIface->tint->frames = 0x7FFF;
    fade = mainIface->tint;
    fade->g = fade->gTo = fade->b = fade->bTo = rec->unk_14;
    mainIface->layers[0]->flags |= 3;
}

/*
================
func_80154D20

Starts main's screen fade (screenFade) from the colour (arg0, arg1, arg2) to (arg3, arg4,
arg5); the sign of arg7 picks the kind, its size goes to unk_4. A copy of WILDARMS.EXE's
Gfx_SetFade, through the interface table; nothing in this program calls it
================
*/
void func_80154D20( s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                    s32 arg7 )
{
    if ( arg7 != 0 ) {
        mainIface->fade->mode = ( arg7 > 0 ) ? 0x101 : 0x201;
    } else {
        mainIface->fade->mode = 0;
    }
    mainIface->fade->abr = arg6;
    mainIface->fade->speed = ABS( arg7 );
    mainIface->fade->r = arg0;
    mainIface->fade->g = arg1;
    mainIface->fade->b = arg2;
    mainIface->fade->rTo = arg3;
    mainIface->fade->gTo = arg4;
    mainIface->fade->bTo = arg5;
}

/*
================
func_80154DF4

Init handler: takes the first free record for handler n, with its frame count cleared and the
first flash 60 frames on
================
*/
void func_80154DF4( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = D_80155698;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_10 = 0;
            rec->unk_18 = 60;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
func_80154E48

Update handler of func_80154DF4's record: lightning. Every unk_18 frames main's colour fade goes
back to grey 128 and the next flash is set 20..78 frames on; 8 frames into each period the fade
starts to 24 (speed 4). A record turned off (unk_4 < 0) is freed, with the fade at 128
================
*/
void func_80154E48( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        mainIface->tint->on = 1;
        mainIface->tint->frames = 0x7FFF;
        mainIface->tint->r = mainIface->tint->rTo = 128;
        mainIface->tint->g = mainIface->tint->gTo = 128;
        mainIface->tint->b = mainIface->tint->bTo = 128;
        return;
    }
    if ( rec->unk_10 % rec->unk_18 == 0 ) {
        mainIface->tint->on = 1;
        mainIface->tint->frames = 0x7FFF;
        mainIface->tint->r = mainIface->tint->rTo = 128;
        mainIface->tint->g = mainIface->tint->gTo = 128;
        mainIface->tint->b = mainIface->tint->bTo = 128;
        rec->unk_18 = mainIface->rand() % 30 * 2 + 20;
        rec->unk_10 = 1;
    }
    if ( rec->unk_10 % rec->unk_18 == 8 ) {
        mainIface->tint->on = 1;
        mainIface->tint->frames = 0x7FFF;
        mainIface->tint->rTo = 24;
        mainIface->tint->gTo = 24;
        mainIface->tint->bTo = 24;
        mainIface->tint->step = 4;
    }
    rec->unk_10++;
}

/*
================
func_80155074

Init handler: takes the first free record for handler n, at (160, 240), with its frame count
cleared
================
*/
void func_80155074( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = D_80155698;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_8 = 160;
            rec->unk_C = 240;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_801550D0

Update handler of func_80155074's record: a record turned off (unk_4 < 0) is freed; else every
32 frames gives the first free record handler 4 at a random place about the record's (x -160..
128, y -80..48, in steps of 32), with its own animation record (resource 402, entry 11)
================
*/
void func_801550D0( progRec_t *rec )
{
    progRec_t   *spark;
    s32             i;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( rec->unk_10 & 0x1F ) ) {
        spark = D_80155698;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 4;
                spark->unk_8 = rec->unk_8 + ( mainIface->rand() % 10 * 32 - 160 );
                spark->unk_C = rec->unk_C + ( mainIface->rand() % 5 * 32 - 80 );
                spark->unk_10 = 0;
                spark->anim = &D_80155A98[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 1;
                spark->anim->resId = 402;
                spark->anim->entry = 11;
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
func_801552B8

Update handler of func_801550D0's records: keeps the animation at the record's place on the
screen, for 49 frames
================
*/
void func_801552B8( progRec_t *rec )
{
    rec->anim->pos.vx = rec->unk_8 - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->unk_C - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 49 ) {
        rec->id = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80155648[4] = {
    { func_80154B7C, func_80154C38 },
    { func_80154DF4, func_80154E48 },
    { func_80155074, func_801550D0 },
    { NULL, func_801552B8 },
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
        D_80155648[argc - 1].unk_0( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            D_80155648[ABS( rec->id ) - 1].unk_4( rec, argv, mainIface->buf );
        }
    }
}

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F040);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F088);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F32C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F330);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B18);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B1C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B20);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B24);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B70);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B74);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B78);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B88);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B8C);
