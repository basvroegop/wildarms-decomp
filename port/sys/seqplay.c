// seqplay.c -- makes the sound of a tune of another game: the sequencer of the later form of Sony's library, on the port's own sound chip (spu.c)
//
// This game's library is in port/psyq/; the later one has formats of its own, so this is another sequencer. It was written after reading that of Wild Arms 2:
// what the numbers of its data mean and how it counts is the same, down to its rounding, as a note that comes a tick early is another
// rhythm. Only what the tunes of that disc use is here: no volume or pitch that slides by itself, no noise, no pedal.
//
// The bank ("SShd"), offsets from its start:
//      0x10    where the instruments are: the last one's number, then a halfword for each, from there; 0xFFFF: there is none
//      0x14    how loud a key is that is struck so hard, from the third byte on
//      0x18    the waves of the vibrato: a halfword of nothing, one for each wave, and 60 bytes each
// An instrument is 8 bytes and 16 for each of its tones; a tone is one sample over some keys.
//
// The tune ("SSsq"): 16 bytes with units a beat and beats a minute, 16 for each channel, and from 0x110 on what happens, in the way of a MIDI file. Three things
// are another way: the wait stands behind an event, not before it; a bend has one byte; and a new speed is in beats a minute.
// Controller 99 says 20 where the tune is to begin again, and 30 where it goes back there.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "makechip.h"
#include "seqplay.h"
#include "../include/state.h"

#define TICKS_NUMBER    147147                  // a tick is a picture of the television: 735.735 samples
#define TICKS_PART      200
#define MOST_TICKS      ( 10 * 60 * 60 )        // ten minutes: three times the longest one
#define PASSES          3                       // of what repeats: see Repeat
#define SILENCE_AFTER   ( 4 * SOUND_RATE )      // at most, of a tune that ends
#define SAME            8                       // of 32768: two samples that nobody can tell from one another

/* ===== What the bank says ===== */

#define BANK_PROGRAMS   0x10
#define BANK_TOUCH      0x14
#define BANK_WAVES      0x18

// an instrument
#define PROGRAM_TONES   0
#define   TONES_ALL     0x80                    // all tones that have the key sound, not only the first
#define   TONES_EACH    0xFF                    // one for each key, from PROGRAM_KEY on
#define PROGRAM_VOLUME  1
#define PROGRAM_PAN     2
#define PROGRAM_BEND    4
#define PROGRAM_WAVE    5
#define PROGRAM_KEY     6
#define PROGRAM_BYTES   8

// a tone
#define TONE_FROM       0x0                     // keys
#define TONE_TO         0x1
#define TONE_KEY        0x2                     // at which the sample has its own pitch
#define TONE_FINE       0x3                     // and so many 16ths of a semitone more
#define TONE_SAMPLE     0x4
#define TONE_ADSR1      0x6
#define TONE_ADSR2      0x8
#define TONE_VOLUME     0xB
#define TONE_PAN        0xC
#define TONE_BEND       0xD                     // semitones
#define TONE_WAVE       0xE
#define TONE_FLAGS      0xF
#define   TONE_HELD     0x01                    // until the key is let go; else its voice is free for others from the start
#define   TONE_BENDS_AS_PROGRAM  0x10
#define   TONE_VIBRATO  0x20
#define   TONE_WAVE_OF_PROGRAM   0x40
#define   TONE_ECHO     0x80
#define TONE_BYTES      16

/* ===== What the tune says ===== */

#define TUNE_UNITS      2                       // of a beat
#define TUNE_BEATS      4                       // a minute
#define TUNE_CHANNELS   0x10
#define   CHANNEL_PROGRAM   2
#define   CHANNEL_VOLUME    3
#define   CHANNEL_PAN       4
#define   CHANNEL_DEPTH     9
#define   CHANNEL_BEND      0xA
#define   CHANNEL_SPEED     0xC
#define TUNE_EVENTS     0x110
#define CHANNELS        16

