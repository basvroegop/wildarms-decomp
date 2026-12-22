// menu_sprite.c -- the menu's moving sprites (icons): place, size, brightness, the hit test and the
// drawing (invented names, R7)
// Starts at file offset 0x44D24 of WILDARMS.EXE; split from menu_window.c (formerly 41554.c) in
// lane 140; the cut is a group boundary that EU's object layout shows, see reports/units.md,
// section 11; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "main/main.h"

s32 spriteCount = 0;

// Commons this unit reaches through $gp (tentative definitions; AGENTS.md section 2, $gp-model)
s32 spriteX;
s32 spriteY;

/*
================
Menu_ClearSprites
================
*/
void Menu_ClearSprites( void )
{
    spriteCount = 0;
    spriteY = 0;
    spriteX = 0;
}

/*
================
Menu_GetSprite
================
*/
menuSprite_t *Menu_GetSprite( s32 i )
{
    return spriteList[i];
}

/*
================
Menu_SetSpriteUV
================
*/
void Menu_SetSpriteUV( menuSprite_t *sprite, s32 u, s32 v )
{
    sprite->u = u;
    sprite->v = v;
}

/*
================
Menu_SetSpritePos
================
*/
void Menu_SetSpritePos( menuSprite_t *sprite, s32 x, s32 y )
{
    sprite->x = x - spriteX;
    sprite->y = y - spriteY;
}

/*
================
Menu_SetSpriteSize
================
*/
void Menu_SetSpriteSize( menuSprite_t *sprite, s32 w, s32 h )
{
    sprite->w = w;
    sprite->h = h;
}

/*
================
Menu_SetSpriteBright
================
*/
void Menu_SetSpriteBright( menuSprite_t *sprite, s32 bright, s32 idx )
{
    sprite->bright[idx] = bright;
}

/*
================
Menu_ShowSprite
================
*/
void Menu_ShowSprite( menuSprite_t *sprite, s32 on )
{
    if ( on ) {
        sprite->flags |= SPRF_SHOWN | SPRF_FADE;
    } else {
        sprite->flags &= ~( SPRF_SHOWN | SPRF_FADE );
    }
    if ( sprite->flags & SPRF_SHOWN ) {
        Menu_SetSpriteBright( sprite, 0xFF, 0 );
    }
}

/*
================
Menu_AddSprite

Adds the sprite to the sprite list and sets it up at pos with the 16x16 icon at tex (u, v, then
the CLUT's x, y): per frame buffer a textured quad and a grey shade.
================
*/
void Menu_AddSprite( menuSprite_t *sprite, menuSpritePrims_t *prims, s16 *pos, s16 *tex )
{
    menuSpriteFrame_t *prim;
    s32 i;

    if ( prims ) {
        spriteList[spriteCount] = sprite;
        spriteOrder[spriteCount] = spriteCount;
        sprite->flags = SPRF_SHADOW;
        Menu_SetSpritePos( sprite, pos[0], pos[1] );
        Menu_SetSpriteSize( sprite, 16, 16 );
        Menu_SetSpriteUV( sprite, tex[0], tex[1] );
        sprite->bright[1] = 0x80;
        sprite->bright[0] = 0x80;
        for ( i = 0; i < 2; i++ ) {
            sprite->prims[i] = &prims->frame[i];
            SetPolyFT4( &prims->frame[i].icon );
            SetSemiTrans( &prims->frame[i].icon, 0 );
            SetShadeTex( &prims->frame[i].icon, 0 );
            prims->frame[i].icon.clut = GetClut( tex[2], tex[3] );
            prims->frame[i].icon.tpage = GetTPage( 0, 1, 896, 256 );
            prim = sprite->prims[i];
            SetPolyF4( &prim->shadow );
            SetSemiTrans( &prim->shadow, 1 );
            SetShadeTex( &prim->shadow, 1 );
            setRGB0( &prim->shadow, 0x20, 0x20, 0x20 );
        }
        spriteCount++;
    }
}

/*
================
Menu_UnhoverSprite
================
*/
void Menu_UnhoverSprite( s32 i )
{
    spriteList[i]->flags &= ~SPRF_HOVER;
}

