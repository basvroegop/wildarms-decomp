// musiclist.c -- goes through all of the game's music: the tunes that every map brings, the ones for the battles, and the tracks of the disc
//
// For --list-music (port/sys/musiclist.c, which names the pieces and writes them down). The game itself does not run then. This loads the
// files with the sound banks and the tunes to where the game has them, map after map, and calls the game's own sound driver
// (src/main/snd_driver.c) for each piece, so that it sounds as in the game.
//
// Where a piece is heard: a map brings only tunes that it plays, so that is told by which maps have it. A track of the disc is asked for by a
// script, with the commands Music, Sound and Encounter, so the scripts are looked through.
#include "common.h"
#include "main/main.h"
#include <libsnd.h>
#include "../include/mapview.h"
#include "../include/musiclist.h"
#include "mapscript.h"

extern int  sprintf( char *buffer, const char *format, ... );

#define COMMON_FILE     "\\SYS\\PC0.BIN;1"
#define COMMON_AT       0x6000                      // the heads of the common sound banks, and behind them the tunes
#define COMMON_BYTES    0x6C00                      // up to the buffer for the tune that plays
#define BODIES_FILE     "\\SYS\\SY0.BIN;1"
#define BODIES_AT       0xB000
#define MAPS_FILE       "\\BIN\\CDSTG.BIN;1"
#define MAPS            128
#define MAP_BYTES       0x91000

#define MAP_TABLE_COUNT 18                          // that Fld_LoadMapData takes up

enum { OP_ENCOUNTER = 0x15, OP_SOUND = 0x21, OP_MUSIC = 0x22 };

#define MUSIC_TRACKS    17                          // of the table for the music
#define VOICE_TRACKS    70                          // and of the other one
#define TITLE_TRACK     1
#define TRACKS          ( MUSIC_TRACKS + VOICE_TRACKS )

static u32 trackMaps[TRACKS][MAPS / 32];

/* ===== The scripts ===== */

static s32 NoteTrack( s32 op, u8 *operands, void *map )
{
    s32 number, id;

    if ( op != OP_MUSIC && op != OP_SOUND && op != OP_ENCOUNTER ) {
        return 0;
    }
    operands += op == OP_ENCOUNTER ? 4 : 0;
    id = operands[0] | operands[1] << 8 | operands[2] << 16;
    number = id & SND_INDEX;
    if ( id == 0xFFFFFF || !( id & SND_XA ) || number >= ( op == OP_SOUND ? VOICE_TRACKS : MUSIC_TRACKS ) ) {
        return 0;
    }
    number += op == OP_SOUND ? MUSIC_TRACKS : 0;
    trackMaps[number][*(s32 *)map / 32] |= 1u << *(s32 *)map % 32;
    return 0;
}

static void LookThroughScripts( s32 map )
{
    static const s32    tables[] = { MAP_KIND_SCRIPTS, MAP_RECT_SCRIPTS, MAP_SCRIPTS };
    s32                 i, k;

    for ( i = 0; i < 3; i++ ) {
        const u16   *scripts = Script_Table( tables[i] );
        s32         count = scripts != NULL ? Script_CountTable( tables[i], sizeof( *scripts ), 512 ) : 0;

        for ( k = 0; k < count; k++ ) {
            if ( scripts[k] >= 2 ) {
                Script_Look( scripts[k], NoteTrack, &map );
            }
        }
    }
}

/* ===== The tunes ===== */

static void NameMap( s32 map, char *to )
{
    const char *name = MapView_PlaceName( map );

    sprintf( to, *name ? "%d %s" : "%d", map, name );
}

// Tune number of the map or of the common ones, whose data begin with a word for each sound bank and each tune, after the banks'.
static void AddTune( s32 id, u8 *packed, const char *where )
{
    Sys_LzExpand( (s32 *)packed, Sys_GetResource( -12 ), 0 );
    if ( MusicList_AddTune( Sys_GetResource( -12 ), where ) ) {
        MusicList_Quiet();
        Snd_SetTrack( &sndTracks[0], id | TRACKF_LOADED << 16 );
        Snd_StartTrack( &sndTracks[0], 0 );
        if ( id == 0 ) {                            // as Snd_StartTrack does it where it unpacks the tune itself
            SsUtSetReverbDepth( 0x20, 0x20 );
        }
        Snd_SetTrackVolume( &sndTracks[0], SND_VOL_MAX, SND_VOL_MAX );
        MusicList_Record();
        Snd_StopTrack( &sndTracks[0], id );
    }
}