#define CONTROL_DEPTH   1                       // of the vibrato
#define CONTROL_SPEED   2
#define CONTROL_VOLUME  7
#define CONTROL_PAN     10
#define CONTROL_REPEAT  99
#define   REPEAT_FROM   20
#define   REPEAT_TO     30

#define MASTER          127
#define BEND_NONE       64
#define UNIT_ONE        4096

/* ===== How the sound is set up ===== */

#define MAIN_VOLUME     0x3000
#define HALF            2                       // but every voice half as loud: with all of it the sum is cut off now and then, on the console as well
#define ECHO_REGISTERS  32
#define SAMPLES_AT      0x1000                  // in the chip's memory. Anywhere does
#define VOICE_OVER      0x10                    // as good as silent

typedef struct {
    int     program, volume, pan, depth, bend, speed;
} channel_t;

typedef struct {
    int     isBusy, isReleased;
    int     order;                              // the lower, the longer it has been there
    int     channel, key, touch;
    int     program, tone;                      // places in the bank
    int     bend;
    int     isVibrating, wave, phase, depth, speed;
} voice_t;

typedef struct {
    const notes_t       *music;
    channel_t           channels[CHANNELS];
    voice_t             voices[SPU_VOICES];
    int                 busy, last;             // voices; the one that was taken last
    unsigned            on, off, echo;          // for the chip, at the end of a tick

    int                 at, status;             // in the tune
    int                 wait, step;             // units, in 4096ths
    int                 units, beats;
    int                 repeatAt, repeatStatus; // -1: it does not repeat
    int                 goesBack, isOver;
} play_t;

static play_t   play;                           // one at a time, as there is one chip
static int      isSetUp;                        // the chip has been, for a piece before
static int      pitches[12 * 16];               // of an octave, 16 a semitone

STATE_OUT( "music of another game is made with it, never anything of this one", play, isSetUp, pitches );

// Its place in the bank.
static int Instrument( int number )             // 0: there is none
{
    part_t  bank = play.music->bank;
    int     list = Part_Word( bank, BANK_PROGRAMS ), place;

    if ( list <= 0 || list >= bank.size || number > Part_Half( bank, list ) ) {
        return 0;
    }
    place = Part_Half( bank, list + 2 + 2 * number );
    return place == 0xFFFF ? 0 : list + place;
}

static int InBank( int at )
{
    return Part_Byte( play.music->bank, at );
}

/* ===== Pitch and volume ===== */

#define PITCH_ONE       0x1000                  // the sample as it is
#define OCTAVE          ( 12 * 16 )

static void MakePitches( void )
{
    int i;

    for ( i = 0; i < OCTAVE; i++ ) {
        pitches[i] = pow( 2, (double)i / OCTAVE ) * PITCH_ONE * 16;     // the 16: so that the octaves above are as exact
    }
}

// The library has a table for this, over three octaves. In Wild Arms 2 it is what is computed here, but for one step here and there.
static int PitchOf( int sixteenths )
{
    int octave = ( sixteenths + 64 * OCTAVE ) / OCTAVE - 64, pitch = pitches[sixteenths - octave * OCTAVE];

    return octave > 4 ? 0xFFFF : octave < -12 ? 0 : octave > 0 ? pitch << octave >> 4 : pitch >> ( 4 - octave );
}

static int Pitch( int key, int own, int fine, int bend, int range )
{
    int     more = fine + ( range * ( bend - BEND_NONE ) >> 2 ), down = own - key;

    if ( down > 0 ) {
        return PitchOf( ( 12 - down % 12 ) * 16 + more ) >> ( down / 12 + 1 );
    }
    return PitchOf( -down % 12 * 16 + more ) << -down / 12 & 0xFFFF;
}

static int Fine( int tone )
{
    return (signed char)InBank( tone + TONE_FINE );
}

static void SetPitch( int number, int range )
{
    const voice_t *v = &play.voices[number];

    Spu_Set( SPU_VOICE( number ) + SPU_PITCH, Pitch( v->key, InBank( v->tone + TONE_KEY ), Fine( v->tone ), v->bend, range ) );
}

