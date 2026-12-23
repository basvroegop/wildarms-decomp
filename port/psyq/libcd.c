// libcd.c -- libcd: files, sectors and the position of the streamed music
//
// Every command is done when the call returns. A read with a ready callback (Cd_Read) hands over its sectors at once,
// inside CdControl: the callback runs until it takes no more sectors. So the game's loops that only look at a variable
// the callback counts down (Cd_Wait, Cd_SectorsLeft) end, without a real interrupt.
#include <sys/types.h>
#include <libcd.h>
#include "port.h"
#include "interrupt.h"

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

static int      streaming;              // CdRead2: the disc plays by itself
static int      streamStart, streamLine;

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

int CdInit( void )
{
    Log_Print( LOG_CD, "CdInit()" );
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

// where the disc is now: it moves by itself while it plays a stream, at double speed
static int CurrentSector( void )
{
    if ( !streaming ) {
        return seekSector;
    }
    // 150 sectors a second, 262.5 lines 59.94 times a second
    return streamStart + ( Clock_Lines() - streamLine ) / ( LINES_PER_FRAME * 60 / ( 2 * SECTORS_PER_SECOND ) );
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
        streaming = 0;
        seekSector = CdPosToInt( (CdlLOC *)param );
        break;
    case CdlSetmode:
        Log_Print( LOG_CD, "CdlSetmode 0x%02X", param[0] );
        break;
    case CdlSetfilter:
        Log_Print( LOG_CD, "CdlSetfilter file %d, channel %d", param[0], param[1] );
        break;
    case CdlPause:
    case CdlStop:
        Log_Print( LOG_CD, "%s", com == CdlPause ? "CdlPause" : "CdlStop" );
        seekSector = CurrentSector();
        streaming = 0;
        break;
    case CdlMute:
    case CdlDemute:
        break;
    case CdlReadN:
        streaming = 0;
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

// Music from the disc: the position moves, so the game sees it start, loop and end; the sound itself is step 5.
int CdRead2( long mode )
{
    int         start;
    const char  *file = Disc_FileAt( seekSector, &start );

    if ( mode & CdlModeStream ) {
        Port_Stop( "CdRead2: films are step 6" );
    }
    Port_Stub( "CdRead2", "streamed music is silent until step 5" );
    Log_Print( LOG_CD, "CdRead2( 0x%lX ): plays %s + 0x%X", mode, file, ( seekSector - start ) * SECTOR_BYTES );
    streaming = 1;
    streamStart = seekSector;
    streamLine = Clock_Lines();
    return 1;
}
