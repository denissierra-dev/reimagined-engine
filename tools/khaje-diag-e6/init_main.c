/*
 * Khaje Core Linux 6.6 — E6 Interactive Diagnostic Environment (PID 1 /init)
 *
 * Strictly freestanding static AArch64 binary (-nostdlib -static).
 * Preserves E5 proven boot sequence, adds debugfs mount, Dual-ACM USB gadget
 * (with automatic E5 Single-ACM fallback), separated static/dynamic telemetry,
 * and a read-only allowlisted interactive diagnostic shell.
 */
#include "sys_compat.h"
#include "security.h"
#include "diag_core.h"

/* ELF .data and .bss integrity probes (checked at PID 1 entry) */
static volatile uint32_t g_elf_data_probe = 0x5A66E601u;
static volatile uint32_t g_elf_bss_probe;

static struct diag_boot_state g_boot_state;

struct tty_ctx {
    int fd;
    int max_wait_ms;
};

static int64_t monotonic_ms(void) {
    struct k_timespec ts;
    if (k_clock_gettime(K_CLOCK_MONOTONIC, &ts) == 0)
        return ts.tv_sec * 1000LL + ts.tv_nsec / 1000000LL;
    return 0;
}

static void sleep_ms(int ms) {
    struct k_timespec req;
    req.tv_sec = ms / 1000;
    req.tv_nsec = (int64_t)(ms % 1000) * 1000000LL;
    (void)k_nanosleep(&req);
}

/* Bounded non-blocking writer so a detached host port never stalls PID 1 */
static void tty_write_cb(void *vctx, const char *buf, size_t len) {
    struct tty_ctx *ctx = (struct tty_ctx *)vctx;
    if (!ctx || ctx->fd < 0 || !buf || len == 0)
        return;

    size_t sent = 0;
    while (sent < len) {
        k_ssize_t r = k_write(ctx->fd, buf + sent, len - sent);
        if (r > 0) {
            sent += (size_t)r;
            continue;
        }
        if (r == -K_EINTR)
            continue;
        if (r == -K_EAGAIN) {
            if (ctx->max_wait_ms <= 0)
                break;
            struct k_pollfd pfd;
            pfd.fd = ctx->fd;
            pfd.events = K_POLLOUT;
            pfd.revents = 0;
            struct k_timespec tmo;
            tmo.tv_sec = ctx->max_wait_ms / 1000;
            tmo.tv_nsec = (int64_t)(ctx->max_wait_ms % 1000) * 1000000LL;
            int pr = k_ppoll(&pfd, 1, &tmo);
            if (pr <= 0 || !(pfd.revents & K_POLLOUT))
                break;
            continue;
        }
        /* Unrecoverable/transient host disconnect: drop remainder cleanly */
        break;
    }
}

/* One-time boot-only write helper strictly for ConfigFS USB gadget setup */
static int configfs_write_str(const char *path, const char *val) {
    int fd = k_open(path, K_O_WRONLY, 0);
    if (fd < 0) return fd;
    size_t n = k_strlen(val);
    k_ssize_t w = k_write(fd, val, n);
    k_close(fd);
    return (w == (k_ssize_t)n) ? 0 : (w < 0 ? (int)w : -1);
}

/* Ensure character device node exists by reading major:minor from sysfs */
static int ensure_chrdev(const char *sys_dev_path, const char *dev_path) {
    struct k_stat st;
    if (k_stat(dev_path, &st) == 0)
        return 1;

    int fd = k_open(sys_dev_path, K_O_RDONLY, 0);
    if (fd < 0)
        return 0;
    char buf[32];
    k_ssize_t n = k_read(fd, buf, sizeof(buf) - 1);
    k_close(fd);
    if (n <= 0)
        return 0;
    buf[n] = '\0';

    unsigned int maj = 0, min = 0;
    size_t i = 0;
    while (buf[i] >= '0' && buf[i] <= '9') { maj = maj * 10 + (unsigned int)(buf[i++] - '0'); }
    if (buf[i] != ':') return 0;
    i++;
    while (buf[i] >= '0' && buf[i] <= '9') { min = min * 10 + (unsigned int)(buf[i++] - '0'); }

    (void)k_mknod(dev_path, K_S_IFCHR | 0600, k_makedev(maj, min));
    return (k_stat(dev_path, &st) == 0) ? 1 : 0;
}

