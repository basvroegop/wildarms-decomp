// libsnd.h -- notes, tunes and banks of samples: port/psyq/libsnd.c and sequence.c
#ifndef PORT_LIBSND_H
#define PORT_LIBSND_H

// A bank of samples as it is in a file: this, then its programs, their tones and the sizes of the samples.
typedef struct {
    long    form;                       // "VABp", from the last letter to the first
    long    ver, id;
    u_long  fsize;
    u_short reserved0;
    u_short ps, ts, vs;                 // how many programs, tones and samples
    u_char  mvol, pan, attr1, attr2;
    u_long  reserved1;
} VabHdr;

typedef struct {
    u_char  tones;                      // how many it has
    u_char  mvol, prior, mode, mpan;
    char    reserved0;
    short   attr;
    u_long  reserved1, reserved2;
} ProgAtr;

typedef struct {
    u_char  prior, mode, vol, pan;
    u_char  center, shift;              // the note at which the sample sounds as it is, and how much finer
    u_char  min, max;                   // the notes it is for
    u_char  vibW, vibT, porW, porT, pbmin, pbmax;
    u_char  reserved1, reserved2;
    u_short adsr1, adsr2;               // how loud from the beginning to the end
    short   prog, vag;                  // its program, and its sample from 1
    short   reserved[4];
} VagAtr;

#define SS_TICK60               1       // SsSetTickMode: 60 steps a second
#define SS_SERIAL_A             0       // SsSetSerialAttr, SsSetSerialVol: the music from the CD
#define SS_MIX                  0       //     is heard
#define SS_SON                  1       //     yes
#define SS_WAIT_COMPLETED       1       // SsVabTransCompleted
#define SS_REV_TYPE_STUDIO_C    4       // SsUtSetReverbType
#define SSPLAY_PLAY             1       // SsSeqPlay: at once

void    SsInit( void );
void    SsStart( void );
void    SsEnd( void );
void    SsQuit( void );
void    SsSetTickMode( long mode );
void    SsSetTableSize( char *table, short sequenceCount, short trackCount );
void    SsSetMVol( short left, short right );
void    SsSetMono( void );
void    SsSetStereo( void );
void    SsSetSerialAttr( char serial, char attribute, char mode );
void    SsSetSerialVol( char serial, short left, short right );

short   SsVabOpenHead( unsigned char *address, short id );
short   SsVabTransBody( unsigned char *body, short id );
short   SsVabTransCompleted( short immediate );
void    SsVabClose( short id );

short   SsSeqOpen( unsigned long *data, short bank );
void    SsSeqPlay( short seq, char mode, short times );
void    SsSeqStop( short seq );
void    SsSeqSetVol( short seq, short left, short right );
void    SsSeqClose( short seq );
void    SsSeqCalledTbyT( void );

short   SsUtKeyOn( short id, short program, short tone, short note, short fine, short left, short right );
short   SsUtKeyOff( short voice, short id, short program, short tone, short note );
void    SsUtAllKeyOff( short mode );
short   SsUtGetVagAtr( short id, short program, short tone, VagAtr *attributes );
short   SsUtSetVagAtr( short id, short program, short tone, VagAtr *attributes );
short   SsUtSetReverbType( short type );
void    SsUtReverbOn( void );
void    SsUtSetReverbDepth( short left, short right );

#endif
