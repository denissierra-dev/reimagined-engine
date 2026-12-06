/*
 * Khaje Core Linux 6.6 — E6 Diagnostic Core, Dynamic Telemetry & Restricted Shell
 *
 * Implements:
 *  - Fase C: Read-only access to all verified Linux 6.6 diagnostic interfaces
 *  - Fase D: Separated static boot info & live dynamic telemetry
 *  - Fase E: Strict read-only allowlist enforcement (zero writes to sysfs/proc/block/mem)
 */
#include "sys_compat.h"
#include "security.h"
#include "diag_core.h"

/* Static .bss buffer for dmesg reads (zero impact on initramfs.cpio.gz size) */
#define KHAJE_DMESG_MAX 262144
static char g_dmesg_buf[KHAJE_DMESG_MAX];
static char g_file_buf[16384];
static uint8_t g_dent_buf[8192];

static void wr_str(diag_write_fn wr, void *ctx, const char *s) {
    if (s && s[0])
        wr(ctx, s, k_strlen(s));
}

static void wr_nl(diag_write_fn wr, void *ctx) {
    wr(ctx, "\r\n", 2);
}

static void wr_line(diag_write_fn wr, void *ctx, const char *s) {
    wr_str(wr, ctx, s);
    wr_nl(wr, ctx);
}

static void wr_u64(diag_write_fn wr, void *ctx, uint64_t v) {
    char num[24];
    size_t n = k_u64_to_str(v, num);
    wr(ctx, num, n);
}

static void wr_i64(diag_write_fn wr, void *ctx, int64_t v) {
    char num[28];
    size_t n = k_i64_to_str(v, num);
    wr(ctx, num, n);
}

/* Write text normalizing lone '\n' to "\r\n" for clean serial terminals */
static void wr_text_crlf(diag_write_fn wr, void *ctx, const char *buf, size_t len) {
    size_t start = 0;
    for (size_t i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            if (i > start)
                wr(ctx, buf + start, i - start);
            if (i == 0 || buf[i - 1] != '\r')
                wr(ctx, "\r\n", 2);
            else
                wr(ctx, "\n", 1);
            start = i + 1;
        }
    }
    if (len > start)
        wr(ctx, buf + start, len - start);
}

/* Open strictly read-only after enforcing Fase E allowlist */
static int safe_open_ro(const char *path, int extra_flags) {
    if (!khaje_path_is_allowed(path))
        return -13; /* -EACCES */
    /* Avoid O_NOFOLLOW only for /proc/device-tree which is a kernel symlink */
    int flags = K_O_RDONLY | extra_flags;
    if (!khaje_path_is_proc_dt(path)) {
        /* Note: sysfs class/bus symlinks are resolved by kernel; disallow /dev links */
    }
    return k_open(path, flags, 0);
}

/* Read small file into buffer, NUL-terminated, trimming trailing CR/LF */
static k_ssize_t read_small_trimmed(const char *path, char *out, size_t outsz) {
    if (outsz == 0) return -1;
    out[0] = '\0';
    int fd = safe_open_ro(path, 0);
    if (fd < 0) return fd;
    k_ssize_t n = k_read(fd, out, outsz - 1);
    k_close(fd);
    if (n < 0) {
        out[0] = '\0';
        return n;
    }
    out[n] = '\0';
    while (n > 0 && (out[n - 1] == '\n' || out[n - 1] == '\r' || out[n - 1] == '\0')) {
        out[--n] = '\0';
    }
    return n;
}

/* Read NUL-separated DT property strings into comma-separated printable string */
static void read_dt_strings(const char *path, char *out, size_t outsz) {
    char raw[256];
    out[0] = '\0';
    int fd = safe_open_ro(path, 0);
    if (fd < 0) return;
    k_ssize_t n = k_read(fd, raw, sizeof(raw) - 1);
    k_close(fd);
    if (n <= 0) return;
    size_t pos = 0;
    for (k_ssize_t i = 0; i < n && pos + 2 < outsz; i++) {
        if (raw[i] == '\0') {
            if (i + 1 < n && pos + 3 < outsz) {
                out[pos++] = ',';
                out[pos++] = ' ';
            }
        } else if ((unsigned char)raw[i] >= 0x20 && (unsigned char)raw[i] <= 0x7e) {
            out[pos++] = raw[i];
        }
    }
    out[pos] = '\0';
}

/* Count non-dot entries in an allowlisted directory */
static int count_dir_entries(const char *path) {
    int fd = safe_open_ro(path, K_O_DIRECTORY);
    if (fd < 0) return -1;
    int count = 0;
    for (;;) {
        long n = k_getdents64(fd, g_dent_buf, sizeof(g_dent_buf));
        if (n <= 0) break;
        long off = 0;
        while (off < n) {
            struct k_dirent64 *d = (struct k_dirent64 *)(g_dent_buf + off);
            if (k_strcmp(d->d_name, ".") != 0 && k_strcmp(d->d_name, "..") != 0)
                count++;
            off += d->d_reclen;
        }
    }
    k_close(fd);
    return count;
}

/* Count lines in an allowlisted file */
static int count_file_lines(const char *path) {
    int fd = safe_open_ro(path, 0);
    if (fd < 0) return -1;
    int lines = 0;
    int non_empty = 0;
    for (;;) {
        k_ssize_t n = k_read(fd, g_file_buf, sizeof(g_file_buf));
        if (n <= 0) break;
        for (k_ssize_t i = 0; i < n; i++) {
            if (g_file_buf[i] == '\n') {
                if (non_empty) lines++;
                non_empty = 0;
            } else if (g_file_buf[i] != ' ' && g_file_buf[i] != '\t' && g_file_buf[i] != '\r') {
                non_empty = 1;
            }
        }
    }
    if (non_empty) lines++;
    k_close(fd);
    return lines;
}