// Two of them put together, each from 0 (left) to 127. Of the library's steps of four.
static int Pan( int a, int b )
{
    int pan = ( a >> 2 ) * 4 + ( b >> 2 ) * 4 - 60;

    return pan < 0 ? 0 : pan > 127 ? 127 : pan;
}

// How loud that is to the right, or the other way round to the left. In the middle both are nearly all of it.
static int Side( int step )                     // 0 to 31
{
    return step > 16 ? 128 : step == 16 ? 120 : step * 8;
}

static void SetVolume( int number )
{
    const voice_t   *v = &play.voices[number];
    const channel_t *c = &play.channels[v->channel];
    int             side, loud, pan;

    loud = ( c->volume * MASTER >> 7 ) * InBank( v->program + PROGRAM_VOLUME ) * v->touch * InBank( v->tone + TONE_VOLUME ) >> 14;
    pan = Pan( Pan( InBank( v->tone + TONE_PAN ) & 0x7F, InBank( v->program + PROGRAM_PAN ) & 0x7F ), c->pan & 0x7F ) >> 2;
    for ( side = 0; side < 2; side++ ) {
        Spu_Set( SPU_VOICE( number ) + 2 * side, ( ( loud * Side( side ? pan : 31 - pan ) >> 7 ) / HALF ) & 0x3FFF );
    }
}

/* ===== Voices ===== */

static void MoveUp( int order )
{
    int i;

    for ( i = 0; i < SPU_VOICES; i++ ) {
        play.voices[i].order -= play.voices[i].isBusy && play.voices[i].order > order;
    }
}

// The next one that is free, round and round; or the oldest one that has been let go; or the first of all.
static int TakeVoice( void )
{
    int i, taken = 0, oldest = SPU_VOICES;

    for ( i = 0; i < SPU_VOICES; i++ ) {
        play.last = ( play.last + 1 ) % SPU_VOICES;
        if ( !play.voices[play.last].isBusy ) {
            return play.last;
        }
    }
    for ( i = 0; i < SPU_VOICES; i++ ) {
        if ( play.voices[i].isReleased && play.voices[i].order < oldest ) {
            oldest = play.voices[i].order;
            taken = i;
        }
    }
    MoveUp( play.voices[taken].order );
    play.busy--;
    play.last = taken;
    return taken;
}

static void FreeVoices( void )
{
    int i;

    for ( i = 0; i < SPU_VOICES; i++ ) {
        voice_t *v = &play.voices[i];

        if ( v->isBusy && v->isReleased && Spu_Get( SPU_VOICE( i ) + SPU_ENVELOPE ) < VOICE_OVER ) {
            v->isBusy = 0;
            MoveUp( v->order );
            play.busy--;
        }
    }
}

static void Sound( int channel, int key, int touch, int program, int tone )
{
    const channel_t *c = &play.channels[channel];
    int             number = TakeVoice(), flags = InBank( tone + TONE_FLAGS );
    voice_t         *v = &play.voices[number];

    v->isBusy = 1;
    v->isReleased = !( flags & TONE_HELD );
    v->order = play.busy;
    play.busy += play.busy < SPU_VOICES;
    v->channel = channel;
    v->key = key;
    v->touch = touch;
    v->program = program;
    v->tone = tone;
    v->bend = c->bend;
    v->phase = 0;
    v->speed = c->speed;
    v->isVibrating = flags & TONE_VIBRATO && c->depth;
    v->depth = v->isVibrating ? c->depth : 0;
    if ( v->isVibrating ) {
        v->wave = InBank( flags & TONE_WAVE_OF_PROGRAM ? program + PROGRAM_WAVE : tone + TONE_WAVE );
    }
    SetPitch( number, InBank( flags & TONE_BENDS_AS_PROGRAM ? program + PROGRAM_BEND : tone + TONE_BEND ) );
    SetVolume( number );
    Spu_Set( SPU_VOICE( number ) + SPU_START, ( SAMPLES_AT / 8 + Part_Half( play.music->bank, tone + TONE_SAMPLE ) ) & 0xFFFF );
    Spu_Set( SPU_VOICE( number ) + SPU_ADSR1, Part_Half( play.music->bank, tone + TONE_ADSR1 ) );
    Spu_Set( SPU_VOICE( number ) + SPU_ADSR2, Part_Half( play.music->bank, tone + TONE_ADSR2 ) );
    play.on |= 1u << number;
    play.echo = ( play.echo & ~( 1u << number ) ) | ( flags & TONE_ECHO ? 1u << number : 0 );
}

