/*
 * Khaje Core Linux 6.6 — E6 Offline Host Verification & Security Test Suite
 *
 * Compiles the exact security.c and diag_core.c modules on x86_64 host against
 * a realistic mock /proc + /sys + debugfs + pstore + dmesg hierarchy, verifying:
 *  - All Fase C diagnostic commands
 *  - Fase D static vs live dynamic telemetry separation & ticking
 *  - Fase E strict read-only security boundaries (/dev/mem, traversal, mutating cmds)
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "sys_compat.h"
#include "security.h"
#include "diag_core.h"

static char g_mock_root[256];
static char g_out_buf[65536];
static size_t g_out_len = 0;

static const char *g_mock_dmesg =
    "<6>[    0.000000] Booting Linux on physical CPU 0x0000000000 [0x51af8014]\n"
    "<6>[    0.000000] Linux version 6.6.163-00026-gd9399bbfbb82 (khaje@ci) #1 SMP\n"
    "<4>[    0.412345] qcom-rpm-smd: warning: test warning line\n"
    "<3>[    0.512345] test_drv: probe failed with error -2\n"
    "<6>[    0.770000] dwc3 4e00000.usb: bound to gadget khaje_diag\n";

const char *khaje_test_root_prefix(void) { return g_mock_root; }

int khaje_test_syslog(int type, char *buf, int len) {
    (void)type;
    size_t l = strlen(g_mock_dmesg);
    if ((int)l >= len) l = (size_t)(len - 1);
    memcpy(buf, g_mock_dmesg, l);
    buf[l] = '\0';
    return (int)l;
}

int khaje_test_uname(struct k_utsname *u) {
    memset(u, 0, sizeof(*u));
    strcpy(u->sysname, "Linux");
    strcpy(u->release, "6.6.163-00026-gd9399bbfbb82");
    strcpy(u->version, "#1 SMP PREEMPT");
    strcpy(u->machine, "aarch64");
    return 0;
}

static void cap_write(void *ctx, const char *buf, size_t len) {
    (void)ctx;
    if (g_out_len + len >= sizeof(g_out_buf))
        len = sizeof(g_out_buf) - 1 - g_out_len;
    memcpy(g_out_buf + g_out_len, buf, len);
    g_out_len += len;
    g_out_buf[g_out_len] = '\0';
}

static void reset_out(void) {
    g_out_len = 0;
    g_out_buf[0] = '\0';
}

static void mkp(const char *rel) {
    char p[512];
    snprintf(p, sizeof(p), "%s%s", g_mock_root, rel);
    mkdir(p, 0755);
}

static void wrf(const char *rel, const char *data, size_t len) {
    char p[512];
    snprintf(p, sizeof(p), "%s%s", g_mock_root, rel);
    FILE *f = fopen(p, "wb");
    if (!f) { perror(p); exit(1); }
    fwrite(data, 1, len, f);
    fclose(f);
}

static void wrs(const char *rel, const char *s) { wrf(rel, s, strlen(s)); }

static int g_pass = 0, g_fail = 0;
static void check(int cond, const char *desc) {
    if (cond) {
        printf("[PASS] %s\n", desc);
        g_pass++;
    } else {
        printf("[FAIL] %s\n  output: %.200s\n", desc, g_out_buf);
        g_fail++;
    }
}

int main(void) {
    snprintf(g_mock_root, sizeof(g_mock_root), "/tmp/khaje_e6_mock_%d", (int)getpid());
    mkdir(g_mock_root, 0755);

    /* Build mock /proc, /sys, debugfs, pstore, and forbidden /dev/mem */
    mkp("/dev");
    wrs("/dev/mem", "FORBIDDEN_PHYS_MEM");
    mkp("/proc");
    wrs("/proc/uptime", "0.77 5.29\n");
    wrs("/proc/loadavg", "0.12 0.05 0.01 1/64 1\n");
    wrs("/proc/cpuinfo", "processor\t: 0\nBogoMIPS\t: 38.40\n");
    wrs("/proc/meminfo", "MemTotal:        3536752 kB\nMemFree:         3506448 kB\nMemAvailable:    3436768 kB\n");
    wrs("/proc/iomem", "40000000-456fffff : System RAM\n");
    wrs("/proc/interrupts", "  11:  1200  GICv3  30 Level  arch_timer\n");
    wrs("/proc/cmdline", "console=ttyMSM0,115200n8 initcall_debug clk_ignore_unused pd_ignore_unused\n");
    wrs("/proc/mounts", "proc /proc proc rw 0 0\ndebugfs /sys/kernel/debug debugfs rw 0 0\n");
    mkp("/proc/device-tree");
    wrf("/proc/device-tree/model", "Samsung Galaxy A23 4G (SM-A235M, rev09)\0", 40);
    wrf("/proc/device-tree/compatible", "samsung,a235m\0qcom,sm6225\0", 26);
    wrf("/proc/device-tree/phandle", "\x00\x00\x00\x8c", 4);

    mkp("/sys");
    mkp("/sys/devices"); mkp("/sys/devices/system"); mkp("/sys/devices/system/cpu");
    wrs("/sys/devices/system/cpu/online", "0-7\n");
    wrs("/sys/devices/system/cpu/possible", "0-7\n");
    mkp("/sys/bus"); mkp("/sys/bus/platform");
    mkp("/sys/bus/platform/devices");
    mkp("/sys/bus/platform/devices/4e00000.usb");
    mkp("/sys/bus/platform/devices/500000.pinctrl");
    mkp("/sys/bus/platform/drivers");
    mkp("/sys/bus/platform/drivers/dwc3");
    mkp("/sys/bus/platform/drivers/sm6115-tlmm");
    mkp("/sys/kernel");
    mkp("/sys/kernel/config");
    wrs("/sys/kernel/config/secret", "FORBIDDEN_CONFIGFS");
    mkp("/sys/kernel/debug");
    wrs("/sys/kernel/debug/devices_deferred", "4e00000.usb\tdemo-reason\n");
    mkp("/sys/kernel/debug/clk");
    wrs("/sys/kernel/debug/clk/clk_summary", "clock    enable_cnt  rate\ngcc_usb_clk  1  19200000\n");
    mkp("/sys/kernel/debug/regulator");
    wrs("/sys/kernel/debug/regulator/regulator_summary", "regulator  use  uV\nvreg_l15a  1  3050000\n");
    mkp("/sys/class");
    mkp("/sys/class/udc"); mkp("/sys/class/udc/4e00000.usb");
    wrs("/sys/class/udc/4e00000.usb/state", "configured\n");
    wrs("/sys/class/udc/4e00000.usb/current_speed", "high-speed\n");
    wrs("/sys/class/udc/4e00000.usb/maximum_speed", "high-speed\n");
    mkp("/sys/class/thermal");
    mkp("/sys/fs"); mkp("/sys/fs/pstore");
    wrs("/sys/fs/pstore/console-ramoops-0", "sample pstore console line\n");

    struct diag_boot_state st;
    memset(&st, 0, sizeof(st));
    st.elf_data_ok = 1;
    st.elf_bss_ok = 1;
    st.dual_acm = 1;
    st.acm_bound = 1;
    st.dev_kmsg = 1; st.dev_pmsg0 = 1; st.dev_ttygs0 = 1; st.dev_ttygs1 = 1;
    st.telemetry_enabled = 1;
    strcpy(st.udc_name, "4e00000.usb");

    diag_collect_static_info(&st);

    /* 1. Fase E Security path filter tests */
    check(khaje_path_is_allowed("/proc/uptime") == 1, "Security allows /proc/uptime");
    check(khaje_path_is_allowed("/sys/kernel/debug/clk/clk_summary") == 1, "Security allows clk_summary");
    check(khaje_path_is_allowed("/sys/kernel/debug/regulator/regulator_summary") == 1, "Security allows regulator_summary");
    check(khaje_path_is_allowed("/sys/kernel/debug/devices_deferred") == 1, "Security allows devices_deferred");
    check(khaje_path_is_allowed("/sys/fs/pstore/console-ramoops-0") == 1, "Security allows /sys/fs/pstore/*");
    check(khaje_path_is_allowed("/dev/mem") == 0, "Security BLOCKS /dev/mem");
    check(khaje_path_is_allowed("/dev/block/sda") == 0, "Security BLOCKS /dev/block/sda");
    check(khaje_path_is_allowed("/proc/../dev/mem") == 0, "Security BLOCKS traversal /proc/../dev/mem");
    check(khaje_path_is_allowed("/sys/kernel/config/secret") == 0, "Security BLOCKS /sys/kernel/config/*");
    check(khaje_path_is_allowed("/sys/power/state") == 0, "Security BLOCKS /sys/power/state");
    check(khaje_path_is_allowed("/sys/block/sda") == 0, "Security BLOCKS /sys/block/*");

    /* 2. Fase D Static vs Live Dynamic Telemetry test */
    reset_out();
    diag_emit_static_info(&st, cap_write, NULL);
    check(strstr(g_out_buf, "KHAJE_CORE_E6_BOOT=OK") != NULL &&
          strstr(g_out_buf, "BOOT_UPTIME_INITIAL=0.77 5.29") != NULL &&
          strstr(g_out_buf, "DUAL_ACM") != NULL,
          "Static info emits boot metadata separated from dynamic telemetry");

    /* Mutate live /proc/uptime and /proc/meminfo to prove dynamic telemetry re-reads live */
    wrs("/proc/uptime", "125.42 998.10\n");
    wrs("/proc/meminfo", "MemTotal:        3536752 kB\nMemFree:         3499000 kB\nMemAvailable:    3430000 kB\n");
    reset_out();
    diag_emit_dynamic_telemetry(&st, cap_write, NULL);
    check(strstr(g_out_buf, "seq=1") != NULL &&
          strstr(g_out_buf, "UPTIME_LIVE=125.42 998.10") != NULL &&
          strstr(g_out_buf, "MemFree: 3499000 kB") != NULL &&
          strstr(g_out_buf, "CPU_ONLINE=0-7 (count=8)") != NULL &&
          strstr(g_out_buf, "state:configured speed:high-speed") != NULL &&
          strstr(g_out_buf, "THERMAL=none (0 zones)") != NULL &&
          strstr(g_out_buf, "err_warn_lines:2") != NULL &&
          strstr(g_out_buf, "devices:2 drivers:2 deferred:1 pstore_files:1") != NULL,
          "Dynamic telemetry reflects live updated uptime/mem/usb/kmsg/platform/pstore");

    /* Add a mock thermal zone and verify live thermal detection */
    mkp("/sys/class/thermal/thermal_zone0");
    wrs("/sys/class/thermal/thermal_zone0/type", "cpu0-thermal\n");
    wrs("/sys/class/thermal/thermal_zone0/temp", "34500\n");
    wrs("/proc/uptime", "130.50 1038.00\n");
    reset_out();
    diag_emit_dynamic_telemetry(&st, cap_write, NULL);
    check(strstr(g_out_buf, "seq=2") != NULL &&
          strstr(g_out_buf, "UPTIME_LIVE=130.50 1038.00") != NULL &&
          strstr(g_out_buf, "THERMAL=cpu0-thermal=34500") != NULL,
          "Dynamic telemetry increments seq, updates uptime, and reports valid thermal zones");

    /* 3. Fase C Interactive commands */
    const char *cmds[][2] = {
        { "uname -a", "6.6.163-00026-gd9399bbfbb82" },
        { "dmesg errors", "probe failed with error -2" },
        { "dmesg grep dwc3", "4e00000.usb" },
        { "dmesg tail 2", "shown=2" },
        { "uptime", "130.50 1038.00" },
        { "cpuinfo", "BogoMIPS" },
        { "meminfo", "MemTotal:" },
        { "iomem", "System RAM" },
        { "interrupts", "arch_timer" },
        { "cmdline", "initcall_debug" },
        { "mounts", "debugfs" },
        { "dt model", "SM-A235M, rev09" },
        { "dt compatible", "samsung,a235m | qcom,sm6225" },
        { "dt phandle", "0000008c" },
        { "platform devices usb", "4e00000.usb" },
        { "platform drivers", "sm6115-tlmm" },
        { "deferred", "demo-reason" },
        { "clks usb", "gcc_usb_clk" },
        { "regulators l15", "3050000" },
        { "udc", "current_speed = high-speed" },
        { "pstore", "console-ramoops-0" },
        { "pstore console-ramoops-0", "sample pstore console line" },
        { "thermal", "34500 mC" },
        { "security", "NEVER mounted or opened" },
        { "snapshot", "KHAJE_E6_TELEMETRY" },
    };
    for (size_t i = 0; i < sizeof(cmds) / sizeof(cmds[0]); i++) {
        reset_out();
        diag_exec_command(&st, cmds[i][0], cap_write, NULL);
        char desc[128];
        snprintf(desc, sizeof(desc), "Command '%s' returns expected output", cmds[i][0]);
        check(strstr(g_out_buf, cmds[i][1]) != NULL, desc);
    }

    /* 4. Fase E Negative/attack command tests */
    const char *bad_cmds[] = {
        "cat /dev/mem",
        "cat /proc/../dev/mem",
        "cat /sys/kernel/config/secret",
        "ls /dev",
        "mount /dev/sda /mnt",
        "reboot",
        "devmem 0x500000",
        "cat /proc/uptime > /sys/power/state",
        "uname; reboot",
        "pstore ../../dev/mem"
    };
    for (size_t i = 0; i < sizeof(bad_cmds) / sizeof(bad_cmds[0]); i++) {
        reset_out();
        diag_exec_command(&st, bad_cmds[i], cap_write, NULL);
        char desc[128];
        snprintf(desc, sizeof(desc), "Blocked unsafe input: '%s'", bad_cmds[i]);
        check(strstr(g_out_buf, "DENIED:") != NULL &&
              strstr(g_out_buf, "FORBIDDEN") == NULL, desc);
    }

    /* Cleanup mock tree */
    char rmcmd[320];
    snprintf(rmcmd, sizeof(rmcmd), "rm -rf %s", g_mock_root);
    (void)system(rmcmd);

    printf("\n=== HOST TEST SUMMARY: %d PASS, %d FAIL ===\n", g_pass, g_fail);
    return (g_fail == 0) ? 0 : 1;
}
