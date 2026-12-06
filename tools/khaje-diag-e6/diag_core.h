/*
 * Khaje Core Linux 6.6 — E6 Diagnostic Core, Dynamic Telemetry & Restricted Shell
 */
#ifndef KHAJE_DIAG_CORE_H
#define KHAJE_DIAG_CORE_H

#include <stdint.h>
#include <stddef.h>

typedef void (*diag_write_fn)(void *ctx, const char *buf, size_t len);

struct diag_boot_state {
    int  rc_devtmpfs;
    int  rc_dev_tmpfs;
    int  rc_proc;
    int  rc_sysfs;
    int  rc_debugfs;
    int  rc_configfs;
    int  rc_pstore;
    int  dev_kmsg;
    int  dev_console;
    int  dev_pmsg0;
    int  dev_ttygs0;
    int  dev_ttygs1;
    int  elf_data_ok;
    int  elf_bss_ok;
    int  dual_acm;       /* 1 = DUAL_ACM (ttyGS0+ttyGS1), 0 = SINGLE_ACM_FALLBACK */
    int  acm_bound;
    char udc_name[64];
    char boot_uptime[64];
    char dt_model[128];
    char dt_compatible[256];
    char cmdline[512];
    char uname_str[256];
    char cpu_possible[64];
    uint64_t telemetry_seq;
    int  telemetry_enabled; /* used in single-ACM fallback mode */
};

/* Collect static boot-time metadata once at init */
void diag_collect_static_info(struct diag_boot_state *st);

/* Emit static boot metadata block (separated from dynamic telemetry) */
void diag_emit_static_info(const struct diag_boot_state *st,
                           diag_write_fn wr, void *ctx);

/* Re-read live kernel/proc/sys/debugfs state and emit dynamic telemetry tick */
void diag_emit_dynamic_telemetry(struct diag_boot_state *st,
                                 diag_write_fn wr, void *ctx);

/* Execute a single restricted read-only diagnostic command line */
void diag_exec_command(struct diag_boot_state *st, const char *line,
                       diag_write_fn wr, void *ctx);

/* Print interactive prompt banner */
void diag_emit_welcome(const struct diag_boot_state *st,
                       diag_write_fn wr, void *ctx);

#endif /* KHAJE_DIAG_CORE_H */
