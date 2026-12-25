// libcd.c -- libcd: files, sectors and the position of the streamed music
//
// Every command is done when the call returns. A read with a ready callback (Cd_Read) hands over its sectors at once,
// inside CdControl: the callback runs until it takes no more sectors. So the game's loops that only look at a variable
// the callback counts down (Cd_Wait, Cd_SectorsLeft) end, without a real interrupt.
#include <sys/types.h>
#include <libcd.h>
#include "port.h"
#include "interrupt.h"
#include "film.h"
#include "state.h"

#define PREGAP              150         // sectors before sector 0 (two seconds)
#define SECTORS_PER_SECOND  75

static int      seekSector;             // where the next read starts
static CdlCB    readyCallback;
static u_char   lastResult[8];

static union {
    u_long  words[SECTOR_BYTES / 4];
    u_char  bytes[SECTOR_BYTES];
} sector;
static int      sectorAt;               // bytes CdGetSector took from it

static int      filterFile, filterChannel;      // CdlSetfilter: which sectors of a stream sound

static int ToBcd( int n )
{
    return n / 10 << 4 | n % 10;
}

static int FromBcd( int n )
{
    return ( n >> 4 ) * 10 + ( n & 0xF );
}

CdlLOC *CdIntToPos( int i, CdlLOC *p )
{
    i += PREGAP;
    p->minute = ToBcd( i / SECTORS_PER_SECOND / 60 );
    p->second = ToBcd( i / SECTORS_PER_SECOND % 60 );
    p->sector = ToBcd( i % SECTORS_PER_SECOND );
    return p;
}

int CdPosToInt( CdlLOC *p )
{
    return ( FromBcd( p->minute ) * 60 + FromBcd( p->second ) ) * SECTORS_PER_SECOND + FromBcd( p->sector ) - PREGAP;
}

static void StopPlaying( void )
{
    Film_Stop();
    Stream_Stop();
}

// The drive is reset: a program that starts finds it standing still.
int CdInit( void )
{
    Log_Print( LOG_CD, "CdInit()" );
    StopPlaying();
    return 1;
}

void CdFlush( void )
{
    Log_Print( LOG_CD, "CdFlush()" );
}

CdlFILE *CdSearchFile( CdlFILE *file, char *name )
{
    int     at, size, i;
    char    *base = name;

    if ( !Disc_FindFile( name, &at, &size ) ) {
        Log_Print( LOG_CD, "CdSearchFile( \"%s\" ): not there", name );
        return 0;
    }
    CdIntToPos( at, &file->pos );
    file->size = size;
    for ( i = 0; name[i]; i++ ) {
        if ( name[i] == '\\' ) {
            base = &name[i + 1];
        }
    }
    for ( i = 0; i < 15 && base[i]; i++ ) {
        file->name[i] = base[i];
    }
    file->name[i] = 0;
    Log_Print( LOG_CD, "CdSearchFile( \"%s\" ): sector %d, %d bytes", name, at, size );
    return file;
}

CdlCB CdReadyCallback( CdlCB func )
{
    CdlCB before = readyCallback;

    readyCallback = func;
    return before;
}

// No sector is handed over by the DMA here, so there is nothing to tell its callback.
void *CdDataCallback( void (*func)() )
{
    return 0;
}

// where the disc is now: it moves by itself while it plays a stream
static int CurrentSector( void )
{
    int at = Stream_Sector();

    return at < 0 ? seekSector : at;
}

static void LogRead( int first, int count )
{
    int         start;
    const char  *file = Disc_FileAt( first, &start );

    Log_Print( LOG_CD, "read %d sectors: %s + 0x%X", count, file, ( first - start ) * SECTOR_BYTES );
}

static void DeliverSectors( void )
{
    int first = seekSector;

    if ( !readyCallback ) {
        Port_Stop( "CdlReadN without a ready callback" );
    }
    lastResult[0] = CdlStatStandby | CdlStatRead;
    do {
        Disc_ReadSector( seekSector++, sector.bytes );
        sectorAt = 0;
        readyCallback( CdlDataReady, lastResult );
    } while ( sectorAt != 0 );
    seekSector--;                       // the last one was not taken
    LogRead( first, seekSector - first );
}