/* Count CPUs in a range string like "0-7" or "0,2-3" */
static int count_cpu_range_str(const char *s) {
    int total = 0;
    size_t i = 0;
    while (s[i]) {
        while (s[i] == ' ' || s[i] == ',') i++;
        if (s[i] < '0' || s[i] > '9') break;
        int a = 0;
        while (s[i] >= '0' && s[i] <= '9') { a = a * 10 + (s[i] - '0'); i++; }
        if (s[i] == '-') {
            i++;
            int b = 0;
            while (s[i] >= '0' && s[i] <= '9') { b = b * 10 + (s[i] - '0'); i++; }
            if (b >= a) total += (b - a + 1);
        } else {
            total += 1;
        }
    }
    return total;
}

/* Parse key memory lines from fresh /proc/meminfo */
static void read_mem_summary(char *out, size_t outsz) {
    out[0] = '\0';
    int fd = safe_open_ro("/proc/meminfo", 0);
    if (fd < 0) {
        k_memcpy(out, "(unreadable)", 13);
        return;
    }
    k_ssize_t n = k_read(fd, g_file_buf, sizeof(g_file_buf) - 1);
    k_close(fd);
    if (n <= 0) {
        k_memcpy(out, "(empty)", 8);
        return;
    }
    g_file_buf[n] = '\0';

    size_t pos = 0;
    int found = 0;
    size_t i = 0;
    while (i < (size_t)n && found < 3) {
        size_t ls = i;
        while (i < (size_t)n && g_file_buf[i] != '\n') i++;
        size_t llen = i - ls;
        if (i < (size_t)n && g_file_buf[i] == '\n') i++;

        if ((llen >= 9 && k_strncmp(g_file_buf + ls, "MemTotal:", 9) == 0) ||
            (llen >= 8 && k_strncmp(g_file_buf + ls, "MemFree:", 8) == 0) ||
            (llen >= 13 && k_strncmp(g_file_buf + ls, "MemAvailable:", 13) == 0)) {
            if (found > 0 && pos + 4 < outsz) {
                out[pos++] = ' '; out[pos++] = '|'; out[pos++] = ' ';
            }
            /* Collapse multiple spaces for concise telemetry */
            int prev_sp = 0;
            for (size_t k = 0; k < llen && pos + 2 < outsz; k++) {
                char c = g_file_buf[ls + k];
                if (c == ' ' || c == '\t') {
                    if (!prev_sp) out[pos++] = ' ';
                    prev_sp = 1;
                } else {
                    out[pos++] = c;
                    prev_sp = 0;
                }
            }
            found++;
        }
    }
    out[pos] = '\0';
}

/* Check whether a dmesg line indicates a kernel error/warning */
static int line_is_kmsg_error(const char *line, size_t len) {
    /* Kernel printk priority prefix <0>..<4> (emerg..warn) */
    if (len >= 3 && line[0] == '<' && line[2] == '>' &&
        line[1] >= '0' && line[1] <= '4') {
        return 1;
    }
    if (k_strcasestr_match(line, len, "error") ||
        k_strcasestr_match(line, len, "panic") ||
        k_strcasestr_match(line, len, "oops") ||
        k_strcasestr_match(line, len, "bug:") ||
        k_strcasestr_match(line, len, "warning:") ||
        k_strcasestr_match(line, len, "failed") ||
        k_strcasestr_match(line, len, "violation") ||
        k_strcasestr_match(line, len, "unhandled fault")) {
        return 1;
    }
    return 0;
}

static int read_dmesg_buffer(int *err_lines_out, int *total_lines_out) {
    int n = k_syslog(K_SYSLOG_READ_ALL, g_dmesg_buf, KHAJE_DMESG_MAX - 1);
    if (n < 0) {
        if (err_lines_out) *err_lines_out = -1;
        if (total_lines_out) *total_lines_out = -1;
        return n;
    }
    g_dmesg_buf[n] = '\0';
    int errs = 0, lines = 0;
    size_t i = 0;
    while (i < (size_t)n) {
        size_t ls = i;
        while (i < (size_t)n && g_dmesg_buf[i] != '\n') i++;
        size_t llen = i - ls;
        if (i < (size_t)n && g_dmesg_buf[i] == '\n') i++;
        if (llen > 0) {
            lines++;
            if (line_is_kmsg_error(g_dmesg_buf + ls, llen))
                errs++;
        }
    }
    if (err_lines_out) *err_lines_out = errs;
    if (total_lines_out) *total_lines_out = lines;
    return n;
}

void diag_collect_static_info(struct diag_boot_state *st) {
    struct k_utsname u;
    k_memset(&u, 0, sizeof(u));
    if (k_uname(&u) == 0) {
        size_t p = 0;
        const char *parts[4] = { u.sysname, u.release, u.version, u.machine };
        for (int i = 0; i < 4; i++) {
            size_t l = k_strlen(parts[i]);
            if (i > 0 && p + 2 < sizeof(st->uname_str))
                st->uname_str[p++] = ' ';
            for (size_t k = 0; k < l && p + 1 < sizeof(st->uname_str); k++)
                st->uname_str[p++] = parts[i][k];
        }
        st->uname_str[p] = '\0';
    } else {
        k_memcpy(st->uname_str, "(uname failed)", 15);
    }

    if (read_small_trimmed("/proc/device-tree/model", st->dt_model, sizeof(st->dt_model)) <= 0)
        k_memcpy(st->dt_model, "(unreadable)", 13);

    read_dt_strings("/proc/device-tree/compatible", st->dt_compatible, sizeof(st->dt_compatible));
    if (!st->dt_compatible[0])
        k_memcpy(st->dt_compatible, "(unreadable)", 13);

    if (read_small_trimmed("/proc/cmdline", st->cmdline, sizeof(st->cmdline)) <= 0)
        k_memcpy(st->cmdline, "(unreadable)", 13);

    if (read_small_trimmed("/proc/uptime", st->boot_uptime, sizeof(st->boot_uptime)) <= 0)
        k_memcpy(st->boot_uptime, "(unreadable)", 13);

    if (read_small_trimmed("/sys/devices/system/cpu/possible", st->cpu_possible, sizeof(st->cpu_possible)) <= 0)
        k_memcpy(st->cpu_possible, "(unreadable)", 13);
}

