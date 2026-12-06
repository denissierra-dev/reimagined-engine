/*
 * Khaje Core Linux 6.6 — E6 Interactive Diagnostic Environment
 * Open-Source Freestanding AArch64 / Host-Testable System Compatibility Layer
 *
 * Strictly read-only diagnostic userspace (Mission 7.27).
 * Zero external libc dependency when compiled with -DKHAJE_FREESTANDING.
 */
#ifndef KHAJE_SYS_COMPAT_H
#define KHAJE_SYS_COMPAT_H

#include <stdint.h>
#include <stddef.h>

#ifdef KHAJE_FREESTANDING

typedef int64_t  k_ssize_t;
typedef int64_t  k_off_t;
typedef uint32_t k_mode_t;
typedef uint32_t k_tcflag_t;
typedef uint8_t  k_cc_t;

/* Verified against Linux 6.6 arch/arm64/include/uapi/asm/ & include/uapi/asm-generic/ */
#define K_NR_ioctl          29
#define K_NR_mknodat        33
#define K_NR_mkdirat        34
#define K_NR_unlinkat       35
#define K_NR_symlinkat      36
#define K_NR_mount          40
#define K_NR_openat         56
#define K_NR_close          57
#define K_NR_getdents64     61
#define K_NR_lseek          62
#define K_NR_read           63
#define K_NR_write          64
#define K_NR_ppoll          73
#define K_NR_readlinkat     78
#define K_NR_newfstatat     79
#define K_NR_fstat          80
#define K_NR_exit_group     94
#define K_NR_nanosleep      101
#define K_NR_clock_gettime  113
#define K_NR_syslog         116
#define K_NR_rt_sigaction   134
#define K_NR_uname          160

#define K_AT_FDCWD          (-100)
#define K_AT_REMOVEDIR      0x200

/* ARM64-specific O_* flags from arch/arm64/include/uapi/asm/fcntl.h */
#define K_O_RDONLY          00000000
#define K_O_WRONLY          00000001
#define K_O_RDWR            00000002
#define K_O_NOCTTY          00000400
#define K_O_NONBLOCK        00004000
#define K_O_DIRECTORY       00040000
#define K_O_NOFOLLOW        00100000
#define K_O_CLOEXEC         02000000

#define K_MS_RDONLY         1UL
#define K_MS_NOSUID         2UL
#define K_MS_NODEV          4UL
#define K_MS_NOEXEC         8UL

#define K_S_IFMT            0170000U
#define K_S_IFDIR           0040000U
#define K_S_IFCHR           0020000U
#define K_S_IFREG           0100000U
#define K_S_IFLNK           0120000U

#define K_TCGETS            0x5401UL
#define K_TCSETS            0x5402UL

#define K_POLLIN            0x0001
#define K_POLLOUT           0x0004
#define K_POLLERR           0x0008
#define K_POLLHUP           0x0010
#define K_POLLNVAL          0x0020

#define K_CLOCK_MONOTONIC   1

#define K_SYSLOG_READ_ALL   3
#define K_SYSLOG_SIZE_BUF   10

#define K_EAGAIN            11
#define K_EINTR             4

#define K_SIGHUP            1
#define K_SIGINT            2
#define K_SIGPIPE           13
#define K_SIGTERM           15

struct k_utsname {
    char sysname[65];
    char nodename[65];
    char release[65];
    char version[65];
    char machine[65];
    char domainname[65];
};

struct k_timespec {
    int64_t tv_sec;
    int64_t tv_nsec;
};

struct k_pollfd {
    int   fd;
    short events;
    short revents;
};

struct k_dirent64 {
    uint64_t d_ino;
    int64_t  d_off;
    uint16_t d_reclen;
    uint8_t  d_type;
    char     d_name[];
};

#define K_DT_DIR            4
#define K_DT_REG            8
#define K_DT_LNK            10

struct k_stat {
    unsigned long st_dev;
    unsigned long st_ino;
    unsigned int  st_mode;
    unsigned int  st_nlink;
    unsigned int  st_uid;
    unsigned int  st_gid;
    unsigned long st_rdev;
    unsigned long __pad1;
    long          st_size;
    int           st_blksize;
    int           __pad2;
    long          st_blocks;
    long          st_atime_s;
    unsigned long st_atime_ns;
    long          st_mtime_s;
    unsigned long st_mtime_ns;
    long          st_ctime_s;
    unsigned long st_ctime_ns;
    unsigned int  __unused4;
    unsigned int  __unused5;
};

