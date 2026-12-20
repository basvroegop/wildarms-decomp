// C72C.c -- BIN\CDSTG.BIN entry 117, the program of map 117; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg117/C72C.h"

/*
================
func_8015B72C

Init handler, by n, for the first record it applies to: 1 takes a free record (D_8015E2C8 in
unk_18, eight times it in unk_1E); 2 gives a record of handler 1 whose unk_18 is the script
variable D_8010DFB8.unk_68 its animation record at the place of that index; 3 restarts the
animation of such a record of handler 2 at the place D_8015EE30 / D_8015EE48 hold
================
*/
void func_8015B72C( s32 n )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015E3A8;
    for ( i = 0; i < 32; i++, rec++ ) {
        switch ( n ) {
        case 1:
            if ( rec->unk_4 == 0 ) {
                rec->unk_4 = n;
                rec->unk_16 = 240;
                rec->unk_1E = D_8015E2C8 * 8;
                rec->unk_18 = D_8015E2C8;
                rec->unk_0 = NULL;
                i = 32;
            }
            break;
        case 2:
            if ( rec->unk_4 != 0 && rec->unk_4 == 1
                 && rec->unk_18 == D_8015F634->unk_44->unk_68 ) {
                rec->unk_4 = n;
                rec->unk_16 = 240;
                rec->unk_1C = D_8015E2E4[rec->unk_18];
                rec->unk_0 = &D_8015E7A8[i];
                rec->unk_0->unk_16 = 0x1000;
                rec->unk_0->unk_1D = D_8015E2FC[rec->unk_18];
                rec->unk_0->unk_10 = 400;
                rec->unk_0->unk_14 = 32;
                rec->unk_0->unk_26.vx = D_8015E2CC[rec->unk_18] - 160;
                rec->unk_0->unk_26.vy = D_8015E2E4[rec->unk_18] - 120;
                rec->unk_0->unk_26.vz = 0;
                i = 32;
            }
            break;
        case 3:
            if ( rec->unk_4 != 0 && rec->unk_4 == 2
                 && rec->unk_18 == D_8015F634->unk_44->unk_68 ) {
                rec->unk_4 = n;
                rec->unk_0->unk_16 = 0x1000;
                rec->unk_0->unk_10 = 400;
                rec->unk_0->unk_14 = 33;
                rec->unk_0->unk_1D = 0;
                rec->unk_0->unk_26.vx = D_8015EE30[rec->unk_18];
                rec->unk_0->unk_26.vy = D_8015EE48[rec->unk_18];
                i = 32;
            }
            break;
        }
    }
}

/*
================
func_8015B99C

Update handler of func_8015B72C's records: ends a record with unk_4 < 0. Handler 2: after the
delay unk_1E, raises the animation by 8 a frame; once it is 32 or less from the top, keeps its
place in D_8015EE30 / D_8015EE48 for the place index, sets the index's word of D_8010DFB8.unk_78
and main's flags 0x1040004. Handler 3 places the animation there
================
*/
void func_8015B99C( unk800D2D38_t *rec )
{
    s32 idx;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    idx = rec->unk_18;
    switch ( rec->unk_4 ) {
    case 2:
        if ( rec->unk_1E != 0 ) {
            rec->unk_1E--;
        } else {
            rec->unk_16 -= 8;
        }
        rec->unk_0->unk_26.vy = rec->unk_1C - rec->unk_16 - 120;
        if ( rec->unk_16 <= 32 ) {
            D_8015EE30[idx] = rec->unk_0->unk_26.vx;
            D_8015EE48[idx] = rec->unk_1C - 124;
            D_8015F634->unk_44->unk_78[idx] = 1;
            D_8015F634->unk_60 = 0x1040004;
        }
        break;
    case 3:
        rec->unk_0->unk_26.vx = D_8015EE30[idx];
        rec->unk_0->unk_26.vy = D_8015EE48[idx];
        break;
    }
}

