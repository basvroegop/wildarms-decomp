// dlfcn.h -- for Windows (windows/posix.c)
#ifndef PORT_WINDOWS_DLFCN_H
#define PORT_WINDOWS_DLFCN_H

#define RTLD_NOW        0
#define RTLD_LOCAL      0

void *dlopen( const char *path, int flags );
void *dlsym( void *library, const char *name );
char *dlerror( void );

#endif