void diag_emit_static_info(const struct diag_boot_state *st,
                           diag_write_fn wr, void *ctx) {
    wr_line(wr, ctx, "=== KHAJE_E6_STATIC_INFO ===");
    wr_line(wr, ctx, "KHAJE_CORE_E6_BOOT=OK");
    wr_line(wr, ctx, "ENV_VERSION=khaje-diag-e6-v1.0 (read-only)");
    wr_str(wr, ctx, "UNAME="); wr_line(wr, ctx, st->uname_str);
    wr_str(wr, ctx, "DT_MODEL="); wr_line(wr, ctx, st->dt_model);
    wr_str(wr, ctx, "DT_COMPATIBLE="); wr_line(wr, ctx, st->dt_compatible);
    wr_str(wr, ctx, "CMDLINE="); wr_line(wr, ctx, st->cmdline);
    wr_str(wr, ctx, "CPU_POSSIBLE="); wr_line(wr, ctx, st->cpu_possible);
    wr_str(wr, ctx, "BOOT_UPTIME_INITIAL="); wr_line(wr, ctx, st->boot_uptime);
    wr_str(wr, ctx, "ELF_RW_CHECK: data="); wr_i64(wr, ctx, st->elf_data_ok);
    wr_str(wr, ctx, " bss_zero="); wr_i64(wr, ctx, st->elf_bss_ok); wr_nl(wr, ctx);
    wr_str(wr, ctx, "MOUNTS: devtmpfs="); wr_i64(wr, ctx, st->rc_devtmpfs);
    wr_str(wr, ctx, " proc="); wr_i64(wr, ctx, st->rc_proc);
    wr_str(wr, ctx, " sysfs="); wr_i64(wr, ctx, st->rc_sysfs);
    wr_str(wr, ctx, " debugfs="); wr_i64(wr, ctx, st->rc_debugfs);
    wr_str(wr, ctx, " configfs="); wr_i64(wr, ctx, st->rc_configfs);
    wr_str(wr, ctx, " pstore="); wr_i64(wr, ctx, st->rc_pstore); wr_nl(wr, ctx);
    wr_str(wr, ctx, "DEVS: kmsg="); wr_i64(wr, ctx, st->dev_kmsg);
    wr_str(wr, ctx, " pmsg0="); wr_i64(wr, ctx, st->dev_pmsg0);
    wr_str(wr, ctx, " ttyGS0="); wr_i64(wr, ctx, st->dev_ttygs0);
    wr_str(wr, ctx, " ttyGS1="); wr_i64(wr, ctx, st->dev_ttygs1); wr_nl(wr, ctx);
    wr_str(wr, ctx, "USB_MODE=");
    wr_line(wr, ctx, st->dual_acm ? "DUAL_ACM (ttyGS0=telemetry, ttyGS1=shell)"
                                  : "SINGLE_ACM_FALLBACK (ttyGS0=telemetry+shell)");
    wr_str(wr, ctx, "USB_UDC="); wr_str(wr, ctx, st->udc_name[0] ? st->udc_name : "NONE");
    wr_line(wr, ctx, st->acm_bound ? " (ACM_BOUND)" : " (ACM_FAILED)");
    wr_line(wr, ctx, "SECURITY=READ_ONLY_ALLOWLIST (no-block-mount, no-dev-mem, no-mmio, no-net)");
    wr_line(wr, ctx, "=== KHAJE_E6_STATIC_INFO_END ===");
}

static void emit_thermal_summary(diag_write_fn wr, void *ctx, int verbose) {
    int fd = safe_open_ro("/sys/class/thermal", K_O_DIRECTORY);
    if (fd < 0) {
        wr_line(wr, ctx, verbose ? "THERMAL: /sys/class/thermal unavailable" : "none (sysfs unavailable)");
        return;
    }
    int zones = 0;
    for (;;) {
        long n = k_getdents64(fd, g_dent_buf, sizeof(g_dent_buf));
        if (n <= 0) break;
        long off = 0;
        while (off < n) {
            struct k_dirent64 *d = (struct k_dirent64 *)(g_dent_buf + off);
            if (k_strncmp(d->d_name, "thermal_zone", 12) == 0) {
                char ptype[128], ptemp[128], ttype[64], ttemp[32];
                size_t l = k_strlen(d->d_name);
                if (l < 40) {
                    k_memcpy(ptype, "/sys/class/thermal/", 19);
                    k_memcpy(ptype + 19, d->d_name, l);
                    k_memcpy(ptype + 19 + l, "/type", 6);
                    k_memcpy(ptemp, "/sys/class/thermal/", 19);
                    k_memcpy(ptemp + 19, d->d_name, l);
                    k_memcpy(ptemp + 19 + l, "/temp", 6);
                    if (read_small_trimmed(ptype, ttype, sizeof(ttype)) <= 0)
                        k_memcpy(ttype, "?", 2);
                    if (read_small_trimmed(ptemp, ttemp, sizeof(ttemp)) <= 0)
                        k_memcpy(ttemp, "N/A", 4);
                    if (verbose) {
                        wr_str(wr, ctx, "  ");
                        wr_str(wr, ctx, d->d_name);
                        wr_str(wr, ctx, " ["); wr_str(wr, ctx, ttype);
                        wr_str(wr, ctx, "]: "); wr_str(wr, ctx, ttemp);
                        wr_line(wr, ctx, " mC");
                    } else {
                        if (zones > 0) wr_str(wr, ctx, ", ");
                        if (zones < 6) {
                            wr_str(wr, ctx, ttype); wr_str(wr, ctx, "="); wr_str(wr, ctx, ttemp);
                        }
                    }
                    zones++;
                }
            }
            off += d->d_reclen;
        }
    }
    k_close(fd);
    if (zones == 0) {
        wr_line(wr, ctx, verbose ? "THERMAL: 0 valid thermal_zone interfaces (sensors disabled in E5 DTB)"
                                 : "none (0 zones)");
    } else if (!verbose) {
        if (zones > 6) {
            wr_str(wr, ctx, " (+"); wr_i64(wr, ctx, zones - 6); wr_str(wr, ctx, " more)");
        }
        wr_nl(wr, ctx);
    }
}

