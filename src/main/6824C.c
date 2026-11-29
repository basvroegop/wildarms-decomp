// 6824C.c -- purpose open (placeholder unit name, R7; boundary evidence in reports/units.md)

#include "common.h"
#include "main/main.h"

#include <abs.h>

#ifdef NON_MATCHING
// this unit's .sbss (statics: 0x800D2A80 lies between 62670's and 6C9EC's); stays with the draft
// of func_80078E6C, its only user, until the .sbss can be built in C (see there)
static s32 D_800D2A80;              // frames func_80078E6C has run
static s32 D_800D2A84;              // its inner radius
static s32 D_800D2A88;              // its outer radius
#endif

#ifdef NON_MATCHING
// NON_MATCHING: same calls, CFG and stores; a schedule residue in the colour stores (retail
// moves angle += 0x200 up past the u8 truncations of r, g, b). Also blocked twice: its statics
// cannot be placed at 0x800D2A80 while the .sbss of the units before 6824C is asm without size
// (a dot-form .sbss lands at the start of the .sbss). Tried: turn first in the loop head
// (closer), r/g/b order and type, interleaved stores.
/*
================
func_80078E6C

Eight rings of lines in random colours around unit, growing for 13 frames (parts 0 to 7, set up
when again is 0); returns 0 once they are freed
================
*/
s32 func_80078E6C( UnkUnit_80071C48 *unit, s32 again )
{
    UnkPart_80078DB0        *part;
    UnkPartData_80078DB0    *line;
    VECTOR                  pos;
    s32                     running = 1;
    s32                     angle;
    s32                     turn;
    s32                     i;
    u8                      r;
    u8                      g;
    u8                      b;

    if ( again == 0 ) {
        for ( i = 0; i < 8; i++ ) {
            func_80078DB0( i, 8, 7, 1 );
        }
        D_800D2A80 = 0;
    }
    D_800D2A88 = D_800D2A80 * 8 + 32;
    D_800D2A84 = ( D_800D2A80 << 7 ) / 12;
    pos = unit->unk_194.unk_2C;
    func_8006CEF4( &pos, &unit->unk_168 );
    pos.vx /= 256;
    pos.vy /= 256;
    pos.vz /= 256;
    for ( turn = 0x100, i = 0; i < 8; i++, turn += 0x200 ) {
        part = &D_800D2C44[i];
        part->unk_4.unk_C = pos;
        part->unk_4.unk_4.vy = turn;
        line = part->unk_54;
        for ( angle = ( i & 1 ) << 8; angle < 0x1000; angle += 0x200 ) {
            line->unk_4.vx = rcos( angle ) * D_800D2A84 / 4096;
            line->unk_4.vy = rsin( angle ) * D_800D2A84 / 4096;
            line->unk_4.vz = 0;
            line->unk_10.vx = rcos( angle ) * D_800D2A88 / 4096;
            line->unk_10.vy = rsin( angle ) * D_800D2A88 / 4096;
            line->unk_10.vz = 0;
            r = rand() & 1;
            g = rand() & 1;
            b = rand() & 1;
            line->unk_0.r = r << 6;
            line->unk_0.g = g << 6;
            line->unk_0.b = b << 6;
            line->unk_C.r = r * 255;
            line->unk_C.g = g * 255;
            line->unk_C.b = b * 255;
            line++;
        }
    }
    if ( ++D_800D2A80 >= 13 ) {
        func_80078D84();
        running = 0;
    }
    return running;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80078E6C);
#endif

