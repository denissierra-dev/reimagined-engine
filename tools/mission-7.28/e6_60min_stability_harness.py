#!/usr/bin/env python3
"""
Khaje Core Linux 6.6 — Mission 7.28 Fase A / E7-TI Integrated Harness
Automated 60-Minute Stability, Thermal (TSENS), Interconnect (RPM/NoC) & USB Monitor

Works seamlessly on BOTH E6 (baseline) and E7-TI (E6 + TSENS + BIMC/CNOC/SNOC).
Monitors Dual-ACM (/dev/ttyACM0 live telemetry + /dev/ttyACM1 interactive
read-only diagnostic shell) and Fedora host USB state for >= 60 minutes.

Automatically captures full read-only snapshots at target minutes:
  0 (baseline), 5, 10, 15, 18, 19, 20, 21, 25, 30, 45, 60

Metrics collected per snapshot:
  1. USB continuity, host xhci/cdc_acm events, UDC state, UPTIME_LIVE
  2. All TSENS thermal zones (min/max/CPU max degC + full thermal dump)
  3. Interconnect & RPM status (platform devices, dmesg grep icc/interconnect/tsens, bus clks)
  4. Interrupts (dwc3, arm-smmu global/context faults, glink-rpm, tsens), clks, regulators
  5. dmesg errors, dmesg tail 40, devices_deferred
  6. Disconnect / EPROTO (-71) host kernel journal capture

Safety policy:
  - Strictly read-only queries on /dev/ttyACM1
  - Zero stress testing; never enables UFS, GPU, display, or modem
"""
import argparse
import csv
import glob
import os
import re
import select
import subprocess
import sys
import time
import tty

SNAPSHOT_MINUTES = [0, 5, 10, 15, 18, 19, 20, 21, 25, 30, 45, 60]


def ts_utc():
    return time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime())


def scan_usb_khaje():
    devs = []
    for p in sorted(glob.glob("/sys/bus/usb/devices/*")):
        vp = os.path.join(p, "idVendor")
        pp = os.path.join(p, "idProduct")
        if os.path.exists(vp) and os.path.exists(pp):
            try:
                vid = open(vp).read().strip()
                pid = open(pp).read().strip()
                if vid == "1d6b" and pid == "0104":
                    def rd(name):
                        fp = os.path.join(p, name)
                        return open(fp).read().strip() if os.path.exists(fp) else ""
                    devs.append({
                        "port": os.path.basename(p),
                        "bus": rd("busnum"),
                        "dev": rd("devnum"),
                        "bcd": rd("bcdDevice"),
                        "speed": rd("speed"),
                        "pwr": rd("power/runtime_status"),
                        "mfg": rd("manufacturer"),
                        "prod": rd("product"),
                        "ser": rd("serial"),
                    })
            except Exception:
                pass
    ttys = sorted(glob.glob("/dev/ttyACM*"))
    return devs, ttys