static void AddCommon( void )
{
    static const char *const    where[] = { "battles", "when all have fallen", "when a battle is won", "running from a battle" };
    s32                         *offsets, i;

    if ( !MusicList_Load( COMMON_FILE, COMMON_AT, vabHeadBuffer, COMMON_BYTES )
         || !MusicList_Load( BODIES_FILE, BODIES_AT, vabBodyBuffer, MAP_BYTES ) ) {
        return;
    }
    sndFlags = SNDF_SE | SNDF_BGM;
    Snd_Init();
    Snd_OpenVabs();
    Snd_InitTables();
    offsets = Sys_GetResource( -8 );
    for ( i = 0; i < seqCount; i++ ) {
        AddTune( i, (u8 *)offsets + offsets[vabCount + i] + 0x30, i < 4 ? where[i] : "" );
    }
}

// 0: there is none (entry 25)
static s32 LoadMap( s32 map )
{
    const u32   *tables = (u32 *)( mapDataBuffer + MAP_TABLES );
    s32         i;

    if ( MusicList_Load( MAPS_FILE, map * MAP_BYTES, mapDataBuffer, MAP_BYTES ) != MAP_BYTES || !tables[MAP_HEADER] ) {
        return 0;
    }
    for ( i = 0; i < MAP_TABLE_COUNT; i++ ) {
        if ( tables[i] && ( tables[i] < MAP_ADDRESS || tables[i] >= MAP_ADDRESS + MAP_BYTES ) ) {
            return 0;
        }
    }
    return 1;
}

static void AddMap( s32 map, s32 withSound )
{
    char    where[80];
    s32     banks, i;

    if ( !LoadMap( map ) ) {
        return;
    }
    Fld_LoadMapData();
    LookThroughScripts( map );
    if ( fldMap.soundBanks == NULL || !( *fldMap.soundBanks & 0x80 ) ) {
        return;
    }
    banks = ( *fldMap.soundBanks & 1 ) + ( *fldMap.soundBanks >> 1 & 1 );
    if ( withSound ) {
        Snd_OpenMapVabs();
    }
    NameMap( map, where );
    for ( i = 0; i < SND_SEQS && ( (s32 *)mapSoundOffsets )[banks + i] != -1; i++ ) {
        AddTune( SND_MAP | i, (u8 *)mapSoundData + ( (s32 *)mapSoundOffsets )[banks + i], where );
    }
    if ( withSound ) {
        Snd_CloseMapVabs();
    }
}

/* ===== The disc's tracks ===== */

static void AddTrack( s32 number, const char *where )
{
    s32             isVoice = number >= MUSIC_TRACKS;
    const sndXa_t   *xa = isVoice ? &xaTracksAlt[number - MUSIC_TRACKS] : &xaTracks[number];

    MusicList_AddTrack( (const char *)&streamLocs[xa->file], xa->chan, xa->length, xa->loop, isVoice, where );
}

static void AddTracks( void )
{
    char    where[80];
    s32     i, map, count;

    for ( i = 0; i < TRACKS; i++ ) {
        for ( map = 0, count = 0; map < MAPS; map++ ) {
            if ( trackMaps[i][map / 32] >> map % 32 & 1 ) {
                NameMap( map, where );
                AddTrack( i, where );
                count++;
            }
        }
        if ( count == 0 ) {
            AddTrack( i, i == TITLE_TRACK ? "the title" : "" );
        }
    }
}

void MusicList_Gather( int withSound )
{
    s32 map;

    AddCommon();
    for ( map = 0; map < MAPS; map++ ) {
        AddMap( map, withSound );
    }
    streamLocs = &fileLocs[FILE_STREAM];            // as Cd_InitFiles has it
    AddTracks();
}