static void configure_tty_raw(int fd) {
    struct k_termios t;
    if (k_ioctl(fd, K_TCGETS, &t) == 0) {
        t.c_iflag &= ~(0x001u | 0x002u | 0x008u | 0x020u | 0x040u | 0x080u | 0x100u | 0x400u);
        t.c_oflag &= ~(0x01u); /* disable OPOST; we emit \r\n explicitly */
        t.c_lflag &= ~(0x00001u | 0x00002u | 0x00008u | 0x00040u | 0x08000u);
        t.c_cflag = (t.c_cflag & ~(0x0030u | 0x0100u)) | 0x0030u; /* CS8 */
        (void)k_ioctl(fd, K_TCSETS, &t);
    }
}

/* Discover first UDC name in /sys/class/udc (e.g., 4e00000.usb) */
static int find_first_udc(char *out, size_t outsz) {
    static uint8_t dbuf[2048];
    out[0] = '\0';
    for (int tries = 0; tries < 60; tries++) {
        int fd = k_open("/sys/class/udc", K_O_RDONLY | K_O_DIRECTORY, 0);
        if (fd >= 0) {
            long n = k_getdents64(fd, dbuf, sizeof(dbuf));
            k_close(fd);
            long off = 0;
            while (off < n) {
                struct k_dirent64 *d = (struct k_dirent64 *)(dbuf + off);
                if (k_strcmp(d->d_name, ".") != 0 && k_strcmp(d->d_name, "..") != 0) {
                    size_t l = k_strlen(d->d_name);
                    if (l > 0 && l < outsz) {
                        k_memcpy(out, d->d_name, l + 1);
                        return 1;
                    }
                }
                off += d->d_reclen;
            }
        }
        sleep_ms(100);
    }
    return 0;
}