struct k_termios {
    k_tcflag_t c_iflag;
    k_tcflag_t c_oflag;
    k_tcflag_t c_cflag;
    k_tcflag_t c_lflag;
    k_cc_t     c_line;
    k_cc_t     c_cc[19];
};

struct k_sigaction {
    void         *sa_handler_ptr;
    unsigned long sa_flags;
    void         *sa_restorer;
    uint64_t      sa_mask;
};

static inline long k_syscall0(long n) {
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0");
    __asm__ volatile("svc #0" : "=r"(x0) : "r"(x8) : "memory");
    return x0;
}

static inline long k_syscall1(long n, long a0) {
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0") = a0;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x8) : "memory");
    return x0;
}

static inline long k_syscall2(long n, long a0, long a1) {
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0") = a0;
    register long x1 __asm__("x1") = a1;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x8), "r"(x1) : "memory");
    return x0;
}

static inline long k_syscall3(long n, long a0, long a1, long a2) {
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0") = a0;
    register long x1 __asm__("x1") = a1;
    register long x2 __asm__("x2") = a2;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2) : "memory");
    return x0;
}

static inline long k_syscall4(long n, long a0, long a1, long a2, long a3) {
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0") = a0;
    register long x1 __asm__("x1") = a1;
    register long x2 __asm__("x2") = a2;
    register long x3 __asm__("x3") = a3;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2), "r"(x3) : "memory");
    return x0;
}

