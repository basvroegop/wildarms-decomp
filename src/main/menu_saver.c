// menu_saver.c -- three menu screens: the Magic Map (its opening, closing and input;
// menu_controller draws it), the screen saver, and "Best 5 Runners!!" (invented names, R7;
// reports/units.md section 5)
// Starts at file offset 0x9EC7C of WILDARMS.EXE, formerly 9EC7C.c; the file name is invented (R7).

#include "common.h"
#include <rand.h>
#include <inline_c.h>
#include "main/main.h"

bestRunners_t   *bestRunners;       /* .sbss: this unit reaches them through $gp */
saverWork_t     *saverWork;         /* .sbss common */

/* ===== The Magic Map ===== */

/*
================
Menu_OpenMagicMap

Opens the Magic Map (MSCREEN_MAGIC_MAP, the item "Magic Map": "Magic map shows known towns.";
invented name, R7): sets up the 16 semi-transparent 2x2 tiles of mapDots (the leader's red, the
others grey) and opens the panel at 96, 56, 48 x 48. arg0, the menu stack's second argument
(Menu_EnterScreen passes it in $a0), is not used
================
*/
void Menu_OpenMagicMap( s32 arg0 )
{
    TILE *tile;
    s32 i;

    for ( i = 0, tile = mapDots; i < 16; i++, tile++ ) {
        SetTile( tile );
        SetSemiTrans( tile, 1 );
        SetShadeTex( tile, 0 );
        tile->w = 2;
        tile->h = 2;
        if ( i == MAPDOT_LEADER ) {
            setRGB0( tile, 0x80, 0, 0 );
        } else {
            setRGB0( tile, 0x80, 0x80, 0x80 );
        }
    }
    screenPanelRect.x = 96;
    screenPanelRect.y = 56;
    screenPanelRect.w = 48;
    screenPanelRect.h = 48;
    Menu_OpenPanel( &screenPanel, &screenPanelRect, PANELF_NO_BODY | PANELF_INSTANT );
}

/*
================
Menu_CloseMagicMap

Closes the Magic Map (invented name, R7): its panel screenPanel
================
*/
void Menu_CloseMagicMap( void )
{
    Menu_ClosePanel( &screenPanel );
}

/*
================
Menu_MagicMapInput

The Magic Map's input (invented name, R7): leaves (Menu_LeaveScreen) on any of the buttons
0x4280000
================
*/
void Menu_MagicMapInput( s32 pad )
{
    if ( pad & 0x4280000 ) {
        Menu_LeaveScreen();
    }
}

/* ===== The screen saver ===== */

/*
================
Menu_DrawSaver

Draws the screen saver into ot (MSCREEN_SAVER; invented name, R7): projects every icon's four
corners into its quad of draw buffer buf (the item's icon in the 20-wide sheet, its palette, grey
0xC0 less the depth / 6), then sorts the icons by depth and links their quads back to front
================
*/
void Menu_DrawSaver( u_long *ot, s32 buf )
{
    SVECTOR v;
    POLY_FT4 *poly;
    s32 n;      // RULE-EXCEPTION: R30, the item, the grey and the sort's inner index: retail
                // keeps all three in $a2; a separate item, grey or index swaps $a1/$a2/$a3
                // (31 words)
    s32 i;
    s32 z;
    s32 id;

    RotMatrix( &saverWork->rot, &saverWork->m );
    ScaleMatrix( &saverWork->m, &saverWork->scale );
    TransMatrix( &saverWork->m, &saverWork->trans );
    SetRotMatrix( &saverWork->m );
    SetTransMatrix( &saverWork->m );
    for ( i = 0; i < SAVER_ICONS; i++ ) {
        poly = &saverWork->poly[buf][i];
        v.vx = saverWork->icons[i].corners[0].vx;
        v.vy = saverWork->icons[i].corners[0].vy;
        v.vz = saverWork->icons[i].corners[0].vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        v.vx = saverWork->icons[i].corners[1].vx;
        v.vy = saverWork->icons[i].corners[1].vy;
        v.vz = saverWork->icons[i].corners[1].vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        v.vx = saverWork->icons[i].corners[2].vx;
        v.vy = saverWork->icons[i].corners[2].vy;
        v.vz = saverWork->icons[i].corners[2].vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        v.vx = saverWork->icons[i].corners[3].vx;
        v.vy = saverWork->icons[i].corners[3].vy;
        v.vz = saverWork->icons[i].corners[3].vz;
        gte_ldv0( &v );
        gte_rtps();
        gte_stsxy( &poly->x3 );
        n = saverWork->icons[i].item;
        setUVWH( poly, n % 20 * 12, n / 20 * 12, 11, 11 );
        poly->clut = itemNames[n]->palette | 0x7CC0;
        n = 0xC0 - saverWork->icons[i].corners[0].vz / 6;
        setRGB0( poly, n, n, n );
        saverWork->z[i] = saverWork->icons[i].corners[0].vz;
        saverWork->order[i] = i;
    }
    for ( i = 0; i < SAVER_ICONS - 1; i++ ) {
        for ( n = i + 1; n < SAVER_ICONS; n++ ) {
            if ( saverWork->z[n] < saverWork->z[i] ) {
                z = saverWork->z[i];
                saverWork->z[i] = saverWork->z[n];
                saverWork->z[n] = z;
                id = saverWork->order[i];
                saverWork->order[i] = saverWork->order[n];
                saverWork->order[n] = id;
            }
        }
        poly = &saverWork->poly[buf][saverWork->order[i]];
        addPrim( ot, poly );
    }
}

