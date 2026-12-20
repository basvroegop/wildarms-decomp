// 8794.c -- UT0.OVR, (the "SC" magic of a memory-card save header); placeholder unit name (R7)
// Unit boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "ut0/ut0.h"

/*
================
func_801B8794

Saves the game as save D_800D2C40 of card D_800D2C4A, one step per call (D_801BFA1E): erase the
save's old file, create the temporary file, write the header and the save data (30 tries for
each), rename it to the save's name, then copy the save's record into D_801BF408 and its icon to
VRAM
================
*/
void func_801B8794( void )
{
    // RULE-EXCEPTION: R30, i holds erase's answer (state 1), the slot (state 6) and the image's
    // x (state 0x62), as in func_801B5144: retail keeps all three in $s2; split, the answer goes
    // to $v1 and x out of $s2 (one word short each)
    s32 i;
    s32 y;
    u32 ev;

    switch ( D_801BFA1E ) {
    case 0:
        func_801B0A1C();
        D_801BE4B4 = D_800D2C40;
        sprintf( D_801BF34C, D_801BE384, D_800D2C4A * 16 );
        if ( D_800D2C86 == 0 ) {
            sprintf( D_801BF35C, D_801BE380, D_800D2C4A * 16, D_801BE4B4 );
        } else {
            sprintf( D_801BF35C, D_801BE37C, D_800D2C4A * 16, D_801BE4B4 );
        }
        if ( D_801BF408[D_800D2C4A][D_800D2C40].unk_0 == 0 ) {
            D_801BFA1E = 2;
            break;
        }
        func_801B09AC( D_801BF35C, 0 );
        D_801BFA1E++;
        break;
    case 1:
        i = func_801B09AC( D_801BF35C, 1 );
        if ( i == 1 ) {
            D_801BFA1E++;
        } else if ( i == 2 ) {
            D_801BFA1E = 100;
        }
        break;
    case 2:
        D_801BF3B4 = open( D_801BF34C, ( 1 << 16 ) | O_CREAT );
        if ( D_801BF3B4 != -1 ) {
            close( D_801BF3B4 );
        }
        D_801BFA1E++;
        break;
    case 3:
        D_801BF3B4 = open( D_801BF34C, O_WRONLY | O_NOWAIT );
        if ( D_801BF3B4 == -1 ) {
            D_801BFA1E = 100;
        } else {
            D_801BFA10 = 0;
            D_801BFA1E++;
        }
        break;
    case 4:
        memcpy( D_801BE4C0.unk_0, "SC", 2 );
        D_801BE4C0.unk_2 = 0x13;
        D_801BE4C0.unk_3 = 1;
        if ( D_800D2C86 == 0 ) {
            memcpy( D_801BE4C0.unk_4, D_80019978[1], 0x40 );
            func_801B86CC( &D_801BE4C0.unk_4[0x1C], D_801BE4B4 + 1, 0 );
            func_801B86CC( &D_801BE4C0.unk_4[0x26],
                           D_80133DD8.chars[D_80133DD8.party.unk_0[0]].level, 1 );
        } else {
            memcpy( D_801BE4C0.unk_4, D_80019978[2], 0x40 );
            func_801B86CC( &D_801BE4C0.unk_4[0x1C], D_801BE4B4 + 1, 0 );
        }
        memset( D_801BE4C0.unk_44, 0, 0x1C );
        func_800A735C( D_801BE4C0.unk_60, 0x180, 0x168, 16, 1 );
        func_800A735C( D_801BE4C0.unk_80, 0x180, 0x138, 4, 0x30 );
        lseek( D_801BF3B4, 0, SEEK_SET );
        while ( write( D_801BF3B4, &D_801BE4C0, 0x200 ) != 0 ) {
        }
        D_801BFA1E++;
        break;
    case 5:
        ev = func_801B5818();
        if ( ev ) {
            if ( ev & 1 ) {
                D_801BFA1E++;
            } else if ( ++D_801BFA10 < 30 ) {
                D_801BFA1E = 4;
            } else {
                close( D_801BF3B4 );
                D_801BFA1E = 100;
            }
        }
        break;
    case 6:
        D_800D3000 = D_80110630;
        SAVE_DATA->unk_220.unk_0 = 1;
        SAVE_DATA->unk_220.unk_18[0] = D_80133DD8.party.unk_0[0];
        SAVE_DATA->unk_220.unk_18[1] = D_80133DD8.party.unk_0[1];
        SAVE_DATA->unk_220.unk_18[2] = D_80133DD8.party.unk_0[2];
        for ( i = 0; i < 3; i++ ) {
            if ( D_80133DD8.party.unk_0[i] != -1 ) {
                SAVE_DATA->unk_220.unk_24[i] = D_80133DD8.chars[D_80133DD8.party.unk_0[i]].level;
            } else {
                SAVE_DATA->unk_220.unk_24[i] = 0;
            }
        }
        SAVE_DATA->unk_220.unk_2 = D_80133DD8.playTime / 3600 % 60;
        SAVE_DATA->unk_220.unk_3 = D_80133DD8.playTime / 216000;
        SAVE_DATA->unk_220.unk_16 = D_80133DD8.unk_6;
        SAVE_DATA->unk_220.unk_2C = D_8010DFB8.unk_0[19].n;
        memset( SAVE_DATA->unk_220.unk_4, 0, 0x12 );
        memcpy( SAVE_DATA->unk_220.unk_4, D_80011ABC[D_80133DD8.party.unk_0[0]],
                strlen( D_80011ABC[D_80133DD8.party.unk_0[0]] ) );
        func_800A735C( SAVE_DATA->unk_0, 0x382, 0x108, 8, 32 );
        func_800A735C( SAVE_DATA->unk_200, 0x3D0, 0x100, 16, 1 );
        for ( i = 0; i < 6; i++ ) {
            func_800A735C( SAVE_DATA->unk_250[i], 0x380 + i * 4, 0x128, 4, 16 );
            func_800A735C( SAVE_DATA->unk_C50[i], 0x3D0, 0x102 + i, 16, 1 );
        }
        for ( i = 6; i < 20; i++ ) {
            func_800A735C( SAVE_DATA->unk_250[i], 0x380 + ( i - 6 ) * 4, 0x140, 4, 16 );
            func_800A735C( SAVE_DATA->unk_C50[i], 0x3E0, 0x100 + ( i - 6 ), 16, 1 );
        }
        memcpy( SAVE_DATA->unk_ED0, D_80011ABC, 0x44 );
        memcpy( SAVE_DATA->unk_F14, D_80016524[0], 0x580 );
        memcpy( SAVE_DATA->unk_1494, D_80015DD0[7], 0x16 );
        memcpy( SAVE_DATA->unk_14AC, &D_80133DD8, 0x47C );
        memcpy( SAVE_DATA->unk_1928, &D_80134268, 0x10 );
        memcpy( SAVE_DATA->unk_1938, D_80104570, 0xA0 );
        memcpy( SAVE_DATA->unk_19D8, &D_8010DFB8, 0x200 );
        memcpy( SAVE_DATA->unk_1BD8, D_800C7654, 0xA0 );
        memcpy( SAVE_DATA->unk_1C78, D_80019A98, 0x5A );
        memset( SAVE_DATA->unk_1CD2, 0, 0x12C );
        D_801BFA10 = 0;
        D_801BFA1E++;
        break;
    case 7:
        lseek( D_801BF3B4, 0x200, SEEK_SET );
        while ( write( D_801BF3B4, D_800D3000, 0x1E00 ) != 0 ) {
        }
        D_801BFA1E++;
        break;
    case 8:
        ev = func_801B5818();
        if ( ev ) {
            if ( ev & 1 ) {
                D_801BFA1E = 0x61;
            } else if ( ++D_801BFA10 < 30 ) {
                D_801BFA1E = 7;
            } else {
                close( D_801BF3B4 );
                D_801BFA1E = 100;
            }
        }
        break;
    case 0x61:
        close( D_801BF3B4 );
        D_801BFA10 = 0;
        D_801BFA1E++;
        break;
    case 0x62:
        if ( rename( D_801BF34C, D_801BF35C ) == 1 ) {
            D_801BFA1E++;
            // memcpy, not an assignment: retail adds the flat index (card * 15 + save) * 0x30 to
            // the base; a struct assignment adds card * 0x2D0 to it first
            memcpy( &D_801BF408[D_800D2C4A][D_800D2C40], &SAVE_DATA->unk_220,
                    sizeof( unkCardSave_t ) );
            i = 0x140 + D_800D2C40 % 8 * 8;
            y = 0x180 + D_800D2C4A * 64 + D_800D2C40 / 8 * 32;
            func_800A7318( SAVE_DATA->unk_0, i, y, 8, 32 );
            func_800A7318( SAVE_DATA->unk_200, 0x180 + D_800D2C4A * 16, 0x1E6 + D_800D2C40, 16, 1 );
            func_801B8430();
        } else if ( ++D_801BFA10 >= 31 ) {
            D_801BFA1E = 100;
        }
        break;
    case 0x63:
        D_801BFA02 = 2;
        D_801BFA1C = 0;
        break;
    case 100:
        Menu_DrawText( (u8 *)D_800195B0[14], 0xC0, 0x1F4, 15, 0, D_800D2558 | 0x300 );
        D_801BFA1E++;
        break;
    }
}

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
        Menu_DrawText( (u8 *)D_800195B0[15], 0xC0, 0x1F4, 15, 0, D_800D2558 | 0x300 );
        D_801BFA1E++;
        break;
    }
}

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
            setLineF5( &D_801BF9A8->unk_2D0[i][j] );
        }
    }
}