static void KeyOn( int channel, int key, int hard )
{
    int program = Instrument( play.channels[channel].program ), tones, first = 0, i;
    int touch = InBank( Part_Word( play.music->bank, BANK_TOUCH ) + 2 + hard );

    if ( !program || !play.channels[channel].volume || key < InBank( program + PROGRAM_KEY ) ) {
        return;
    }
    tones = InBank( program + PROGRAM_TONES );
    if ( tones == TONES_EACH ) {
        first = key - InBank( program + PROGRAM_KEY );
        Sound( channel, key, touch, program, program + PROGRAM_BYTES + first * TONE_BYTES );
        return;
    }
    for ( i = 0; i <= ( tones & ~TONES_ALL ); i++ ) {
        int tone = program + PROGRAM_BYTES + i * TONE_BYTES;

        if ( key >= InBank( tone + TONE_FROM ) && key <= InBank( tone + TONE_TO ) ) {
            Sound( channel, key, touch, program, tone );
            if ( !( tones & TONES_ALL ) ) {
                return;
            }
        }
    }
}

static void KeyOff( int channel, int key )
{
    int i;

    for ( i = 0; i < SPU_VOICES; i++ ) {
        voice_t *v = &play.voices[i];

        if ( v->isBusy && v->channel == channel && v->key == key ) {
            v->isReleased = 1;
            play.off |= 1u << i;
        }
    }
}

/* ===== The vibrato ===== */

#define VIBRATO_MOST    0xF0                    // four times the 60 bytes of a wave
#define VIBRATO_SLOW    0x78                    // counts in another way: see there

static void Vibrate( int number )
{
    voice_t *v = &play.voices[number];
    int     waves = Part_Word( play.music->bank, BANK_WAVES ), value = 0x80;
    int     range = InBank( v->tone + TONE_BEND ), bent = v->bend >= BEND_NONE ? v->bend - BEND_NONE : BEND_NONE - v->bend, semitones, rest;

    if ( ( v->speed & 0xFFF ) != VIBRATO_SLOW ) {
        v->phase += v->speed & 0xFFF;
    } else if ( v->speed & 0xF000 ) {           // five ticks of six
        v->speed -= 0x1000;
        v->phase += VIBRATO_SLOW;
    } else {
        v->speed |= 0x6000;
    }
    if ( waves > 0 && waves % 2 == 0 ) {
        if ( v->phase >= VIBRATO_MOST ) {
            v->phase = ( v->speed & 0xFFF ) >> 1;
        }
        value = InBank( waves + Part_Half( play.music->bank, waves + 2 + 2 * v->wave ) + ( v->phase >> 2 ) );
    }
    // the bend goes into the key and the fine pitch, for the wave takes the bend's place: a semitone up and down at most
    semitones = bent * range >> 6;
    rest = ( bent * range >> 2 ) - semitones * 16;
    if ( v->bend < BEND_NONE ) {
        semitones = -semitones;
        rest = -rest;
    }
    value = value * v->depth / 255 - ( ( v->depth + 1 ) >> 1 ) + BEND_NONE;
    Spu_Set( SPU_VOICE( number ) + SPU_PITCH, Pitch( v->key + semitones, InBank( v->tone + TONE_KEY ), Fine( v->tone ) + rest, value, 1 ) );
}