#ifdef NON_MATCHING
// NON_MATCHING: same calls, CFG and stores; schedule residue: retail fills the delay slot of
// rcos with the rand() % 60 and moves angle += 16 up past the last stores. Tried: radius in one
// statement (worse), 60 + first (worse), while/do-while/increment in the body, chained colour
// stores.
/*
================
func_80079158

Step 0 sets up part 0 (256 lines) and step 1 fills it: a ring of lines from a random radius of
60 to 119 out to 200, black to grey; step 2 frees the part and the records
================
*/
void func_80079158( s32 step )
{
    UnkPart_80078DB0        *part;
    UnkPartData_80078DB0    *line;
    s32                     angle;
    s32                     radius;

    part = D_800D2C44;
    switch ( step ) {
    case 0:
        part = func_80078DB0( 0, 256, 9, 1 );
        // fall through
    case 1:
        line = part->unk_54;
        for ( angle = 0; angle < 0x1000; angle += 16 ) {
            radius = rand() % 60;
            radius += 60;
            line->unk_4.vx = rcos( angle ) * radius / 4096;
            line->unk_4.vy = rsin( angle ) * radius / 4096;
            line->unk_4.vz = 0;
            line->unk_10.vx = rcos( angle ) * 200 / 4096;
            line->unk_10.vy = rsin( angle ) * 200 / 4096;
            line->unk_10.vz = 0;
            line->unk_0.r = 0;
            line->unk_0.g = 0;
            line->unk_0.b = 0;
            line->unk_C.r = 0x80;
            line->unk_C.g = 0x80;
            line->unk_C.b = 0x80;
            line++;
        }
        break;
    case 2:
        part->unk_0 = 0;
        D_800D2EB0 = 0;
        break;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80079158);
#endif

/*
================
func_80079324

Stops the moves of ctx->unk_7024 in mask (bit i: move i)
================
*/
void func_80079324( UnkCtx_80071C48 *ctx, s32 mask )
{
    if ( mask & 1 ) {
        ctx->unk_7024.unk_E4[0] = 0;
    }
    if ( mask & 2 ) {
        ctx->unk_7024.unk_E4[1] = 0;
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: exact but for the unused search loop: here it leaves an 8-byte phantom slot
// (frame 0x48, retail 0x40) and swaps i and the unk_54 cursor ($a1/$a2). Tried: while, goto,
// nested ifs, a unit local, no group local, local order.
/*
================
func_80079348

Places the two moves of ctx->unk_7024 (handler 4, 16 frames) for the camera setting
D_80134268.unk_1: below 2 handler 1 for both; 2 a side view, each at its start's distance
(ctx->unk_7024.unk_4[0], ctx->unk_7024.unk_4[1]) from the middle, with the picture D_800D2EAA 0x179
or 0xA0 shifted by 100; above, a view from the front. The places are kept in D_8012D760
================
*/
void func_80079348( UnkCtx_80071C48 *ctx )
{
    UnkGroup_80071C48   *group;
    VECTOR              to0;
    VECTOR              to1;
    s32                 i;
    s32                 x;
    s32                 z;

    if ( D_80134268.unk_1 < 2 ) {
        ctx->unk_7024.unk_E4[0] = 1;
        ctx->unk_7024.unk_E4[1] = 1;
        return;
    }
    // R36: the search's result is not used, as in retail
    for ( i = 0; i < ctx->unk_50; i++ ) {
        group = &ctx->unk_64[ctx->unk_54[i]];
        if ( group->unk_A != 0 && ( group->unk_1C[group->unk_C[0]].unk_8->unk_88 & 0x8000 ) ) {
            break;
        }
    }
    if ( D_80134268.unk_1 == 2 ) {
        x = abs( ctx->unk_7024.unk_4[0].vx ) / 10;
        z = abs( ctx->unk_7024.unk_4[0].vz ) / 10;
        to0.vx = -csqrt( ( x * x + z * z ) << 12 ) / 4096 * 10;
        to0.vy = -300;
        to0.vz = 0;
        x = abs( ctx->unk_7024.unk_4[1].vx ) / 10;
        z = abs( ctx->unk_7024.unk_4[1].vz ) / 10;
        to1.vx = -csqrt( ( x * x + z * z ) << 12 ) / 4096 * 10;
        to1.vy = ctx->unk_7024.unk_4[1].vy;
        to1.vz = 0;
        if ( D_800D2EAA == 0x179 ) {
            to0.vx -= 100;
        }
        if ( D_800D2EAA == 0xA0 ) {
            to1.vx += 100;
        }
    } else {
        x = abs( ctx->unk_7024.unk_4[0].vx ) / 10;
        z = abs( ctx->unk_7024.unk_4[0].vz ) / 10;
        to0.vx = 0;
        to0.vy = ctx->unk_7024.unk_4[0].vy;
        to0.vz = -csqrt( ( x * x + z * z ) << 12 ) / 4096 * 10;
        x = abs( ctx->unk_7024.unk_4[1].vx ) / 10;
        z = abs( ctx->unk_7024.unk_4[1].vz ) / 10;
        to1.vx = 0;
        to1.vy = ctx->unk_7024.unk_4[1].vy;
        to1.vz = -csqrt( ( x * x + z * z ) << 12 ) / 4096 * 10;
    }
    func_8006CF68( &ctx->unk_7024.unk_24[0], &to0 );
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    D_8012D760[0] = to0;
    func_8006CF68( &ctx->unk_7024.unk_24[1], &to1 );
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
    D_8012D760[1] = to1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_80079348);
#endif

/*
================
func_80079778

Moves 0 and 1 of ctx->unk_7024 (handler 4) in 16 frames: move 0 to place D_800D2EB4 of
D_800C9174, mirrored at random, move 1 to D_800C92C4
================
*/
void func_80079778( UnkCtx_80071C48 *ctx )
{
    func_8006CF68( &ctx->unk_7024.unk_24[0], &D_800C9174[D_800D2EB4] );
    if ( rand() & 1 ) {
        ctx->unk_7024.unk_24[0].unk_1C.vx = -ctx->unk_7024.unk_24[0].unk_1C.vx;
    }
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    func_8006CF68( &ctx->unk_7024.unk_24[1], D_800C92C4 );
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_80079824

Moves 0 and 1 of ctx->unk_7024 (handler 4) in 32 frames: move 0 to D_800C92E4, mirrored at
random, move 1 to where unit is, plus its unk_168
================
*/
void func_80079824( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_8006CF68( &ctx->unk_7024.unk_24[0], &D_800C92E4 );
    if ( rand() & 1 ) {
        ctx->unk_7024.unk_24[0].unk_1C.vx = -ctx->unk_7024.unk_24[0].unk_1C.vx;
    }
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0xE0;
    ctx->unk_7024.unk_E4[0] = 4;
    ctx->unk_7024.unk_24[1].unk_1C = unit->unk_194.unk_2C;
    func_8006CEF4( &ctx->unk_7024.unk_24[1].unk_1C, &unit->unk_168 );
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0xE0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_800798F4

Kind 17: moves 0 and 1 of ctx->unk_7024 (handler 4) in 32 frames to places of D_800C92F4; move
0 to its second place with D_800D2EC4 8 or 9, mirrored at random
================
*/
void func_800798F4( UnkCtx_80071C48 *ctx )
{
    D_800D2E74 = 17;
    func_8006CF68( &ctx->unk_7024.unk_24[0], &D_800C92F4[0] );
    if ( D_800D2EC4 == 8 || D_800D2EC4 == 9 ) {
        func_8006CF68( &ctx->unk_7024.unk_24[0], &D_800C92F4[1] );
    }
    if ( rand() & 1 ) {
        ctx->unk_7024.unk_24[0].unk_1C.vx = -ctx->unk_7024.unk_24[0].unk_1C.vx;
    }
    ctx->unk_7024.unk_24[0].unk_0 = 32;
    ctx->unk_7024.unk_24[0].unk_4 = 32;
    ctx->unk_7024.unk_24[0].unk_8 = 0xE0;
    ctx->unk_7024.unk_E4[0] = 4;
    func_8006CF68( &ctx->unk_7024.unk_24[1], &D_800C92F4[2] );
    ctx->unk_7024.unk_24[1].unk_0 = 32;
    ctx->unk_7024.unk_24[1].unk_4 = 32;
    ctx->unk_7024.unk_24[1].unk_8 = 0xE0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_800799D0

Runs move 0 of ctx->unk_7024 (handler 4) over frames to the middle of where moves 0 and 1 are,
at height -70
================
*/
void func_800799D0( UnkCtx_80071C48 *ctx, s32 frames )
{
    VECTOR to;
    VECTOR add;

    to = ctx->unk_7024.unk_24[0].unk_2C;
    add = ctx->unk_7024.unk_24[1].unk_2C;
    to.vx = ( to.vx + add.vx ) / 512;
    to.vy = -70;
    to.vz = ( to.vz + add.vz ) / 512;
    func_8006CF68( &ctx->unk_7024.unk_24[0], &to );
    ctx->unk_7024.unk_24[0].unk_0 = frames;
    ctx->unk_7024.unk_24[0].unk_4 = frames;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_80079AA8

func_80079AD0 at 8/4096 of the way, with pos's own height
================
*/
void func_80079AA8( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 frames )
{
    func_80079AD0( ctx, pos, frames, 0, 8 );
}

/*
================
func_80079AD0

Runs move 0 of ctx->unk_7024 (handler 4) over frames, from where it is to scale/4096 of where
it is plus pos; at height -50 plus where it is unless keepHeight is 0
================
*/
void func_80079AD0( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 frames, s32 keepHeight,
                    s32 scale )
{
    VECTOR to;
    VECTOR add;
    s32             y;

    to = ctx->unk_7024.unk_24[0].unk_2C;
    add = *pos;
    y = -50;
    if ( keepHeight == 0 ) {
        y = add.vy;
    }
    to.vx = ( to.vx + add.vx ) * scale / 4096;
    to.vy = ( to.vy + y ) * scale / 4096;
    to.vz = ( to.vz + add.vz ) * scale / 4096;
    func_8006CF68( &ctx->unk_7024.unk_24[0], &to );
    ctx->unk_7024.unk_24[0].unk_0 = frames;
    ctx->unk_7024.unk_24[0].unk_4 = frames;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_80079BE8

Makes move 1 of ctx->unk_7024 follow unit (handler 5)
================
*/
void func_80079BE8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7024.unk_EC[1] = unit;
    ctx->unk_7024.unk_E4[1] = 5;
}

/*
================
func_80079BF8

Moves move 0 of ctx->unk_7024 (handler 4) over frames a third of the way from it towards move 1,
at height -70 above; with unit's unk_4 and state bit 9 clear, also move 1 to the target of
unit's command, at its own height
================
*/
void func_80079BF8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 frames )
{
    VECTOR to;
    VECTOR target;

    to = ctx->unk_7024.unk_24[0].unk_2C;
    target = ctx->unk_7024.unk_24[1].unk_2C;
    to.vx = ( ( to.vx + target.vx ) / 3 - target.vx ) / 256;
    to.vy = -70;
    to.vz = ( ( to.vz + target.vz ) / 3 - target.vz ) / 256;
    to.vx += ctx->unk_7024.unk_24[0].unk_2C.vx / 256;
    to.vy += ctx->unk_7024.unk_24[0].unk_2C.vy / 256;
    to.vz += ctx->unk_7024.unk_24[0].unk_2C.vz / 256;
    func_8006CF68( &ctx->unk_7024.unk_24[0], &to );
    ctx->unk_7024.unk_24[0].unk_0 = frames;
    ctx->unk_7024.unk_24[0].unk_4 = frames;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    if ( unit->unk_4 != NULL && func_800705D0( unit->unk_1D, 9 ) == 0 ) {
        func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6, &target );
        ctx->unk_7024.unk_24[1].unk_1C.vx = ctx->unk_7024.unk_24[1].unk_2C.vx;
        ctx->unk_7024.unk_24[1].unk_1C.vy = target.vy;
        ctx->unk_7024.unk_24[1].unk_1C.vz = ctx->unk_7024.unk_24[1].unk_2C.vz;
        ctx->unk_7024.unk_24[1].unk_0 = frames;
        ctx->unk_7024.unk_24[1].unk_4 = frames;
        ctx->unk_7024.unk_24[1].unk_8 = 0;
        ctx->unk_7024.unk_E4[1] = 4;
    }
}

/*
================
func_80079DE0

Runs move 1 of ctx->unk_7024 (handler 4) over frames to pos; with direct 0 through
func_8006CF68, else pos as it is
================
*/
void func_80079DE0( UnkCtx_80071C48 *ctx, VECTOR *pos, s32 frames, s32 direct )
{
    if ( direct == 0 ) {
        // BUG: passes the address of the parameter pos, not pos
        func_8006CF68( &ctx->unk_7024.unk_24[1], &pos );
    } else {
        ctx->unk_7024.unk_24[1].unk_1C = *pos;
    }
    ctx->unk_7024.unk_24[1].unk_0 = frames;
    ctx->unk_7024.unk_24[1].unk_4 = frames;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_80079E64

Move 0 of ctx->unk_7024 circles move 1 (handler 5) from where it is, turning by step a frame:
a full turn in 0x1000 / |step| frames, or 16 without a step
================
*/
void func_80079E64( UnkCtx_80071C48 *ctx, s32 step )
{
    s32 radius;
    s32 angle;

    ctx->unk_7024.unk_24[0].unk_C = ctx->unk_7024.unk_24[1].unk_2C;
    ctx->unk_7024.unk_24[0].unk_1C = ctx->unk_7024.unk_24[0].unk_2C;
    radius = func_8006CFF4( &ctx->unk_7024.unk_24[0] );
    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended (5BA18.h)
    angle = func_8006C6A0( ctx->unk_7024.unk_24[0].unk_1C.vz / 256,
                           ctx->unk_7024.unk_24[0].unk_1C.vx / 256,
                           ctx->unk_7024.unk_24[0].unk_C.vz / 256,
                           ctx->unk_7024.unk_24[0].unk_C.vx / 256 );
    ctx->unk_7024.unk_24[0].unk_1C.vx = radius;
    ctx->unk_7024.unk_24[0].unk_1C.vy = angle;
    ctx->unk_7024.unk_24[0].unk_4 = 0;
    if ( step != 0 ) {
        ctx->unk_7024.unk_24[0].unk_0 = 0x1000 / abs( step );
    } else {
        ctx->unk_7024.unk_24[0].unk_0 = 16;
    }
    ctx->unk_7024.unk_24[0].unk_8 = step;
    ctx->unk_7024.unk_E4[0] = 5;
    ctx->unk_7024.unk_E4[1] = 0;
}

/*
================
func_80079FA8

Puts the move of ctx->unk_6EE4 at pos
================
*/
void func_80079FA8( UnkCtx_80071C48 *ctx, VECTOR pos )
{
    ctx->unk_6EE4.unk_14.unk_2C = pos;
}

/*
================
func_80079FDC

Stops the move of ctx->unk_6EE4
================
*/
void func_80079FDC( UnkCtx_80071C48 *ctx )
{
    ctx->unk_6EE4.unk_138 = 0;
}

/*
================
func_80079FE4

Runs the move of ctx->unk_6EE4 with handler 1 over frames
================
*/
void func_80079FE4( UnkCtx_80071C48 *ctx, s32 frames )
{
    ctx->unk_6EE4.unk_138 = 1;
    ctx->unk_6EE4.unk_14.unk_0 = frames;
    ctx->unk_6EE4.unk_14.unk_4 = frames;
}

/*
================
func_80079FF8

The move of ctx->unk_6EE4 circles from at the height of to (handler 3), from where to is,
turning by step a frame: a full turn in 0x1000 / |step| frames, or 16 without a step
================
*/
void func_80079FF8( UnkCtx_80071C48 *ctx, s32 step, VECTOR from, VECTOR to )
{
    s32 radius;
    s32 angle;

    ctx->unk_6EE4.unk_14.unk_C = from;
    ctx->unk_6EE4.unk_14.unk_1C = to;
    radius = func_8006CFF4( &ctx->unk_6EE4.unk_14 );
    // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended (5BA18.h)
    angle = func_8006C6A0( ctx->unk_6EE4.unk_14.unk_1C.vz / 256,
                           ctx->unk_6EE4.unk_14.unk_1C.vx / 256,
                           ctx->unk_6EE4.unk_14.unk_C.vz / 256,
                           ctx->unk_6EE4.unk_14.unk_C.vx / 256 );
    ctx->unk_6EE4.unk_14.unk_1C.vx = radius;
    ctx->unk_6EE4.unk_14.unk_1C.vy = angle;
    if ( step != 0 ) {
        ctx->unk_6EE4.unk_14.unk_4 = ctx->unk_6EE4.unk_14.unk_0 = 0x1000 / abs( step );
    } else {
        ctx->unk_6EE4.unk_14.unk_4 = ctx->unk_6EE4.unk_14.unk_0 = 16;
    }
    ctx->unk_6EE4.unk_14.unk_8 = step;
    ctx->unk_6EE4.unk_14.unk_C.vy = to.vy;
    ctx->unk_6EE4.unk_138 = 3;
}

/*
================
func_8007A148

Runs the move of ctx->unk_6EE4 from from to to over frames (handler 2)
================
*/
void func_8007A148( UnkCtx_80071C48 *ctx, VECTOR *from, VECTOR *to,
                    s32 frames )
{
    ctx->unk_6EE4.unk_14.unk_C = *from;
    ctx->unk_6EE4.unk_14.unk_1C = *to;
    ctx->unk_6EE4.unk_14.unk_0 = frames;
    ctx->unk_6EE4.unk_14.unk_4 = frames;
    ctx->unk_6EE4.unk_14.unk_8 = 0;
    ctx->unk_6EE4.unk_138 = 2;
}

/*
================
func_8007A1A0

Handler 0 of move 0: ends it
================
*/
s32 func_8007A1A0( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    cam->unk_0 &= ~1;
    cam->unk_E8[idx] = cam->unk_E4[idx];
    return 0;
}

/*
================
func_8007A1CC

Handler 1 of move 0: from where it is back to cam->unk_4 in 16 frames
================
*/
s32 func_8007A1CC( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_2C;
        func_8006CF68( &cam->unk_24[idx], &cam->unk_4[idx] );
        cam->unk_24[idx].unk_0 = 16;
        cam->unk_24[idx].unk_4 = 16;
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else if ( func_8006C250( &cam->unk_24[idx] ) == 0 ) {
        cam->unk_E4[idx] = 0;
    }
    return 0;
}

#ifdef NON_MATCHING
// NON_MATCHING: same calls, CFG and stores; schedule wall at the end. Retail computes
// &cam->unk_E4[idx] and the return value before the stores to unk_0/unk_4 of the move; here they
// follow them. Tried: chained assignments of the zeros and of the vector copies, the handler swap
// ahead of the zeros (worse).
/*
================
func_8007A294

Handlers 2 and 3 of move 0: puts it at cam->unk_4 (handler 3 at D_8012D760 when
D_80134268.unk_1 is 2 or more)
================
*/
s32 func_8007A294( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkMove_8006C250 *move;

    move = &cam->unk_24[idx];
    func_8006CF68( move, &cam->unk_4[idx] );
    if ( cam->unk_E4[idx] == 3 && D_80134268.unk_1 >= 2 ) {
        func_8006CF68( move, &D_8012D760[idx] );
    }
    cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_1C;
    cam->unk_24[idx].unk_2C = cam->unk_24[idx].unk_C;
    cam->unk_24[idx].unk_0 = 0;
    cam->unk_24[idx].unk_4 = 0;
    cam->unk_E8[idx] = cam->unk_E4[idx];
    cam->unk_E4[idx] = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007A294);
#endif

/*
================
func_8007A3AC

Handler 4 of move 0: starts from where it is, then steps it (func_8006C37C when unk_8 is set)
================
*/
s32 func_8007A3AC( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    s32 running;

    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_2C;
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else {
        if ( cam->unk_24[idx].unk_8 != 0 ) {
            running = func_8006C37C( &cam->unk_24[idx] );
        } else {
            running = func_8006C250( &cam->unk_24[idx] );
        }
        if ( running == 0 ) {
            cam->unk_E4[idx] = 0;
        }
    }
    return 0;
}

/*
================
func_8007A484

Handler 5 of move 0: circles unk_C, radius unk_1C.unk_0 at angle unk_1C.unk_4, both stepped
(by unk_4 and unk_8) for unk_0 frames
================
*/
s32 func_8007A484( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkMove_8006C250 *move;

    move = &cam->unk_24[idx];
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else {
        cam->unk_24[idx].unk_2C.vx = cam->unk_24[idx].unk_C.vx;
        cam->unk_24[idx].unk_2C.vz = cam->unk_24[idx].unk_C.vz;
        cam->unk_24[idx].unk_2C.vx +=
        ( move->unk_1C.vx * rsin( move->unk_1C.vy ) / 4096 ) << 8;
        cam->unk_24[idx].unk_2C.vz +=
        ( move->unk_1C.vx * rcos( move->unk_1C.vy ) / 4096 ) << 8;
        move->unk_1C.vy += move->unk_8;
        move->unk_1C.vx += move->unk_4;
        if ( move->unk_0 > 0 && --move->unk_0 == 0 ) {
            cam->unk_E4[idx] = 0;
        }
    }
    return 0;
}

/*
================
func_8007A5B8

Handler 6 of move 0: circles unk_C like handler 5, the radius growing by unk_1C.unk_8, and
falls until unk_2C.unk_4 is -0x7D000
================
*/
s32 func_8007A5B8( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkMove_8006C250 *move;

    move = &cam->unk_24[idx];
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    }
    cam->unk_24[idx].unk_2C.vx = cam->unk_24[idx].unk_C.vx;
    cam->unk_24[idx].unk_2C.vz = cam->unk_24[idx].unk_C.vz;
    cam->unk_24[idx].unk_2C.vx +=
        ( move->unk_1C.vx * rsin( move->unk_1C.vy ) / 4096 ) << 8;
    cam->unk_24[idx].unk_2C.vz +=
        ( move->unk_1C.vx * rcos( move->unk_1C.vy ) / 4096 ) << 8;
    move->unk_1C.vy += move->unk_8;
    move->unk_1C.vx += cam->unk_24[idx].unk_1C.vz;
    cam->unk_24[idx].unk_2C.vy -= 0x5D00;
    if ( cam->unk_24[idx].unk_2C.vy < -0x7D000 ) {
        cam->unk_24[idx].unk_2C.vy = -0x7D000;
        cam->unk_E4[idx] = 0;
    }
    return 0;
}

/*
================
func_8007A6F4

The last handler of move 0: does nothing
================
*/
s32 func_8007A6F4( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    }
    return 0;
}

/*
================
func_8007A728

Runs the handler of move 0 of cam (ctx->unk_7024); with D_80134268.unk_1 set, states from 12 on
but 16 take handler 3
================
*/
void func_8007A728( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam )
{
    cam->unk_0 |= 1;
    if ( D_80134268.unk_1 != 0 && ctx->unk_2 >= 12 && ctx->unk_2 != 16 ) {
        cam->unk_E4[0] = 3;
        cam->unk_0 &= ~1;
    }
    D_800C9324[cam->unk_E4[0]]( ctx, cam, 0 );
}

/*
================
func_8007A7B8

Handler 0 of move 1: ends it
================
*/
s32 func_8007A7B8( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    cam->unk_0 &= ~2;
    cam->unk_E8[idx] = cam->unk_E4[idx];
    return 0;
}

/*
================
func_8007A7E4

Handler 1 of move 1: from where it is back to cam->unk_4 in 16 frames
================
*/
s32 func_8007A7E4( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_2C;
        func_8006CF68( &cam->unk_24[idx], &cam->unk_4[idx] );
        cam->unk_24[idx].unk_0 = 16;
        cam->unk_24[idx].unk_4 = 16;
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else if ( func_8006C250( &cam->unk_24[idx] ) == 0 ) {
        cam->unk_E4[idx] = 0;
    }
    return 0;
}

#ifdef NON_MATCHING
// NON_MATCHING: the twin of func_8007A294, with the same schedule wall.
/*
================
func_8007A8AC

Handlers 2 and 3 of move 1: puts it at cam->unk_4 (handler 3 at D_8012D760 when
D_80134268.unk_1 is 2 or more)
================
*/
s32 func_8007A8AC( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkMove_8006C250 *move;

    move = &cam->unk_24[idx];
    func_8006CF68( move, &cam->unk_4[idx] );
    if ( cam->unk_E4[idx] == 3 && D_80134268.unk_1 >= 2 ) {
        func_8006CF68( move, &D_8012D760[idx] );
    }
    cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_1C;
    cam->unk_24[idx].unk_2C = cam->unk_24[idx].unk_C;
    cam->unk_24[idx].unk_0 = 0;
    cam->unk_24[idx].unk_4 = 0;
    cam->unk_E8[idx] = cam->unk_E4[idx];
    cam->unk_E4[idx] = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007A8AC);
#endif

/*
================
func_8007A9C4

Handler 4 of move 1: starts from where it is, then steps it (func_8006C37C when unk_8 is set)
================
*/
s32 func_8007A9C4( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    s32 running;

    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_24[idx].unk_C = cam->unk_24[idx].unk_2C;
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else {
        if ( cam->unk_24[idx].unk_8 != 0 ) {
            running = func_8006C37C( &cam->unk_24[idx] );
        } else {
            running = func_8006C250( &cam->unk_24[idx] );
        }
        if ( running == 0 ) {
            cam->unk_E4[idx] = 0;
        }
    }
    return 0;
}

/*
================
func_8007AA9C

Handler 5 of move 1: puts it halfway between unk_1C and unk_2C of the move of the unit it
follows, the latter plus the unit's unk_168
================
*/
s32 func_8007AA9C( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkUnit_80071C48    *unit;
    UnkMove_8006C250    move;

    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else {
        unit = cam->unk_EC[idx];
        move = unit->unk_194;
        func_8006CEF4( &move.unk_2C, &unit->unk_168 );
        cam->unk_24[idx].unk_2C.vx = ( move.unk_2C.vx + move.unk_1C.vx ) / 2;
        cam->unk_24[idx].unk_2C.vz = ( move.unk_2C.vz + move.unk_1C.vz ) / 2;
    }
    return 0;
}

/*
================
func_8007ABA8

Handler 6 of move 1: takes the move of the unit it follows, plus the unit's unk_178
================
*/
s32 func_8007ABA8( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    UnkUnit_80071C48 *unit;

    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    } else {
        unit = cam->unk_EC[idx];
        cam->unk_24[idx] = unit->unk_194;
        func_8006CEF4( &cam->unk_24[idx].unk_2C, &unit->unk_178 );
    }
    return 0;
}

/*
================
func_8007AC70
================
*/
s32 func_8007AC70( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam, s32 idx )
{
    if ( cam->unk_E4[idx] != cam->unk_E8[idx] ) {
        cam->unk_E8[idx] = cam->unk_E4[idx];
    }
    cam->unk_E8[idx] = cam->unk_E4[idx];
    return 0;
}

/*
================
func_8007ACB0

Runs the handler of move 1 of cam (ctx->unk_7024); with D_80134268.unk_1 set, states from 12 on
but 16 take handler 3
================
*/
void func_8007ACB0( UnkCtx_80071C48 *ctx, UnkCam_8007A728 *cam )
{
    cam->unk_0 |= 2;
    if ( D_80134268.unk_1 != 0 && ctx->unk_2 >= 12 && ctx->unk_2 != 16 ) {
        cam->unk_E4[1] = 3;
        cam->unk_0 &= ~2;
    }
    D_800C9340[cam->unk_E4[1]]( ctx, cam, 1 );
}

/*
================
func_8007AD40

Handler 0 of the move of ctx->unk_6EE4: ends it
================
*/
s32 func_8007AD40( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    obj->unk_0 &= ~1;
    obj->unk_13A = obj->unk_138;
    return 0;
}

/*
================
func_8007AD60

Handler 1: from where it is back to obj->unk_4, in 32 frames unless they are set
================
*/
s32 func_8007AD60( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    if ( obj->unk_138 != obj->unk_13A ) {
        obj->unk_14.unk_C = obj->unk_14.unk_2C;
        func_8006CF68( &obj->unk_14, &obj->unk_4 );
        if ( obj->unk_14.unk_4 == 0 ) {
            obj->unk_14.unk_0 = 32;
            obj->unk_14.unk_4 = 32;
        }
        obj->unk_13A = obj->unk_138;
    } else if ( func_8006C250( &obj->unk_14 ) == 0 ) {
        obj->unk_138 = 0;
    }
    return 0;
}

/*
================
func_8007AE00

Handler 2: starts from where it is, then steps it (func_8006C37C when unk_8 is set)
================
*/
s32 func_8007AE00( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    s32 running;

    if ( obj->unk_138 != obj->unk_13A ) {
        obj->unk_14.unk_C = obj->unk_14.unk_2C;
        obj->unk_13A = obj->unk_138;
    } else {
        if ( obj->unk_14.unk_8 != 0 ) {
            running = func_8006C37C( &obj->unk_14 );
        } else {
            running = func_8006C250( &obj->unk_14 );
        }
        if ( running == 0 ) {
            obj->unk_138 = 0;
        }
    }
    return 0;
}

/*
================
func_8007AE9C

Handler 3: circles unk_C like func_8007A484, the radius fixed
================
*/
s32 func_8007AE9C( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    UnkMove_8006C250 *move;

    move = &obj->unk_14;
    if ( obj->unk_138 != obj->unk_13A ) {
        obj->unk_13A = obj->unk_138;
    } else {
        move->unk_2C.vx = move->unk_C.vx;
        move->unk_2C.vy = move->unk_C.vy;
        move->unk_2C.vz = move->unk_C.vz;
        move->unk_2C.vx += ( move->unk_1C.vx * rsin( move->unk_1C.vy ) / 4096 ) << 8;
        move->unk_2C.vz += ( move->unk_1C.vx * rcos( move->unk_1C.vy ) / 4096 ) << 8;
        move->unk_1C.vy += move->unk_8;
        if ( move->unk_0 > 0 && --move->unk_0 == 0 ) {
            obj->unk_138 = 0;
        }
    }
    return 0;
}

/*
================
func_8007AF90
================
*/
s32 func_8007AF90( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    if ( obj->unk_138 != obj->unk_13A ) {
        obj->unk_13A = obj->unk_138;
    }
    return 0;
}

/*
================
func_8007AFBC

Runs the handler of obj (ctx->unk_6EE4)
================
*/
void func_8007AFBC( UnkCtx_80071C48 *ctx, UnkObj_8007AFBC *obj )
{
    obj->unk_0 |= 1;
    D_800C935C[obj->unk_138]( ctx, obj );
}

/*
================
func_8007B000

The shake of ctx->unk_7024 (flag 0x4): from func_800678BC's place, a random step of up to half
its size each way, for unk_7024.unk_F4 frames, the size shrinking by one a frame
================
*/
void func_8007B000( UnkCtx_80071C48 *ctx )
{
    s32 half;

    if ( ctx->unk_7024.unk_0 & 4 ) {
        func_800678BC( ctx );
        if ( ctx->unk_7024.unk_F4 >= 2 ) {
            half = ctx->unk_7024.unk_F6 / 2;
            if ( half > 0 ) {
                ctx->unk_7514 += rand() % half - ctx->unk_7024.unk_F6;
                ctx->unk_7518 += rand() % half - ctx->unk_7024.unk_F6;
            }
            ctx->unk_7024.unk_F4--;
            ctx->unk_7024.unk_F6--;
        } else {
            ctx->unk_7024.unk_0 &= ~4;
        }
    }
}

/*
================
func_8007B138

Move 1 of ctx->unk_7024 to the middle of move (high up, at -70 or -50), move 0 to one of 13
turns around it, at a distance by frames and a random height; both in 16 frames
================
*/
void func_8007B138( UnkCtx_80071C48 *ctx, UnkMove_8006C250 *move, s32 frames )
{
    UnkMove_8006C250    *move0 = &ctx->unk_7024.unk_24[0];
    UnkMove_8006C250    *move1 = &ctx->unk_7024.unk_24[1];
    VECTOR              pos;
    VECTOR              to;
    s32                 limits[5] = { 5, 7, 13, 17, 999 };
    s32                 xs[5] = { 1400, 1500, 1600, 1700, 1800 };
    s32                 zs[5] = { 1000, 1150, 1300, 1450, 1600 };
    s32                 angle;
    s32                 x;
    s32                 z;
    s32                 i;

    pos.vx = ( move->unk_C.vx + move->unk_1C.vx ) / 512;
    pos.vz = ( move->unk_C.vz + move->unk_1C.vz ) / 512;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
    angle = rand() % 13 * 256 + 0x200;
    // x and z stay unset for frames above 999
    for ( i = 0; i < 5; i++ ) {
        if ( frames <= limits[i] ) {
            x = xs[i];
            z = zs[i];
            break;
        }
    }
    to = pos;
    to.vx += rsin( angle ) * x / 4096;
    to.vz += rcos( angle ) * z / 4096;
    move0->unk_0 = 16;
    move0->unk_4 = 16;
    move0->unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    to.vy = -100 - rand() % 400;
    if ( to.vy >= -119 ) {
        pos.vy = -50;
    } else {
        pos.vy = -70;
    }
    func_8006CF68( move1, &pos );
    func_8006CF68( move0, &to );
}

/*
================
func_8007B400

func_8007BA54 with four turns; again, at 32 frames and 0xE0 (no turns: halfway to unit)
================
*/
void func_8007B400( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again )
{
    s32 turns[4] = { -0x300, -0x200, 0x200, 0x300 };

    if ( again == 0 ) {
        func_8007BA54( ctx, unit, 16, 0, 0, turns, 4, 0x300 );
    } else {
        func_8007BA54( ctx, unit, 32, 0xE0, 1, NULL, -1, -1 );
    }
}

/*
================
func_8007B4A8

Kind 2: move 1 of ctx->unk_7024 to above unit (its unk_178), move 0 in 16 frames to one of four
turns around unit; again, move 1 follows unit (handler 6)
================
*/
void func_8007B4A8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again )
{
    s32 turns[4] = { -0x300, -0x200, 0x200, 0x300 };
    s32 angle;

    if ( again == 0 ) {
        ctx->unk_7024.unk_24[1].unk_1C = unit->unk_194.unk_2C;
        func_8006CEF4( &ctx->unk_7024.unk_24[1].unk_1C, &unit->unk_178 );
        ctx->unk_7024.unk_24[1].unk_0 = 16;
        ctx->unk_7024.unk_24[1].unk_4 = 16;
        ctx->unk_7024.unk_24[1].unk_8 = 0;
        ctx->unk_7024.unk_E4[1] = 4;
        angle = func_80071AAC( unit )->unk_0.unk_4.vy;
        func_80081F84( &ctx->unk_7024.unk_24[0].unk_1C, &unit->unk_194.unk_2C, angle, unit->unk_108,
                       turns[rand() % 4], 0x300 );
        ctx->unk_7024.unk_24[0].unk_1C.vy = -0x2000;
        ctx->unk_7024.unk_24[0].unk_1C.vz = 0;
        ctx->unk_7024.unk_24[0].unk_0 = 16;
        ctx->unk_7024.unk_24[0].unk_4 = 16;
        ctx->unk_7024.unk_24[0].unk_8 = 0;
        ctx->unk_7024.unk_E4[0] = 4;
    } else {
        ctx->unk_7024.unk_EC[1] = unit;
        ctx->unk_7024.unk_E4[1] = 6;
    }
}

/*
================
func_8007B5FC

Kind 3: move 1 of ctx->unk_7024 to the origin, move 0 high above to the side of unit, both in
16 frames
================
*/
void func_8007B5FC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again )
{
    if ( again == 0 ) {
        ctx->unk_7024.unk_24[1].unk_1C.vx = 0;
        ctx->unk_7024.unk_24[1].unk_1C.vy = 0;
        ctx->unk_7024.unk_24[1].unk_1C.vz = 0;
        ctx->unk_7024.unk_24[1].unk_0 = 16;
        ctx->unk_7024.unk_24[1].unk_4 = 16;
        ctx->unk_7024.unk_24[1].unk_8 = 0;
        ctx->unk_7024.unk_E4[1] = 4;
        ctx->unk_7024.unk_24[0].unk_1C.vx = unit->unk_4 ? -0x5000 : 0x5000;
        ctx->unk_7024.unk_24[0].unk_1C.vz = unit->unk_4 ? -0x3C00 : 0x3C00;
        ctx->unk_7024.unk_24[0].unk_1C.vy = -0x7D000;
        ctx->unk_7024.unk_24[0].unk_0 = 16;
        ctx->unk_7024.unk_24[0].unk_4 = 16;
        ctx->unk_7024.unk_24[0].unk_8 = 0;
        ctx->unk_7024.unk_E4[0] = 4;
    }
}

/*
================
func_8007B678

Kind 6 (once): stops move 1 of ctx->unk_7024 at the middle of where unit's move runs, high up;
move 0 circles it from there (handler 6), from radius 100 and turn 0x200, growing
================
*/
void func_8007B678( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again )
{
    if ( again == 0 ) {
        ctx->unk_7024.unk_24[1].unk_2C.vx
            = ( unit->unk_194.unk_C.vx + unit->unk_194.unk_1C.vx ) / 2;
        ctx->unk_7024.unk_24[1].unk_2C.vz
            = ( unit->unk_194.unk_C.vz + unit->unk_194.unk_1C.vz ) / 2;
        ctx->unk_7024.unk_24[1].unk_2C.vy = -0x4600;
        ctx->unk_7024.unk_E4[1] = 0;
        ctx->unk_7024.unk_24[0].unk_2C = ctx->unk_7024.unk_24[1].unk_2C;
        ctx->unk_7024.unk_24[0].unk_C = ctx->unk_7024.unk_24[0].unk_2C;
        ctx->unk_7024.unk_24[0].unk_1C.vx = 100;
        ctx->unk_7024.unk_24[0].unk_1C.vy = 0x200;
        ctx->unk_7024.unk_24[0].unk_1C.vz = 16;
        ctx->unk_7024.unk_24[0].unk_0 = 32;
        ctx->unk_7024.unk_24[0].unk_8 = 0x80;
        ctx->unk_7024.unk_24[0].unk_4 = 0;
        ctx->unk_7024.unk_E4[0] = 6;
    }
}

#ifdef NON_MATCHING
// NON_MATCHING: exact (checked) only with an unused VECTOR local: retail's frame has an
// untouched 16-byte area (deferred: unused stack areas). The undeclared call is settled.
/*
================
func_8007B744

Kind 5: stops move 1 of ctx->unk_7024 at the middle of where unit's move runs, high up, and
moves move 0 in 16 frames to above and in front of unit; again, move 0 circles move 1 from where
it is (handler 5), in 0x55 frames, the way it faces
================
*/
void func_8007B744( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again )
{
    UnkMove_8006C250    *move = &ctx->unk_7024.unk_24[0];
    s32                 radius;
    s32                 angle;

    if ( again == 0 ) {
        ctx->unk_7024.unk_24[1].unk_2C.vx
            = ( unit->unk_194.unk_C.vx + unit->unk_194.unk_1C.vx ) / 2;
        ctx->unk_7024.unk_24[1].unk_2C.vz
            = ( unit->unk_194.unk_C.vz + unit->unk_194.unk_1C.vz ) / 2;
        ctx->unk_7024.unk_24[1].unk_2C.vy = -0x4600;
        ctx->unk_7024.unk_E4[1] = 0;
        ctx->unk_7024.unk_24[0].unk_1C = unit->unk_194.unk_2C;
        ctx->unk_7024.unk_24[0].unk_0 = 16;
        ctx->unk_7024.unk_24[0].unk_4 = 16;
        ctx->unk_7024.unk_24[0].unk_1C.vy = -0x4600;
        ctx->unk_7024.unk_24[0].unk_8 = 0;
        ctx->unk_7024.unk_E4[0] = 4;
        ctx->unk_7024.unk_24[0].unk_1C.vz += -500 << 8;
    } else {
        ctx->unk_7024.unk_24[0].unk_C = ctx->unk_7024.unk_24[1].unk_2C;
        ctx->unk_7024.unk_24[0].unk_1C = ctx->unk_7024.unk_24[0].unk_2C;
        radius = func_8006CFF4( move );
        // RULE-EXCEPTION: R25, undeclared: retail keeps the s16 result unextended (5BA18.h)
        angle = func_8006C6A0( ctx->unk_7024.unk_24[0].unk_1C.vz / 256,
                               ctx->unk_7024.unk_24[0].unk_1C.vx / 256,
                               ctx->unk_7024.unk_24[0].unk_C.vz / 256,
                               ctx->unk_7024.unk_24[0].unk_C.vx / 256 );
        ctx->unk_7024.unk_24[0].unk_1C.vy = angle;
        ctx->unk_7024.unk_24[0].unk_1C.vx = radius;
        ctx->unk_7024.unk_24[0].unk_4 = 0;
        ctx->unk_7024.unk_24[0].unk_0 = 0x55;
        ctx->unk_7024.unk_24[0].unk_8 = ( ctx->unk_7024.unk_24[0].unk_2C.vx > 0 ) ? 0x30 : -0x30;
        ctx->unk_7024.unk_E4[0] = 5;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007B744);
#endif

#ifdef NON_MATCHING
// NON_MATCHING: a register wall (the call to func_80071AAC( unit ) is exact): retail
// keeps ctx in $s0 and unit in $s1, here they swap. Same calls, CFG and stores.
/*
================
func_8007B8E4

Kind 7, step again: 0, func_8007BA54 with the five turns of D_800C936C; 1, move 1 of
ctx->unk_7024 follows unit (handler 6) and move 0 stops at one of the turns of D_800C9380;
2, func_8007BA54 at 32 frames and 0xE0 with the six turns of D_800C9390
================
*/
void func_8007B8E4( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again )
{
    s32 angle;

    switch ( again ) {
    case 0:
        func_8007BA54( ctx, unit, 16, 0, 0, D_800C936C, 5, 0x300 );
        break;
    case 1:
        ctx->unk_7024.unk_24[1].unk_2C = unit->unk_194.unk_2C;
        func_8006CEF4( &ctx->unk_7024.unk_24[1].unk_2C, &unit->unk_178 );
        ctx->unk_7024.unk_EC[1] = unit;
        ctx->unk_7024.unk_E4[1] = 6;
        angle = func_80071AAC( unit )->unk_0.unk_4.vy;
        func_80081F84( &ctx->unk_7024.unk_24[0].unk_2C, &unit->unk_194.unk_2C, angle, unit->unk_108,
                       D_800C9380[rand() % 4], 0x200 );
        ctx->unk_7024.unk_24[0].unk_2C.vy = -0x2000;
        ctx->unk_7024.unk_24[0].unk_2C.vz = 0;
        ctx->unk_7024.unk_E4[0] = 0;
        break;
    case 2:
        func_8007BA54( ctx, unit, 32, 0xE0, 0, D_800C9390, 6, 0x300 );
        break;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007B8E4);
#endif

#ifdef NON_MATCHING
// NON_MATCHING: a register wall (the call to func_80071AAC( unit ) is exact): retail
// leaves dist in its stack slot (loaded at the call) and gives angle $s4 and turn count's $s1;
// here dist takes $s3 and angle $s0. Tried: local order, move last. Same calls, CFG and stores.
/*
================
func_8007BA54

Runs move 0 of ctx->unk_7024 (handler 4) over frames (unk_8 step): first move 1 to above unit
(its unk_168) and move 0 to a random one of count turns around unit, at dist; again, move 0
halfway to unit
================
*/
void func_8007BA54( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 frames, s32 step,
                    s32 again, s32 *turns, s32 count, s32 dist )
{
    UnkMove_8006C250    *move = &ctx->unk_7024.unk_24[0];
    s32                 angle;
    s32                 turn;

    if ( again == 0 ) {
        ctx->unk_7024.unk_24[1].unk_2C = unit->unk_194.unk_2C;
        func_8006CEF4( &ctx->unk_7024.unk_24[1].unk_2C, &unit->unk_168 );
        ctx->unk_7024.unk_24[1].unk_1C = ctx->unk_7024.unk_24[1].unk_2C;
        ctx->unk_7024.unk_24[1].unk_C = ctx->unk_7024.unk_24[1].unk_1C;
    }
    ctx->unk_7024.unk_E4[1] = 0;
    if ( again == 0 ) {
        angle = func_80071AAC( unit )->unk_0.unk_4.vy;
        turn = turns[rand() % count];
        func_80081F84( &ctx->unk_7024.unk_24[0].unk_C, &unit->unk_194.unk_2C, angle, unit->unk_108,
                       turn, dist );
        ctx->unk_7024.unk_24[0].unk_C.vy = 0;
        func_8006CEF4( &ctx->unk_7024.unk_24[0].unk_C, &unit->unk_168 );
        ctx->unk_7024.unk_24[0].unk_2C = ctx->unk_7024.unk_24[0].unk_C;
        func_80081F84( &ctx->unk_7024.unk_24[0].unk_1C, &unit->unk_194.unk_2C, angle, unit->unk_108,
                       turn, 0x100 );
        ctx->unk_7024.unk_24[0].unk_1C.vy = 0;
        func_8006CEF4( &ctx->unk_7024.unk_24[0].unk_1C, &unit->unk_168 );
    } else {
        ctx->unk_7024.unk_24[0].unk_1C = ctx->unk_7024.unk_24[0].unk_2C;
        ctx->unk_7024.unk_24[0].unk_1C.vx
            += ( unit->unk_194.unk_2C.vx - ctx->unk_7024.unk_24[0].unk_2C.vx ) / 2;
        ctx->unk_7024.unk_24[0].unk_1C.vy = 0;
        ctx->unk_7024.unk_24[0].unk_1C.vz
            += ( unit->unk_194.unk_2C.vz - ctx->unk_7024.unk_24[0].unk_2C.vz ) / 2;
        func_8006CEF4( &ctx->unk_7024.unk_24[0].unk_1C, &unit->unk_168 );
    }
    move->unk_0 = frames;
    move->unk_4 = frames;
    move->unk_8 = step;
    ctx->unk_7024.unk_E4[0] = 4;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007BA54);
#endif

/*
================
func_8007BCB8

Runs move 1 of ctx->unk_7024 (handler 4) over frames to where unit is, plus its unk_168
================
*/
void func_8007BCB8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 frames )
{
    ctx->unk_7024.unk_24[1].unk_1C = unit->unk_194.unk_2C;
    func_8006CEF4( &ctx->unk_7024.unk_24[1].unk_1C, &unit->unk_168 );
    ctx->unk_7024.unk_24[1].unk_0 = frames;
    ctx->unk_7024.unk_24[1].unk_4 = frames;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
}

/*
================
func_8007BD28

Nonzero while a move of ctx->unk_7024 runs
================
*/
inline s32 func_8007BD28( UnkCtx_80071C48 *ctx )
{
    return ctx->unk_7024.unk_0 & 3;
}

/*
================
func_8007BD34
================
*/
s32 func_8007BD34( UnkCtx_80071C48 *ctx, s32 arg1, s32 arg2 )
{
    s32 result;

    result = 0;
    if ( D_800D2E74 != 0 && D_800D2E74 == 1 ) {
        result = arg1 < arg2 * 3 / 4;
    }
    return result;
}

/*
================
func_8007BD78

Kind 0: move 1 of ctx->unk_7024 follows unit, move 0 goes to it; the next call stops move 1
================
*/
s32 func_8007BD78( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 != 0 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_80079BE8( ctx, unit );
        func_80079AA8( ctx, &unit->unk_194.unk_1C, 32 );
        break;
    case 1:
        func_80079324( ctx, 2 );
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007BE14

Kind 1: move 1 of ctx->unk_7024 goes to target; once both moves are done, stops them
================
*/
s32 func_8007BE14( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    if ( D_800D2E74 != 1 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_8007BCB8( ctx, target, 8 );
        break;
    case 1:
        if ( !( ctx->unk_7024.unk_0 & 3 ) ) {
            D_800D2FDC = 2;
            func_80079324( ctx, 3 );
        }
        break;
    case 2:         // done
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007BEAC

Kind 2: func_8007B4A8 once; the next call stops move 1
================
*/
s32 func_8007BEAC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 != 2 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_8007B4A8( ctx, unit, 1 );
        break;
    case 1:
        func_80079324( ctx, 2 );
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007BF20

Kind 4: move 1 of ctx->unk_7024 follows unit, move 0 goes 6/4096 of the way to it; the next call
stops move 1
================
*/
s32 func_8007BF20( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 != 4 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_80079BE8( ctx, unit );
        func_80079AD0( ctx, &unit->unk_194.unk_1C, 16, 0, 6 );
        break;
    case 1:
        func_80079324( ctx, 2 );
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007BFCC

Kind 5: move 1 of ctx->unk_7024 follows unit, then func_8007B744; the next call stops both
================
*/
s32 func_8007BFCC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 != 5 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_80079BE8( ctx, unit );
        func_8007B744( ctx, unit, 1 );
        break;
    case 1:
        func_80079324( ctx, 3 );
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007C06C

Kind 7: func_8007B8E4 on unit, then on target
================
*/
s32 func_8007C06C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    if ( D_800D2E74 != 7 ) {
        return 0;
    }
    switch ( D_800D2FDC ) {
    case 0:
        D_800D2FDC = 1;
        func_8007B8E4( ctx, unit, 1 );
        break;
    case 1:
        D_800D2FDC = 2;
        func_8007B8E4( ctx, target, 2 );
        break;
    case 2:         // done
        break;
    }
    // R36: falls off its end, like retail (implicit int)
}

#ifdef NON_MATCHING
// NON_MATCHING: exact (checked). Parked with func_8007C188 and func_8007C368, which share its
// turns (one rodata copy, D_8001E8CC): they leave INCLUDE_RODATA together.
/*
================
func_8007C0F0

func_8007BA54 with seven turns, once
================
*/
void func_8007C0F0( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again )
{
    s32 turns[7] = { 0, -0x200, -0x400, -0x600, 0x200, 0x400, 0x600 };

    if ( again == 0 ) {
        func_8007BA54( ctx, unit, 16, 0, 0, turns, 7, 0x300 );
    }
}
#else
INCLUDE_RODATA("asm/main/nonmatchings/6824C", D_8001E8CC);

INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007C0F0);
#endif

#ifdef NON_MATCHING
// NON_MATCHING: a register wall (the call to func_80071AAC( unit ) is exact): retail
// gives turn $s0, 0x200 $s1, &unit->unk_194.unk_2C $s2 and angle $s3; here angle takes $s0 and
// the rest shift up by one. Tried: angle as s16 (worse). Same calls, CFG and stores.
/*
================
func_8007C188

Once: stops move 1 of ctx->unk_7024 above unit (its unk_178), and moves move 0 in 32 frames from
high up at a random one of seven turns around unit down to it
================
*/
void func_8007C188( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again )
{
    s32 turns[7] = { 0, -0x200, -0x400, -0x600, 0x200, 0x400, 0x600 };
    s32 angle;
    s32 turn;

    if ( again == 0 ) {
        ctx->unk_7024.unk_24[1].unk_2C = unit->unk_194.unk_2C;
        func_8006CEF4( &ctx->unk_7024.unk_24[1].unk_2C, &unit->unk_178 );
        ctx->unk_7024.unk_24[1].unk_1C = ctx->unk_7024.unk_24[1].unk_2C;
        ctx->unk_7024.unk_24[1].unk_C = ctx->unk_7024.unk_24[1].unk_1C;
        ctx->unk_7024.unk_E4[1] = 0;
        angle = func_80071AAC( unit )->unk_0.unk_4.vy;
        turn = turns[rand() % 7];
        func_80081F84( &ctx->unk_7024.unk_24[0].unk_C, &unit->unk_194.unk_2C, angle, unit->unk_108,
                       turn, 0x200 );
        ctx->unk_7024.unk_24[0].unk_C.vy = -300 << 8;
        ctx->unk_7024.unk_24[0].unk_2C = ctx->unk_7024.unk_24[0].unk_C;
        func_80081F84( &ctx->unk_7024.unk_24[0].unk_1C, &unit->unk_194.unk_2C, angle, unit->unk_108,
                       turn, 0x200 );
        ctx->unk_7024.unk_24[0].unk_1C.vy = -0x2000;
        ctx->unk_7024.unk_24[0].unk_0 = 32;
        ctx->unk_7024.unk_24[0].unk_4 = 32;
        ctx->unk_7024.unk_24[0].unk_8 = 0;
        ctx->unk_7024.unk_E4[0] = 4;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007C188);
#endif

#ifdef NON_MATCHING
// NON_MATCHING: exact (checked); parked with func_8007C0F0 (see there).
/*
================
func_8007C368

Once: stops move 1 of ctx->unk_7024 above unit (its unk_178); move 0 circles it from high up
(handler 5) from radius 400 at a random one of seven turns, 0x100 frames
================
*/
void func_8007C368( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, s32 again )
{
    s32 turns[7] = { 0, -0x200, -0x400, -0x600, 0x200, 0x400, 0x600 };

    if ( again == 0 ) {
        ctx->unk_7024.unk_24[1].unk_2C = unit->unk_194.unk_2C;
        func_8006CEF4( &ctx->unk_7024.unk_24[1].unk_2C, &unit->unk_178 );
        ctx->unk_7024.unk_24[1].unk_1C = ctx->unk_7024.unk_24[1].unk_2C;
        ctx->unk_7024.unk_24[1].unk_C = ctx->unk_7024.unk_24[1].unk_1C;
        ctx->unk_7024.unk_E4[1] = 0;
        ctx->unk_7024.unk_24[0].unk_C = ctx->unk_7024.unk_24[1].unk_2C;
        ctx->unk_7024.unk_24[0].unk_C.vy = -500 << 8;
        ctx->unk_7024.unk_24[0].unk_2C = ctx->unk_7024.unk_24[0].unk_C;
        ctx->unk_7024.unk_24[0].unk_1C.vx = 400;
        ctx->unk_7024.unk_24[0].unk_1C.vy = turns[rand() % 7];
        ctx->unk_7024.unk_24[0].unk_0 = 0x100;
        ctx->unk_7024.unk_24[0].unk_8 = 16;
        ctx->unk_7024.unk_24[0].unk_4 = 0;
        ctx->unk_7024.unk_E4[0] = 5;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007C368);
#endif

/*
================
func_8007C504

With kind 11, stops both moves of ctx->unk_7024 once
================
*/
s32 func_8007C504( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 != 11 ) {
        return 0;
    }
    if ( D_800D2FDC == 0 ) {
        D_800D2FDC = 1;
        func_80079324( ctx, 3 );
    }
    // R36: falls off its end, like retail (implicit int)
}

/*
================
func_8007C55C

Moves 0 and 1 of ctx->unk_7024 (handler 4) in 16 frames: move 0 high above and in front of
unit, move 1 to the target of unit's command; then no kind
================
*/
void func_8007C55C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    ctx->unk_7024.unk_24[0].unk_1C = unit->unk_194.unk_2C;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -0x7800;
    ctx->unk_7024.unk_24[0].unk_1C.vz += -0x15E00;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
    func_8006FC2C( ctx, unit, unit->unk_128->unk_4, unit->unk_128->unk_6,
                   &ctx->unk_7024.unk_24[1].unk_1C );
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
    D_800D2E74 = -1;
    D_800D2FDC = 0;
}

/*
================
func_8007C624

Kind 12, one step: move 1 of ctx->unk_7024 to where target is (plus its unk_168), move 0 in 3
frames to turn D_800D2FDC of twelve around unit, at one of three heights
================
*/
void func_8007C624( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    UnkMove_8006C250    *move0 = &ctx->unk_7024.unk_24[0];
    UnkMove_8006C250    *move1 = &ctx->unk_7024.unk_24[1];
    s32                 turns[12] = {
        0x200, -0x300, 0, 0, 0x100, -0x100, 0x300, -0x200, 0x100, -0x200, 0x200, 0
    };
    s32                 height;
    s32                 turn;

    move1->unk_2C = target->unk_194.unk_2C;
    func_8006CEF4( &move1->unk_2C, &target->unk_168 );
    move1->unk_1C = move1->unk_2C;
    move1->unk_C = move1->unk_1C;
    ctx->unk_7024.unk_E4[1] = 0;
    height = rand() % 3;
    turn = turns[D_800D2FDC++];
    func_80081F84( &move0->unk_C, &unit->unk_194.unk_2C, 0, unit->unk_108, turn, 0x200 );
    move0->unk_C.vy = -0x800;
    switch ( height ) {
    case 0:
        func_8006CEF4( &move0->unk_C, &unit->unk_168 );
        break;
    case 1:
        move0->unk_C.vy = -0x1FC00;
        break;
    case 2:
        move0->unk_C.vy = 0x1600;
        break;
    }
    move0->unk_2C = move0->unk_C;
    func_80081F84( &move0->unk_1C, &unit->unk_194.unk_2C, 0, unit->unk_108, turn, 0x100 );
    move0->unk_1C.vy = -0x800;
    switch ( height ) {
    case 0:
        func_8006CEF4( &move0->unk_1C, &unit->unk_168 );
        break;
    case 1:
        move0->unk_1C.vy = -0xD000;
        break;
    case 2:
        move0->unk_1C.vy = -0x800;
        break;
    }
    move0->unk_0 = 3;
    move0->unk_4 = 3;
    move0->unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_8007C8B0

Once: stops move 1 of ctx->unk_7024 at pos; move 0 goes in 32 frames from above one of six
places around pos down to it
================
*/
void func_8007C8B0( UnkCtx_80071C48 *ctx, VECTOR pos, s32 again )
{
    s32 xs[6] = { 0x200, 0, -0x200, -0x200, 0, 0x200 };
    s32 zs[6] = { 1000, 1000, 1000, -1000, -1000, -1000 };
    s32 i;

    if ( again == 0 ) {
        ctx->unk_7024.unk_24[1].unk_2C = pos;
        ctx->unk_7024.unk_24[1].unk_1C = ctx->unk_7024.unk_24[1].unk_2C;
        ctx->unk_7024.unk_24[1].unk_C = ctx->unk_7024.unk_24[1].unk_1C;
        ctx->unk_7024.unk_E4[1] = 0;
        ctx->unk_7024.unk_24[0].unk_C = pos;
        i = rand() % 6;
        ctx->unk_7024.unk_24[0].unk_C.vx += xs[i] << 8;
        ctx->unk_7024.unk_24[0].unk_C.vy -= 0x2000;
        ctx->unk_7024.unk_24[0].unk_C.vz += zs[i] << 8;
        ctx->unk_7024.unk_24[0].unk_2C = ctx->unk_7024.unk_24[0].unk_C;
        ctx->unk_7024.unk_24[0].unk_1C = ctx->unk_7024.unk_24[0].unk_C;
        ctx->unk_7024.unk_24[0].unk_0 = 32;
        ctx->unk_7024.unk_24[0].unk_4 = 32;
        ctx->unk_7024.unk_24[0].unk_1C.vy = -300 << 8;
        ctx->unk_7024.unk_24[0].unk_8 = 0;
        ctx->unk_7024.unk_E4[0] = 4;
    }
}

/*
================
func_8007CAB8

Move 1 of ctx->unk_7024 to ctx->unk_7540, move 0 to one of eight turns around it at distance
1000, both high up and in 16 frames
================
*/
void func_8007CAB8( UnkCtx_80071C48 *ctx )
{
    s32 angle;

    ctx->unk_7024.unk_24[1].unk_1C = ctx->unk_7540;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x4600;
    ctx->unk_7024.unk_24[1].unk_0 = 16;
    ctx->unk_7024.unk_24[1].unk_4 = 16;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
    angle = rand() % 8 * 512;
    ctx->unk_7024.unk_24[0].unk_1C.vx = ( rsin( angle ) * 1000 / 4096 ) << 8;
    ctx->unk_7024.unk_24[0].unk_1C.vz = ( rcos( angle ) * 1000 / 4096 ) << 8;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -1000 << 8;
    ctx->unk_7024.unk_24[0].unk_0 = 16;
    ctx->unk_7024.unk_24[0].unk_4 = 16;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_8007CBD8

Move 1 of ctx->unk_7024 to ctx->unk_7540 in 8 frames, move 0 in 64 to one of eight turns from
0x400 around it at distance 1700, height 250
================
*/
void func_8007CBD8( UnkCtx_80071C48 *ctx )
{
    s32 angle;

    ctx->unk_7024.unk_24[1].unk_1C = ctx->unk_7540;
    ctx->unk_7024.unk_24[1].unk_1C.vy = -0x3200;
    ctx->unk_7024.unk_24[1].unk_0 = 8;
    ctx->unk_7024.unk_24[1].unk_4 = 8;
    ctx->unk_7024.unk_24[1].unk_8 = 0;
    ctx->unk_7024.unk_E4[1] = 4;
    angle = rand() % 8 * 256 + 0x400;
    ctx->unk_7024.unk_24[0].unk_1C.vx = ( rsin( angle ) * 1700 / 4096 ) << 8;
    ctx->unk_7024.unk_24[0].unk_1C.vz = ( rcos( angle ) * 1700 / 4096 ) << 8;
    ctx->unk_7024.unk_24[0].unk_1C.vy = -250 << 8;
    ctx->unk_7024.unk_24[0].unk_0 = 64;
    ctx->unk_7024.unk_24[0].unk_4 = 64;
    ctx->unk_7024.unk_24[0].unk_8 = 0;
    ctx->unk_7024.unk_E4[0] = 4;
}

/*
================
func_8007CD08

func_8007C8B0, with the place on the side of pos (three on each)
================
*/
void func_8007CD08( UnkCtx_80071C48 *ctx, VECTOR pos, s32 again )
{
    s32 xs[6] = { 0x200, 0, -0x200, -0x200, 0, 0x200 };
    s32 zs[6] = { 1000, 1000, 1000, -1000, -1000, -1000 };
    s32 i;

    if ( again == 0 ) {
        ctx->unk_7024.unk_24[1].unk_2C = pos;
        ctx->unk_7024.unk_24[1].unk_1C = ctx->unk_7024.unk_24[1].unk_2C;
        ctx->unk_7024.unk_24[1].unk_C = ctx->unk_7024.unk_24[1].unk_1C;
        ctx->unk_7024.unk_E4[1] = 0;
        ctx->unk_7024.unk_24[0].unk_C = pos;
        i = rand() % 3;
        if ( pos.vz > 0 ) {
            i += 3;
        }
        ctx->unk_7024.unk_24[0].unk_C.vx += xs[i] << 8;
        ctx->unk_7024.unk_24[0].unk_C.vy -= 0x2000;
        ctx->unk_7024.unk_24[0].unk_C.vz += zs[i] << 8;
        ctx->unk_7024.unk_24[0].unk_2C = ctx->unk_7024.unk_24[0].unk_C;
        ctx->unk_7024.unk_24[0].unk_1C = ctx->unk_7024.unk_24[0].unk_C;
        ctx->unk_7024.unk_24[0].unk_0 = 32;
        ctx->unk_7024.unk_24[0].unk_4 = 32;
        ctx->unk_7024.unk_24[0].unk_1C.vy = -300 << 8;
        ctx->unk_7024.unk_24[0].unk_8 = 0;
        ctx->unk_7024.unk_E4[0] = 4;
    }
}

/*
================
func_8007CF18

Draws the kind (D_800D2E74) from row row of D_800C93A8, the percent chance of each, and starts
it: kind 0 runs unit's move through func_8007B138, over the mean of the two unk_104 / 10
================
*/
void func_8007CF18( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target,
                    s32 row )
{
    u8  *chance;
    s32 roll;
    s32 sum;
    s32 kind;

    chance = D_800C93A8[row];
    roll = rand() % 100 + 1;
    sum = 0;
    for ( kind = 0; kind < 16; kind++, chance++ ) {
        sum += *chance;
        if ( sum >= roll ) {
            break;
        }
    }
    D_800D2E74 = kind;
    D_800D2FDC = 0;
    switch ( kind ) {
    case 0:
        func_8007B138( ctx, &unit->unk_194, ( unit->unk_104 + target->unk_104 ) / 20 );
        break;
    case 1:
        func_8007B400( ctx, unit, 0 );
        break;
    case 2:
        func_8007B4A8( ctx, unit, 0 );
        break;
    case 3:
        func_8007B5FC( ctx, unit, 0 );
        break;
    case 4:
        func_8007B678( ctx, unit, 0 );
        break;
    case 5:
        func_8007B744( ctx, unit, 0 );
        break;
    case 7:
        func_8007B8E4( ctx, unit, 0 );
        break;
    case 9:
        func_8007C0F0( ctx, unit, 0 );
        break;
    case 10:
        func_8007C188( ctx, unit, 0 );
        break;
    case 11:
        func_8007C368( ctx, unit, 0 );
        break;
    case 17:        // kinds 12 to 17 start elsewhere (func_8007D2EC, func_800798F4)
        break;
    }
}

/*
================
func_8007D11C
================
*/
void func_8007D11C( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    func_8007CF18( ctx, unit, unit, 0 );
}

#ifdef NON_MATCHING
// NON_MATCHING: register wall: retail keeps kind in $v0 and moves kind + 1 into $a3; here GCC
// builds kind in $a3. Tried: kind++ before the call, 1 + kind, kind = 1 / 2 by an if (CFG changes).
/*
================
func_8007D140
================
*/
void func_8007D140( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    s32 kind;

    kind = ( unit->unk_100 & 0x404 ) != 0;
    if ( target->unk_8->unk_88 & 0x8000 ) {
        kind += 2;
    }
    func_8007CF18( ctx, unit, target, 1 + kind );
}
#else
INCLUDE_ASM("asm/main/nonmatchings/6824C", func_8007D140);
#endif

/*
================
func_8007D184
================
*/
void func_8007D184( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    func_8007CF18( ctx, unit, target, ( target->unk_8->unk_88 >> 15 ) + 5 );
}

/*
================
func_8007D1B8
================
*/
void func_8007D1B8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkCmd_8008EE10 *cmd;
    VECTOR pos;

    cmd = unit->unk_128;
    if ( cmd->unk_4 == -3 ) {
        func_8007D11C( ctx, &ctx->unk_25E8->unk_1C[0] );
    } else if ( cmd->unk_6 == -1 ) {
        func_8006FC2C( ctx, unit, cmd->unk_4, -1, &pos );
        func_8007C8B0( ctx, pos, 0 );
    } else {
        func_8007D11C( ctx, &ctx->unk_64[cmd->unk_4].unk_1C[cmd->unk_6] );
    }
}

/*
================
func_8007D288
================
*/
void func_8007D288( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    UnkCmd_8008EE10 *cmd;
    VECTOR pos;

    cmd = unit->unk_128;
    func_8006FC2C( ctx, unit, cmd->unk_4, cmd->unk_6, &pos );
    func_8007CD08( ctx, pos, 0 );
}

/*
================
func_8007D2EC

Starts kind 12 at a random one of the four turn groups of func_8007C624
================
*/
void func_8007D2EC( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit, UnkUnit_80071C48 *target )
{
    D_800D2E74 = 12;
    D_800D2FDC = rand() % 4 * 3;
    switch ( D_800D2FDC ) {
    case 0:
    case 3:
    case 6:
    case 9:
        func_8007C624( ctx, unit, target );
        break;
    }
}

/*
================
func_8007D3AC
================
*/
s32 func_8007D3AC( UnkCtx_80071C48 *ctx )
{
    s32 result;

    result = 0;
    if ( D_800D2E74 == 12 ) {
        result = func_8007BD28( ctx ) == 0;
    }
    return result;
}

/*
================
func_8007D3D8

Draws kind 0 or 1 (8 to 24 of 32; always 1 for commands 6 and 7). Kind 0 runs unit's move in
reverse (func_8007B138), towards the target of its command when bit 4 of its unk_1 is set; kind 1
is func_8007D11C
================
*/
void func_8007D3D8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    s32 weights[2] = { 8, 24 };
    s32 kind;
    s32 dist;

    kind = func_8006C0D8( weights, 2, 32 );
    if ( unit->unk_128->unk_1 == 6 || unit->unk_128->unk_1 == 7 ) {
        kind = 1;
    }
    D_800D2FDC = 0;
    switch ( kind ) {
    case 0:
        D_800D2E74 = 0;
        if ( ( unit->unk_128->unk_1 >> 4 ) & 1 ) {
            dist = func_8006FF60( ctx, unit->unk_128->unk_4, unit->unk_128->unk_6, unit->unk_104 );
            func_8006D158( &unit->unk_194, dist );
            func_8007B138( ctx, &unit->unk_194, dist / 20 );
        } else {
            unit->unk_194.unk_1C = unit->unk_194.unk_2C;
            unit->unk_194.unk_C = unit->unk_194.unk_1C;
            unit->unk_194.unk_1C.vx = -unit->unk_194.unk_1C.vx;
            unit->unk_194.unk_1C.vz = -unit->unk_194.unk_1C.vz;
            func_8007B138( ctx, &unit->unk_194, 3 );
        }
        break;
    case 1:
        func_8007D11C( ctx, unit );
        break;
    }
}

/*
================
func_8007D564
================
*/
void func_8007D564( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 == 0 ) {
        if ( unit->unk_128->unk_1 == 16 ) {
            func_80079BF8( ctx, unit, 64 );
        }
    } else {
        func_8007D1B8( ctx, unit );
    }
}

/*
================
func_8007D5B8
================
*/
void func_8007D5B8( UnkCtx_80071C48 *ctx, UnkUnit_80071C48 *unit )
{
    if ( D_800D2E74 == 0 ) {
        if ( unit->unk_128->unk_1 == 28 ) {
            func_80079BF8( ctx, unit, 64 );
        }
    } else {
        func_8007D288( ctx, unit );
    }
}