void diag_emit_dynamic_telemetry(struct diag_boot_state *st,
                                 diag_write_fn wr, void *ctx) {
    char uptime[64], loadavg[64], cpu_on[64], mem[192];
    char udc_state[64], udc_speed[64], path[128];

    st->telemetry_seq++;

    if (read_small_trimmed("/proc/uptime", uptime, sizeof(uptime)) <= 0)
        k_memcpy(uptime, "(unreadable)", 13);
    if (read_small_trimmed("/proc/loadavg", loadavg, sizeof(loadavg)) <= 0)
        k_memcpy(loadavg, "(unreadable)", 13);
    if (read_small_trimmed("/sys/devices/system/cpu/online", cpu_on, sizeof(cpu_on)) <= 0)
        k_memcpy(cpu_on, "(unreadable)", 13);
    int cpu_cnt = count_cpu_range_str(cpu_on);
    read_mem_summary(mem, sizeof(mem));

    udc_state[0] = '\0';
    udc_speed[0] = '\0';
    if (st->udc_name[0]) {
        size_t ul = k_strlen(st->udc_name);
        if (ul < 60) {
            k_memcpy(path, "/sys/class/udc/", 15);
            k_memcpy(path + 15, st->udc_name, ul);
            k_memcpy(path + 15 + ul, "/state", 7);
            read_small_trimmed(path, udc_state, sizeof(udc_state));
            k_memcpy(path + 15 + ul, "/current_speed", 15);
            read_small_trimmed(path, udc_speed, sizeof(udc_speed));
        }
    }

    int kmsg_errs = 0, kmsg_lines = 0;
    int kmsg_bytes = read_dmesg_buffer(&kmsg_errs, &kmsg_lines);
    int plat_devs = count_dir_entries("/sys/bus/platform/devices");
    int plat_drvs = count_dir_entries("/sys/bus/platform/drivers");
    int deferred_n = count_file_lines("/sys/kernel/debug/devices_deferred");
    int pstore_n = count_dir_entries("/sys/fs/pstore");

    wr_str(wr, ctx, "=== KHAJE_E6_TELEMETRY seq="); wr_u64(wr, ctx, st->telemetry_seq);
    wr_line(wr, ctx, " ===");
    wr_str(wr, ctx, "UPTIME_LIVE="); wr_line(wr, ctx, uptime);
    wr_str(wr, ctx, "LOADAVG="); wr_line(wr, ctx, loadavg);
    wr_str(wr, ctx, "CPU_ONLINE="); wr_str(wr, ctx, cpu_on);
    wr_str(wr, ctx, " (count="); wr_i64(wr, ctx, cpu_cnt); wr_line(wr, ctx, ")");
    wr_str(wr, ctx, "MEM_LIVE="); wr_line(wr, ctx, mem);
    wr_str(wr, ctx, "USB_STATE=udc:"); wr_str(wr, ctx, st->udc_name[0] ? st->udc_name : "none");
    wr_str(wr, ctx, " state:"); wr_str(wr, ctx, udc_state[0] ? udc_state : "unknown");
    wr_str(wr, ctx, " speed:"); wr_line(wr, ctx, udc_speed[0] ? udc_speed : "unknown");
    wr_str(wr, ctx, "THERMAL="); emit_thermal_summary(wr, ctx, 0);
    wr_str(wr, ctx, "KMSG_STATS=bytes:"); wr_i64(wr, ctx, kmsg_bytes);
    wr_str(wr, ctx, " lines:"); wr_i64(wr, ctx, kmsg_lines);
    wr_str(wr, ctx, " err_warn_lines:"); wr_i64(wr, ctx, kmsg_errs); wr_nl(wr, ctx);
    wr_str(wr, ctx, "PLATFORM_STATE=devices:"); wr_i64(wr, ctx, plat_devs);
    wr_str(wr, ctx, " drivers:"); wr_i64(wr, ctx, plat_drvs);
    wr_str(wr, ctx, " deferred:"); wr_i64(wr, ctx, deferred_n);
    wr_str(wr, ctx, " pstore_files:"); wr_i64(wr, ctx, pstore_n); wr_nl(wr, ctx);
    wr_line(wr, ctx, "=== KHAJE_E6_TELEMETRY_END ===");
}

/* Stream an allowlisted file read-only with optional case-insensitive substring filter */
static void cmd_cat_filtered(const char *path, const char *filter,
                             diag_write_fn wr, void *ctx) {
    if (!khaje_path_is_allowed(path)) {
        wr_str(wr, ctx, "DENIED: read-only allowlist blocks path: ");
        wr_line(wr, ctx, path);
        return;
    }
    int fd = safe_open_ro(path, 0);
    if (fd < 0) {
        wr_str(wr, ctx, "ERR: cannot open ");
        wr_str(wr, ctx, path);
        wr_str(wr, ctx, " (rc="); wr_i64(wr, ctx, fd); wr_line(wr, ctx, ")");
        return;
    }

    if (!filter || !filter[0]) {
        size_t total = 0;
        for (;;) {
            k_ssize_t n = k_read(fd, g_file_buf, sizeof(g_file_buf));
            if (n <= 0) break;
            wr_text_crlf(wr, ctx, g_file_buf, (size_t)n);
            total += (size_t)n;
        }
        if (total > 0 && g_file_buf[0] != '\0') {
            /* ensure clean trailing newline */
            wr_nl(wr, ctx);
        }
        k_close(fd);
        return;
    }

    /* Filtered line-by-line streaming */
    char linebuf[1024];
    size_t lpos = 0;
    int matched = 0;
    for (;;) {
        k_ssize_t n = k_read(fd, g_file_buf, sizeof(g_file_buf));
        if (n <= 0) break;
        for (k_ssize_t i = 0; i < n; i++) {
            char c = g_file_buf[i];
            if (c == '\n' || lpos + 1 >= sizeof(linebuf)) {
                linebuf[lpos] = '\0';
                if (k_strcasestr_match(linebuf, lpos, filter)) {
                    wr(ctx, linebuf, lpos);
                    wr_nl(wr, ctx);
                    matched++;
                }
                lpos = 0;
            } else if (c != '\r') {
                linebuf[lpos++] = c;
            }
        }
    }
    if (lpos > 0) {
        linebuf[lpos] = '\0';
        if (k_strcasestr_match(linebuf, lpos, filter)) {
            wr(ctx, linebuf, lpos);
            wr_nl(wr, ctx);
            matched++;
        }
    }
    k_close(fd);
    if (matched == 0)
        wr_line(wr, ctx, "(0 matching lines)");
}