/* ===== The tune ===== */

static int Next( void )
{
    return Part_Byte( play.music->tune, play.at++ );
}

static void SetTempo( int beats )
{
    play.beats = beats;
    play.step = (int)( (unsigned)play.units * play.beats * UNIT_ONE ) / 60 / 60;
}

static void Control( int channel, int control, int value )
{
    channel_t   *c = &play.channels[channel];
    int         i;

    if ( control == CONTROL_REPEAT ) {
        play.goesBack |= value == REPEAT_TO && play.repeatAt >= 0;
        return;
    }
    if ( control == CONTROL_DEPTH ) {
        c->depth = value;
    } else if ( control == CONTROL_SPEED ) {
        c->speed = VIBRATO_MOST / ( 0x3C - ( value & 0x7F ) * 0x3A / 127 );
    } else if ( control == CONTROL_VOLUME ) {
        c->volume = value;
    } else if ( control == CONTROL_PAN ) {
        c->pan = value;
    } else {
        return;
    }
    for ( i = 0; i < SPU_VOICES; i++ ) {
        voice_t *v = &play.voices[i];

        if ( !v->isBusy || v->channel != channel ) {
            continue;
        }
        if ( control == CONTROL_DEPTH ) {
            v->isVibrating = 1;
            v->depth = value;
        } else if ( control == CONTROL_SPEED ) {
            v->speed = c->speed;
        } else if ( !v->isReleased ) {
            SetVolume( i );
        }
    }
}

static void Bend( int channel, int value )
{
    int i;

    play.channels[channel].bend = value;
    for ( i = 0; i < SPU_VOICES; i++ ) {
        if ( play.voices[i].isBusy && play.voices[i].channel == channel ) {
            play.voices[i].bend = value;
            SetPitch( i, InBank( play.voices[i].tone + TONE_BEND ) );
        }
    }
}

static void End( void )
{
    int i;

    play.isOver = 1;
    for ( i = 0; i < SPU_VOICES; i++ ) {
        play.voices[i].isVibrating = 0;
        play.voices[i].bend = BEND_NONE;
    }
}

static void Event( void )
{
    int from = play.at, status, first, second, channel, units = 0, letter;

    if ( Part_Byte( play.music->tune, play.at ) & 0x80 ) {
        play.status = Next();
    }
    status = play.status;
    channel = status & 0xF;
    first = Next();
    switch ( status & 0xF0 ) {
    case 0x80:
        Next();
        KeyOff( channel, first );
        break;
    case 0x90:
        second = Next();
        if ( second ) {
            KeyOn( channel, first, second );
        } else {
            KeyOff( channel, first );
        }
        break;
    case 0xB0:
        second = Next();
        if ( first == CONTROL_REPEAT && second == REPEAT_FROM ) {
            play.repeatAt = from;
            play.repeatStatus = status;
        }
        Control( channel, first, second );
        break;
    case 0xC0:
        play.channels[channel].program = first;
        play.channels[channel].bend = BEND_NONE;
        break;
    case 0xE0:
        Bend( channel, first );
        break;
    default:
        if ( status == 0xFF && first == 0x51 ) {
            second = Next();
            SetTempo( second | Next() << 8 );
            break;
        }
        End();                                  // the mark of the end, or nothing that this knows
        return;
    }
    do {
        letter = Next();
        units = ( units << 7 | ( letter & 0x7F ) ) & 0x3FFFF;
    } while ( letter & 0x80 );
    play.wait += units * UNIT_ONE;
    if ( play.at >= play.music->tune.size ) {
        End();
    }
}