/*
================
func_801B9C80

Adds a double frame around the rectangle x, y, w, h of the panel to ot: the polylines line[0]
(one pixel outside it) and line[1] (two pixels), in r, g, b
================
*/
void func_801B9C80( lineF5_t *line, u_long *ot, menuPanel_t *panel, s32 x, s32 y, s32 w, s32 h,
                    s16 r, s16 g, s16 b )
{
    setRGB0( line, r, g, b );
    line->x0 = line->x3 = line->x4 = D_80134268.screenX + ( panel->rect.x + x ) - 1;
    line->x1 = line->x2 = D_80134268.screenX + ( panel->rect.x + x ) + w;
    line->y0 = line->y1 = line->y4 = D_80134268.screenY + ( panel->rect.y + y ) - 1;
    line->y2 = line->y3 = D_80134268.screenY + ( panel->rect.y + y ) + h;
    AddPrim( ot, line );
    line++;
    setRGB0( line, r, g, b );
    line->x0 = line->x3 = line->x4 = D_80134268.screenX + ( panel->rect.x + x ) - 2;
    line->x1 = line->x2 = D_80134268.screenX + ( panel->rect.x + x ) + w + 1;
    line->y0 = line->y1 = line->y4 = D_80134268.screenY + ( panel->rect.y + y ) - 2;
    line->y2 = line->y3 = D_80134268.screenY + ( panel->rect.y + y ) + h + 1;
    AddPrim( ot, line );
}

void func_801B9E54(void) {
}