static void cmd_ls_dir(const char *path, const char *filter, int show_driver_link,
                       diag_write_fn wr, void *ctx) {
    if (!khaje_path_is_allowed(path)) {
        wr_str(wr, ctx, "DENIED: read-only allowlist blocks path: ");
        wr_line(wr, ctx, path);
        return;
    }
    int fd = safe_open_ro(path, K_O_DIRECTORY);
    if (fd < 0) {
        wr_str(wr, ctx, "ERR: cannot list ");
        wr_str(wr, ctx, path);
        wr_str(wr, ctx, " (rc="); wr_i64(wr, ctx, fd); wr_line(wr, ctx, ")");
        return;
    }
    int count = 0;
    for (;;) {
        long n = k_getdents64(fd, g_dent_buf, sizeof(g_dent_buf));
        if (n <= 0) break;
        long off = 0;
        while (off < n) {
            struct k_dirent64 *d = (struct k_dirent64 *)(g_dent_buf + off);
            if (k_strcmp(d->d_name, ".") != 0 && k_strcmp(d->d_name, "..") != 0) {
                size_t nl = k_strlen(d->d_name);
                if (!filter || !filter[0] || k_strcasestr_match(d->d_name, nl, filter)) {
                    wr_str(wr, ctx, d->d_name);
                    if (d->d_type == K_DT_DIR) wr_str(wr, ctx, "/");
                    if (show_driver_link && nl < 120) {
                        char lpath[256], ltarget[256];
                        size_t pl = k_strlen(path);
                        if (pl + nl + 10 < sizeof(lpath)) {
                            k_memcpy(lpath, path, pl);
                            lpath[pl] = '/';
                            k_memcpy(lpath + pl + 1, d->d_name, nl);
                            k_memcpy(lpath + pl + 1 + nl, "/driver", 8);
                            k_ssize_t rl = k_readlink(lpath, ltarget, sizeof(ltarget) - 1);
                            if (rl > 0) {
                                ltarget[rl] = '\0';
                                /* Extract basename of driver symlink */
                                const char *base = ltarget;
                                for (k_ssize_t k = 0; k < rl; k++) {
                                    if (ltarget[k] == '/') base = ltarget + k + 1;
                                }
                                wr_str(wr, ctx, " -> ");
                                wr_str(wr, ctx, base);
                            }
                        }
                    }
                    wr_nl(wr, ctx);
                    count++;
                }
            }
            off += d->d_reclen;
        }
    }
    k_close(fd);
    wr_str(wr, ctx, "[total="); wr_i64(wr, ctx, count); wr_line(wr, ctx, "]");
}

static void cmd_dt_inspect(const char *subpath, diag_write_fn wr, void *ctx) {
    char full[384];
    const char *base = "/proc/device-tree";
    size_t bl = k_strlen(base);
    k_memcpy(full, base, bl);
    if (!subpath || !subpath[0] || k_strcmp(subpath, "/") == 0) {
        full[bl] = '\0';
    } else {
        size_t sl = k_strlen(subpath);
        size_t off = (subpath[0] == '/') ? 1 : 0;
        if (bl + 1 + (sl - off) >= sizeof(full)) {
            wr_line(wr, ctx, "DENIED: path too long");
            return;
        }
        full[bl] = '/';
        k_memcpy(full + bl + 1, subpath + off, sl - off + 1);
    }

    if (!khaje_path_is_allowed(full)) {
        wr_str(wr, ctx, "DENIED: invalid device-tree path: ");
        wr_line(wr, ctx, full);
        return;
    }

    /* Try opening as directory first */
    int dfd = safe_open_ro(full, K_O_DIRECTORY);
    if (dfd >= 0) {
        k_close(dfd);
        cmd_ls_dir(full, NULL, 0, wr, ctx);
        return;
    }

    /* Otherwise read DT property safely (printable string or hex cells) */
    int fd = safe_open_ro(full, 0);
    if (fd < 0) {
        wr_str(wr, ctx, "ERR: cannot open DT node/prop: ");
        wr_line(wr, ctx, full);
        return;
    }
    k_ssize_t n = k_read(fd, g_file_buf, 4096);
    k_close(fd);
    if (n <= 0) {
        wr_line(wr, ctx, "(empty property)");
        return;
    }

    int printable = 1;
    for (k_ssize_t i = 0; i < n; i++) {
        unsigned char c = (unsigned char)g_file_buf[i];
        if (c == 0) continue;
        if (c < 0x20 || c > 0x7e) { printable = 0; break; }
    }
    if (printable && g_file_buf[n - 1] == '\0') {
        for (k_ssize_t i = 0; i < n; i++) {
            if (g_file_buf[i] == '\0') {
                if (i + 1 < n) wr_str(wr, ctx, " | ");
            } else {
                wr(ctx, &g_file_buf[i], 1);
            }
        }
        wr_nl(wr, ctx);
    } else {
        static const char hex[] = "0123456789abcdef";
        char out[4];
        for (k_ssize_t i = 0; i < n; i++) {
            unsigned char b = (unsigned char)g_file_buf[i];
            out[0] = hex[b >> 4];
            out[1] = hex[b & 0xf];
            out[2] = (((i + 1) % 4) == 0) ? ' ' : '\0';
            wr(ctx, out, (out[2] ? 3 : 2));
            if (((i + 1) % 16) == 0 && i + 1 < n) wr_nl(wr, ctx);
        }
        wr_nl(wr, ctx);
    }
}