// What the game does with each picture. Gives whether the tune has gone back.
static int Tick( void )
{
    int i, goesBack;

    FreeVoices();
    while ( play.wait <= 0 && !play.isOver ) {
        Event();
    }
    play.wait -= play.step;
    goesBack = play.goesBack;
    if ( goesBack ) {
        play.at = play.repeatAt;
        play.status = play.repeatStatus;
        play.wait = 0;
        play.isOver = play.goesBack = 0;
    }
    for ( i = 0; i < 2; i++ ) {
        Spu_Set( SPU_ECHO_VOICES + 2 * i, play.echo >> 16 * i & 0xFFFF );
        Spu_Set( SPU_KEY_OFF + 2 * i, play.off >> 16 * i & 0xFFFF );
        Spu_Set( SPU_KEY_ON + 2 * i, play.on >> 16 * i & 0xFFFF );
    }
    play.on = play.off = 0;
    for ( i = 0; i < SPU_VOICES; i++ ) {
        if ( play.voices[i].isBusy && play.voices[i].isVibrating ) {
            Vibrate( i );
        }
    }
    return goesBack;
}

/* ===== Starting ===== */

static void Render( short *to, int frames )
{
    static const short  silence[2 * SOUND_RATE / 10];
    short               away[2 * 256];

    while ( frames > 0 ) {
        int part = frames < 256 ? frames : 256;

        Spu_Render( to ? to : away, silence, NULL, part );
        to += to ? 2 * part : 0;
        frames -= part;
    }
}

// The kinds of echo that Sony's library has: where in the chip's memory they begin, and the chip's registers. Every description of the console lists them.
static const unsigned short echoes[OTHER_ECHO_KINDS][1 + ECHO_REGISTERS] = {
    // a room
    { 0xFB28, 0x007D, 0x005B, 0x6D80, 0x54B8, 0xBED0, 0x0000, 0x0000, 0xBA80, 0x5800, 0x5300, 0x04D6, 0x0333, 0x03F0, 0x0227, 0x0374, 0x01EF,
      0x0334, 0x01B5, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x01B4, 0x0136, 0x00B8, 0x005C, 0x8000, 0x8000 },
    // a studio: small, medium, large
    { 0xFC18, 0x0033, 0x0025, 0x70F0, 0x4FA8, 0xBCE0, 0x4410, 0xC0F0, 0x9C00, 0x5280, 0x4EC0, 0x03E4, 0x031B, 0x03A4, 0x02AF, 0x0372, 0x0266,
      0x031C, 0x025D, 0x025C, 0x018E, 0x022F, 0x0135, 0x01D2, 0x00B7, 0x018F, 0x00B5, 0x00B4, 0x0080, 0x004C, 0x0026, 0x8000, 0x8000 },
    { 0xF6F8, 0x00B1, 0x007F, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xB4C0, 0x5280, 0x4EC0, 0x0904, 0x076B, 0x0824, 0x065F, 0x07A2, 0x0616,
      0x076C, 0x05ED, 0x05EC, 0x042E, 0x050F, 0x0305, 0x0462, 0x02B7, 0x042F, 0x0265, 0x0264, 0x01B2, 0x0100, 0x0080, 0x8000, 0x8000 },
    { 0xF204, 0x00E3, 0x00A9, 0x6F60, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0xA680, 0x5680, 0x52C0, 0x0DFB, 0x0B58, 0x0D09, 0x0A3C, 0x0BD9, 0x0973,
      0x0B59, 0x08DA, 0x08D9, 0x05E9, 0x07EC, 0x04B0, 0x06EF, 0x03D2, 0x05EA, 0x031D, 0x031C, 0x0238, 0x0154, 0x00AA, 0x8000, 0x8000 },
    // a hall
    { 0xEA44, 0x01A5, 0x0139, 0x6000, 0x5000, 0x4C00, 0xB800, 0xBC00, 0xC000, 0x6000, 0x5C00, 0x15BA, 0x11BB, 0x14C2, 0x10BD, 0x11BC, 0x0DC1,
      0x11C0, 0x0DC3, 0x0DC0, 0x09C1, 0x0BC4, 0x07C1, 0x0A00, 0x06CD, 0x09C2, 0x05C1, 0x05C0, 0x041A, 0x0274, 0x013A, 0x8000, 0x8000 },
    // space
    { 0xE128, 0x033D, 0x0231, 0x7E00, 0x5000, 0xB400, 0xB000, 0x4C00, 0xB000, 0x6000, 0x5400, 0x1ED6, 0x1A31, 0x1D14, 0x183B, 0x1BC2, 0x16B2,
      0x1A32, 0x15EF, 0x15EE, 0x1055, 0x1334, 0x0F2D, 0x11F6, 0x0C5D, 0x1056, 0x0AE1, 0x0AE0, 0x07A2, 0x0464, 0x0232, 0x8000, 0x8000 },
    // it comes again and again, or once
    { 0xE000, 0x0001, 0x0001, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x8100, 0x0000, 0x0000, 0x1FFF, 0x0FFF, 0x1005, 0x0005, 0x0000, 0x0000,
      0x1005, 0x0005, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1004, 0x1002, 0x0004, 0x0002, 0x8000, 0x8000 },
    { 0xE000, 0x0001, 0x0001, 0x7FFF, 0x7FFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1FFF, 0x0FFF, 0x1005, 0x0005, 0x0000, 0x0000,
      0x1005, 0x0005, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1004, 0x1002, 0x0004, 0x0002, 0x8000, 0x8000 },
    // a pipe
    { 0xFC8C, 0x0017, 0x0013, 0x70F0, 0x4FA8, 0xBCE0, 0x4510, 0xBEF0, 0x8500, 0x5F80, 0x54C0, 0x0371, 0x02AF, 0x02E5, 0x01DF, 0x02B0, 0x01D7,
      0x0358, 0x026A, 0x01D6, 0x011E, 0x012D, 0x00B1, 0x011F, 0x0059, 0x01A0, 0x00E3, 0x0058, 0x0040, 0x0028, 0x0014, 0x8000, 0x8000 },
    // none
    { 0xFFFE },
};

