// btl_util.c -- small helpers of the battle: chances and draws, the steps of a move
// Starts at file offset 0x5B42C of WILDARMS.EXE; split from btl_main.c (formerly 55710.c) in lane
// 137. The cut is a group boundary, see reports/units.md, section 11; the file name is invented
// (R7).

#include "common.h"
#include <rand.h>
#include "main/main.h"

/* ===== Chances, moves and small helpers ===== */

/*
================
func_8006C04C

Empty; no caller
================
*/
void func_8006C04C( void )
{
}

/*
================
Btl_Chance

1 when chance of range comes up: always when range is below chance, never without a chance,
else rand() % range < chance
================
*/
s32 Btl_Chance( s32 range, s32 chance )
{
    if ( range < chance ) {
        return 1;
    }
    if ( chance > 0 ) {
        return rand() % range < chance;
    }
    return 0;
}

/*
================
Btl_PickWeighted

Picks an index by weight: weights[0..n-1] add up to total
================
*/
s32 Btl_PickWeighted( s32 *weights, s32 n, s32 total )
{
    s32 sum;
    s32 r;
    s32 i;

    r = rand() % total;
    sum = 0;
    for ( i = 0; i < n; i++ ) {
        sum += weights[i];
        if ( r < sum ) {
            return i;
        }
    }
    return n - 1;
}

/*
================
Btl_Vary

value moved by a random amount below percent % of it: down if dir < 0, up if dir > 0, either
way at random if dir is 0
================
*/
s32 Btl_Vary( s32 value, s32 percent, s32 dir )
{
    s32 range;
    s32 r;

    range = value * percent / 100;
    if ( range == 0 ) {
        return value;
    }
    r = rand() % range;
    if ( dir == 0 ) {
        dir = -1;
        if ( rand() & 1 ) {
            dir = 1;
        }
    }
    if ( dir < 0 ) {
        return value - r;
    } else if ( dir > 0 ) {
        return value + r;
    }
    // R36: no return for dir 0, which cannot happen here (it was set above); retail leaves
    // value - r in $v0, as this does
}

/*
================
Btl_StepMove

Steps a linear move from `from` towards `to` into pos (invented name, R7); returns the frames that
were left
================
*/
s32 Btl_StepMove( btlMove_t *move )
{
    s32 left;

    if ( move->left < 0 ) {
        move->left = 0;
    }
    move->pos.vx = move->to.vx
                         + ( move->from.vx - move->to.vx ) * move->left / move->frames;
    move->pos.vy = move->to.vy
                         + ( move->from.vy - move->to.vy ) * move->left / move->frames;
    move->pos.vz = move->to.vz
                         + ( move->from.vz - move->to.vz ) * move->left / move->frames;
    left = move->left;
    if ( left > 0 ) {
        move->left = left - 1;
    }
    return left;
}

/*
================
Btl_EaseMove

Eases a move into pos (invented name, R7): the distance from `to` shrinks by ease / 256 for every
elapsed frame; returns the frames that were left
================
*/
s32 Btl_EaseMove( btlMove_t *move )
{
    s32 dx;
    s32 dy;
    s32 dz;
    s32 n;
    s32 i;
    s32 left;

    if ( move->left < 0 ) {
        move->left = 0;
    }
    n = move->frames - move->left;
    dx = move->from.vx - move->to.vx;
    dy = move->from.vy - move->to.vy;
    dz = move->from.vz - move->to.vz;
    for ( i = n - 1; i != -1; i-- ) {
        if ( dx == 0 ) {
            break;
        }
        dx = dx * move->ease / 256;
    }
    for ( i = n - 1; i != -1; i-- ) {
        if ( dy == 0 ) {
            break;
        }
        dy = dy * move->ease / 256;
    }
    for ( i = n - 1; i != -1; i-- ) {
        if ( dz == 0 ) {
            break;
        }
        dz = dz * move->ease / 256;
    }
    move->pos.vx = move->to.vx + dx;
    move->pos.vy = move->to.vy + dy;
    move->pos.vz = move->to.vz + dz;
    left = move->left;
    if ( left > 0 ) {
        move->left = left - 1;
    }
    return left;
}

/*
================
Btl_RunMove

Steps move one frame, eased when its ease is set (invented name, R7)
================
*/
void Btl_RunMove( btlMove_t *move )
{
    if ( move->ease == 0 ) {
        Btl_StepMove( move );
    } else {
        Btl_EaseMove( move );
    }
}

/*
================
Btl_SwapShorts

Swaps the halfwords at a and b (invented name, R7)
================
*/
void Btl_SwapShorts( s16 *a, s16 *b )
{
    s16 t;

    t = *a;
    *a = *b;
    *b = t;
}

/*
================
Btl_LowestBit

The index of the lowest set bit of the low n bits of flags, -1 if none
================
*/
s32 Btl_LowestBit( s32 flags, s32 n )
{
    s32 i;
    s32 bit;

    bit = 1;
    for ( i = 0; i < n; i++ ) {
        if ( flags & bit ) {
            return i;
        }
        bit <<= 1;
    }
    return -1;
}

/*
================
Btl_MulMovePos

Multiplies the move's position by scale (invented name, R7); undoes Btl_DivMovePos
================
*/
void Btl_MulMovePos( btlMove_t *move, s32 scale )
{
    move->pos.vx *= scale;
    move->pos.vy *= scale;
    move->pos.vz *= scale;
}

/*
================
Btl_DivMovePos

Divides the move's position by scale (invented name, R7): Btl_Draw brings the camera and light
moves down from 24.8 by 256 for the frame's drawing
================
*/
void Btl_DivMovePos( btlMove_t *move, s32 scale )
{
    move->pos.vx /= scale;
    move->pos.vy /= scale;
    move->pos.vz /= scale;
}