static inline long k_syscall5(long n, long a0, long a1, long a2, long a3, long a4) {
    register long x8 __asm__("x8") = n;
    register long x0 __asm__("x0") = a0;
    register long x1 __asm__("x1") = a1;
    register long x2 __asm__("x2") = a2;
    register long x3 __asm__("x3") = a3;
    register long x4 __asm__("x4") = a4;
    __asm__ volatile("svc #0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2), "r"(x3), "r"(x4) : "memory");
    return x0;
}

static inline int k_open(const char *path, int flags, k_mode_t mode) {
    return (int)k_syscall4(K_NR_openat, K_AT_FDCWD, (long)path, flags, mode);
}
static inline int k_close(int fd) {
    return (int)k_syscall1(K_NR_close, fd);
}
static inline k_ssize_t k_read(int fd, void *buf, size_t count) {
    return (k_ssize_t)k_syscall3(K_NR_read, fd, (long)buf, (long)count);
}
static inline k_ssize_t k_write(int fd, const void *buf, size_t count) {
    return (k_ssize_t)k_syscall3(K_NR_write, fd, (long)buf, (long)count);
}
static inline int k_mkdir(const char *path, k_mode_t mode) {
    return (int)k_syscall3(K_NR_mkdirat, K_AT_FDCWD, (long)path, mode);
}
static inline int k_unlink(const char *path) {
    return (int)k_syscall3(K_NR_unlinkat, K_AT_FDCWD, (long)path, 0);
}
static inline int k_rmdir(const char *path) {
    return (int)k_syscall3(K_NR_unlinkat, K_AT_FDCWD, (long)path, K_AT_REMOVEDIR);
}
static inline int k_symlink(const char *target, const char *linkpath) {
    return (int)k_syscall3(K_NR_symlinkat, (long)target, K_AT_FDCWD, (long)linkpath);
}
static inline k_ssize_t k_readlink(const char *path, char *buf, size_t bufsz) {
    return (k_ssize_t)k_syscall4(K_NR_readlinkat, K_AT_FDCWD, (long)path, (long)buf, (long)bufsz);
}
static inline int k_mknod(const char *path, k_mode_t mode, unsigned long dev) {
    return (int)k_syscall4(K_NR_mknodat, K_AT_FDCWD, (long)path, mode, (long)dev);
}
static inline int k_mount(const char *src, const char *tgt, const char *fstype,
                          unsigned long flags, const void *data) {
    return (int)k_syscall5(K_NR_mount, (long)src, (long)tgt, (long)fstype, (long)flags, (long)data);
}
static inline int k_fstat(int fd, struct k_stat *st) {
    return (int)k_syscall2(K_NR_fstat, fd, (long)st);
}
static inline int k_stat(const char *path, struct k_stat *st) {
    return (int)k_syscall4(K_NR_newfstatat, K_AT_FDCWD, (long)path, (long)st, 0);
}
static inline long k_getdents64(int fd, void *dirp, size_t count) {
    return k_syscall3(K_NR_getdents64, fd, (long)dirp, (long)count);
}
static inline int k_ioctl(int fd, unsigned long req, void *arg) {
    return (int)k_syscall3(K_NR_ioctl, fd, (long)req, (long)arg);
}
static inline int k_ppoll(struct k_pollfd *fds, size_t nfds, const struct k_timespec *tmo) {
    return (int)k_syscall5(K_NR_ppoll, (long)fds, (long)nfds, (long)tmo, 0, 8);
}
static inline int k_nanosleep(const struct k_timespec *req) {
    return (int)k_syscall2(K_NR_nanosleep, (long)req, 0);
}
static inline int k_clock_gettime(int clk_id, struct k_timespec *tp) {
    return (int)k_syscall2(K_NR_clock_gettime, clk_id, (long)tp);
}
static inline int k_uname(struct k_utsname *buf) {
    return (int)k_syscall1(K_NR_uname, (long)buf);
}
static inline int k_syslog(int type, char *buf, int len) {
    return (int)k_syscall3(K_NR_syslog, type, (long)buf, len);
}
static inline void k_ignore_signal(int sig) {
    struct k_sigaction sa;
    sa.sa_handler_ptr = (void *)1UL; /* SIG_IGN */
    sa.sa_flags = 0x10000000UL;      /* SA_RESTART */
    sa.sa_restorer = (void *)0;
    sa.sa_mask = 0;
    (void)k_syscall4(K_NR_rt_sigaction, sig, (long)&sa, 0, 8);
}
static inline unsigned long k_makedev(unsigned int maj, unsigned int min) {
    return (((unsigned long)(min) & 0xffUL) |
            (((unsigned long)(maj) & 0xfffUL) << 8) |
            (((unsigned long)(min) & ~0xffUL) << 12) |
            (((unsigned long)(maj) & ~0xfffUL) << 32));
}

#else /* KHAJE_HOST_TEST */

#define _GNU_SOURCE
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <sys/syscall.h>
#include <errno.h>
#include <time.h>
#include <dirent.h>
#include <string.h>

typedef ssize_t  k_ssize_t;
typedef mode_t   k_mode_t;

#define K_O_RDONLY      O_RDONLY
#define K_O_WRONLY      O_WRONLY
#define K_O_RDWR        O_RDWR
#define K_O_NOCTTY      O_NOCTTY
#define K_O_NONBLOCK    O_NONBLOCK
#define K_O_DIRECTORY   O_DIRECTORY
#define K_O_NOFOLLOW    O_NOFOLLOW
#define K_S_IFMT        S_IFMT
#define K_S_IFDIR       S_IFDIR
#define K_S_IFREG       S_IFREG
#define K_S_IFLNK       S_IFLNK
#define K_DT_DIR        DT_DIR
#define K_DT_REG        DT_REG
#define K_DT_LNK        DT_LNK
#define K_SYSLOG_READ_ALL 3
#define K_EAGAIN        EAGAIN
#define K_EINTR         EINTR

struct k_utsname {
    char sysname[65];
    char nodename[65];
    char release[65];
    char version[65];
    char machine[65];
    char domainname[65];
};

struct k_stat {
    unsigned int st_mode;
    long         st_size;
};

struct k_dirent64 {
    uint64_t d_ino;
    int64_t  d_off;
    uint16_t d_reclen;
    uint8_t  d_type;
    char     d_name[];
};

/* Host test harness hooks (implemented in test_host.c) */
extern const char *khaje_test_root_prefix(void);
extern int khaje_test_syslog(int type, char *buf, int len);
extern int khaje_test_uname(struct k_utsname *u);

static inline void khaje_map_path(const char *path, char *out, size_t outsz) {
    const char *pfx = khaje_test_root_prefix();
    size_t i = 0;
    if (pfx && pfx[0] && path[0] == '/') {
        while (pfx[i] && i + 1 < outsz) { out[i] = pfx[i]; i++; }
    }
    size_t j = 0;
    while (path[j] && i + 1 < outsz) { out[i++] = path[j++]; }
    out[i] = '\0';
}

static inline int k_open(const char *path, int flags, k_mode_t mode) {
    char realp[1024];
    khaje_map_path(path, realp, sizeof(realp));
    int r = open(realp, flags, mode);
    return (r < 0) ? -errno : r;
}
static inline int k_close(int fd) { return close(fd); }
static inline k_ssize_t k_read(int fd, void *buf, size_t count) {
    ssize_t r = read(fd, buf, count);
    return (r < 0) ? -errno : r;
}
static inline k_ssize_t k_write(int fd, const void *buf, size_t count) {
    ssize_t r = write(fd, buf, count);
    return (r < 0) ? -errno : r;
}
static inline k_ssize_t k_readlink(const char *path, char *buf, size_t bufsz) {
    char realp[1024];
    khaje_map_path(path, realp, sizeof(realp));
    ssize_t r = readlink(realp, buf, bufsz);
    return (r < 0) ? -errno : r;
}
static inline int k_fstat(int fd, struct k_stat *st) {
    struct stat hs;
    if (fstat(fd, &hs) < 0) return -errno;
    st->st_mode = hs.st_mode;
    st->st_size = hs.st_size;
    return 0;
}
static inline int k_stat(const char *path, struct k_stat *st) {
    char realp[1024];
    khaje_map_path(path, realp, sizeof(realp));
    struct stat hs;
    if (stat(realp, &hs) < 0) return -errno;
    st->st_mode = hs.st_mode;
    st->st_size = hs.st_size;
    return 0;
}
static inline long k_getdents64(int fd, void *dirp, size_t count) {
    long r = syscall(SYS_getdents64, fd, dirp, count);
    return (r < 0) ? -errno : r;
}
static inline int k_uname(struct k_utsname *buf) { return khaje_test_uname(buf); }
static inline int k_syslog(int type, char *buf, int len) { return khaje_test_syslog(type, buf, len); }

#endif /* KHAJE_FREESTANDING */

/* Minimal zero-dependency string & formatting helpers */
static inline size_t k_strlen(const char *s) {
    size_t n = 0;
    while (s && s[n]) n++;
    return n;
}

static inline int k_strcmp(const char *a, const char *b) {
    while (*a && (*a == *b)) { a++; b++; }
    return (unsigned char)*a - (unsigned char)*b;
}

static inline int k_strncmp(const char *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (a[i] != b[i] || a[i] == '\0')
            return (unsigned char)a[i] - (unsigned char)b[i];
    }
    return 0;
}