/*
================
Menu_HitSprite

Finds the first shown sprite whose box holds x, y and marks it SPRF_HOVER, clearing the
mark on all others. Returns that sprite's index + 1 and keeps x, y relative to it in
spriteX, spriteY; 0 when none.
================
*/
s32 Menu_HitSprite( s32 x, s32 y )
{
    menuSprite_t *sprite;
    s32 hit;
    s32 i;
    s32 idx;
    s32 halfW;
    s32 halfH;
    s32 dx;
    s32 dy;

    hit = 0;
    for ( i = 0; i < spriteCount; i++ ) {
        idx = spriteOrder[i];
        sprite = spriteList[idx];
        halfW = sprite->w / 2;
        dx = ABS( x - ( sprite->x + halfW ) );
        halfH = sprite->h / 2;
        dy = ABS( y - ( sprite->y + halfH ) );
        if ( ( sprite->flags & SPRF_SHOWN ) && dx < halfW && dy < halfH ) {
            if ( !hit ) {
                hit = idx + 1;
                sprite->flags |= SPRF_HOVER;
            } else {
                sprite->flags &= ~SPRF_HOVER;
            }
        } else {
            sprite->flags &= ~SPRF_HOVER;
        }
    }
    if ( hit ) {
        sprite = spriteList[hit - 1];
        spriteX = ABS( x - sprite->x );
        spriteY = ABS( y - sprite->y );
    }
    return hit;
}

/*
================
Menu_StepSprites

Steps the sprites: a raised (SPRF_RAISE) or hovered (SPRF_HOVER) sprite moves to the front of the
sprite order; a fading one (SPRF_FADE) moves its brightness toward its target, a growing one
(SPRF_GROW_W, SPRF_GROW_H) its width and height toward 16.
================
*/
void Menu_StepSprites( void )
{
    menuSprite_t *sprite;
    s32 i;
    s32 j;
    s32 id;

    if ( runFlags & RUNF_SCREEN ) {
        return;
    }
    for ( i = 0; i < spriteCount; i++ ) {
        if ( spriteList[spriteOrder[i]]->flags & SPRF_RAISE ) {
            spriteList[spriteOrder[i]]->flags &= ~SPRF_RAISE;
            id = spriteOrder[i];
            j = i;
            while ( j > 0 ) {
                spriteOrder[j] = spriteOrder[j - 1];
                j--;
            }
            spriteOrder[j] = id;
        }
        if ( spriteList[spriteOrder[i]]->flags & SPRF_HOVER ) {
            j = i;
            id = spriteOrder[i];
            while ( j > 0 ) {
                spriteOrder[j] = spriteOrder[j - 1];
                j--;
            }
            spriteOrder[j] = id;
        }
    }
    for ( i = 0; i < spriteCount; i++ ) {
        // RULE-EXCEPTION: R30, retail loads the sprite index into j's register (an id of its own
        // moves 7 words)
        j = spriteOrder[i];
        sprite = spriteList[j];
        if ( sprite == NULL ) {
            continue;
        }
        if ( sprite->flags & SPRF_FADE ) {
            STEP_DOWN( sprite->bright[0], sprite->bright[1], frameStep * 8 );
            STEP_UP( sprite->bright[0], sprite->bright[1], frameStep * 8 );
        }
        if ( sprite->flags & SPRF_GROW_W ) {
            STEP_DOWN( sprite->w, 16, frameStep );
            STEP_UP( sprite->w, 16, frameStep );
        }
        if ( sprite->flags & SPRF_GROW_H ) {
            STEP_DOWN( sprite->h, 16, frameStep );
            STEP_UP( sprite->h, 16, frameStep );
        }
    }
}

