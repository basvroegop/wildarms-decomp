// libsnd.c -- libsnd and libspu: the system, sample banks and voices (sequences: sequence.c)
//
// The volumes, pitches and the choice of a voice follow the library's own arithmetic to the last bit, and so do its odd
// corners; port/tests/sound.py compares the chip's registers with what the original code writes. As in the library
// nothing sounds at once: a change waits in `next` and `changed` until the tick of the sound's clock (port/sys/sound.c).
//
// The banks' headers stay where the game loaded them, in its own memory: it reads tones back from there and changes them.
#include <sys/types.h>
#include <libspu.h>
#include <libsnd.h>
#include "port.h"
#include "voices.h"
#include "tables.h"
#include "state.h"

#define MAX_BANKS           16
#define TONES               16              // a program's
#define MOST_PROGRAMS       128
#define NO_SAMPLE           0xFF            // in a voice; as a tone's sample it would mean noise
#define AGE_AT_FIRST        24
#define SAMPLE_UNIT         8               // bytes in the chip's addresses

/* ===== The library's memory on the chip ===== */

#define HEAP_START          0x1010          // before it the library keeps a silent sample, for voices that rest
#define SILENCE             0x1000
#define MAX_BLOCKS          32

static struct {
    int start, size;
} blocks[MAX_BLOCKS];                       // in use, in order
static int  blockCount;

// The first gap that is large enough.
static int Allocate( int size )
{
    int i, k, at = HEAP_START;

    size = ( size + SAMPLE_UNIT - 1 ) / SAMPLE_UNIT * SAMPLE_UNIT;
    for ( i = 0; i < blockCount && blocks[i].start - at < size; i++ ) {
        at = blocks[i].start + blocks[i].size;
    }
    if ( blockCount == MAX_BLOCKS || at + size > SPU_RAM_BYTES ) {
        return -1;
    }
    for ( k = blockCount++; k > i; k-- ) {
        blocks[k] = blocks[k - 1];
    }
    blocks[i].start = at;
    blocks[i].size = size;
    return at;
}

static void Free( int start )
{
    int i;

    for ( i = 0; i < blockCount && blocks[i].start != start; i++ ) {
    }
    if ( i < blockCount ) {
        for ( blockCount--; i < blockCount; i++ ) {
            blocks[i] = blocks[i + 1];
        }
    }
}

// whether samples lie in the memory from there on
static int IsUsedFrom( int start )
{
    return blockCount && blocks[blockCount - 1].start + blocks[blockCount - 1].size > start;
}

/* ===== The system ===== */

static int      tickMode = -1;
static int      isTicking;                  // between SsStart and SsEnd
static int      mono;

static void SetControl( int bits, int on )
{
    int control = Spu_Get( SPU_CONTROL );

    Spu_Set( SPU_CONTROL, on ? control | bits : control & ~bits );
}

void SsSetTickMode( long mode )
{
    Log_Print( LOG_SND, "SsSetTickMode( %ld )", mode );
    if ( mode != SS_TICK60 ) {
        Port_Stop( "SsSetTickMode( %ld ) is not written: the game uses SS_TICK60", mode );
    }
    tickMode = mode;
}

void SsEnd( void )
{
    Log_Print( LOG_SND, "SsEnd()" );
    Sound_Lock();
    isTicking = 0;
    Sound_SetTick( 0 );
    Sound_Unlock();
}

void SsQuit( void )
{
    Log_Print( LOG_SND, "SsQuit()" );
}

void SsSetMVol( short left, short right )
{
    Log_Print( LOG_SND, "SsSetMVol( %d, %d )", left, right );
    Sound_Lock();
    Spu_Set( SPU_MAIN_LEFT, left * 0x81 );
    Spu_Set( SPU_MAIN_RIGHT, right * 0x81 );
    Sound_Unlock();
}

void SsSetMono( void )
{
    Log_Print( LOG_SND, "SsSetMono()" );
    mono = 1;
}

void SsSetStereo( void )
{
    Log_Print( LOG_SND, "SsSetStereo()" );
    mono = 0;
}

int Voice_IsMono( void )
{
    return mono;
}

