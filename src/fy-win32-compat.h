#ifndef FY_WIN32_COMPAT_H
#define FY_WIN32_COMPAT_H

#ifdef _WIN32

#include <malloc.h>   /* alloca on mingw */
#include <winsock2.h> /* must come before windows.h */
#include <windows.h>
#include <io.h>

/* Undefine Windows macros that conflict with C identifiers */
#undef near
#undef far
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- Endian detection ---- */
#ifndef __BYTE_ORDER__
#define __BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__
#endif
#ifndef __ORDER_LITTLE_ENDIAN__
#define __ORDER_LITTLE_ENDIAN__ 1234
#endif
#ifndef __ORDER_BIG_ENDIAN__
#define __ORDER_BIG_ENDIAN__ 4321
#endif
/* htobe/htole macros */
#ifndef htobe16
#define htobe16(x) __builtin_bswap16(x)
#define htobe32(x) __builtin_bswap32(x)
#define htobe64(x) __builtin_bswap64(x)
#define be16toh(x) __builtin_bswap16(x)
#define be32toh(x) __builtin_bswap32(x)
#define be64toh(x) __builtin_bswap64(x)
#define htole16(x) (x)
#define htole32(x) (x)
#define htole64(x) (x)
#define le16toh(x) (x)
#define le32toh(x) (x)
#define le64toh(x) (x)
#endif

/* ---- mmap stubs using Windows VirtualAlloc ---- */
#define PROT_READ     0x1
#define PROT_WRITE    0x2
#define PROT_EXEC     0x4
#define MAP_PRIVATE   0x02
#define MAP_SHARED    0x01
#define MAP_ANONYMOUS 0x20
#define MAP_ANON      MAP_ANONYMOUS
#define MAP_FAILED    ((void*)-1)

static inline void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset) {
    (void)addr; (void)prot; (void)flags; (void)fd; (void)offset;
    void *p = VirtualAlloc(NULL, length, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    return p ? p : MAP_FAILED;
}

static inline int munmap(void *addr, size_t length) {
    (void)length;
    return VirtualFree(addr, 0, MEM_RELEASE) ? 0 : -1;
}

/* ---- sysconf / page size ---- */
#ifndef _SC_PAGESIZE
#define _SC_PAGESIZE 30
#endif
#ifndef _SC_PAGE_SIZE
#define _SC_PAGE_SIZE _SC_PAGESIZE
#endif
static inline long sysconf(int name) {
    if (name == _SC_PAGESIZE) {
        SYSTEM_INFO si;
        GetSystemInfo(&si);
        return (long)si.dwPageSize;
    }
    return -1;
}

/* ---- termios stubs ---- */
struct termios { int c_lflag; int c_iflag; int c_oflag; int c_cc[20]; };
#define ECHO    0x0001
#define ECHONL  0x0002
#define ICANON  0x0004
#define ISIG    0x0008
#define IEXTEN  0x0010
#define TCSANOW 0
#define TCSADRAIN 1
#define TCSAFLUSH 2
#define VMIN  0
#define VTIME 1
static inline int tcgetattr(int fd, struct termios *t) { (void)fd; memset(t, 0, sizeof(*t)); return 0; }
static inline int tcsetattr(int fd, int opt, const struct termios *t) { (void)fd; (void)opt; (void)t; return 0; }
static inline void cfmakeraw(struct termios *t) { memset(t, 0, sizeof(*t)); }

/* ---- ioctl stub ---- */
#define TIOCGWINSZ 0x5413
struct winsize { unsigned short ws_row; unsigned short ws_col; unsigned short ws_xpixel; unsigned short ws_ypixel; };
static inline int ioctl(int fd, unsigned long req, ...) { (void)fd; (void)req; return -1; }

/* ---- select - winsock2 already included above ---- */

/* ---- sysmacros ---- */
#ifndef major
#define major(dev) (0)
#define minor(dev) (0)
#define makedev(maj, min) (0)
#endif

/* ---- syscall stub ---- */
#ifndef SYS_gettid
#define SYS_gettid 0
#endif
static inline long syscall(long n, ...) { (void)n; return (long)GetCurrentThreadId(); }

/* ---- open_memstream stub ---- */
static inline FILE *open_memstream(char **bufp, size_t *sizep) {
    /* Use a temp file as a fallback */
    (void)bufp; (void)sizep;
    return tmpfile();
}

/* ---- misc POSIX compat ---- */
#ifndef S_ISREG
#define S_ISREG(m) (((m) & S_IFMT) == S_IFREG)
#endif
#ifndef S_ISDIR
#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)
#endif

#endif /* _WIN32 */
#endif /* FY_WIN32_COMPAT_H */