static void cmd_dmesg(const char *arg1, const char *arg2,
                      diag_write_fn wr, void *ctx) {
    int errs = 0, total = 0;
    int n = read_dmesg_buffer(&errs, &total);
    if (n < 0) {
        wr_str(wr, ctx, "ERR: syslog(READ_ALL) rc="); wr_i64(wr, ctx, n); wr_nl(wr, ctx);
        return;
    }

    int mode = 0; /* 0=all, 1=tail, 2=head, 3=grep, 4=errors */
    uint32_t limit = 50;
    const char *needle = NULL;

    if (arg1 && arg1[0]) {
        if (k_strcmp(arg1, "errors") == 0) {
            mode = 4;
        } else if (k_strcmp(arg1, "tail") == 0) {
            mode = 1;
            if (arg2 && arg2[0] && k_parse_u32(arg2, &limit) != 0) limit = 50;
        } else if (k_strcmp(arg1, "head") == 0) {
            mode = 2;
            if (arg2 && arg2[0] && k_parse_u32(arg2, &limit) != 0) limit = 50;
        } else if (k_strcmp(arg1, "grep") == 0 && arg2 && arg2[0]) {
            mode = 3;
            needle = arg2;
        } else {
            wr_line(wr, ctx, "USAGE: dmesg [tail N | head N | grep <text> | errors]");
            return;
        }
    }

    int start_line = 0;
    if (mode == 1 && (int)limit < total)
        start_line = total - (int)limit;

    int cur_line = 0, emitted = 0;
    size_t i = 0;
    while (i < (size_t)n) {
        size_t ls = i;
        while (i < (size_t)n && g_dmesg_buf[i] != '\n') i++;
        size_t llen = i - ls;
        if (i < (size_t)n && g_dmesg_buf[i] == '\n') i++;
        if (llen == 0) continue;

        int show = 0;
        if (mode == 0) show = 1;
        else if (mode == 1) show = (cur_line >= start_line);
        else if (mode == 2) show = (cur_line < (int)limit);
        else if (mode == 3) show = k_strcasestr_match(g_dmesg_buf + ls, llen, needle);
        else if (mode == 4) show = line_is_kmsg_error(g_dmesg_buf + ls, llen);

        if (show) {
            wr(ctx, g_dmesg_buf + ls, llen);
            wr_nl(wr, ctx);
            emitted++;
        }
        cur_line++;
    }
    wr_str(wr, ctx, "[dmesg bytes="); wr_i64(wr, ctx, n);
    wr_str(wr, ctx, " total_lines="); wr_i64(wr, ctx, total);
    wr_str(wr, ctx, " err_warn="); wr_i64(wr, ctx, errs);
    wr_str(wr, ctx, " shown="); wr_i64(wr, ctx, emitted); wr_line(wr, ctx, "]");
}

static void cmd_udc_info(const struct diag_boot_state *st,
                         diag_write_fn wr, void *ctx) {
    wr_line(wr, ctx, "=== /sys/class/udc ===");
    cmd_ls_dir("/sys/class/udc", NULL, 0, wr, ctx);
    if (!st->udc_name[0]) return;
    static const char *const attrs[] = {
        "state", "current_speed", "maximum_speed", "is_selfpowered", "function", NULL
    };
    for (size_t i = 0; attrs[i]; i++) {
        char p[160], val[128];
        size_t ul = k_strlen(st->udc_name);
        size_t al = k_strlen(attrs[i]);
        if (15 + ul + 1 + al >= sizeof(p)) continue;
        k_memcpy(p, "/sys/class/udc/", 15);
        k_memcpy(p + 15, st->udc_name, ul);
        p[15 + ul] = '/';
        k_memcpy(p + 15 + ul + 1, attrs[i], al + 1);
        if (read_small_trimmed(p, val, sizeof(val)) >= 0) {
            wr_str(wr, ctx, "  "); wr_str(wr, ctx, attrs[i]);
            wr_str(wr, ctx, " = "); wr_line(wr, ctx, val[0] ? val : "(empty)");
        }
    }
}

static void cmd_help(diag_write_fn wr, void *ctx) {
    wr_line(wr, ctx, "=== Khaje Core Linux 6.6 — E6 Restricted Read-Only Diagnostic Shell ===");
    wr_line(wr, ctx, "  help                         Show this help");
    wr_line(wr, ctx, "  static                       Static boot metadata (separated from telemetry)");
    wr_line(wr, ctx, "  telemetry [on|off]           Emit live dynamic telemetry (or toggle periodic in fallback)");
    wr_line(wr, ctx, "  snapshot                     Full diagnostic summary (static + telemetry + deferred + errors)");
    wr_line(wr, ctx, "  uname [-a]                   Kernel version and architecture");
    wr_line(wr, ctx, "  dmesg [tail N|head N|grep X|errors]  Read kernel ring buffer (read-only)");
    wr_line(wr, ctx, "  uptime                       Live /proc/uptime and /proc/loadavg");
    wr_line(wr, ctx, "  cpuinfo                      CPU online/possible + /proc/cpuinfo");
    wr_line(wr, ctx, "  meminfo                      Live /proc/meminfo");
    wr_line(wr, ctx, "  iomem                        Live /proc/iomem");
    wr_line(wr, ctx, "  interrupts                   Live /proc/interrupts");
    wr_line(wr, ctx, "  cmdline                      /proc/cmdline");
    wr_line(wr, ctx, "  mounts                       /proc/mounts");
    wr_line(wr, ctx, "  dt [subpath]                 Inspect /proc/device-tree node or property");
    wr_line(wr, ctx, "  platform devices [filter]    List /sys/bus/platform/devices (with bound driver)");
    wr_line(wr, ctx, "  platform drivers [filter]    List /sys/bus/platform/drivers");
    wr_line(wr, ctx, "  deferred                     /sys/kernel/debug/devices_deferred");
    wr_line(wr, ctx, "  clks [filter]                /sys/kernel/debug/clk/clk_summary");
    wr_line(wr, ctx, "  regulators [filter]          /sys/kernel/debug/regulator/regulator_summary");
    wr_line(wr, ctx, "  udc                          Inspect /sys/class/udc state & speed");
    wr_line(wr, ctx, "  pstore [filename]            List or read /sys/fs/pstore entries");
    wr_line(wr, ctx, "  thermal                      Inspect /sys/class/thermal/thermal_zone*");
    wr_line(wr, ctx, "  ls <allowed_path>            List allowlisted /proc or /sys directory");
    wr_line(wr, ctx, "  cat <allowed_path> [grep X]  Read allowlisted /proc or /sys file (O_RDONLY)");
    wr_line(wr, ctx, "  security                     Show enforced Fase E read-only security boundaries");
}