// The first "serial" input of the chip is the disc.
void SsSetSerialAttr( char serial, char attribute, char mode )
{
    Log_Print( LOG_SND, "SsSetSerialAttr( %d, %d, %d )", serial, attribute, mode );
    if ( serial == SS_SERIAL_A ) {
        Sound_Lock();
        SetControl( attribute == SS_MIX ? SPU_STREAM_ON : SPU_STREAM_ECHO, mode );
        Sound_Unlock();
    }
}

void SsSetSerialVol( char serial, short left, short right )
{
    Log_Print( LOG_SND, "SsSetSerialVol( %d, %d, %d )", serial, left, right );
    if ( serial == SS_SERIAL_A ) {
        Sound_Lock();
        Spu_Set( SPU_STREAM_LEFT, ( left > VOLUME_MOST ? VOLUME_MOST : left ) * 0x102 );
        Spu_Set( SPU_STREAM_RIGHT, ( right > VOLUME_MOST ? VOLUME_MOST : right ) * 0x102 );
        Sound_Unlock();
    }
}

/* ===== Echo ===== */

// The library's tables of the kinds of echo, read from the game's program on the disc.
#define GAME_PROGRAM        "\\EXE\\WILDARMS.EXE;1"
#define GAME_PROGRAM_AT     0x80011420
#define ECHO_STARTS         0x800D2248      // long[ECHO_KINDS], in the chip's units
#define ECHO_SHAPES         0x800D2298      // echoShape_t[ECHO_KINDS]
#define ECHO_KINDS          10

typedef struct {
    long    mask;                           // which registers count: 0, all
    u_short regs[32];                       // from SPU_ECHO_SHAPE on
} echoShape_t;

static u_long       echoStarts[ECHO_KINDS];
static echoShape_t  echoShapes[ECHO_KINDS];

static void ReadProgram( unsigned addr, void *to, int size )
{
    static u_char   data[SECTOR_BYTES];
    STATE_OUT( "used at once", data );
    u_char          *bytes = to;
    int             sector, fileSize, at = addr - GAME_PROGRAM_AT + SECTOR_BYTES, i, loaded = -1;

    if ( !Disc_FindFile( GAME_PROGRAM, &sector, &fileSize ) || at + size > fileSize ) {
        Port_Stop( "no %s on the disc for the kinds of echo", GAME_PROGRAM );
    }
    for ( i = 0; i < size; i++, at++ ) {
        if ( at / SECTOR_BYTES != loaded ) {
            loaded = at / SECTOR_BYTES;
            Disc_ReadSector( sector + loaded, data );
        }
        bytes[i] = data[at % SECTOR_BYTES];
    }
}

static int IsEchoKind( int kind )
{
    if ( echoStarts[0] == 0 ) {
        ReadProgram( ECHO_STARTS, echoStarts, sizeof( echoStarts ) );
        ReadProgram( ECHO_SHAPES, echoShapes, sizeof( echoShapes ) );
    }
    return kind >= 0 && kind < ECHO_KINDS && !IsUsedFrom( echoStarts[kind] * SAMPLE_UNIT );
}

// The echo keeps silent until its depth is set again.
short SsUtSetReverbType( short type )
{
    int i;

    Log_Print( LOG_SND, "SsUtSetReverbType( %d )", type );
    if ( !IsEchoKind( type ) ) {
        Log_Print( LOG_SND, "no such echo, or samples are in its way" );
        return -1;
    }
    Sound_Lock();
    Spu_Set( SPU_ECHO_LEFT, 0 );
    Spu_Set( SPU_ECHO_RIGHT, 0 );
    for ( i = 0; i < 32; i++ ) {
        Spu_Set( SPU_ECHO_SHAPE + i * 2, echoShapes[type].regs[i] );
    }
    Spu_Set( SPU_ECHO_START, echoStarts[type] );
    Sound_Unlock();
    return type;
}

void SsUtReverbOn( void )
{
    Log_Print( LOG_SND, "SsUtReverbOn()" );
    Sound_Lock();
    SetControl( SPU_ECHO_ON, !IsUsedFrom( Spu_Get( SPU_ECHO_START ) * SAMPLE_UNIT ) );
    Sound_Unlock();
}

void Voice_SetEchoDepth( int left, int right )
{
    Spu_Set( SPU_ECHO_LEFT, left * 0x7FFF / VOLUME_MOST );
    Spu_Set( SPU_ECHO_RIGHT, right * 0x7FFF / VOLUME_MOST );
}

