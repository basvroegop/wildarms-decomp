// libgs.h -- of the library that draws whole models the game uses nothing but this: how an object of a TMD file begins
#ifndef PORT_LIBGS_H
#define PORT_LIBGS_H

struct TMD_STRUCT {
    unsigned long   *vertop;            // the corners, and how many
    unsigned long   vern;
    unsigned long   *nortop;            // the normals
    unsigned long   norn;
    unsigned long   *primtop;           // the primitives
    unsigned long   primn;
    long            scale;
};

#endif
