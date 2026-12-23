// libsnd.c -- libsnd and libspu: sample banks, sequences and voices
//
// Silent until step 5. The banks and sequences are kept, because the game reads tones back and works with their
// numbers; everything that would sound says so once and is logged.
#include <sys/types.h>
#include <libspu.h>
#include <libsnd.h>
#include "port.h"

#define SILENT          "silent until step 5"
#define MAX_BANKS       16
#define MAX_SEQS        32
#define MAX_PROGRAMS    128
#define TONES           16              // a program's
#define VOICES          24

static struct {
    int     open;
    VabHdr  *head;
} banks[MAX_BANKS];

static struct {
    int     open, bank;
    u_long  *data;
} seqs[MAX_SEQS];

/* ===== The system ===== */

void SsInit( void )
{
    Log_Print( LOG_SND, "SsInit()" );
}

void SsStart( void )
{
    Log_Print( LOG_SND, "SsStart()" );
}

void SsEnd( void )
{
    Log_Print( LOG_SND, "SsEnd()" );
}

void SsQuit( void )
{
    Log_Print( LOG_SND, "SsQuit()" );
}

void SsSetTickMode( long mode )
{
    Log_Print( LOG_SND, "SsSetTickMode( %ld )", mode );
}

void SsSetTableSize( char *table, short sequences, short tracks )
{
    Log_Print( LOG_SND, "SsSetTableSize( %p, %d, %d )", table, sequences, tracks );
}

void SsSetMVol( short left, short right )
{
    Log_Print( LOG_SND, "SsSetMVol( %d, %d )", left, right );
}

void SsSetMono( void )
{
    Log_Print( LOG_SND, "SsSetMono()" );
}

void SsSetStereo( void )
{
    Log_Print( LOG_SND, "SsSetStereo()" );
}

void SsSetSerialAttr( char serial, char attribute, char mode )
{
    Log_Print( LOG_SND, "SsSetSerialAttr( %d, %d, %d )", serial, attribute, mode );
}

void SsSetSerialVol( char serial, short left, short right )
{
    Log_Print( LOG_SND, "SsSetSerialVol( %d, %d, %d )", serial, left, right );
}

void SsUtReverbOn( void )
{
    Log_Print( LOG_SND, "SsUtReverbOn()" );
}

short SsUtSetReverbType( short type )
{
    Log_Print( LOG_SND, "SsUtSetReverbType( %d )", type );
    return type;
}

void SsUtSetReverbDepth( short left, short right )
{
    Log_Print( LOG_SND, "SsUtSetReverbDepth( %d, %d )", left, right );
}

long SpuClearReverbWorkArea( long mode )
{
    Log_Print( LOG_SND, "SpuClearReverbWorkArea( %ld )", mode );
    return 0;
}

/* ===== Sample banks ===== */

short SsVabOpenHead( unsigned char *head, short id )
{
    if ( id < 0 ) {
        for ( id = 0; id < MAX_BANKS && banks[id].open; id++ ) {
        }
    }
    if ( id >= MAX_BANKS || ( (VabHdr *)head )->form != 0x56414270 ) {      // "pBAV"
        Log_Always( "SsVabOpenHead( %p ): %s", head, id >= MAX_BANKS ? "no bank free" : "no sample bank" );
        return -1;
    }
    banks[id].open = 1;
    banks[id].head = (VabHdr *)head;
    Log_Print( LOG_SND, "SsVabOpenHead( %p ) = %d: %d programs, %d tones, %d samples", head, id,
               banks[id].head->ps, banks[id].head->ts, banks[id].head->vs );
    return id;
}

short SsVabTransBody( unsigned char *body, short id )
{
    if ( id < 0 || id >= MAX_BANKS || !banks[id].open ) {
        Log_Always( "SsVabTransBody( %p, %d ): bank not open", body, id );
        return -1;
    }
    Log_Print( LOG_SND, "SsVabTransBody( %p, %d )", body, id );
    return id;
}