void SsUtSetReverbDepth( short left, short right )
{
    Log_Print( LOG_SND, "SsUtSetReverbDepth( %d, %d )", left, right );
    Sound_Lock();
    Voice_SetEchoDepth( left, right );
    Sound_Unlock();
}

long SpuClearReverbWorkArea( long mode )
{
    Log_Print( LOG_SND, "SpuClearReverbWorkArea( %ld )", mode );
    if ( !IsEchoKind( mode ) ) {
        return -1;
    }
    Sound_Lock();
    Spu_Write( echoStarts[mode] * SAMPLE_UNIT, 0, SPU_RAM_BYTES - echoStarts[mode] * SAMPLE_UNIT );
    Sound_Unlock();
    return 0;
}

/* ===== Sample banks ===== */

typedef enum { BANK_CLOSED, BANK_READY, BANK_HEAD } bankState_t;

static struct {
    bankState_t state;
    VabHdr      *head;
    ProgAtr     *programs;
    VagAtr      *tones;                     // TONES for every program that has any
    int         programCount;
    int         samples, size;              // where they are on the chip
} banks[MAX_BANKS];

// What the library writes into a bank's program headers when it opens it. The samples' places stand there two to a
// program, whatever program uses them.
typedef struct {
    u_long  index;                          // the programs with tones before this one
    u_short starts[2];                      // of samples 2 n + 1 and 2 n + 2, in the chip's units
} programExtra_t;

static programExtra_t *Extra( ProgAtr *program )
{
    return (programExtra_t *)&program->reserved1;
}

short SsVabOpenHead( unsigned char *address, short id )
{
    VabHdr          *head = (VabHdr *)address;
    ProgAtr         *programs = (ProgAtr *)( head + 1 );
    const u_short   *sizes;
    int             i, unit, total = 0, used = 0, programCount;

    if ( id < 0 ) {
        for ( id = 0; id < MAX_BANKS && banks[id].state != BANK_CLOSED; id++ ) {
        }
    }
    if ( id >= MAX_BANKS || banks[id].state != BANK_CLOSED || !Mem_IsRam( head, sizeof( *head ) )
         || (u_long)head->form >> 8 != 0x564142 ) {                         // "VAB"
        Log_Always( "SsVabOpenHead( %p ): %s", address, id >= MAX_BANKS ? "no bank free" : "no sample bank" );
        return -1;
    }
    programCount = ( head->form & 0xFF ) == 'p' && head->ver >= 5 ? MOST_PROGRAMS : MOST_PROGRAMS / 2;
    unit = head->ver >= 5 ? 8 : 4;
    sizes = (u_short *)( (VagAtr *)( programs + programCount ) + head->ps * TONES );
    if ( head->ps > programCount || head->vs > 255 || !Mem_IsRam( head, (u_char *)( sizes + 256 ) - address ) ) {
        Log_Always( "SsVabOpenHead( %p ): a wrong header", address );
        return -1;
    }
    for ( i = 0; i <= head->vs; i++ ) {
        total += sizes[i] * unit;
    }
    for ( i = 0; i < programCount; i++ ) {
        Extra( &programs[i] )->index = used;
        used += programs[i].tones != 0;
    }
    Sound_Lock();
    banks[id].samples = Allocate( total );
    Sound_Unlock();
    if ( banks[id].samples < 0 ) {
        Log_Always( "SsVabOpenHead( %p ): no room for 0x%X bytes of samples", address, total );
        return -1;
    }
    banks[id].head = head;
    banks[id].programs = programs;
    banks[id].tones = (VagAtr *)( programs + programCount );
    banks[id].programCount = programCount;
    banks[id].size = total;
    // the first size belongs to no sample
    for ( i = 0, total = 0; i <= head->vs; i++ ) {
        total += sizes[i] * unit;
        Extra( &programs[i / 2] )->starts[i % 2] = ( banks[id].samples + total ) / SAMPLE_UNIT;
    }
    banks[id].state = BANK_HEAD;
    Log_Print( LOG_SND, "SsVabOpenHead( %p ) = %d: %d programs, %d tones, %d samples: 0x%X bytes at 0x%X", address, id,
               head->ps, head->ts, head->vs, banks[id].size, banks[id].samples );
    return id;
}