INCLUDE_ASM("asm/main/nonmatchings/menu_sprite", Menu_DrawSprites);
#ifdef NON_MATCHING
// not exact (draft, 32 words): registers only. global-alloc takes dx (prio 8627) before du
// (8571), so dx gets $a1 and du $a2; retail has du $a1, dx $a2 in both loops. The permuter
// (decl, 15 min) only gets closer with a fake do-while round du = 15 (more loop-depth weight
// for du); du placement, ?:, du--, u8 widths and setUVWH tried. Open.
// Lane 70 (make why): du (8 refs / 28, 8571) and dy (8380) fix dx's window: dx needs a live length
// of 103..105 (now 102; 22 refs). x3 of the shade written gameSettings.screenX + ( ... + 3 ) gives
// 105 and retail's du/dx/dy registers (27 words), but changes x3's own code (7 words); dy/dx
// order, prim after dy, dv = 16 earlier (moves du to 35) do not. Independent of that: loop 2's
// head temporaries (prim's address $a0, the unk_4/unk_6 loads) differ in local-alloc (19 words)
// Lane 102: EU (cdk) also gives du its register before dx (du $a1, dy $a2, dx $a3), so the order
// is source. dv = 16 before the dx test: worse (du's life 35); dx/dy declared per loop body
// (separate pseudos for the shade loop): worse (45)
/*
================
Menu_DrawSprites

Draws the shown sprites (SPRF_SHOWN) into ot from their primitives of frame buffer buf: the
icons (unless SPRF_NO_ICON, semi-transparent with SPRF_SEMI), sized around their centre, then
the texture window, then the shadows (SPRF_SHADOW), a layer deeper unless hovered.
================
*/
void Menu_DrawSprites( u_long *ot, s32 buf )
{
    menuSprite_t *sprite;
    menuSpriteFrame_t *prim;
    POLY_FT4 *poly;
    DR_MODE *mode;
    u_long *shadeOt;
    s32 i;
    s32 dx;
    s32 dy;
    s32 du;
    s32 dv;
    s32 layer;

    if ( runFlags & RUNF_NO_WINDOWS ) {
        return;
    }
    for ( i = 0; i < spriteCount; i++ ) {
        sprite = spriteList[spriteOrder[i]];
        if ( sprite == NULL ) {
            continue;
        }
        if ( !( sprite->flags & SPRF_SHOWN ) ) {
            continue;
        }
        if ( sprite->flags & SPRF_NO_ICON ) {
            continue;
        }
        prim = sprite->prims[buf];
        poly = &prim->icon;
        SetSemiTrans( poly, sprite->flags >> 2 & 1 );     // SPRF_SEMI
        du = 16;
        dx = ( sprite->w - 16 ) / 2;
        dy = ( sprite->h - 16 ) / 2;
        poly->x0 = gameSettings.screenX + ( sprite->x - dx );
        poly->y0 = gameSettings.screenY + ( sprite->y - dy );
        poly->x1 = gameSettings.screenX + ( sprite->w + ( sprite->x - dx ) );
        poly->y1 = gameSettings.screenY + ( sprite->y - dy );
        poly->x2 = gameSettings.screenX + ( sprite->x - dx );
        poly->y2 = gameSettings.screenY + ( sprite->h + ( sprite->y - dy ) );
        poly->x3 = gameSettings.screenX + ( sprite->w + ( sprite->x - dx ) );
        poly->y3 = gameSettings.screenY + ( sprite->h + ( sprite->y - dy ) );
        if ( dx ) {
            du = 15;
        }
        dv = 16;
        if ( dy ) {
            dv = 15;
        }
        poly->u0 = sprite->u;
        poly->v0 = sprite->v;
        poly->u1 = sprite->u + du;
        poly->v1 = sprite->v;
        poly->u2 = sprite->u;
        poly->v2 = sprite->v + dv;
        poly->u3 = sprite->u + du;
        poly->v3 = sprite->v + dv;
        poly->r0 = poly->g0 = poly->b0 = sprite->bright[0];
        AddPrim( ot, poly );
    }
    mode = &spriteTw[buf];
    SetTexWindow( mode, &noTexWindow );
    AddPrim( ot, mode );
    for ( i = 0; i < spriteCount; i++ ) {
        sprite = spriteList[spriteOrder[i]];
        if ( sprite == NULL ) {
            continue;
        }
        if ( !( sprite->flags & SPRF_SHOWN ) ) {
            continue;
        }
        if ( !( sprite->flags & SPRF_SHADOW ) ) {
            continue;
        }
        prim = sprite->prims[buf];
        dx = ( sprite->w - 16 ) / 2;
        dy = ( sprite->h - 16 ) / 2;
        prim->shadow.x0 = sprite->x - dx + 3 + gameSettings.screenX;
        prim->shadow.y0 = sprite->y - dy + 2 + gameSettings.screenY;
        prim->shadow.x1 = sprite->w + ( sprite->x - dx ) + 3 + gameSettings.screenX;
        prim->shadow.y1 = sprite->y - dy + 2 + gameSettings.screenY;
        prim->shadow.x2 = sprite->x - dx + 3 + gameSettings.screenX;
        prim->shadow.y2 = sprite->h + ( sprite->y - dy ) + 2 + gameSettings.screenY;
        prim->shadow.x3 = sprite->w + ( sprite->x - dx ) + 3 + gameSettings.screenX;
        prim->shadow.y3 = sprite->h + ( sprite->y - dy ) + 2 + gameSettings.screenY;
        layer = !( sprite->flags & SPRF_HOVER );
        shadeOt = &ot[layer];
        AddPrim( shadeOt, &prim->shadow );
        SetDrawMode( &prim->shadowMode, 1, 0, GetTPage( 0, 0, 0, 0 ), NULL );
        AddPrim( shadeOt, &prim->shadowMode );
    }
}
#endif
