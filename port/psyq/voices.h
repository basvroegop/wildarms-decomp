// voices.h -- what the sequencer (sequence.c) and the voices (libsnd.c) know of each other
//
// All of it is called with the sound locked (Sound_Lock).
#ifndef PORT_VOICES_H
#define PORT_VOICES_H

#define CHANNELS            16
#define VOLUME_MOST         127
#define PAN_MIDDLE          64
#define NO_SEQUENCE         0x21            // the "sequence" of the voices of SsUtKeyOn, as the library numbers them

// what a sequence does to the volume of its notes
typedef struct {
    int     left, right;
    int     channel;                        // of the last event
    int     channelVolume[CHANNELS];
} mix_t;

// sequence.c
void Sequence_Reset( void );                // closes them all
void Sequence_StepAll( void );              // a tick
const mix_t *Sequence_Mix( int sequence );
int  Sequence_IsLeft( int sequence );       // a file of a mod plays instead of it, so nobody is to hear its voices
void Sequence_TakenUp( void );              // from a save state

// libsnd.c
void Voice_KeyOnNote( int sequence, int bank, int program, int note, int velocity, int pan );
void Voice_KeyOffNote( int sequence, int bank, int program, int note );
void Voice_KeyOffSequence( int sequence );
void Voice_SetProgramVolume( int sequence, int bank, int program, int volume, int pan );
void Voice_SetSequenceVolume( int sequence );       // after a change in its mix
void Voice_Bend( int sequence, int bank, int program, int bend );
void Voice_SetHold( int on );
void Voice_SetEchoDepth( int left, int right );
int  Voice_IsMono( void );

#endif