short SsVabTransBody( unsigned char *body, short id )
{
    if ( id < 0 || id >= MAX_BANKS || banks[id].state != BANK_HEAD || !Mem_IsRam( body, banks[id].size ) ) {
        Log_Always( "SsVabTransBody( %p, %d ): no bank open for it", body, id );
        return -1;
    }
    Log_Print( LOG_SND, "SsVabTransBody( %p, %d )", body, id );
    Sound_Lock();
    Spu_Write( banks[id].samples, body, banks[id].size );
    banks[id].state = BANK_READY;
    Sound_Unlock();
    return id;
}

short SsVabTransCompleted( short immediate )
{
    return 1;
}

void SsVabClose( short id )
{
    Log_Print( LOG_SND, "SsVabClose( %d )", id );
    if ( id >= 0 && id < MAX_BANKS && banks[id].state == BANK_READY ) {
        Sound_Lock();
        Free( banks[id].samples );
        banks[id].state = BANK_CLOSED;
        Sound_Unlock();
    }
}

static ProgAtr *FindProgram( int bank, int program )
{
    if ( bank < 0 || bank >= MAX_BANKS || banks[bank].state != BANK_READY || program < 0
         || program >= banks[bank].programCount ) {
        return 0;
    }
    return &banks[bank].programs[program];
}

// The bank that was used last. The library works out the volume of a whole sequence with its programs and tones, whatever
// bank the sequence plays: when the last thing before a fade's step was a sound, the music gets the volumes of the sounds.
static struct {
    const VabHdr    *head;
    ProgAtr         *programs;
    VagAtr          *tones;
} used;

static ProgAtr *UseProgram( int bank, int program )
{
    ProgAtr *found = FindProgram( bank, program );

    if ( found ) {
        used.head = banks[bank].head;
        used.programs = banks[bank].programs;
        used.tones = banks[bank].tones;
    }
    return found;
}

// index: a program's place among those with tones
static VagAtr *UsedTone( int index, int tone )
{
    VagAtr *at = &used.tones[index * TONES + tone];

    return tone >= 0 && Mem_IsRam( at, sizeof( *at ) ) ? at : 0;
}

static VagAtr *UseTone( int bank, int program, int tone )
{
    ProgAtr *found = UseProgram( bank, program );

    return found ? UsedTone( Extra( found )->index, tone ) : 0;
}

// Copies a tone out or in.
static int CopyTone( int bank, int program, int tone, const VagAtr *in, VagAtr *out )
{
    VagAtr *found;

    Sound_Lock();
    found = UseTone( bank, program, tone );
    if ( found && in ) {
        *found = *in;
    } else if ( found ) {
        *out = *found;
    }
    Sound_Unlock();
    if ( !found ) {
        Log_Print( LOG_SND, "bank %d, program %d, tone %d: no such tone", bank, program, tone );
    }
    return found ? 0 : -1;
}

short SsUtGetVagAtr( short id, short program, short tone, VagAtr *attributes )
{
    return CopyTone( id, program, tone, 0, attributes );
}

short SsUtSetVagAtr( short id, short program, short tone, VagAtr *attributes )
{
    return CopyTone( id, program, tone, attributes, 0 );
}

/* ===== Voices ===== */

// what waits for the tick
#define CHANGED_VOLUME      1
#define CHANGED_PITCH       4
#define CHANGED_START       8
#define CHANGED_ENVELOPE    0x10

typedef struct {
    int     busy;
    int     level;                          // its envelope at the last tick
    int     age;                            // keys pressed since its own
    int     priority;
    int     sequence, bank, program, tone, note, velocity, pan;     // what it plays
    int     index;                          // of the program, for UsedTone
} voice_t;

static voice_t          voices[SPU_VOICES];
static struct {
    u_short left, right, pitch, start, adsr1, adsr2;
} next[SPU_VOICES];
static u_char           changed[SPU_VOICES];
static u_long           keyOn, keyOff, echoes;      // a bit for each voice

// The voices that had fallen silent at each of the last ticks. A voice is free when it was at all of them but one,
// which one goes round: the library looks at fifteen of the sixteen places.
#define SILENT_TICKS        16

static u_long           silent[SILENT_TICKS];
static int              silentAt;

static u_short          pitches[192];               // an octave in steps of a sixteenth of a semitone
static int              holdPedal;                  // added to a release: slower