static void cmd_security(diag_write_fn wr, void *ctx) {
    wr_line(wr, ctx, "=== E6 Security Policy (Fase E — Enforced by Construction) ===");
    wr_line(wr, ctx, "  1. Block storage: DATA/SYSTEM/VENDOR/UFS NEVER mounted or opened.");
    wr_line(wr, ctx, "  2. Physical memory: /dev/mem, /dev/kmem, /dev/port STRICTLY BLOCKED.");
    wr_line(wr, ctx, "  3. MMIO / TZ / XPU: Zero direct MMIO writes; TrustZone/XPU untouched.");
    wr_line(wr, ctx, "  4. Tuning protection: Zero writes to regulators, clocks, CPU freq, or sysfs.");
    wr_line(wr, ctx, "  5. Network isolation: Zero socket() syscalls; USB physical ACM only.");
    wr_line(wr, ctx, "  6. Path enforcement: Strict allowlist under /proc & /sys, '..' rejected.");
}

void diag_emit_welcome(const struct diag_boot_state *st,
                       diag_write_fn wr, void *ctx) {
    wr_nl(wr, ctx);
    wr_line(wr, ctx, "==================================================================");
    wr_line(wr, ctx, " Khaje Core Linux 6.6 — E6 Interactive Diagnostic Environment");
    wr_str(wr, ctx,  " Kernel: "); wr_line(wr, ctx, st->uname_str);
    wr_str(wr, ctx,  " Model : "); wr_line(wr, ctx, st->dt_model);
    wr_line(wr, ctx, " Policy: Read-Only Allowlisted Interpreter (type 'help')");
    wr_line(wr, ctx, "==================================================================");
}

/* Split command line into up to 4 whitespace-separated tokens */
static int tokenize(char *buf, char *argv[4]) {
    int argc = 0;
    size_t i = 0;
    while (buf[i] && argc < 4) {
        while (buf[i] == ' ' || buf[i] == '\t' || buf[i] == '\r' || buf[i] == '\n') i++;
        if (!buf[i]) break;
        argv[argc++] = &buf[i];
        while (buf[i] && buf[i] != ' ' && buf[i] != '\t' && buf[i] != '\r' && buf[i] != '\n') i++;
        if (buf[i]) buf[i++] = '\0';
    }
    return argc;
}