// The chip as the console's library sets it up, with nothing in it of the piece before.
static int SetUpChip( void )
{
    const unsigned short *echo = echoes[play.music->echoKind];
    int                  start = echo[0], i;

    if ( !isSetUp ) {
        Spu_Init();
        MakePitches();
        isSetUp = 1;
    }
    if ( SAMPLES_AT + play.music->samples.size > start * 8 ) {
        return 0;
    }
    for ( i = 0; i < SPU_VOICES; i++ ) {
        Spu_Set( SPU_VOICE( i ) + SPU_ADSR2, 0 );
        Spu_Set( SPU_VOICE( i ) + SPU_LEFT, 0 );
        Spu_Set( SPU_VOICE( i ) + SPU_RIGHT, 0 );
    }
    Spu_Set( SPU_KEY_OFF, 0xFFFF );
    Spu_Set( SPU_KEY_OFF + 2, 0xFFFF );
    Spu_Write( 0, NULL, SPU_RAM_BYTES );
    Spu_Set( SPU_CONTROL, 0 );
    Render( NULL, 1024 );                       // the voices are off now, and the echo's filters empty
    Spu_Write( SAMPLES_AT, play.music->samples.data, play.music->samples.size );
    Spu_Set( SPU_ECHO_START, start );
    for ( i = 0; i < ECHO_REGISTERS; i++ ) {
        Spu_Set( SPU_ECHO_SHAPE + 2 * i, echo[1 + i] );
    }
    for ( i = 0; i < 2; i++ ) {
        Spu_Set( SPU_MAIN_LEFT + 2 * i, MAIN_VOLUME );
        Spu_Set( SPU_ECHO_LEFT + 2 * i, play.music->echoDepth );
    }
    Spu_Set( SPU_CONTROL, SPU_ECHO_ON );
    return 1;
}