/*
================
Menu_PlaceSaverIcon

Puts the saver's icon i at a random place (x -140..139, y -100..99, z 0x800) as an 11 x 11 quad,
with random angles and the icon of a random item in use (itemNames; invented name, R7)
================
*/
void Menu_PlaceSaverIcon( s32 i )
{
    SVECTOR pos;
    s32 item;

    pos.vx = rand() % 280 - 140;
    pos.vy = rand() % 200 - 100;
    pos.vz = 0x800;
    saverWork->icons[i].corners[0].vx = pos.vx;
    saverWork->icons[i].corners[0].vy = pos.vy;
    saverWork->icons[i].corners[0].vz = pos.vz;
    saverWork->icons[i].corners[1].vx = pos.vx + 11;
    saverWork->icons[i].corners[1].vy = pos.vy;
    saverWork->icons[i].corners[1].vz = pos.vz;
    saverWork->icons[i].corners[2].vx = pos.vx;
    saverWork->icons[i].corners[2].vy = pos.vy + 11;
    saverWork->icons[i].corners[2].vz = pos.vz;
    saverWork->icons[i].corners[3].vx = pos.vx + 11;
    saverWork->icons[i].corners[3].vy = pos.vy + 11;
    saverWork->icons[i].corners[3].vz = pos.vz;
    saverWork->icons[i].angleX = rand() & 0xFFF;
    saverWork->icons[i].angleY = rand() & 0xFFF;
    saverWork->icons[i].angleZ = rand() & 0xFFF;
    for ( ;; ) {
        item = rand() % 256;
        if ( itemNames[item]->palette != 0xFF ) {
            saverWork->icons[i].item = item;
            break;
        }
    }
}

/*
================
Menu_OpenSaver

Opens the screen saver (invented name, R7; main() enters it once saverIdle reaches saverDelay, the
option "Screen Svr"): its work area in workBuffer (no rotation, 0x200 deep, scale 1), the icons
(Menu_PlaceSaverIcon) and their quads in both draw buffers
================
*/
void Menu_OpenSaver( void )
{
    saverWork_t *work;
    POLY_FT4 *poly;
    s32 buf;
    s32 i;

    work = (saverWork_t *)workBuffer;
    saverWork = work;
    work->rot.vx = 0;
    work->rot.vy = 0;
    work->rot.vz = 0;
    work->trans.vx = 0;
    work->trans.vy = 0;
    work->trans.vz = 0x200;
    work->scale.vx = 0x1000;
    work->scale.vy = 0x1000;
    work->scale.vz = 0x1000;
    for ( buf = 0; buf < 2; buf++ ) {
        for ( i = 0; i < SAVER_ICONS; i++ ) {
            Menu_PlaceSaverIcon( i );
            poly = &saverWork->poly[buf][i];
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, before the code
            poly->tag = 0x09000000;
            setcode( poly, 0x2C );
            poly->tpage = getTPage( 0, 1, 832, 256 );
        }
    }
}

/*
================
Menu_CloseSaver

Closes the screen saver (invented name, R7): the field redrawn (Fld_RedrawLayers)
================
*/
void Menu_CloseSaver( void )
{
    Fld_RedrawLayers( 3 );
}

