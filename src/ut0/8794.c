// 8794.c -- UT0.OVR, (the "SC" magic of a memory-card save header); placeholder unit name (R7)
// Unit boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "ut0/ut0.h"

INCLUDE_RODATA("asm/ut0/nonmatchings/8794", D_801B07C8);

INCLUDE_ASM("asm/ut0/nonmatchings/8794", func_801B8794);

/*
================
func_801B9660

Loads save D_800D2C40 of card D_800D2C4A into D_800D3000, one step per call (D_801BFA1E):
open, read after the header, wait for the end of i/o (30 tries), close
================
*/
void func_801B9660( void )
{
    u32 ev;

    switch ( D_801BFA1E ) {
    case 0:
        func_801B0A1C();
        D_801BE4B4 = D_800D2C40;
        D_801BFA1E++;
        break;
    case 1:
        if ( D_800D2C86 == 0 ) {
            sprintf( D_801BF35C, D_801BE380, D_800D2C4A * 16, D_801BE4B4 );
        } else {
            sprintf( D_801BF35C, D_801BE37C, D_800D2C4A * 16, D_801BE4B4 );
        }
        D_801BF3B4 = open( D_801BF35C, O_RDONLY | O_NOWAIT );
        if ( D_801BF3B4 == -1 ) {
            D_801BFA1E = 100;
        } else {
            D_801BFA10 = 0;
            D_801BFA1E++;
        }
        break;
    case 2:
        lseek( D_801BF3B4, 0x200, SEEK_SET );
        while ( read( D_801BF3B4, D_800D3000, 0x1E00 ) != 0 ) {
        }
        D_801BFA1E++;
        break;
    case 3:
        ev = func_801B5818();
        if ( ev ) {
            if ( ev & 1 ) {
                D_801BFA1E = 0x62;
            } else if ( ++D_801BFA10 < 30 ) {
                D_801BFA1E = 2;
            } else {
                close( D_801BF3B4 );
                D_801BFA1E = 100;
            }
        }
        break;
    case 0x62:
        close( D_801BF3B4 );
        D_801BFA1E = 0x63;
        break;
    case 0x63:
        D_801BFA02 = 0x63;
        D_801BFA1C = 0;
        break;
    case 100:
        func_800540F4( (u8 *)D_800195B0[15], 0xC0, 0x1F4, 15, 0, D_800D2558 | 0x300 );
        D_801BFA1E++;
        break;
    }
}

// NON_MATCHING: 52 of 244 words differ, all in the last loop (the lineF5_t set-up): retail
// loads D_801BF9A8 again after the code store and uses the new pointer for unk_1C only, where
// this draft keeps one load per pass and strength-reduces j. Tried: the three stores in other
// orders, setcode() (it reloads before the tag as well), a cast store of the tag word.
INCLUDE_ASM("asm/ut0/nonmatchings/8794", func_801B98AC);
#ifdef NON_MATCHING
/*
================
func_801B98AC

Sets up the primitives of the memory card screen (D_801BF9A8, in the data block D_80110630)
================
*/
void func_801B98AC( void )
{
    POLY_FT4    *ft4;
    TILE        *tile;
    s32         i;
    s32         j;

    D_801BF9A8 = (unkCardPrims_t *)D_80110630;
    for ( i = 0; i < 2; i++ ) {
        ft4 = &D_801BF9A8->unk_0[i];
        SetPolyFT4( ft4 );
        SetSemiTrans( ft4, 0 );
        SetShadeTex( ft4, 1 );
        setUV4( ft4, 0x2B, 7, 0x3C, 7, 0x2B, 0x18, 0x3C, 0x18 );
        setXY4( ft4, 0x14, 0x1C, 0x9C, 0x1C, 0x14, 0xA4, 0x9C, 0xA4 );
        ft4->tpage = GetTPage( 0, 0, 0x180, 0x100 );
        ft4->clut = GetClut( 0x1A0, 0x1E6 );

        ft4 = &D_801BF9A8->unk_50[i];
        SetPolyFT4( ft4 );
        SetSemiTrans( ft4, 0 );
        SetShadeTex( ft4, 1 );
        setUV4( ft4, 0x2B, 7, 0x3C, 7, 0x2B, 0x18, 0x3C, 0x18 );
        setXY4( ft4, 0x14, 0x1C, 0x9C, 0x1C, 0x14, 0xA4, 0x9C, 0xA4 );
        ft4->tpage = GetTPage( 0, 0, 0x180, 0x100 );
        ft4->clut = GetClut( 0x1A0, 0x1E6 );

        tile = &D_801BF9A8->unk_A0[i];
        SetTile( tile );
        setRGB0( tile, 1, 1, 1 );
        setWH( tile, 0x18, 0x18 );

        tile = &D_801BF9A8->unk_450[i];
        SetTile( tile );
        setRGB0( tile, 1, 1, 1 );
        setWH( tile, 0x48, 0x48 );

        for ( j = 0; j < 15; j++ ) {
            tile = &D_801BF9A8->unk_C0[i][j];
            SetTile( tile );
            setWH( tile, 8, 16 );
        }

        tile = &D_801BF9A8->unk_470[i];
        SetTile( tile );
        setRGB0( tile, 200, 0, 0 );
        setWH( tile, 0x18, 4 );

        tile = &D_801BF9A8->unk_490[i];
        SetTile( tile );
        setRGB0( tile, 0, 200, 0 );
        setWH( tile, 0x18, 4 );

        tile = &D_801BF9A8->unk_4B0[i];
        SetTile( tile );
        setRGB0( tile, 0, 0, 200 );
        setWH( tile, 0x18, 4 );

        for ( j = 0; j < 6; j++ ) {
            D_801BF9A8->unk_2D0[i][j].code = 0x48;
            D_801BF9A8->unk_2D0[i][j].tag = 0x07000000;
            D_801BF9A8->unk_2D0[i][j].unk_1C = 0x50005000;
        }
    }
}
#endif

/*
================
func_801B9C80

Adds a double frame around the rectangle x, y, w, h of the panel to ot: the polylines line[0]
(one pixel outside it) and line[1] (two pixels), in r, g, b
================
*/
void func_801B9C80( lineF5_t *line, u_long *ot, unkPanel_t *panel, s32 x, s32 y, s32 w, s32 h,
                    s16 r, s16 g, s16 b )
{
    setRGB0( line, r, g, b );
    line->x0 = line->x3 = line->x4 = D_80134268.unk_8 + ( panel->unk_8.x + x ) - 1;
    line->x1 = line->x2 = D_80134268.unk_8 + ( panel->unk_8.x + x ) + w;
    line->y0 = line->y1 = line->y4 = D_80134268.unk_A + ( panel->unk_8.y + y ) - 1;
    line->y2 = line->y3 = D_80134268.unk_A + ( panel->unk_8.y + y ) + h;
    AddPrim( ot, line );
    line++;
    setRGB0( line, r, g, b );
    line->x0 = line->x3 = line->x4 = D_80134268.unk_8 + ( panel->unk_8.x + x ) - 2;
    line->x1 = line->x2 = D_80134268.unk_8 + ( panel->unk_8.x + x ) + w + 1;
    line->y0 = line->y1 = line->y4 = D_80134268.unk_A + ( panel->unk_8.y + y ) - 2;
    line->y2 = line->y3 = D_80134268.unk_A + ( panel->unk_8.y + y ) + h + 1;
    AddPrim( ot, line );
}

void func_801B9E54(void) {
}