// The voices of a tune that a file of a mod plays instead of (port/sys/music.c). A voice becomes one of them, or stops being one, at the moment
// when the chip begins the new note.
static u_long           leftOut;

STATE_OUT( "which tunes have such a file: found again with the first tick", leftOut );

static void LeaveOut( u_long which )
{
    int i;

    for ( i = 0; i < SPU_VOICES; i++ ) {
        if ( which >> i & 1 ) {
            leftOut = Sequence_IsLeft( voices[i].sequence ) ? leftOut | 1 << i : leftOut & ~( 1 << i );
        }
    }
    Spu_Leave( leftOut );
}

static void WriteBoth( int reg, u_long bits )
{
    Spu_Set( reg, bits & 0xFFFF );
    Spu_Set( reg + 2, bits >> 16 );
}

// Brings what has changed since the last tick to the chip.
static void Flush( void )
{
    u_long  resting = 0xFFFFFFFF;
    int     i;

    silentAt = ( silentAt + 1 ) % SILENT_TICKS;
    silent[silentAt] = 0;
    for ( i = 0; i < SPU_VOICES; i++ ) {
        voices[i].level = Spu_Get( SPU_VOICE( i ) + SPU_ENVELOPE );
        silent[silentAt] |= ( voices[i].level == 0 ) << i;
    }
    for ( i = 0; i < SILENT_TICKS - 1; i++ ) {
        resting &= silent[i];
    }
    for ( i = 0; i < SPU_VOICES; i++ ) {
        int at = SPU_VOICE( i );

        if ( resting >> i & 1 ) {
            voices[i].busy = 0;
        }
        if ( changed[i] & CHANGED_VOLUME ) {
            Spu_Set( at + SPU_LEFT, next[i].left );
            Spu_Set( at + SPU_RIGHT, next[i].right );
        }
        if ( changed[i] & CHANGED_PITCH ) {
            Spu_Set( at + SPU_PITCH, next[i].pitch );
        }
        if ( changed[i] & CHANGED_START ) {
            Spu_Set( at + SPU_START, next[i].start );
        }
        if ( changed[i] & CHANGED_ENVELOPE ) {
            Spu_Set( at + SPU_ADSR1, next[i].adsr1 );
            Spu_Set( at + SPU_ADSR2, next[i].adsr2 );
        }
        changed[i] = 0;
    }
    keyOn &= ~keyOff;
    WriteBoth( SPU_KEY_OFF, keyOff );
    WriteBoth( SPU_KEY_ON, keyOn );
    LeaveOut( keyOn );
    WriteBoth( SPU_ECHO_VOICES, echoes );
    keyOff = keyOn = 0;
}

// The tick, by its name in the library, so that a test finds it (port/sys/soundtwins.c).
void SsSeqCalledTbyT( void )
{
    Flush();
    Sequence_StepAll();
}

static void KeyOff( int number )
{
    voices[number].busy = 0;
    keyOff |= 1 << number;
    keyOn &= ~keyOff;
}

// Turns a volume down on the side a pan points away from.
static void Pan( u_long side[2], u_long pan )
{
    int i = pan < PAN_MIDDLE;

    side[i] = side[i] * ( i ? pan : VOLUME_MOST - pan ) / 63;
}

// The same in signed 16-bit numbers, as the library has it for whole sequences. It makes a difference only for a pan above
// 127. The game's banks do have one: a negative volume, and that is no volume at all for the chip but a sweep.
static void PanNarrow( u_long side[2], int pan )
{
    int i = pan < PAN_MIDDLE;

    side[i] = (u_short)( (u_short)side[i] * ( i ? pan : VOLUME_MOST - pan ) / 63 );
}