static void setup_usb_acm_gadget(struct diag_boot_state *st) {
    const char *g = "/sys/kernel/config/usb_gadget/khaje_diag";

    (void)k_mkdir(g, 0755);
    (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/idVendor", "0x1d6b\n");
    (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/idProduct", "0x0104\n");
    (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/bcdUSB", "0x0200\n");

    (void)k_mkdir("/sys/kernel/config/usb_gadget/khaje_diag/strings/0x409", 0755);
    (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/strings/0x409/manufacturer", "KhajeCore6.6\n");
    (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/strings/0x409/product", "SM-A235M E6 Interactive Diag\n");
    (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/strings/0x409/serialnumber", "KHAJE66E6DIAG\n");

    (void)k_mkdir("/sys/kernel/config/usb_gadget/khaje_diag/configs/c.1", 0755);
    (void)k_mkdir("/sys/kernel/config/usb_gadget/khaje_diag/configs/c.1/strings/0x409", 0755);

    (void)k_mkdir("/sys/kernel/config/usb_gadget/khaje_diag/functions/acm.usb0", 0755);
    (void)k_symlink("/sys/kernel/config/usb_gadget/khaje_diag/functions/acm.usb0",
                    "/sys/kernel/config/usb_gadget/khaje_diag/configs/c.1/acm.usb0");

    if (!find_first_udc(st->udc_name, sizeof(st->udc_name))) {
        st->acm_bound = 0;
        st->dual_acm = 0;
        return;
    }

    /* Attempt Dual-ACM (ttyGS0 telemetry + ttyGS1 interactive shell) with IAD class */
    int rc_acm1 = k_mkdir("/sys/kernel/config/usb_gadget/khaje_diag/functions/acm.usb1", 0755);
    int rc_lnk1 = -1;
    if (rc_acm1 == 0) {
        rc_lnk1 = k_symlink("/sys/kernel/config/usb_gadget/khaje_diag/functions/acm.usb1",
                            "/sys/kernel/config/usb_gadget/khaje_diag/configs/c.1/acm.usb1");
    }

    char udc_nl[72];
    size_t ul = k_strlen(st->udc_name);
    k_memcpy(udc_nl, st->udc_name, ul);
    udc_nl[ul] = '\n';
    udc_nl[ul + 1] = '\0';

    if (rc_acm1 == 0 && rc_lnk1 == 0) {
        (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/bDeviceClass", "0xef\n");
        (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/bDeviceSubClass", "0x02\n");
        (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/bDeviceProtocol", "0x01\n");
        (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/configs/c.1/strings/0x409/configuration", "E6 Dual ACM Diag\n");
        if (configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/UDC", udc_nl) == 0) {
            st->dual_acm = 1;
            st->acm_bound = 1;
            return;
        }
        /* Dual-ACM bind failed: cleanly roll back to proven E5 Single-ACM */
        (void)k_unlink("/sys/kernel/config/usb_gadget/khaje_diag/configs/c.1/acm.usb1");
        (void)k_rmdir("/sys/kernel/config/usb_gadget/khaje_diag/functions/acm.usb1");
    }

    (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/bDeviceClass", "0x00\n");
    (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/bDeviceSubClass", "0x00\n");
    (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/bDeviceProtocol", "0x00\n");
    (void)configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/configs/c.1/strings/0x409/configuration", "E6 ACM Diag\n");
    st->dual_acm = 0;
    st->acm_bound = (configfs_write_str("/sys/kernel/config/usb_gadget/khaje_diag/UDC", udc_nl) == 0) ? 1 : 0;
}

static void log_boot_banner_to_dev(const char *dev_path, const struct diag_boot_state *st) {
    int fd = k_open(dev_path, K_O_WRONLY | K_O_NONBLOCK, 0);
    if (fd < 0) return;
    struct tty_ctx ctx = { .fd = fd, .max_wait_ms = 0 };
    diag_emit_static_info(st, tty_write_cb, &ctx);
    k_close(fd);
}

struct shell_line_state {
    char   buf[256];
    size_t len;
    int    welcomed;
    int    last_was_cr;
};

static void emit_prompt(struct tty_ctx *ctx) {
    static const char p[] = "khaje66-e6> ";
    tty_write_cb(ctx, p, sizeof(p) - 1);
}

static void handle_shell_rx(struct diag_boot_state *st, struct tty_ctx *ctx,
                            struct shell_line_state *ls, const char *rx, size_t n) {
    if (!ls->welcomed) {
        ls->welcomed = 1;
        diag_emit_welcome(st, tty_write_cb, ctx);
        emit_prompt(ctx);
    }

    for (size_t i = 0; i < n; i++) {
        unsigned char c = (unsigned char)rx[i];
        if (c == '\n' && ls->last_was_cr) {
            ls->last_was_cr = 0;
            continue;
        }
        ls->last_was_cr = (c == '\r');

        if (c == '\r' || c == '\n') {
            tty_write_cb(ctx, "\r\n", 2);
            ls->buf[ls->len] = '\0';
            if (ls->len > 0) {
                diag_exec_command(st, ls->buf, tty_write_cb, ctx);
            }
            ls->len = 0;
            emit_prompt(ctx);
        } else if (c == 0x03) { /* Ctrl-C: clear line, never terminate PID 1 */
            ls->len = 0;
            tty_write_cb(ctx, "^C\r\n", 4);
            emit_prompt(ctx);
        } else if (c == 0x7f || c == 0x08) { /* Backspace / DEL */
            if (ls->len > 0) {
                ls->len--;
                tty_write_cb(ctx, "\b \b", 3);
            }
        } else if (c >= 0x20 && c <= 0x7e) {
            if (ls->len + 1 < sizeof(ls->buf)) {
                ls->buf[ls->len++] = (char)c;
                char ch = (char)c;
                tty_write_cb(ctx, &ch, 1);
            }
        }
    }
}

void khaje_init_main(void) {
    /* PID 1 must never terminate on signals */
    k_ignore_signal(K_SIGHUP);
    k_ignore_signal(K_SIGINT);
    k_ignore_signal(K_SIGPIPE);
    k_ignore_signal(K_SIGTERM);

    struct diag_boot_state *st = &g_boot_state;
    k_memset(st, 0, sizeof(*st));
    st->elf_data_ok = (g_elf_data_probe == 0x5A66E601u) ? 1 : 0;
    st->elf_bss_ok  = (g_elf_bss_probe == 0u) ? 1 : 0;
    st->telemetry_enabled = 1;

    /* Mount ONLY pseudo-filesystems (NEVER block devices / DATA / SYSTEM / VENDOR / UFS) */
    (void)k_mkdir("/dev", 0755);
    (void)k_mkdir("/proc", 0755);
    (void)k_mkdir("/sys", 0755);

    st->rc_devtmpfs = k_mount("devtmpfs", "/dev", "devtmpfs", K_MS_NOSUID, "mode=0755");
    if (st->rc_devtmpfs != 0)
        st->rc_dev_tmpfs = k_mount("tmpfs", "/dev", "tmpfs", K_MS_NOSUID, "mode=0755");
    st->rc_proc = k_mount("proc", "/proc", "proc", K_MS_NOSUID | K_MS_NODEV | K_MS_NOEXEC, NULL);
    st->rc_sysfs = k_mount("sysfs", "/sys", "sysfs", K_MS_NOSUID | K_MS_NODEV | K_MS_NOEXEC, NULL);

    /* Mount debugfs (unlocks devices_deferred, clk_summary, regulator_summary), configfs & pstore */
    st->rc_debugfs = k_mount("debugfs", "/sys/kernel/debug", "debugfs",
                             K_MS_NOSUID | K_MS_NODEV | K_MS_NOEXEC, NULL);
    st->rc_configfs = k_mount("configfs", "/sys/kernel/config", "configfs",
                              K_MS_NOSUID | K_MS_NODEV | K_MS_NOEXEC, NULL);
    st->rc_pstore = k_mount("pstore", "/sys/fs/pstore", "pstore",
                            K_MS_NOSUID | K_MS_NODEV | K_MS_NOEXEC, NULL);

    st->dev_kmsg = ensure_chrdev("/sys/class/mem/kmsg/dev", "/dev/kmsg");
    st->dev_console = ensure_chrdev("/sys/class/tty/console/dev", "/dev/console");
    st->dev_pmsg0 = ensure_chrdev("/sys/class/pmsg/pmsg0/dev", "/dev/pmsg0");

    /* Bring up Dual-ACM (or E5 Single-ACM fallback) on 4e00000.usb */
    setup_usb_acm_gadget(st);

    /* Wait briefly for u_serial ttyGS nodes */
    for (int i = 0; i < 40; i++) {
        st->dev_ttygs0 = ensure_chrdev("/sys/class/tty/ttyGS0/dev", "/dev/ttyGS0");
        if (st->dual_acm)
            st->dev_ttygs1 = ensure_chrdev("/sys/class/tty/ttyGS1/dev", "/dev/ttyGS1");
        if (st->dev_ttygs0 && (!st->dual_acm || st->dev_ttygs1))
            break;
        sleep_ms(50);
    }

    /* Collect immutable static boot metadata once */
    diag_collect_static_info(st);

    /* Record boot evidence to /dev/kmsg and /dev/pmsg0 */
    log_boot_banner_to_dev("/dev/kmsg", st);
    log_boot_banner_to_dev("/dev/pmsg0", st);

    int fd_telem = -1;
    int fd_shell = -1;

    if (st->dev_ttygs0) {
        fd_telem = k_open("/dev/ttyGS0", K_O_RDWR | K_O_NOCTTY | K_O_NONBLOCK, 0);
        if (fd_telem >= 0) configure_tty_raw(fd_telem);
    }
    if (st->dual_acm && st->dev_ttygs1) {
        fd_shell = k_open("/dev/ttyGS1", K_O_RDWR | K_O_NOCTTY | K_O_NONBLOCK, 0);
        if (fd_shell >= 0) configure_tty_raw(fd_shell);
    } else {
        /* Single-ACM fallback: share ttyGS0 for shell + periodic telemetry */
        fd_shell = fd_telem;
    }

    struct tty_ctx telem_ctx = { .fd = fd_telem, .max_wait_ms = 50 };
    struct tty_ctx shell_ctx = { .fd = fd_shell, .max_wait_ms = 2000 };
    struct shell_line_state sh_state;
    k_memset(&sh_state, 0, sizeof(sh_state));

    int64_t next_telem_ms = monotonic_ms();
    int64_t quiet_until_ms = 0;
    uint64_t static_repeat = 0;

    /* Main PID 1 event loop (never exits) */
    for (;;) {
        int64_t now = monotonic_ms();

        /* Periodic dynamic telemetry every 5000 ms */
        if (fd_telem >= 0 && now >= next_telem_ms) {
            int allow_emit = st->dual_acm ? 1 : (st->telemetry_enabled && now >= quiet_until_ms);
            if (allow_emit) {
                /* Re-emit static metadata every 12 ticks (60s) so late listeners see both */
                if ((static_repeat % 12ULL) == 0ULL)
                    diag_emit_static_info(st, tty_write_cb, &telem_ctx);
                static_repeat++;
                diag_emit_dynamic_telemetry(st, tty_write_cb, &telem_ctx);
            }
            next_telem_ms = now + 5000LL;
        }

        /* Re-open ttyGS nodes if initially unavailable */
        if (fd_telem < 0 && st->acm_bound) {
            if (ensure_chrdev("/sys/class/tty/ttyGS0/dev", "/dev/ttyGS0")) {
                st->dev_ttygs0 = 1;
                fd_telem = k_open("/dev/ttyGS0", K_O_RDWR | K_O_NOCTTY | K_O_NONBLOCK, 0);
                if (fd_telem >= 0) {
                    configure_tty_raw(fd_telem);
                    telem_ctx.fd = fd_telem;
                    if (!st->dual_acm) { fd_shell = fd_telem; shell_ctx.fd = fd_shell; }
                }
            }
        }
        if (st->dual_acm && fd_shell < 0 && st->acm_bound) {
            if (ensure_chrdev("/sys/class/tty/ttyGS1/dev", "/dev/ttyGS1")) {
                st->dev_ttygs1 = 1;
                fd_shell = k_open("/dev/ttyGS1", K_O_RDWR | K_O_NOCTTY | K_O_NONBLOCK, 0);
                if (fd_shell >= 0) {
                    configure_tty_raw(fd_shell);
                    shell_ctx.fd = fd_shell;
                }
            }
        }

        struct k_pollfd pfds[2];
        size_t nfds = 0;
        int shell_idx = -1, telem_idx = -1;

        if (fd_shell >= 0) {
            shell_idx = (int)nfds;
            pfds[nfds].fd = fd_shell;
            pfds[nfds].events = K_POLLIN;
            pfds[nfds].revents = 0;
            nfds++;
        }
        if (fd_telem >= 0 && fd_telem != fd_shell) {
            telem_idx = (int)nfds;
            pfds[nfds].fd = fd_telem;
            pfds[nfds].events = K_POLLIN;
            pfds[nfds].revents = 0;
            nfds++;
        }

        if (nfds == 0) {
            sleep_ms(500);
            continue;
        }

        struct k_timespec tmo = { .tv_sec = 0, .tv_nsec = 250000000LL };
        int pr = k_ppoll(pfds, nfds, &tmo);
        if (pr > 0) {
            char rx[128];
            if (shell_idx >= 0 && (pfds[shell_idx].revents & K_POLLIN)) {
                k_ssize_t r = k_read(fd_shell, rx, sizeof(rx));
                if (r > 0) {
                    if (!st->dual_acm)
                        quiet_until_ms = monotonic_ms() + 30000LL;
                    handle_shell_rx(st, &shell_ctx, &sh_state, rx, (size_t)r);
                }
            }
            if (telem_idx >= 0 && (pfds[telem_idx].revents & K_POLLIN)) {
                /* Drain telemetry port RX; emit immediate static+telemetry on newline */
                k_ssize_t r = k_read(fd_telem, rx, sizeof(rx));
                if (r > 0) {
                    for (k_ssize_t i = 0; i < r; i++) {
                        if (rx[i] == '\r' || rx[i] == '\n') {
                            diag_emit_static_info(st, tty_write_cb, &telem_ctx);
                            diag_emit_dynamic_telemetry(st, tty_write_cb, &telem_ctx);
                            break;
                        }
                    }
                }
            }
        }
    }
}

/* Freestanding AArch64 entry point (never exits PID 1) */
__asm__(
    ".global _start\n"
    ".type _start, %function\n"
    "_start:\n"
    "  mov x0, sp\n"
    "  and x0, x0, #-16\n"
    "  mov sp, x0\n"
    "  bl khaje_init_main\n"
    "1:\n"
    "  wfe\n"
    "  b 1b\n"
);