short SsVabTransCompleted( short immediate )
{
    return 1;
}

void SsVabClose( short id )
{
    Log_Print( LOG_SND, "SsVabClose( %d )", id );
    if ( id >= 0 && id < MAX_BANKS ) {
        banks[id].open = 0;
    }
}

// The bank's header, 128 program headers, then 16 tones for every program that has any.
static VagAtr *FindTone( short id, short program, short tone )
{
    const ProgAtr   *programs;
    int             i, before = 0;

    if ( id < 0 || id >= MAX_BANKS || !banks[id].open || program < 0 || program >= MAX_PROGRAMS || tone < 0
         || tone >= TONES ) {
        return 0;
    }
    programs = (const ProgAtr *)( banks[id].head + 1 );
    for ( i = 0; i < program; i++ ) {
        before += programs[i].tones != 0;
    }
    return (VagAtr *)( programs + MAX_PROGRAMS ) + before * TONES + tone;
}

short SsUtGetVagAtr( short id, short program, short tone, VagAtr *attributes )
{
    const VagAtr *found = FindTone( id, program, tone );

    if ( !found ) {
        Log_Print( LOG_SND, "SsUtGetVagAtr( %d, %d, %d ): no such tone", id, program, tone );
        return -1;
    }
    *attributes = *found;
    return 0;
}

short SsUtSetVagAtr( short id, short program, short tone, VagAtr *attributes )
{
    VagAtr *found = FindTone( id, program, tone );

    if ( !found ) {
        Log_Print( LOG_SND, "SsUtSetVagAtr( %d, %d, %d ): no such tone", id, program, tone );
        return -1;
    }
    *found = *attributes;
    return 0;
}

/* ===== Sequences ===== */

short SsSeqOpen( unsigned long *data, short bank )
{
    int i;

    for ( i = 0; i < MAX_SEQS && seqs[i].open; i++ ) {
    }
    if ( i == MAX_SEQS ) {
        Log_Always( "SsSeqOpen( %p, %d ): no sequence free", data, bank );
        return -1;
    }
    seqs[i].open = 1;
    seqs[i].bank = bank;
    seqs[i].data = data;
    Log_Print( LOG_SND, "SsSeqOpen( %p, %d ) = %d", data, bank, i );
    return i;
}

void SsSeqClose( short seq )
{
    Log_Print( LOG_SND, "SsSeqClose( %d )", seq );
    if ( seq >= 0 && seq < MAX_SEQS ) {
        seqs[seq].open = 0;
    }
}

void SsSeqPlay( short seq, char mode, short times )
{
    Port_Stub( "SsSeqPlay", SILENT );
    Log_Print( LOG_SND, "SsSeqPlay( %d, %d, %d )", seq, mode, times );
}

void SsSeqStop( short seq )
{
    Log_Print( LOG_SND, "SsSeqStop( %d )", seq );
}

void SsSeqSetVol( short seq, short left, short right )
{
    Log_Print( LOG_SND, "SsSeqSetVol( %d, %d, %d )", seq, left, right );
}

/* ===== Voices ===== */

short SsUtKeyOn( short id, short program, short tone, short note, short fine, short left, short right )
{
    static int  next;
    int         voice = next;

    next = ( next + 1 ) % VOICES;
    Port_Stub( "SsUtKeyOn", SILENT );
    Log_Print( LOG_SND, "SsUtKeyOn( %d, %d, %d, note %d, %d, %d ) = %d", id, program, tone, note, left, right, voice );
    return voice;
}

short SsUtKeyOff( short voice, short id, short program, short tone, short note )
{
    Log_Print( LOG_SND, "SsUtKeyOff( %d, %d, %d, %d, %d )", voice, id, program, tone, note );
    return 0;
}

void SsUtAllKeyOff( short mode )
{
    Log_Print( LOG_SND, "SsUtAllKeyOff( %d )", mode );
}
