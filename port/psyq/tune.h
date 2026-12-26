// tune.h -- what a tune is by itself: its name, how long it is and where it repeats (tune.c)
#ifndef PORT_TUNE_H
#define PORT_TUNE_H

#define TUNE_NAME       16                      // "tune-4958D3BD"

typedef struct {
    int     notes;                              // 0: this is no tune
    char    name[TUNE_NAME];
    long    length;                             // in samples of the sound's clock, up to its end or to where it goes back
    long    repeatsFrom;                        // where it goes back to
} tune_t;

// header: of the SEQ data, in the console's memory. at: a place in them, or 0; gives how long the tune has played there the first time it passes.
long Tune_Read( const unsigned char *header, const unsigned char *at, tune_t *to );

#endif