// volume and pan are the note's; the bank (the one that was used last), the program, the tone and the sequence have
// theirs too.
static void SetVolume( int number, u_long volume, int pan, int narrow )
{
    voice_t         *v = &voices[number];
    const ProgAtr   *program = &used.programs[v->program];
    const VagAtr    *tone = UsedTone( v->index, v->tone );
    u_long          side[2];
    int             i;

    if ( !tone ) {
        return;                             // it has never played
    }
    volume = volume * ( used.head->mvol * 0x3FFF ) / ( VOLUME_MOST * VOLUME_MOST );
    volume = volume * program->mvol * tone->vol / ( VOLUME_MOST * VOLUME_MOST );
    side[0] = side[1] = volume;
    if ( v->sequence != NO_SEQUENCE ) {
        const mix_t *mix = Sequence_Mix( v->sequence );

        side[0] = side[0] * mix->left / VOLUME_MOST;
        side[1] = side[1] * mix->right / VOLUME_MOST;
    }
    Pan( side, tone->pan );
    if ( narrow ) {
        PanNarrow( side, program->mpan );
        PanNarrow( side, pan );
    } else {
        Pan( side, program->mpan );
        Pan( side, pan );
    }
    if ( mono ) {
        side[0] = side[1] = side[0] < side[1] ? side[1] : side[0];
    }
    for ( i = 0; i < 2; i++ ) {
        side[i] = side[i] * side[i] / 0x3FFF;       // the ear hears it so
    }
    next[number].left = side[0];
    next[number].right = side[1];
    changed[number] |= CHANGED_VOLUME;
}

// The pitch for a number of semitones, 60 is the sample's own, and sixteenths of one.
static int Pitch( int semitones, int sixteenths )
{
    int octave = semitones / 12 - 5, place = semitones % 12 * 16 + sixteenths;
    int pitch = place < 0 ? 0 : pitches[place];     // a few notes are too low for the library: it reads before its table

    return ( octave > 0 ? pitch << octave : pitch >> -octave ) & 0xFFFF;
}

// A sequence's note.
static int NotePitch( const VagAtr *tone, int note )
{
    return Pitch( note + 60 - tone->center, tone->shift / 8 < 15 ? tone->shift / 8 : 15 );
}

// A note and 128ths of a semitone.
static int FinePitch( const VagAtr *tone, int note, int fine )
{
    int sixteenths = ( fine + tone->shift ) / 8, carry = sixteenths >= 16;

    return Pitch( note + 60 - tone->center + carry, sixteenths - carry * 16 );
}

// The voice for a new note: a free one, else the least important one that is not more important than the note, of those
// the quietest, of those the oldest; -1 when they are all more important.
static int ChooseVoice( int priority )
{
    int i, best = -1, lowest = priority, quietest = 0xFFFF, oldest = 0;

    for ( i = 0; i < SPU_VOICES; i++ ) {
        const voice_t *v = &voices[i];

        if ( !v->busy && v->level == 0 ) {
            best = i;
            break;
        }
        if ( v->priority < lowest || ( v->priority == lowest
             && ( v->level < quietest || ( v->level == quietest && v->age > oldest ) ) ) ) {
            best = i;
            lowest = v->priority;
            quietest = v->level;
            oldest = v->age;
        }
    }
    if ( best < 0 ) {
        return -1;
    }
    for ( i = 0; i < SPU_VOICES; i++ ) {
        voices[i].age++;
    }
    voices[best].age = 0;
    voices[best].priority = priority;
    return best;
}

// Gives a tone a voice; the caller sets the pitch and the volume.
static int StartVoice( int sequence, int bank, int program, int tone, int note )
{
    ProgAtr         *found = UseProgram( bank, program );
    const VagAtr    *attributes = UsedTone( Extra( found )->index, tone );
    int             number, sample, i;
    voice_t         *v;

    if ( attributes->vag == NO_SAMPLE ) {
        Port_Stub( "noise", "silent: no tone of the game has it" );
        return -1;
    }
    number = ChooseVoice( attributes->prior );
    if ( number < 0 ) {
        return -1;
    }
    v = &voices[number];
    v->sequence = sequence;
    v->bank = bank;
    v->program = program;
    v->index = Extra( found )->index;
    v->tone = tone;
    v->note = note;
    v->busy = 1;
    v->level = 0x7FFF;
    for ( i = 0; i < SILENT_TICKS; i++ ) {
        silent[i] &= ~( 1 << number );
    }
    sample = attributes->vag - 1;
    next[number].start = Extra( &banks[bank].programs[sample / 2] )->starts[sample % 2 != 0];
    next[number].adsr1 = attributes->adsr1;
    next[number].adsr2 = attributes->adsr2 + holdPedal;
    changed[number] |= CHANGED_START | CHANGED_ENVELOPE | CHANGED_PITCH;
    keyOn |= 1 << number;
    keyOff &= ~keyOn;
    echoes = attributes->mode & 4 ? echoes | 1 << number : echoes & ~( 1 << number );
    return number;
}