/*
================
func_8015BAE0

Init handler: starts up to 4 free records with handler n: the frame count cleared, unk_18 from
the script variable D_8010DFB8.unk_68, the slot in unk_1C and a delay in unk_1E (1 for the
first, 1..32 at random for the others)
================
*/
void func_8015BAE0( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_8015E3A8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 4 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_18 = D_8015F634->unk_44->unk_68;
            rec->unk_16 = 0;
            if ( count != 0 ) {
                rec->unk_1E = ( D_8015F634->rand() & 0x1F ) + 1;
            } else {
                rec->unk_1E = 1;
            }
            count++;
            rec->unk_1C = i;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015BBC8

Update handler of func_8015BAE0's records: ends a record with unk_4 < 0. After the delay
unk_1E, takes animation record unk_1C (resource 602, entry 3) within 15 of the place
D_8015EE30 / D_8015EE48 of index unk_18, facing up when below it, with a random speed in unk_14;
then drifts it up and away from the place sideways, and waits again (unk_1E 1, no animation)
once the animation has played its entry to the end
================
*/
void func_8015BBC8( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;
    s32 place;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    place = rec->unk_18;
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            rec->unk_0 = &D_8015E7A8[rec->unk_1C];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_10 = 602;
            rec->unk_0->unk_14 = 3;
            rec->unk_0->unk_26.vx = D_8015EE30[place] + ( D_8015F634->rand() & 0x1F ) - 15;
            rec->unk_0->unk_26.vy = D_8015EE48[place] + ( D_8015F634->rand() & 0x1F ) - 15;
            rec->unk_0->unk_26.vz = 0;
            rec->unk_0->unk_1D = rec->unk_0->unk_26.vy >= D_8015EE48[place];
            rec->unk_14 = D_8015F634->rand() & 0x1F;
            rec->unk_1A = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        if ( rec->unk_0->unk_26.vx >= D_8015EE30[place] ) {
            rec->unk_0->unk_26.vx += rec->unk_1A >> 5;
        } else {
            rec->unk_0->unk_26.vx -= rec->unk_1A >> 5;
        }
        rec->unk_1A &= 0x1F;
        rec->unk_0->unk_26.vy--;
        anim = rec->unk_0;
        entry = &anim->unk_0[anim->unk_14];
        if ( anim->unk_18 == 1 && anim->unk_1A + 1 == entry->unk_0 ) {
            rec->unk_16 = 0;
            rec->unk_1E = 1;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015BE0C

Init handler: starts up to 8 free records with handler n: unk_14 cleared, a delay in unk_1E (1
for the first, 1..32 at random for the others), the slot in unk_10 and unk_1C, and a random
direction (0 or 1) in unk_18
================
*/
void func_8015BE0C( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_8015E3A8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_16 = 0;
            if ( count != 0 ) {
                rec->unk_1E = ( D_8015F634->rand() & 0x1F ) + 1;
            } else {
                rec->unk_1E = 1;
            }
            rec->unk_10 = i;
            rec->unk_1C = i;
            count++;
            rec->unk_18 = D_8015F634->rand() & 1;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015BEFC

Update handler of func_8015BE0C's records: ends a record with unk_4 < 0. After the delay
unk_1E, takes animation record unk_1C (resource 602, entry 3) at a random place on the screen,
with a random speed in unk_14, and sets main's flags 0x1040004; then drifts it up and sideways
(by unk_18), and waits again (unk_1E 1, no animation) once the animation has played its entry
to the end
================
*/
void func_8015BEFC( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            rec->unk_0 = &D_8015E7A8[rec->unk_1C];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_10 = 602;
            rec->unk_0->unk_14 = 3;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 160;
            rec->unk_0->unk_26.vy = D_8015F634->rand() % 240 - 120;
            rec->unk_0->unk_26.vz = 0;
            rec->unk_0->unk_1D = 1;
            rec->unk_14 = D_8015F634->rand() & 0x1F;
            rec->unk_1A = 0;
            D_8015F634->unk_60 = 0x1040004;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        if ( rec->unk_18 != 0 ) {
            rec->unk_0->unk_26.vx += rec->unk_1A >> 5;
        } else {
            rec->unk_0->unk_26.vx -= rec->unk_1A >> 5;
        }
        rec->unk_1A &= 0x1F;
        rec->unk_0->unk_26.vy--;
        anim = rec->unk_0;
        entry = &anim->unk_0[anim->unk_14];
        if ( anim->unk_18 == 1 && anim->unk_1A + 1 == entry->unk_0 ) {
            rec->unk_16 = 0;
            rec->unk_1E = 1;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015C164

Init handler: picks a random place (x -160..159, y -120..119) for the place index of
D_8010DFB8.unk_9C, and takes up to three free records for handler n there, their delays 1, 17
and 33 (the later two up to 7 frames more), each with its slot, a random direction and its
number among the three
================
*/
void func_8015C164( s32 n )
{
    unk800D2D38_t   *rec;
    s32             place;
    s32             count;
    s32             i;

    place = D_8015F634->unk_44->unk_9C;
    D_8015EDC8[place] = D_8015F634->rand() % 320 - 160;
    D_8015EDD8[place] = D_8015F634->rand() % 240 - 120;
    count = 0;
    rec = D_8015E3A8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_1E = count * 16 + 1;
            if ( rec->unk_1E != 1 ) {
                rec->unk_1E += D_8015F634->rand() & 7;
            }
            rec->unk_10 = i;
            rec->unk_1C = i;
            rec->unk_18 = D_8015F634->rand() & 1;
            rec->unk_8 = count++;
            rec->unk_C = place;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015C33C

Update handler of func_8015C164's records: the first record of a place (unk_8 0) moves the
place D_8015EDC8 / D_8015EDD8 of index unk_C against the player's step, and wraps it round the
screen to a random point on the far edge. After the delay unk_1E, takes animation record
unk_1C (resource 602, entry 3) at the place, with a random speed in unk_14; then drifts it up
and sideways (by unk_18) against the player's step, within the screen, and waits again (unk_1E
1, no animation) once the animation has played its entry to the end
================
*/
void func_8015C33C( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;
    s32 place;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    place = rec->unk_C;
    if ( rec->unk_8 == 0 ) {
        D_8015EDC8[place] -= D_8015F634->unk_18->unk_410->unk_4;
        D_8015EDD8[place] -= D_8015F634->unk_18->unk_410->unk_8;
        if ( D_8015EDC8[place] < -192 ) {
            D_8015EDC8[place] = 192;
            D_8015EDD8[place] = D_8015F634->rand() % 240 - 120;
        }
        if ( D_8015EDC8[place] > 192 ) {
            D_8015EDC8[place] = -192;
            D_8015EDD8[place] = D_8015F634->rand() % 240 - 120;
        }
        if ( D_8015EDD8[place] < -152 ) {
            D_8015EDD8[place] = 152;
            D_8015EDC8[place] = D_8015F634->rand() % 320 - 160;
        }
        if ( D_8015EDD8[place] > 152 ) {
            D_8015EDD8[place] = -152;
            D_8015EDC8[place] = D_8015F634->rand() % 320 - 160;
        }
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            rec->unk_0 = &D_8015E7A8[rec->unk_1C];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_10 = 602;
            rec->unk_0->unk_14 = 3;
            rec->unk_0->unk_26.vx = D_8015EDC8[place];
            rec->unk_0->unk_26.vy = D_8015EDD8[place];
            rec->unk_0->unk_26.vz = 0;
            rec->unk_0->unk_1D = 1;
            rec->unk_14 = D_8015F634->rand() & 0x1F;
            rec->unk_1A = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        if ( rec->unk_18 != 0 ) {
            rec->unk_0->unk_26.vx += rec->unk_1A >> 5;
        } else {
            rec->unk_0->unk_26.vx -= rec->unk_1A >> 5;
        }
        rec->unk_1A &= 0x1F;
        rec->unk_0->unk_26.vy--;
        rec->unk_0->unk_26.vx -= D_8015F634->unk_18->unk_410->unk_4;
        rec->unk_0->unk_26.vy -= D_8015F634->unk_18->unk_410->unk_8;
        if ( rec->unk_0->unk_26.vx < -192 ) {
            rec->unk_0->unk_26.vx = -192;
        }
        if ( rec->unk_0->unk_26.vx > 192 ) {
            rec->unk_0->unk_26.vx = 192;
        }
        if ( rec->unk_0->unk_26.vy < -152 ) {
            rec->unk_0->unk_26.vy = -152;
        }
        if ( rec->unk_0->unk_26.vy > 152 ) {
            rec->unk_0->unk_26.vy = 152;
        }
        anim = rec->unk_0;
        entry = &anim->unk_0[anim->unk_14];
        if ( anim->unk_18 == 1 && anim->unk_1A + 1 == entry->unk_0 ) {
            rec->unk_1E = 1;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015C7D8

Init handler: starts up to 8 free records with handler n at the last actor whose definition has
kind 0xAB (unk_C): the slot in unk_10 and unk_1C, the count in unk_8, a random direction (0 or
1) in unk_18 and a delay in unk_1E of 1, 7, 13, ... plus 0..7 at random after the first
================
*/
void func_8015C7D8( s32 n )
{
    unk800D2D38_t *rec;
    s32 actor;
    s32 count;
    s32 i;

    actor = 0;
    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0xAB ) {
            actor = i;
        }
    }
    rec = D_8015E3A8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_1E = count * 6 + 1;
            if ( rec->unk_1E != 1 ) {
                rec->unk_1E += D_8015F634->rand() & 7;
            }
            rec->unk_10 = i;
            rec->unk_1C = i;
            rec->unk_18 = D_8015F634->rand() & 1;
            rec->unk_8 = count;
            count++;
            rec->unk_C = actor;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015C954

Update handler of func_8015C7D8's records: after the delay unk_1E, takes animation record
unk_1C (resource 602) at the actor unk_C, 32 above it, with a random speed in unk_14; then
drifts it up and sideways (by unk_18) against the player's step, and waits again (unk_1E 1,
no animation) once the animation has played its entry to the end
================
*/
void func_8015C954( unk800D2D38_t *rec )
{
    UnkActor_8003ADE8 *actor;
    unkActorAnim_t *anim;
    unkActorAnimEntry_t *entry;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            actor = &D_8015F634->unk_2C[rec->unk_C];
            rec->unk_0 = &D_8015E7A8[rec->unk_1C];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_10 = 602;
            rec->unk_0->unk_14 = 1;
            rec->unk_0->unk_26.vx = actor->unk_C.unk_26.vx;
            rec->unk_0->unk_26.vy = actor->unk_C.unk_26.vy - 32;
            rec->unk_0->unk_26.vz = 0;
            rec->unk_0->unk_1D = 1;
            rec->unk_14 = D_8015F634->rand() & 0x1F;
            rec->unk_1A = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        if ( rec->unk_18 != 0 ) {
            rec->unk_0->unk_26.vx += rec->unk_1A >> 6;
        } else {
            rec->unk_0->unk_26.vx -= rec->unk_1A >> 5;
        }
        rec->unk_1A &= 0x3F;
        rec->unk_0->unk_26.vy--;
        rec->unk_0->unk_26.vx -= D_8015F634->unk_18->unk_410->unk_4;
        rec->unk_0->unk_26.vy -= D_8015F634->unk_18->unk_410->unk_8;
        anim = rec->unk_0;
        entry = &anim->unk_0[anim->unk_14];
        if ( anim->unk_18 == 1 && anim->unk_1A + 1 == entry->unk_0 ) {
            rec->unk_1E = 1;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015CB70

Starts up to 8 free records of the map's 32 with id: random unk_14 and unk_16 (rsin( 0x600 ) times
1..4, / 1024, times 16), the slot in unk_18 and a random delay of 1..64 frames in unk_1E
================
*/
void func_8015CB70( s32 id )
{
    unk800D2D38_t *rec;
    s32 n;
    s32 i;

    rec = D_8015E3A8;
    n = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( n >= 8 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_14 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_16 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_18 = i;
            n++;
            rec->unk_1E = ( D_8015F634->rand() & 0x3F ) + 1;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_8015CD20

A drifting particle: after its delay unk_1E it takes animation record unk_18 at a random place;
then it moves by unk_14 / unk_16 (in 1/64) against the player's step, and starts again at the
top (or the record ends, when unk_4 is negative) once it leaves the screen
================
*/
void func_8015CD20( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            anim = &D_8015E7A8[rec->unk_18];
            rec->unk_0 = anim;
            anim->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = 29;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_26.vy = ( D_8015F634->rand() & 0x7F ) + 120;
            rec->unk_0->unk_26.vz = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        rec->unk_1C += rec->unk_16;
        rec->unk_0->unk_26.vx += rec->unk_1A >> 6;
        rec->unk_0->unk_26.vy -= rec->unk_1C >> 6;
        rec->unk_0->unk_26.vx -= D_8015F634->unk_18->unk_410->unk_4;
        rec->unk_0->unk_26.vy -= D_8015F634->unk_18->unk_410->unk_8;
        rec->unk_1A &= 0x3F;
        rec->unk_1C &= 0x3F;
        if ( rec->unk_0->unk_26.vy < -120 || rec->unk_0->unk_26.vx > 160 ) {
            if ( rec->unk_4 < 0 ) {
                rec->unk_4 = 0;
                return;
            }
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_26.vy = 104;
        }
    }
}

/*
================
func_8015CFAC

Init handler: takes the first free record for handler n, at brightness 128 (unk_14) going down
(unk_16 -1, unk_18 1) without an animation, and starts main's colour fade: the first component
to 240 for handler 9, else 160, the other two to grey 128
================
*/
void func_8015CFAC( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_8015E3A8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 = 128;
            rec->unk_16 = -1;
            rec->unk_18 = 1;
            D_8015F634->unk_34->unk_0 = 1;
            D_8015F634->unk_34->unk_2 = 0x7FFF;
            D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = n == 9 ? 240 : 160;
            D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = 128;
            D_8015F634->unk_34->unk_E = D_8015F634->unk_34->unk_10 = 128;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_8015D080

Update handler of func_8015CFAC's record: moves the brightness unk_14 by unk_18 and, once it
leaves 88..128 (104..128 for handler 9), turns back at a random speed of unk_16 or twice it;
the colour fade of main (D_8011FB28) gets it as all its components
================
*/
void func_8015D080( unk800D2D38_t *rec )
{
    unk8011FB28_t *fade;

    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_14 += rec->unk_18;
    if ( rec->unk_4 == 9 ) {
        if ( rec->unk_14 < 88 || rec->unk_14 > 128 ) {
            rec->unk_16 = -rec->unk_16;
            rec->unk_18 = rec->unk_16 << ( D_8015F634->rand() & 1 );
        }
        if ( rec->unk_14 > 128 ) {
            rec->unk_14 = 128;
        }
        if ( rec->unk_14 < 88 ) {
            rec->unk_14 = 88;
        }
    } else {
        if ( rec->unk_14 < 104 || rec->unk_14 > 128 ) {
            rec->unk_16 = -rec->unk_16;
            rec->unk_18 = rec->unk_16 << ( D_8015F634->rand() & 1 );
        }
        if ( rec->unk_14 > 128 ) {
            rec->unk_14 = 128;
        }
        if ( rec->unk_14 < 104 ) {
            rec->unk_14 = 104;
        }
    }
    D_8015F634->unk_34->unk_2 = 0x7FFF;
    fade = D_8015F634->unk_34;
    fade->unk_A = fade->unk_C = fade->unk_E = fade->unk_10 = rec->unk_14;
    D_8015F634->unk_1C[0]->flags |= 3;
}

/*
================
func_8015D218

Init handler: takes the first free record for handler n, with unk_10 cleared, and sets up both
buffers' semi-transparent screen quad and its draw mode
================
*/
void func_8015D218( s32 n )
{
    unk800D2D38_t *rec;
    POLY_G4 *poly;
    s32 i;
    s32 buf;

    rec = D_8015E3A8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015EDE8[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setStgDrawMode( &D_8015EDB0[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015D2BC

Update handler: draws the screen quad over the whole screen, fading in by the record's unk_10
(15 a frame, in 16ths, up to 0x780): first the top-right corner up to grey 60, then the other
three corners after it, into entry 1 of the second ordering table
================
*/
void func_8015D2BC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     c;

    ot = &arg->unk_0[3][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    c = rec->unk_10 / 16;
    poly = &D_8015EDE8[buf];
    if ( c < 60 ) {
        setRGB0( poly, 0, 0, 0 );
        setRGB1( poly, c, c, c );
        setRGB2( poly, 0, 0, 0 );
        setRGB3( poly, 0, 0, 0 );
    } else {
        c -= 60;
        setRGB0( poly, c, c, c );
        setRGB1( poly, 60, 60, 60 );
        setRGB2( poly, c, c, c );
        setRGB3( poly, c, c, c );
    }
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &D_8015EDB0[buf] );
    if ( rec->unk_10 < 0x780 ) {
        rec->unk_10 += 15;
    }
}

/*
================
func_8015D440

Puts id into the first free record of the map's 32 (unk_4 0), without an animation and with
unk_14 cleared
================
*/
void func_8015D440( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015E3A8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_14 = 0;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_8015D48C

Update handler of func_8015D440's record: now and then (1 in 256 frames) sets main's flags
0x1040009 and runs for 128 to 255 frames (unk_16 against unk_18), then sets 0x1060009; also
when main's flags 0xE0000004 stop it, or the record ends (unk_4 < 0)
================
*/
void func_8015D48C( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        if ( rec->unk_14 != 0 ) {
            D_8015F634->unk_60 = 0x1060009;
            rec->unk_14 = 0;
        }
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        if ( rec->unk_14 != 0 ) {
            D_8015F634->unk_60 = 0x1060009;
            rec->unk_14 = 0;
        }
        return;
    }
    if ( rec->unk_14 != 0 ) {
        if ( ++rec->unk_16 > rec->unk_18 + 128 ) {
            D_8015F634->unk_60 = 0x1060009;
            rec->unk_14 = 0;
        }
    } else if ( ( D_8015F634->rand() & 0xFF ) == 0 ) {
        D_8015F634->unk_60 = 0x1040009;
        rec->unk_14 = 1;
        rec->unk_16 = 0;
        rec->unk_18 = D_8015F634->rand() & 0x7F;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015E314[12] = {
    { func_8015B72C, func_8015B99C },
    { func_8015B72C, func_8015B99C },
    { func_8015B72C, func_8015B99C },
    { func_8015BAE0, func_8015BBC8 },
    { func_8015BE0C, func_8015BEFC },
    { func_8015C164, func_8015C33C },
    { func_8015C7D8, func_8015C954 },
    { func_8015CB70, func_8015CD20 },
    { func_8015CFAC, func_8015D080 },
    { func_8015CFAC, func_8015D080 },
    { func_8015D218, func_8015D2BC },
    { func_8015D440, func_8015D48C },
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
    unk800D2D38_t *rec;

    if ( argc != 0 ) {
        D_8015E314[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015E314[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015D658
================
*/
void func_8015D658( void )
{
    D_8015F634->unk_18->unk_434[2] = 6;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = 0xC8;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = 0x980;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 0xC;
}

/*
================
func_8015D698

Every actor of kind 0x8B: its unk_3C.unk_22 to 12
================
*/
void func_8015D698( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x8B ) {
            D_8015F634->unk_2C[i].unk_3C.unk_22 = 12;
        }
    }
}

/*
================
func_8015D714

Every actor of kind 0x8B: its unk_3C.unk_22 to -1
================
*/
void func_8015D714( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x8B ) {
            D_8015F634->unk_2C[i].unk_3C.unk_22 = -1;
        }
    }
}

/*
================
func_8015D790

Every actor of kind 0x89, 0x8A, 0x3E: its unk_3C.unk_22 to -1
================
*/
void func_8015D790( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        kind = D_8015F634->unk_2C[i].unk_4->unk_A;
        if ( kind == 0x89 || kind == 0x8A || kind == 0x3E ) {
            D_8015F634->unk_2C[i].unk_3C.unk_22 = -1;
        }
    }
}

/*
================
func_8015D81C

Every actor of kind 0xA6..0xAA: flags 0x10009 on, its body's extent half as large again
================
*/
void func_8015D81C( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        kind = D_8015F634->unk_2C[i].unk_4->unk_A;
        if ( kind >= 0xA6 && kind <= 0xAA ) {
            D_8015F634->unk_2C[i].unk_90 |= 0x10009;
            D_8015F634->unk_2C[i].unk_3C.unk_1C = D_8015F634->unk_2C[i].unk_3C.unk_1C * 3 / 2;
            D_8015F634->unk_2C[i].unk_3C.unk_1E = D_8015F634->unk_2C[i].unk_3C.unk_1E * 3 / 2;
        }
    }
}

/*
================
func_8015D904

Every actor of kind 0xAB..0xAF or 0xBF..0xC8: flags 0x10009 on, its body's extent half as large
again
================
*/
void func_8015D904( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        kind = D_8015F634->unk_2C[i].unk_4->unk_A;
        if ( ( kind >= 0xAB && kind <= 0xAF ) || ( kind >= 0xBF && kind <= 0xC8 ) ) {
            D_8015F634->unk_2C[i].unk_90 |= 0x10009;
            D_8015F634->unk_2C[i].unk_3C.unk_1C = D_8015F634->unk_2C[i].unk_3C.unk_1C * 3 / 2;
            D_8015F634->unk_2C[i].unk_3C.unk_1E = D_8015F634->unk_2C[i].unk_3C.unk_1E * 3 / 2;
        }
    }
}

/*
================
func_8015D9F8

Gives every actor whose definition has the kind in script variable 18 a
random unk_78 of 1..256
================
*/
void func_8015D9F8( void )
{
    UnkActor_8003ADE8 *actor;
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == D_8015F634->unk_44->unk_0[18].n ) {
            actor = &D_8015F634->unk_2C[i];
            actor->unk_78 = ( D_8015F634->rand() & 0xFF ) + 1;
        }
    }
}

/*
================
func_8015DAA8

For the first actor whose definition has the kind in script variable 18,
clamps unk_7C and unk_80 to 0x1000; once both are there, clears its body's flag 0x40 and
returns 1, else 0
================
*/
s32 func_8015DAA8( void )
{
    UnkActor_8003ADE8 *actor;
    s32 done;
    s32 i;

    done = 0;
    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == D_8015F634->unk_44->unk_0[18].n ) {
            actor = &D_8015F634->unk_2C[i];
            if ( actor->unk_7C >= 0x1000 ) {
                actor->unk_7C = 0x1000;
            }
            if ( actor->unk_80 >= 0x1000 ) {
                actor->unk_80 = 0x1000;
            }
            if ( actor->unk_7C == 0x1000 && actor->unk_80 == 0x1000 ) {
                done = 1;
                actor->unk_3C.unk_0 &= ~0x40;
            }
            break;
        }
    }
    return done;
}

/*
================
func_8015DB88

Puts every actor whose definition has the kind in script variable 18 at the
place the script variable D_8010DFB8.unk_68 picks (kept in D_8015E2C8), on its layer
================
*/
void func_8015DB88( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == D_8015F634->unk_44->unk_0[18].n ) {
            D_8015E2C8 = D_8015F634->unk_44->unk_68;
            D_8015F634->unk_2C[i].unk_3C.unk_4 = D_8015F634->unk_1C[0]->scrollX + D_8015E2CC[D_8015E2C8];
            D_8015F634->unk_2C[i].unk_3C.unk_8 =
                D_8015F634->unk_1C[0]->scrollY + D_8015E2E4[D_8015E2C8];
            D_8015F634->unk_2C[i].unk_3C.unk_26 = D_8015E2FC[D_8015E2C8];
        }
    }
}

/*
================
func_8015DC7C

Like func_8015DB88, 12 higher, and on layer 0
================
*/
void func_8015DC7C( void )
{
    s16 place;
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == D_8015F634->unk_44->unk_0[18].n ) {
            place = D_8015E2C8 = D_8015F634->unk_44->unk_68;
            D_8015F634->unk_2C[i].unk_3C.unk_4 = D_8015F634->unk_1C[0]->scrollX + D_8015E2CC[place];
            D_8015F634->unk_2C[i].unk_3C.unk_8 =
                D_8015F634->unk_1C[0]->scrollY + D_8015E2E4[place] - 12;
            D_8015F634->unk_2C[i].unk_3C.unk_26 = 0;
        }
    }
}

/*
================
func_8015DD64

Like func_8015DB88, 6 higher, and on layer 0
================
*/
void func_8015DD64( void )
{
    s16 place;
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == D_8015F634->unk_44->unk_0[18].n ) {
            place = D_8015E2C8 = D_8015F634->unk_44->unk_68;
            D_8015F634->unk_2C[i].unk_3C.unk_4 = D_8015F634->unk_1C[0]->scrollX + D_8015E2CC[place];
            D_8015F634->unk_2C[i].unk_3C.unk_8 = D_8015F634->unk_1C[0]->scrollY + D_8015E2E4[place] - 6;
            D_8015F634->unk_2C[i].unk_3C.unk_26 = 0;
        }
    }
}

/*
================
func_8015DE4C

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015DE4C( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_8015DEB8

Character 2: unk_4 from unk_6 (unless flag 0x40 is set), unk_8 from unk_A, and unk_1C one up or
down by chance, within 0..4
================
*/
void func_8015DEB8( void )
{
    unkGame_t *game;

    game = D_8015F634->unk_18;
    if ( !( game->unk_14[2].unk_1 & 0x40 ) ) {
        game->unk_14[2].unk_4 = game->unk_14[2].unk_6;
    }
    game->unk_14[2].unk_8 = game->unk_14[2].unk_A;
    game->unk_14[2].unk_1C += D_8015F634->rand() % 3 - 1;
    if ( game->unk_14[2].unk_1C < 0 ) {
        game->unk_14[2].unk_1C = 0;
    }
    if ( game->unk_14[2].unk_1C >= 5 ) {
        game->unk_14[2].unk_1C = 4;
    }
}

/*
================
func_8015DF84
================
*/
void func_8015DF84( void )
{
    D_8015F634->unk_18->unk_14[2].unk_1 = 0;
}

/*
================
func_8015DF9C

Character 2 to the place of every actor of kind 0x8B
================
*/
void func_8015DF9C( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x8B ) {
            D_8015F634->unk_18->unk_434[2] = 29;
            D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = D_8015F634->unk_2C[i].unk_3C.unk_4;
            D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = D_8015F634->unk_2C[i].unk_3C.unk_8;
            D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 12;
        }
    }
}

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F040);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F088);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80150350);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80150354);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_801504EC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80150534);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80150538);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156464);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156468);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8015646C);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156470);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_801564FC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156500);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156504);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_80156518);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/C72C", D_8015651C);