def open_raw_tty(path):
    fd = os.open(path, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
    tty.setraw(fd)
    return fd


def read_until_prompt(fd, timeout_s=10.0, idle_s=0.35):
    buf = b""
    deadline = time.monotonic() + timeout_s
    last_rx = time.monotonic()
    while time.monotonic() < deadline:
        r, _, _ = select.select([fd], [], [], 0.1)
        if r:
            try:
                chunk = os.read(fd, 8192)
            except BlockingIOError:
                continue
            if chunk:
                buf += chunk
                last_rx = time.monotonic()
                if buf.endswith(b"khaje66-e6> "):
                    break
        elif buf and (time.monotonic() - last_rx) >= idle_s:
            if b"khaje66-e6> " in buf[-32:]:
                break
    return buf.decode("utf-8", errors="replace").replace("\r\n", "\n")


def run_shell_cmd(fd, cmd, timeout_s=10.0):
    while True:
        r, _, _ = select.select([fd], [], [], 0.02)
        if not r:
            break
        try:
            os.read(fd, 4096)
        except Exception:
            break
    os.write(fd, (cmd + "\r").encode())
    out = read_until_prompt(fd, timeout_s=timeout_s)
    if out.endswith("khaje66-e6> "):
        out = out[:-len("khaje66-e6> ")]
    return out


def parse_snapshot_metrics(snaps):
    m = {
        "uptime_live": "",
        "cpus_online": "",
        "mem_avail_kb": "",
        "dwc3_irqs": "",
        "rpm_irqs": "",
        "tsens_irqs": "",
        "smmu_faults": "",
        "udc_state": "",
        "kmsg_errs": "",
        "deferred_cnt": "",
        "thermal_zones": "0",
        "temp_min_c": "",
        "temp_max_c": "",
        "temp_cpu_max_c": "",
        "icc_bound_devs": "0",
    }
    t = snaps.get("telemetry", "")
    g = re.search(r"UPTIME_LIVE=([^\n]+)", t)
    if g:
        m["uptime_live"] = g.group(1).strip()
    g = re.search(r"CPU_ONLINE=([^\n]+)", t)
    if g:
        m["cpus_online"] = g.group(1).strip()
    g = re.search(r"MemAvailable:\s*(\d+)\s*kB", t)
    if g:
        m["mem_avail_kb"] = g.group(1)
    g = re.search(r"USB_STATE=([^\n]+)", t)
    if g:
        m["udc_state"] = g.group(1).strip()
    g = re.search(r"err_warn_lines:(\d+)", t)
    if g:
        m["kmsg_errs"] = g.group(1)
    g = re.search(r"deferred:(\d+)", t)
    if g:
        m["deferred_cnt"] = g.group(1)

    irqs = snaps.get("interrupts", "")
    g = re.search(r"^\s*\d+:\s+(\d+).*\bdwc3\s*$", irqs, re.M)
    if g:
        m["dwc3_irqs"] = g.group(1)
    g = re.search(r"^\s*\d+:\s+(\d+).*glink-rpm", irqs, re.M)
    if g:
        m["rpm_irqs"] = g.group(1)
    tsens_hits = re.findall(r"^\s*\d+:\s+(\d+).*tsens", irqs, re.M | re.I)
    if tsens_hits:
        m["tsens_irqs"] = "+".join(tsens_hits)
    smmu_g = re.findall(r"^\s*\d+:\s+(\d+).*arm-smmu.*fault", irqs, re.M)
    if smmu_g:
        m["smmu_faults"] = "+".join(smmu_g)

    # Parse all thermal zones from `thermal` command output:
    #   thermal_zone6 [cpu4-thermal]: 38400 mC
    th = snaps.get("thermal", "")
    temps_all = []
    temps_cpu = []
    for zname, ztype, ztemp in re.findall(r"(thermal_zone\d+)\s+\[([^\]]+)\]:\s+(-?\d+)\s+mC", th):
        val_c = int(ztemp) / 1000.0
        temps_all.append(val_c)
        if "cpu" in ztype.lower():
            temps_cpu.append(val_c)
    m["thermal_zones"] = str(len(temps_all))
    if temps_all:
        m["temp_min_c"] = f"{min(temps_all):.1f}"
        m["temp_max_c"] = f"{max(temps_all):.1f}"
    if temps_cpu:
        m["temp_cpu_max_c"] = f"{max(temps_cpu):.1f}"

    # Count bound interconnect providers from `platform devices`
    pdevs = snaps.get("platform-devices", "")
    icc_bound = re.findall(r"interconnect[^\n]*->\s*\S+", pdevs)
    m["icc_bound_devs"] = str(len(icc_bound))
    return m


def capture_host_journal(out_path, lines=60):
    try:
        txt = subprocess.check_output(
            ["journalctl", "-k", "-n", str(lines), "--no-pager"],
            stderr=subprocess.STDOUT,
        ).decode("utf-8", errors="replace")
    except Exception as e:
        txt = f"journalctl error: {e}\n"
    with open(out_path, "w") as f:
        f.write(txt)


def take_snapshot(outdir, minute_label, elapsed_s, usb_info, disconnects, shell_dev="/dev/ttyACM1"):
    sdir = os.path.join(outdir, "snapshots", f"min-{minute_label:02d}")
    os.makedirs(sdir, exist_ok=True)
    snaps = {}
    cmds = [
        ("telemetry", "telemetry", 8.0),
        ("uptime", "uptime", 5.0),
        ("meminfo", "meminfo", 8.0),
        ("thermal", "thermal", 8.0),
        ("interrupts", "interrupts", 8.0),
        ("udc", "udc", 5.0),
        ("deferred", "deferred", 5.0),
        ("platform-devices", "platform devices", 8.0),
        ("dmesg-errors", "dmesg errors", 10.0),
        ("dmesg-tail40", "dmesg tail 40", 10.0),
        ("clks", "clks", 12.0),
        ("regulators", "regulators", 10.0),
    ]
    # On baseline min 0 (and min 60), also capture full dmesg + subsystem greps
    if minute_label in (0, 60):
        cmds.extend([
            ("static", "static", 6.0),
            ("dmesg-icc", "dmesg grep interconnect", 10.0),
            ("dmesg-rpm", "dmesg grep rpm", 10.0),
            ("dmesg-tsens", "dmesg grep tsens", 10.0),
            ("dmesg-full", "dmesg", 20.0),
        ])

    err_msg = ""
    try:
        fd = open_raw_tty(shell_dev)
        try:
            os.write(fd, b"\r")
            _ = read_until_prompt(fd, timeout_s=3.0)
            for name, cmd, tmo in cmds:
                out = run_shell_cmd(fd, cmd, timeout_s=tmo)
                snaps[name] = out
                with open(os.path.join(sdir, f"{name}.txt"), "w") as f:
                    f.write(out)
        finally:
            os.close(fd)
    except Exception as e:
        err_msg = str(e)
        with open(os.path.join(sdir, "snapshot-error.txt"), "w") as f:
            f.write(f"{ts_utc()} ERROR: {err_msg}\n")

    capture_host_journal(os.path.join(sdir, "host-journal-tail.log"), lines=40)
    m = parse_snapshot_metrics(snaps)
    devnum = usb_info[0]["dev"] if usb_info else "NONE"
    row = {
        "target_min": minute_label,
        "utc": ts_utc(),
        "host_elapsed_s": int(elapsed_s),
        "devnum": devnum,
        "disconnects": disconnects,
        "uptime_live": m["uptime_live"],
        "cpus_online": m["cpus_online"],
        "mem_avail_kb": m["mem_avail_kb"],
        "thermal_zones": m["thermal_zones"],
        "temp_min_c": m["temp_min_c"],
        "temp_max_c": m["temp_max_c"],
        "temp_cpu_max_c": m["temp_cpu_max_c"],
        "icc_bound_devs": m["icc_bound_devs"],
        "deferred_cnt": m["deferred_cnt"],
        "dwc3_irqs": m["dwc3_irqs"],
        "rpm_irqs": m["rpm_irqs"],
        "tsens_irqs": m["tsens_irqs"],
        "smmu_faults": m["smmu_faults"],
        "udc_state": m["udc_state"],
        "kmsg_errs": m["kmsg_errs"],
        "error": err_msg,
    }
    return row


def self_test():
    sample = {
        "telemetry": (
            "UPTIME_LIVE=1205.40 9600.12\n"
            "CPU_ONLINE=0-7 (count=8)\n"
            "MEM_LIVE=MemTotal: 3536748 kB | MemFree: 3500000 kB | MemAvailable: 3437000 kB\n"
            "USB_STATE=udc:4e00000.usb state:configured speed:high-speed\n"
            "KMSG_STATS=bytes:142000 lines:1980 err_warn_lines:9\n"
            "PLATFORM_STATE=devices:36 drivers:975 deferred:0 pstore_files:0\n"
        ),
        "interrupts": (
            " 16:         82  0  0  0  0  0  0  0  GICv3 226 Edge   glink-rpm\n"
            " 17:          0  0  0  0  0  0  0  0  GICv3 113 Level  arm-smmu global fault\n"
            " 18:          0  0  0  0  0  0  0  0  GICv3 120 Level  arm-smmu-context-fault\n"
            " 85:      14200  0  0  0  0  0  0  0  GICv3 287 Level  dwc3\n"
            " 86:          0  0  0  0  0  0  0  0  GICv3 307 Level  tsens-uplow\n"
        ),
        "thermal": (
            "  thermal_zone0 [mapss-thermal]: 32100 mC\n"
            "  thermal_zone6 [cpu4-thermal]: 39800 mC\n"
            "  thermal_zone15 [gpu-thermal]: 35200 mC\n"
        ),
        "platform-devices": (
            "1880000.interconnect -> qnoc-sm6115\n"
            "1900000.interconnect -> qnoc-sm6115\n"
            "4480000.interconnect -> qnoc-sm6115\n"
            "1880000.interconnect:interconnect-clk -> qnoc-sm6115\n"
            "1880000.interconnect:interconnect-mmrt -> qnoc-sm6115\n"
            "1880000.interconnect:interconnect-mmnrt -> qnoc-sm6115\n"
        ),
    }
    m = parse_snapshot_metrics(sample)
    assert m["uptime_live"] == "1205.40 9600.12", m
    assert m["cpus_online"] == "0-7 (count=8)", m
    assert m["mem_avail_kb"] == "3437000", m
    assert m["dwc3_irqs"] == "14200", m
    assert m["rpm_irqs"] == "82", m
    assert m["tsens_irqs"] == "0", m
    assert m["smmu_faults"] == "0+0", m
    assert m["kmsg_errs"] == "9", m
    assert m["deferred_cnt"] == "0", m
    assert m["thermal_zones"] == "3", m
    assert m["temp_min_c"] == "32.1", m
    assert m["temp_max_c"] == "39.8", m
    assert m["temp_cpu_max_c"] == "39.8", m
    assert m["icc_bound_devs"] == "6", m
    assert SNAPSHOT_MINUTES == [0, 5, 10, 15, 18, 19, 20, 21, 25, 30, 45, 60]
    print("E7TI_60MIN_HARNESS_SELF_TEST=PASS")
    return 0


def main():
    ap = argparse.ArgumentParser(description="Mission 7.28 — 60-min E6/E7-TI integrated stability harness")
    ap.add_argument("--outdir", default="/home/denissierra/KhajeCore-A23/first-boot/e7ti-60min-stability-run")
    ap.add_argument("--duration-min", type=int, default=60)
    ap.add_argument("--telem-dev", default="/dev/ttyACM0")
    ap.add_argument("--shell-dev", default="/dev/ttyACM1")
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()

    if args.self_test:
        return self_test()

    os.makedirs(os.path.join(args.outdir, "snapshots"), exist_ok=True)
    os.makedirs(os.path.join(args.outdir, "events"), exist_ok=True)

    ev_log = open(os.path.join(args.outdir, "usb-events.log"), "a", buffering=1)
    telem_log = open(os.path.join(args.outdir, "ttyACM0-stream.log"), "ab", buffering=0)
    csv_path = os.path.join(args.outdir, "stability-summary.csv")
    fields = [
        "target_min", "utc", "host_elapsed_s", "devnum", "disconnects",
        "uptime_live", "cpus_online", "mem_avail_kb",
        "thermal_zones", "temp_min_c", "temp_max_c", "temp_cpu_max_c",
        "icc_bound_devs", "deferred_cnt",
        "dwc3_irqs", "rpm_irqs", "tsens_irqs", "smmu_faults",
        "udc_state", "kmsg_errs", "error",
    ]
    csv_f = open(csv_path, "w", newline="")
    writer = csv.DictWriter(csv_f, fieldnames=fields)
    writer.writeheader()
    csv_f.flush()

    start_mono = time.monotonic()
    end_mono = start_mono + args.duration_min * 60 + 5
    pending = [m for m in SNAPSHOT_MINUTES if m <= args.duration_min]

    ev_log.write(f"{ts_utc()} HARNESS_START duration_min={args.duration_min} targets={pending}\n")

    prev_state = None
    disconnects = 0
    fd0 = None
    last_err0 = None

    while time.monotonic() <= end_mono:
        elapsed = time.monotonic() - start_mono
        devs, ttys = scan_usb_khaje()
        state_key = (tuple((d["port"], d["bus"], d["dev"], d["speed"], d["pwr"]) for d in devs), tuple(ttys))

        if state_key != prev_state:
            if prev_state is not None:
                had = len(prev_state[0]) > 0
                has = len(devs) > 0
                if had and not has:
                    disconnects += 1
                    ev_log.write(
                        f"{ts_utc()} ALERT_DISCONNECT elapsed_s={int(elapsed)} disconnects={disconnects} "
                        f"NOTE='Check physical cable, USB-C connector, and device temperature before assuming kernel panic!'\n"
                    )
                    capture_host_journal(
                        os.path.join(args.outdir, "events", f"disconnect-{disconnects:02d}-{int(elapsed)}s.log"),
                        lines=80,
                    )
                elif has and not had:
                    ev_log.write(f"{ts_utc()} REENUM elapsed_s={int(elapsed)} devs={devs} ttys={ttys}\n")
                else:
                    ev_log.write(f"{ts_utc()} STATE_CHANGE elapsed_s={int(elapsed)} devs={devs} ttys={ttys}\n")
            else:
                ev_log.write(f"{ts_utc()} INITIAL_STATE devs={devs} ttys={ttys}\n")
            prev_state = state_key

        if devs and args.telem_dev in ttys and fd0 is None:
            try:
                fd0 = open_raw_tty(args.telem_dev)
                last_err0 = None
                ev_log.write(f"{ts_utc()} OPENED_TELEM {args.telem_dev}\n")
            except Exception as e:
                if str(e) != last_err0:
                    ev_log.write(f"{ts_utc()} WAIT_TELEM {args.telem_dev}: {e}\n")
                    last_err0 = str(e)

        if fd0 is not None:
            if not devs or args.telem_dev not in ttys:
                try:
                    os.close(fd0)
                except Exception:
                    pass
                fd0 = None
            else:
                try:
                    r, _, _ = select.select([fd0], [], [], 0.25)
                    if r:
                        data = os.read(fd0, 8192)
                        if data:
                            telem_log.write(data)
                except BlockingIOError:
                    pass
                except Exception as e:
                    ev_log.write(f"{ts_utc()} TELEM_READ_ERR: {e}\n")
                    try:
                        os.close(fd0)
                    except Exception:
                        pass
                    fd0 = None
        else:
            time.sleep(0.25)

        if pending and elapsed >= pending[0] * 60:
            target_m = pending.pop(0)
            ev_log.write(f"{ts_utc()} SNAPSHOT_START min={target_m} elapsed_s={int(elapsed)}\n")
            row = take_snapshot(args.outdir, target_m, elapsed, devs, disconnects, shell_dev=args.shell_dev)
            writer.writerow(row)
            csv_f.flush()
            ev_log.write(
                f"{ts_utc()} SNAPSHOT_DONE min={target_m} uptime={row['uptime_live']} "
                f"tz={row['thermal_zones']} t_max={row['temp_max_c']}C icc={row['icc_bound_devs']} "
                f"def={row['deferred_cnt']} dwc3={row['dwc3_irqs']} smmu={row['smmu_faults']} "
                f"kmsg_errs={row['kmsg_errs']} err={row['error']}\n"
            )

        if not pending and elapsed >= args.duration_min * 60:
            break

    if fd0 is not None:
        try:
            os.close(fd0)
        except Exception:
            pass
    capture_host_journal(os.path.join(args.outdir, "host-journal-final.log"), lines=120)
    ev_log.write(f"{ts_utc()} HARNESS_COMPLETE total_disconnects={disconnects}\n")
    ev_log.close()
    telem_log.close()
    csv_f.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