/* ===== Notes of sequences ===== */

static int NoteVolume( const voice_t *v )
{
    const mix_t *mix = Sequence_Mix( v->sequence );

    // the channel is that of the sequence's last event, not the note's: the library's own slip
    return v->velocity * mix->channelVolume[mix->channel] / VOLUME_MOST;
}

void Voice_KeyOnNote( int sequence, int bank, int program, int note, int velocity, int pan )
{
    ProgAtr *found = UseProgram( bank, program );
    int     i;

    if ( !found || Extra( found )->index >= banks[bank].head->ps ) {
        return;
    }
    for ( i = 0; i < found->tones; i++ ) {
        const VagAtr *tone = UsedTone( Extra( found )->index, i );

        if ( tone && note >= tone->min && note <= tone->max ) {
            int number = StartVoice( sequence, bank, program, i, note );

            if ( number >= 0 ) {
                voices[number].velocity = velocity;
                voices[number].pan = pan;
                next[number].pitch = NotePitch( tone, note );
                SetVolume( number, NoteVolume( &voices[number] ), pan, 0 );
            }
        }
    }
}

void Voice_KeyOffNote( int sequence, int bank, int program, int note )
{
    int i;

    for ( i = 0; i < SPU_VOICES; i++ ) {
        const voice_t *v = &voices[i];

        if ( v->note == note && v->program == program && v->sequence == sequence && v->bank == bank ) {
            KeyOff( i );
        }
    }
}

void Voice_KeyOffSequence( int sequence )
{
    int i;

    for ( i = 0; i < SPU_VOICES; i++ ) {
        if ( voices[i].sequence == sequence ) {
            KeyOff( i );
        }
    }
}

void Voice_SetProgramVolume( int sequence, int bank, int program, int volume, int pan )
{
    int i;

    UseProgram( bank, program );
    for ( i = 0; i < SPU_VOICES; i++ ) {
        const voice_t *v = &voices[i];

        if ( v->sequence == sequence && v->program == program && v->bank == bank ) {
            SetVolume( i, v->velocity * ( volume ? volume : 1 ) / VOLUME_MOST, pan ? pan : 1, 0 );
        }
    }
}

void Voice_SetSequenceVolume( int sequence )
{
    int i;

    for ( i = 0; i < SPU_VOICES; i++ ) {
        if ( voices[i].sequence == sequence ) {
            SetVolume( i, NoteVolume( &voices[i] ), voices[i].pan, 1 );
        }
    }
}

// bend: 64 is none; how far it goes up and down is the tone's.
void Voice_Bend( int sequence, int bank, int program, int bend )
{
    int i;

    UseProgram( bank, program );
    bend -= 64;
    for ( i = 0; i < SPU_VOICES; i++ ) {
        const voice_t   *v = &voices[i];
        const VagAtr    *tone;
        int             note = v->note, fine = 0, amount;

        if ( v->sequence != sequence || v->bank != bank || v->program != program
             || !( tone = UsedTone( v->index, v->tone ) ) ) {
            continue;
        }
        if ( bend > 0 ) {
            amount = bend * tone->pbmax;
            note += amount / 63;
            fine = amount % 63 * 2;
        } else if ( bend < 0 ) {
            amount = bend * tone->pbmin;
            note += amount / 64 - 1;
            fine = amount % 64 * 2 + 127;
        }
        next[i].pitch = FinePitch( tone, note, fine );
        changed[i] |= CHANGED_PITCH;
    }
}

void Voice_SetHold( int on )
{
    holdPedal = on ? 2 : 0;
}

/* ===== Single sounds ===== */

short SsUtKeyOn( short id, short program, short tone, short note, short fine, short left, short right )
{
    const VagAtr    *attributes;
    int             number = -1, pan = PAN_MIDDLE;

    if ( rushing ) {
        left = right = 0;                       // a scene that is not shown: the voice is taken, and silent
    }
    if ( right < left ) {
        pan = right * 64 / left;
    } else if ( left < right ) {
        pan = VOLUME_MOST - left * 64 / right;
    }
    Sound_Lock();
    attributes = UseTone( id, program, tone );
    if ( attributes && attributes->vag ) {
        number = StartVoice( NO_SEQUENCE, id, program, tone, note );
        if ( number >= 0 ) {
            next[number].pitch = FinePitch( attributes, note, fine );
            SetVolume( number, left > right ? left : right, pan, 0 );
        }
    }
    Sound_Unlock();
    Log_Print( LOG_SND, "SsUtKeyOn( %d, %d, %d, note %d, %d, %d ) = %d", id, program, tone, note, left, right, number );
    return number;
}

