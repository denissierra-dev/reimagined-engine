/*
 * Khaje Core Linux 6.6 — E6 Strict Read-Only Security Filter (Fase E)
 */
#ifndef KHAJE_SECURITY_H
#define KHAJE_SECURITY_H

/*
 * Returns 1 if `path` is strictly permitted for read-only diagnostic access,
 * 0 if denied. Enforces:
 *  - Absolute path, printable ASCII only, no ".." traversal, no "//"
 *  - Explicit block of /dev/... (including /dev/mem, block devices), /sys/kernel/config
 *  - Allowlist restricted strictly to validated read-only /proc and /sys interfaces
 */
int khaje_path_is_allowed(const char *path);

/*
 * Returns 1 if `path` requires following the single kernel symlink /proc/device-tree
 * (pointing to /sys/firmware/devicetree/base), 0 otherwise.
 */
int khaje_path_is_proc_dt(const char *path);

#endif /* KHAJE_SECURITY_H */