void diag_exec_command(struct diag_boot_state *st, const char *line,
                       diag_write_fn wr, void *ctx) {
    char copy[256];
    size_t len = k_strlen(line);
    if (len >= sizeof(copy)) len = sizeof(copy) - 1;
    k_memcpy(copy, line, len);
    copy[len] = '\0';

    /* Reject shell metacharacters (redirection, pipes, command chaining) */
    for (size_t i = 0; i < len; i++) {
        char c = copy[i];
        if (c == '>' || c == '<' || c == '|' || c == ';' || c == '&' || c == '$' || c == '`') {
            wr_line(wr, ctx, "DENIED: shell redirection/chaining operators are forbidden in read-only mode");
            return;
        }
    }

    char *argv[4] = { NULL, NULL, NULL, NULL };
    int argc = tokenize(copy, argv);
    if (argc == 0) return;

    const char *cmd = argv[0];

    if (k_strcmp(cmd, "help") == 0 || k_strcmp(cmd, "?") == 0) {
        cmd_help(wr, ctx);
    } else if (k_strcmp(cmd, "static") == 0) {
        diag_emit_static_info(st, wr, ctx);
    } else if (k_strcmp(cmd, "telemetry") == 0) {
        if (argc >= 2 && k_strcmp(argv[1], "off") == 0) {
            st->telemetry_enabled = 0;
            wr_line(wr, ctx, "TELEMETRY_PERIODIC=OFF");
        } else if (argc >= 2 && k_strcmp(argv[1], "on") == 0) {
            st->telemetry_enabled = 1;
            wr_line(wr, ctx, "TELEMETRY_PERIODIC=ON");
        } else {
            diag_emit_dynamic_telemetry(st, wr, ctx);
        }
    } else if (k_strcmp(cmd, "snapshot") == 0) {
        diag_emit_static_info(st, wr, ctx);
        diag_emit_dynamic_telemetry(st, wr, ctx);
        wr_line(wr, ctx, "--- devices_deferred ---");
        cmd_cat_filtered("/sys/kernel/debug/devices_deferred", NULL, wr, ctx);
        wr_line(wr, ctx, "--- udc ---");
        cmd_udc_info(st, wr, ctx);
        wr_line(wr, ctx, "--- thermal ---");
        emit_thermal_summary(wr, ctx, 1);
        wr_line(wr, ctx, "--- pstore ---");
        cmd_ls_dir("/sys/fs/pstore", NULL, 0, wr, ctx);
        wr_line(wr, ctx, "--- dmesg errors/warnings ---");
        cmd_dmesg("errors", NULL, wr, ctx);
    } else if (k_strcmp(cmd, "uname") == 0) {
        wr_line(wr, ctx, st->uname_str);
    } else if (k_strcmp(cmd, "dmesg") == 0) {
        cmd_dmesg(argc >= 2 ? argv[1] : NULL, argc >= 3 ? argv[2] : NULL, wr, ctx);
    } else if (k_strcmp(cmd, "uptime") == 0) {
        wr_str(wr, ctx, "uptime : "); cmd_cat_filtered("/proc/uptime", NULL, wr, ctx);
        wr_str(wr, ctx, "loadavg: "); cmd_cat_filtered("/proc/loadavg", NULL, wr, ctx);
    } else if (k_strcmp(cmd, "cpuinfo") == 0) {
        wr_str(wr, ctx, "online  : "); cmd_cat_filtered("/sys/devices/system/cpu/online", NULL, wr, ctx);
        wr_str(wr, ctx, "possible: "); cmd_cat_filtered("/sys/devices/system/cpu/possible", NULL, wr, ctx);
        cmd_cat_filtered("/proc/cpuinfo", NULL, wr, ctx);
    } else if (k_strcmp(cmd, "meminfo") == 0) {
        cmd_cat_filtered("/proc/meminfo", NULL, wr, ctx);
    } else if (k_strcmp(cmd, "iomem") == 0) {
        cmd_cat_filtered("/proc/iomem", NULL, wr, ctx);
    } else if (k_strcmp(cmd, "interrupts") == 0) {
        cmd_cat_filtered("/proc/interrupts", NULL, wr, ctx);
    } else if (k_strcmp(cmd, "cmdline") == 0) {
        cmd_cat_filtered("/proc/cmdline", NULL, wr, ctx);
    } else if (k_strcmp(cmd, "mounts") == 0) {
        cmd_cat_filtered("/proc/mounts", NULL, wr, ctx);
    } else if (k_strcmp(cmd, "dt") == 0) {
        cmd_dt_inspect(argc >= 2 ? argv[1] : NULL, wr, ctx);
    } else if (k_strcmp(cmd, "platform") == 0) {
        if (argc >= 2 && k_strcmp(argv[1], "devices") == 0) {
            cmd_ls_dir("/sys/bus/platform/devices", argc >= 3 ? argv[2] : NULL, 1, wr, ctx);
        } else if (argc >= 2 && k_strcmp(argv[1], "drivers") == 0) {
            cmd_ls_dir("/sys/bus/platform/drivers", argc >= 3 ? argv[2] : NULL, 0, wr, ctx);
        } else {
            wr_line(wr, ctx, "USAGE: platform <devices|drivers> [filter]");
        }
    } else if (k_strcmp(cmd, "deferred") == 0) {
        cmd_cat_filtered("/sys/kernel/debug/devices_deferred", NULL, wr, ctx);
    } else if (k_strcmp(cmd, "clks") == 0) {
        cmd_cat_filtered("/sys/kernel/debug/clk/clk_summary", argc >= 2 ? argv[1] : NULL, wr, ctx);
    } else if (k_strcmp(cmd, "regulators") == 0) {
        cmd_cat_filtered("/sys/kernel/debug/regulator/regulator_summary", argc >= 2 ? argv[1] : NULL, wr, ctx);
    } else if (k_strcmp(cmd, "udc") == 0) {
        cmd_udc_info(st, wr, ctx);
    } else if (k_strcmp(cmd, "pstore") == 0) {
        if (argc >= 2) {
            char p[256];
            size_t fl = k_strlen(argv[1]);
            if (15 + fl >= sizeof(p)) {
                wr_line(wr, ctx, "DENIED: filename too long");
            } else {
                k_memcpy(p, "/sys/fs/pstore/", 15);
                k_memcpy(p + 15, argv[1], fl + 1);
                cmd_cat_filtered(p, NULL, wr, ctx);
            }
        } else {
            cmd_ls_dir("/sys/fs/pstore", NULL, 0, wr, ctx);
        }
    } else if (k_strcmp(cmd, "thermal") == 0) {
        emit_thermal_summary(wr, ctx, 1);
    } else if (k_strcmp(cmd, "ls") == 0) {
        if (argc < 2) wr_line(wr, ctx, "USAGE: ls <allowed_path>");
        else cmd_ls_dir(argv[1], NULL, 0, wr, ctx);
    } else if (k_strcmp(cmd, "cat") == 0) {
        if (argc < 2) {
            wr_line(wr, ctx, "USAGE: cat <allowed_path> [grep <substr>]");
        } else if (argc >= 4 && k_strcmp(argv[2], "grep") == 0) {
            cmd_cat_filtered(argv[1], argv[3], wr, ctx);
        } else {
            cmd_cat_filtered(argv[1], NULL, wr, ctx);
        }
    } else if (k_strcmp(cmd, "security") == 0) {
        cmd_security(wr, ctx);
    } else if (k_strcmp(cmd, "mount") == 0 || k_strcmp(cmd, "umount") == 0 ||
               k_strcmp(cmd, "reboot") == 0 || k_strcmp(cmd, "poweroff") == 0 ||
               k_strcmp(cmd, "dd") == 0 || k_strcmp(cmd, "devmem") == 0 ||
               k_strcmp(cmd, "insmod") == 0 || k_strcmp(cmd, "rmmod") == 0 ||
               k_strcmp(cmd, "sh") == 0 || k_strcmp(cmd, "write") == 0) {
        wr_str(wr, ctx, "DENIED: privileged/mutating command blocked by Fase E policy: ");
        wr_line(wr, ctx, cmd);
    } else {
        wr_str(wr, ctx, "UNKNOWN_CMD: ");
        wr_str(wr, ctx, cmd);
        wr_line(wr, ctx, " (type 'help' for allowed read-only commands)");
    }
}