// Whatever the voice plays by now.
short SsUtKeyOff( short voice, short id, short program, short tone, short note )
{
    Log_Print( LOG_SND, "SsUtKeyOff( %d, %d, %d, %d, %d )", voice, id, program, tone, note );
    if ( voice < 0 || voice >= SPU_VOICES ) {
        return -1;
    }
    Sound_Lock();
    KeyOff( voice );
    Sound_Unlock();
    return 0;
}

static void Rest( int number )
{
    voice_t *v = &voices[number];
    int     at = SPU_VOICE( number );

    v->busy = v->level = 0;
    v->age = AGE_AT_FIRST;
    v->sequence = -1;
    v->program = 0;
    v->tone = -1;
    Spu_Set( at + SPU_START, SILENCE / SAMPLE_UNIT );
    Spu_Set( at + SPU_PITCH, 0x1000 );
    Spu_Set( at + SPU_ADSR1, 0x80FF );
    Spu_Set( at + SPU_LEFT, 0 );
    Spu_Set( at + SPU_RIGHT, 0 );
    Spu_Set( at + SPU_ADSR2, 0x4000 );
    KeyOff( number );
}

void SsUtAllKeyOff( short mode )
{
    int i;

    Log_Print( LOG_SND, "SsUtAllKeyOff( %d )", mode );
    Sound_Lock();
    for ( i = 0; i < SPU_VOICES; i++ ) {
        Rest( i );
    }
    Sound_Unlock();
}

/* ===== The start ===== */

void SsInit( void )
{
    static const u_char loop[16] = { 0, 7 };        // a sample of silence that goes round
    int                 i;

    Log_Print( LOG_SND, "SsInit()" );
    Sound_Lock();
    Table_Pitches( pitches );
    blockCount = 0;
    for ( i = 0; i < MAX_BANKS; i++ ) {
        banks[i].state = BANK_CLOSED;
    }
    Sequence_Reset();
    Spu_Write( SILENCE, loop, sizeof( loop ) );
    for ( i = 0; i < SPU_VOICES; i++ ) {
        Rest( i );
        voices[i].note = voices[i].bank = voices[i].velocity = voices[i].priority = 0;
        voices[i].pan = PAN_MIDDLE;
        next[i].left = next[i].right = next[i].pitch = next[i].start = next[i].adsr1 = next[i].adsr2 = 0;
        changed[i] = 0;
    }
    used.head = 0;
    used.programs = 0;
    used.tones = 0;
    echoes = keyOn = 0;
    keyOff = 0xFF0000;                              // the library forgets to clear the upper half
    holdPedal = 0;
    mono = 0;
    Spu_Set( SPU_MAIN_LEFT, 0x3FFF );
    Spu_Set( SPU_MAIN_RIGHT, 0x3FFF );
    Spu_Set( SPU_ECHO_LEFT, 0 );
    Spu_Set( SPU_ECHO_RIGHT, 0 );
    Spu_Set( SPU_CONTROL, 0xC000 );                 // on
    Flush();
    Sound_Unlock();
}

void SsStart( void )
{
    Log_Print( LOG_SND, "SsStart()" );
    if ( tickMode < 0 ) {
        Port_Stop( "SsStart without SsSetTickMode" );
    }
    Sound_Lock();
    isTicking = 1;
    Sound_SetTick( SsSeqCalledTbyT );
    Sound_Unlock();
}

// Another game is taken up, with its music in the middle. Called locked.
void Music_TakenUp( void )
{
    Sound_SetTick( isTicking ? SsSeqCalledTbyT : 0 );
    Sequence_TakenUp();
    LeaveOut( ~keyOn );
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, blocks, blockCount, tickMode, isTicking, mono, echoStarts, echoShapes, voices, next, changed, keyOn, keyOff, echoes, silent, silentAt );
STATE_PART( 1, pitches, holdPedal );
STATE_CONSOLE( 1, banks, used );