static inline void *k_memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    for (size_t i = 0; i < n; i++) d[i] = s[i];
    return dst;
}

static inline void *k_memset(void *dst, int v, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    for (size_t i = 0; i < n; i++) d[i] = (uint8_t)v;
    return dst;
}

static inline char k_tolower(char c) {
    return (c >= 'A' && c <= 'Z') ? (char)(c + ('a' - 'A')) : c;
}

static inline int k_strcasestr_match(const char *haystack, size_t hlen, const char *needle) {
    size_t nlen = k_strlen(needle);
    if (nlen == 0) return 1;
    if (nlen > hlen) return 0;
    for (size_t i = 0; i <= hlen - nlen; i++) {
        size_t j = 0;
        while (j < nlen && k_tolower(haystack[i + j]) == k_tolower(needle[j])) j++;
        if (j == nlen) return 1;
    }
    return 0;
}

static inline size_t k_u64_to_str(uint64_t v, char *out) {
    char tmp[24];
    size_t n = 0;
    if (v == 0) { out[0] = '0'; out[1] = '\0'; return 1; }
    while (v > 0) { tmp[n++] = (char)('0' + (v % 10)); v /= 10; }
    for (size_t i = 0; i < n; i++) out[i] = tmp[n - 1 - i];
    out[n] = '\0';
    return n;
}

static inline size_t k_i64_to_str(int64_t v, char *out) {
    if (v < 0) {
        out[0] = '-';
        return 1 + k_u64_to_str((uint64_t)(-(v + 1)) + 1ULL, out + 1);
    }
    return k_u64_to_str((uint64_t)v, out);
}

static inline int k_parse_u32(const char *s, uint32_t *out) {
    uint64_t acc = 0;
    size_t i = 0;
    if (!s || !s[0]) return -1;
    while (s[i] >= '0' && s[i] <= '9') {
        acc = acc * 10 + (uint64_t)(s[i] - '0');
        if (acc > 0xFFFFFFFFULL) return -1;
        i++;
    }
    if (i == 0 || (s[i] != '\0' && s[i] != ' ' && s[i] != '\t' && s[i] != '\r' && s[i] != '\n'))
        return -1;
    *out = (uint32_t)acc;
    return 0;
}

#endif /* KHAJE_SYS_COMPAT_H */