/*
================
Menu_SaverInput

The screen saver's frame (invented name, R7): turns every icon's three angles by 8, places its quad
by them (z 0x200 + rcos / 8, x by rsin * 180, y by rsin * 140) and gives an icon that is 0x400
or farther another random item; then leaves (Menu_LeaveScreen) on any button
================
*/
void Menu_SaverInput( s32 pad )
{
    s32 i;
    s32 v;      // RULE-EXCEPTION: R30, the depth, x, y and then the item: retail computes all
                // four in $a1; separate locals differ (s32 z, x, y: 56 words, s16: 91; a
                // separate item alone goes to $a0)

    for ( i = 0; i < SAVER_ICONS; i++ ) {
        v = rcos( saverWork->icons[i].angleZ ) / 8 + 0x200;
        saverWork->icons[i].corners[0].vz = v;
        saverWork->icons[i].corners[1].vz = v;
        saverWork->icons[i].corners[2].vz = v;
        saverWork->icons[i].corners[3].vz = v;
        v = rsin( saverWork->icons[i].angleX ) * 180 / 4096;
        saverWork->icons[i].corners[0].vx = v;
        saverWork->icons[i].corners[1].vx = v + 0x21;
        saverWork->icons[i].corners[2].vx = v;
        saverWork->icons[i].corners[3].vx = v + 0x21;
        v = rsin( saverWork->icons[i].angleY ) * 140 / 4096;
        saverWork->icons[i].corners[0].vy = v;
        saverWork->icons[i].corners[1].vy = v;
        saverWork->icons[i].corners[2].vy = v + 0x21;
        saverWork->icons[i].corners[3].vy = v + 0x21;
        saverWork->icons[i].angleX = ( saverWork->icons[i].angleX + 8 ) & 0xFFF;
        saverWork->icons[i].angleY = ( saverWork->icons[i].angleY + 8 ) & 0xFFF;
        saverWork->icons[i].angleZ = ( saverWork->icons[i].angleZ + 8 ) & 0xFFF;
        if ( saverWork->icons[i].corners[0].vz >= 0x400 ) {
            for ( ;; ) {
                v = rand() % 256;
                if ( itemNames[v]->palette != 0xFF ) {
                    saverWork->icons[i].item = v;
                    break;
                }
            }
        }
    }
    if ( pad ) {
        Menu_LeaveScreen();
    }
}

/* ===== "Best 5 Runners!!" ===== */

/*
================
Menu_DrawBestRunners

Draws the best runners (MSCREEN_BEST_RUNNERS; invented name, R7): the title runnersTitle ("Best 5
Runners!!"), then five rows of a name (runnerNames, 18 bytes each) and "No%d  %02d:%02d.%d", a
rank (equal times share it) and a time in frames as minutes, seconds and tenths; the row of the
new time blinks
================
*/
void Menu_DrawBestRunners( u_long *ot )
{
    s32 colour;
    s32 rank;
    s32 min;
    s32 sec;
    s32 tenth;
    s32 x;
    s32 y;
    s32 i;

    Menu_SetDrawTarget( ot, &screenPanel );
    textSpacing.advance = 8;
    Menu_Printf( 96, 8, 3, 0, runnersTitle );
    rank = 1;
    for ( i = 0, y = 32; i < 5; y += 16, i++ ) {
        min = scriptBlock.bestTimes[i] / 60 / 60;
        sec = scriptBlock.bestTimes[i] / 60 % 60;
        tenth = scriptBlock.bestTimes[i] % 60 / 6;
        if ( i == bestRunners->rank ) {
            colour = bestRunners->blink + 1;
        } else {
            colour = textColour;
        }
        if ( i != 0 && scriptBlock.bestTimes[i] != scriptBlock.bestTimes[i - 1] ) {
            rank++;
        }
        if ( !( i & 1 ) ) {
            x = bestRunners->evenX;
        } else {
            x = bestRunners->oddX;
        }
        textSpacing.advance = -8;
        Menu_Printf( x + 0x70, y, colour, 0, "%s", &runnerNames[i * 18] );
        textSpacing.advance = 8;
        Menu_Printf( x, y, colour, 0, "No%d  %02d:%02d.%d", rank, min, sec, tenth );
    }
    Menu_SetTPage( 0x3C0, 0x100 );
}

/*
================
Menu_OpenBestRunners

Opens the best runners (invented name, R7): the work area in workBuffer (the rows start at x -0xB0
and 0x140; the highlight on script variable 9, the rank a map program gave the new time) and the
panel at 0, 56, 32 x 32
================
*/
void Menu_OpenBestRunners( void )
{
    bestRunners_t *work;

    work = (bestRunners_t *)workBuffer;
    bestRunners = work;
    work->evenX = -0xB0;
    work->oddX = 0x140;
    work->blink = 0;
    work->rank = scriptBlock.vars[9].n;
    screenPanelRect.x = 0;
    screenPanelRect.y = 56;
    screenPanelRect.w = 32;
    screenPanelRect.h = 32;
    Menu_OpenPanel( &screenPanel, &screenPanelRect, PANELF_INSTANT );
}

/*
================
Menu_CloseBestRunners

Closes the best runners (invented name, R7): the panel screenPanel
================
*/
void Menu_CloseBestRunners( void )
{
    Menu_ClosePanel( &screenPanel );
}

/*
================
Menu_BestRunnersInput

The best runners' frame (invented name, R7): slides the rows in (8 a frame, until the even ones are
at x 0x48) and then leaves on the buttons 0x280000; the highlight blinks (blink counts 0..5)
================
*/
void Menu_BestRunnersInput( s32 pad )
{
    bestRunners_t *work;

    work = bestRunners;
    mapTint.frames = 0x7D00;
    work->blink = ( work->blink + 1 ) % 6;
    if ( work->evenX < 0x48 ) {
        work->evenX += 8;
        work->oddX -= 8;
    } else if ( pad & 0x280000 ) {
        Menu_LeaveScreen();
    }
}
