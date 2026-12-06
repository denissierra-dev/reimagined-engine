/*
 * Khaje Core Linux 6.6 — E6 Strict Read-Only Security Filter (Fase E)
 *
 * Enforces:
 *  - No block-device access (/dev/block, /dev/sd*, /dev/mmcblk*, UFS, DATA, SYSTEM, VENDOR)
 *  - No /dev/mem, /dev/kmem, /dev/port
 *  - No /sys/kernel/config mutation or sysfs tuning nodes
 *  - No path traversal ("..")
 *  - Explicit allowlist of diagnostic read-only /proc and /sys subtrees
 */
#include "sys_compat.h"
#include "security.h"

static int has_prefix_boundary(const char *path, const char *prefix) {
    size_t plen = k_strlen(prefix);
    if (k_strncmp(path, prefix, plen) != 0)
        return 0;
    return (path[plen] == '\0' || path[plen] == '/');
}

static int path_has_bad_syntax(const char *path) {
    if (!path || path[0] != '/')
        return 1;
    size_t len = k_strlen(path);
    if (len == 0 || len >= 384)
        return 1;

    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)path[i];
        /* Allow printable ASCII except whitespace/shell metacharacters */
        if (c < 0x21 || c > 0x7e)
            return 1;
        if (c == '/' && i + 1 < len && path[i + 1] == '/')
            return 1;
        /* Reject "." or ".." path components */
        if (c == '.' && (i == 0 || path[i - 1] == '/')) {
            if (path[i + 1] == '\0' || path[i + 1] == '/')
                return 1;
            if (path[i + 1] == '.' && (path[i + 2] == '\0' || path[i + 2] == '/'))
                return 1;
        }
    }
    return 0;
}

int khaje_path_is_proc_dt(const char *path) {
    return has_prefix_boundary(path, "/proc/device-tree");
}

int khaje_path_is_allowed(const char *path) {
    if (path_has_bad_syntax(path))
        return 0;

    /* Explicit deny list (defense in depth) */
    if (has_prefix_boundary(path, "/dev"))
        return 0;
    if (has_prefix_boundary(path, "/sys/kernel/config"))
        return 0;
    if (has_prefix_boundary(path, "/sys/power"))
        return 0;
    if (has_prefix_boundary(path, "/sys/block"))
        return 0;
    if (has_prefix_boundary(path, "/sys/class/block"))
        return 0;

    /* Exact read-only /proc files */
    static const char *const proc_exact[] = {
        "/proc/uptime",
        "/proc/cpuinfo",
        "/proc/meminfo",
        "/proc/iomem",
        "/proc/interrupts",
        "/proc/cmdline",
        "/proc/mounts",
        "/proc/loadavg",
        "/proc/version",
        "/proc/stat",
        "/proc/devices",
        "/proc/filesystems",
        "/proc/modules",
        "/proc/softirqs",
        "/proc/vmstat",
        "/proc/zoneinfo",
        NULL
    };
    for (size_t i = 0; proc_exact[i]; i++) {
        if (k_strcmp(path, proc_exact[i]) == 0)
            return 1;
    }

    /* Allowlisted read-only subtrees */
    static const char *const allowed_subtrees[] = {
        "/proc/device-tree",
        "/sys/firmware/devicetree/base",
        "/sys/bus/platform/devices",
        "/sys/bus/platform/drivers",
        "/sys/devices/system/cpu",
        "/sys/devices/platform",
        "/sys/kernel/debug/devices_deferred",
        "/sys/kernel/debug/clk",
        "/sys/kernel/debug/regulator",
        "/sys/kernel/debug/pinctrl",
        "/sys/kernel/debug/gpio",
        "/sys/kernel/debug/wakeup_sources",
        "/sys/class/udc",
        "/sys/class/thermal",
        "/sys/class/regulator",
        "/sys/class/tty",
        "/sys/fs/pstore",
        NULL
    };
    for (size_t i = 0; allowed_subtrees[i]; i++) {
        if (has_prefix_boundary(path, allowed_subtrees[i]))
            return 1;
    }

    return 0;
}
