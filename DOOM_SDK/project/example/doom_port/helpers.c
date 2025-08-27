#include "stdio.h"
#include "stdint.h"
#include <unistd.h> 
#include <sys/stat.h>
#include <errno.h>

#undef errno
extern int errno;


int _close(int file)
{
    errno = ENOSYS;
    return -1;
}

int _lseek(int file, int ptr, int dir)
{
    errno = ENOSYS;
    return -1;
}

int _read(int file, char *ptr, int len)
{
    errno = ENOSYS;
    return -1;
}

int _fstat(int file, struct stat *st)
{
    st->st_mode = S_IFCHR;
    return 0;
}

int _isatty(int file)
{
    return 1;
}

void _exit(int status) {
    while(1) {}
}

void _kill(int pid, int sig) {
    return;
}

int _getpid(void) {
    return -1;
}

int _write(int file, char *ptr, int len)
{
    return len;
}