static void Begin( const notes_t *music )
{
    int i;

    memset( &play, 0, sizeof( play ) );
    play.music = music;
    play.last = -1;
    play.repeatAt = -1;
    play.at = TUNE_EVENTS;
    play.units = Part_Half( music->tune, TUNE_UNITS );
    SetTempo( Part_Half( music->tune, TUNE_BEATS ) );
    for ( i = 0; i < CHANNELS; i++ ) {
        channel_t   *c = &play.channels[i];
        int         at = TUNE_CHANNELS + 16 * i;

        c->program = Part_Byte( music->tune, at + CHANNEL_PROGRAM );
        c->volume = Part_Byte( music->tune, at + CHANNEL_VOLUME );
        c->pan = Part_Byte( music->tune, at + CHANNEL_PAN );
        c->depth = Part_Byte( music->tune, at + CHANNEL_DEPTH );
        c->bend = Part_Byte( music->tune, at + CHANNEL_BEND );
        c->speed = Part_Byte( music->tune, at + CHANNEL_SPEED );
    }
}

/* ===== The whole piece ===== */

// Where a repeat can be taken out so that nobody hears it. The notes are the same each time round, but what still sounds when one begins is not: at first it is what
// came before, later the end of the tune itself. So the third time round is held against the second: from the place on where both are the same to
// the end, either can follow the other.
static void Repeat( otherSound_t *of, const int *passes )
{
    int second = passes[0], third = passes[1], length = passes[2] - third, at, side;

    for ( at = length; at > 0; at-- ) {
        int apart = 0;

        for ( side = 0; side < 2; side++ ) {
            int d = abs( of->samples[2 * ( second + at - 1 ) + side] - of->samples[2 * ( third + at - 1 ) + side] );

            apart = d > apart ? d : apart;
        }
        if ( apart > SAME ) {
            break;
        }
        of->apart = apart > of->apart ? apart : of->apart;
    }
    if ( at == length ) {                       // never: then the third time, as it is the nearest to a fourth
        for ( side = 0; side < 2; side++ ) {
            int d = abs( of->samples[2 * ( third - 1 ) + side] - of->samples[2 * ( passes[2] - 1 ) + side] );

            of->apart = d > of->apart ? d : of->apart;
        }
        at = 0;
        second = third;
        third = passes[2];
    }
    of->from = second + at;
    of->to = of->frames = third + at;
}

int SeqPlay_Make( const notes_t *music, const volatile int *stop, otherSound_t *to, char *why, int size )
{
    int passes[PASSES], pass = 0, room = 0, begin = 0, ticks = 0, all, silent = 0;

    memset( to, 0, sizeof( *to ) );
    Begin( music );
    if ( !SetUpChip() || play.step <= 0 ) {
        snprintf( why, size, "its data is not as it should be" );
        return 0;
    }
    for ( all = 0; all < MOST_TICKS && pass < PASSES && silent < SILENCE_AFTER; all++ ) {
        int goesBack = Tick(), next = begin + (int)( (long long)++ticks * TICKS_NUMBER / TICKS_PART );

        if ( goesBack ) {
            next += next & 1;                   // each time round begins at the same place of the ticks, and of the echo, which takes every other sample
        }
        if ( stop && *stop ) {
            break;
        }
        if ( next > room ) {
            short *more;

            room = next + 60 * SOUND_RATE;
            more = realloc( to->samples, 4 * (size_t)room );
            if ( !more ) {
                free( to->samples );
                to->samples = NULL;
                snprintf( why, size, "there is not enough memory for it" );
                return 0;
            }
            to->samples = more;
        }
        Render( &to->samples[2 * to->frames], next - to->frames );
        silent += play.isOver ? next - to->frames : 0;
        to->frames = next;
        if ( goesBack ) {
            passes[pass++] = begin = next;
            ticks = 0;
        }
    }
    if ( pass == PASSES ) {
        Repeat( to, passes );
        return 1;
    }
    if ( silent >= SILENCE_AFTER ) {
        return 1;                               // it ends
    }
    free( to->samples );
    to->samples = NULL;
    snprintf( why, size, all < MOST_TICKS ? "it was not wanted any more" : "it is longer than a piece of music can be" );
    return 0;
}