static int Command( u_char com, u_char *param )
{
    int i;

    Interrupt_Deliver();
    for ( i = 0; i < 8; i++ ) {
        lastResult[i] = 0;
    }
    lastResult[0] = CdlStatStandby;
    switch ( com ) {
    case CdlNop:
        break;
    case CdlSetloc:
    case CdlSeekL:
    case CdlSeekP:
        StopPlaying();
        seekSector = CdPosToInt( (CdlLOC *)param );
        break;
    case CdlSetmode:
        Log_Print( LOG_CD, "CdlSetmode 0x%02X", param[0] );
        break;
    case CdlSetfilter:
        Log_Print( LOG_CD, "CdlSetfilter file %d, channel %d", param[0], param[1] );
        filterFile = param[0];
        filterChannel = param[1];
        break;
    case CdlPause:
    case CdlStop:
        Log_Print( LOG_CD, "%s", com == CdlPause ? "CdlPause" : "CdlStop" );
        seekSector = CurrentSector();
        StopPlaying();
        break;
    case CdlMute:
    case CdlDemute:
        break;
    case CdlReadN:
        StopPlaying();
        DeliverSectors();
        break;
    case CdlGetlocP: {
        // track, index, the place in the track (it starts at 0:00:00), the place on the disc
        CdlLOC  place;
        int     now = CurrentSector();

        lastResult[0] = lastResult[1] = 1;
        CdIntToPos( now - PREGAP, &place );
        lastResult[2] = place.minute;
        lastResult[3] = place.second;
        lastResult[4] = place.sector;
        CdIntToPos( now, &place );
        lastResult[5] = place.minute;
        lastResult[6] = place.second;
        lastResult[7] = place.sector;
        break;
    }
    default:
        Port_Stop( "CdControl: command 0x%02X is not written yet", com );
    }
    return 1;
}

int CdControl( u_char com, u_char *param, u_char *result )
{
    int i, ok = Command( com, param );

    for ( i = 0; result && i < 8; i++ ) {
        result[i] = lastResult[i];
    }
    return ok;
}

int CdControlB( u_char com, u_char *param, u_char *result )
{
    return CdControl( com, param, result );
}

int CdControlF( u_char com, u_char *param )
{
    return Command( com, param );
}

int CdSync( int mode, u_char *result )
{
    int i;

    Interrupt_Deliver();
    for ( i = 0; result && i < 8; i++ ) {
        result[i] = lastResult[i];
    }
    return CdlComplete;
}

int CdGetSector( void *madr, int size )
{
    u_long  *to = madr;
    int     i;

    if ( sectorAt + size * 4 > SECTOR_BYTES ) {
        Port_Stop( "CdGetSector: %d bytes after %d of a sector", size * 4, sectorAt );
    }
    for ( i = 0; i < size; i++ ) {
        to[i] = sector.words[sectorAt / 4 + i];
    }
    sectorAt += size * 4;
    return 1;
}

// Music or a film from the disc: from here on it plays by itself (port/sys/stream.c), until another command.
int CdRead2( long mode )
{
    int         start;
    const char  *file = Disc_FileAt( seekSector, &start );

    Log_Print( LOG_CD, "CdRead2( 0x%lX ): plays %s + 0x%X", mode, file, ( seekSector - start ) * SECTOR_BYTES );
    if ( mode & CdlModeRT ) {
        Stream_SetFilter( ( mode & CdlModeSF ) != 0, filterFile, filterChannel );
        if ( mode & CdlModeStream ) {
            Film_Start( seekSector );
        }
        Stream_Start( seekSector, mode & CdlModeSpeed ? 2 * SECTORS_PER_SECOND : SECTORS_PER_SECOND );
    }
    return 1;
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, seekSector, lastResult, filterFile, filterChannel );
STATE_OUT( "a read is over when CdControl returns", sector, sectorAt );
STATE_CONSOLE( 1, readyCallback );
