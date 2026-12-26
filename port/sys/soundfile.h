// soundfile.h -- a file with sound: Ogg Vorbis or WAV (soundfile.c)
#ifndef SYS_SOUNDFILE_H
#define SYS_SOUNDFILE_H

typedef struct soundFile_s soundFile_t;

typedef struct {
    int     rate, sides;                        // frames a second; 1 or 2
    int     frames;                             // of all of it
    int     from, to;                           // where the file itself says that it repeats: the first frame, and the first one behind; to 0: it does not
    int     memory;                             // bytes that reading it takes
} soundInfo_t;

soundFile_t *SoundFile_Open( const char *path, char *wrong, unsigned size );        // NULL, and why
const soundInfo_t *SoundFile_Info( const soundFile_t *of );
// Frames from that one on, left and right in turn, also of a file with one side. How many there were: 0 at the end, or where it is broken.
int  SoundFile_Read( soundFile_t *of, int at, short *to, int count );
void SoundFile_Close( soundFile_t *of );

#endif
