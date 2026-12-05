import struct, os, sys

FDT_MAGIC = 0xd00dfeed
FDT_BEGIN_NODE = 1
FDT_END_NODE = 2
FDT_PROP = 3
FDT_NOP = 4
FDT_END = 9

def align4(x):
    return (x + 3) & ~3

def parse_fdt(path):
    data = open(path, "rb").read()
    magic, totalsize, off_struct, off_strings, off_rsvmap, version, last_comp, boot_cpuid, size_strings, size_struct = struct.unpack_from(">10I", data, 0)
    assert magic == FDT_MAGIC, f"Bad magic in {path}: {magic:#x}"

    # Count mem_rsvmap entries
    rsv_off = off_rsvmap
    rsv_entries = []
    while True:
        addr, size = struct.unpack_from(">QQ", data, rsv_off)
        rsv_off += 16
        if addr == 0 and size == 0:
            break
        rsv_entries.append((addr, size))
    rsv_bytes = rsv_off - off_rsvmap

    # Walk struct block
    pos = off_struct
    end = off_struct + size_struct
    nodes = 0
    props = 0
    nops = 0
    phandles = 0
    max_phandle = 0
    unique_prop_names = {}
    nameoff_to_name = {}
    struct_rebuilt_size = 0 # without NOPs
    symbols_props = 0
    fixups_props = 0
    local_fixups_nodes = 0
    path_stack = []

    strings_blob = data[off_strings:off_strings + size_strings]
    def get_str(no):
        z = strings_blob.find(b"\0", no)
        return strings_blob[no:z].decode("utf-8", errors="replace")

    while pos < end:
        tag = struct.unpack_from(">I", data, pos)[0]
        pos += 4
        if tag == FDT_BEGIN_NODE:
            z = data.find(b"\0", pos)
            name = data[pos:z].decode("utf-8", errors="replace")
            nlen = (z - pos) + 1
            pos = align4(z + 1)
            nodes += 1
            path_stack.append(name)
            struct_rebuilt_size += 4 + align4(nlen)
            if len(path_stack) >= 2 and path_stack[1] == "__local_fixups__":
                local_fixups_nodes += 1
        elif tag == FDT_END_NODE:
            path_stack.pop()
            struct_rebuilt_size += 4
        elif tag == FDT_PROP:
            plen, nameoff = struct.unpack_from(">II", data, pos)
            pos += 8
            pdata = data[pos:pos + plen]
            pos = align4(pos + plen)
            props += 1
            pname = get_str(nameoff)
            unique_prop_names[pname] = unique_prop_names.get(pname, 0) + 1
            nameoff_to_name[nameoff] = pname
            struct_rebuilt_size += 12 + align4(plen)
            if pname in ("phandle", "linux,phandle") and plen == 4:
                ph = struct.unpack(">I", pdata)[0]
                phandles += 1
                if ph > max_phandle:
                    max_phandle = ph
            if len(path_stack) == 2 and path_stack[1] == "__symbols__":
                symbols_props += 1
            if len(path_stack) == 2 and path_stack[1] == "__fixups__":
                fixups_props += 1
        elif tag == FDT_NOP:
            nops += 1
        elif tag == FDT_END:
            struct_rebuilt_size += 4
            break
        else:
            raise ValueError(f"Unknown tag {tag} at {pos-4}")

    # Compute exact string table size WITHOUT suffix sharing (as libufdt ufdt_to_fdt builds it!)
    ufdt_strings_size = sum(len(s.encode("utf-8")) + 1 for s in unique_prop_names)
    # Suffix-shared bytes saved by dtc!
    # Also check how many distinct nameoffs point into the middle of another string!
    # Note: fdt_create() sets off_mem_rsvmap = FDT_ALIGN(sizeof(fdt_header)=40, 8) = 40
    # Then each mem_rsv entry is 16 bytes + 16 bytes terminator -> off_dt_struct = 40 + (len(rsv_entries)+1)*16
    ufdt_off_struct = 40 + (len(rsv_entries) + 1) * 16
    # During ufdt_to_fdt (before fdt_finish):
    # fdt_end_node adds 4, fdt_finish adds 4 for FDT_END
    # struct_rebuilt_size already includes FDT_END (+4)
    # Note: in libfdt fdt_sw.c, fdt_finish checks/adds FDT_END (4 bytes)
    # AND during output_ufdt_node_to_fdt, ALL properties & nodes are written, EXCEPT the final FDT_END (4 bytes) is written in fdt_finish()
    ufdt_needed_before_finish = ufdt_off_struct + (struct_rebuilt_size - 4) + ufdt_strings_size
    ufdt_needed_with_finish = ufdt_off_struct + struct_rebuilt_size + ufdt_strings_size

    # Also check suffix-sharing count
    all_str_offsets = sorted(nameoff_to_name.keys())
    null_delim_strings = [x for x in strings_blob.split(b"\0") if x]

    return {
        "path": path,
        "file_size": len(data),
        "totalsize": totalsize,
        "version": version,
        "off_rsvmap": off_rsvmap,
        "rsv_count": len(rsv_entries),
        "rsv_bytes": rsv_bytes,
        "off_struct": off_struct,
        "size_struct": size_struct,
        "off_strings": off_strings,
        "size_strings": size_strings,
        "header_plus_rsv_struct_strings": off_struct + size_struct + size_strings,
        "slack_in_blob": totalsize - (off_strings + size_strings),
        "nodes": nodes,
        "props": props,
        "nops": nops,
        "phandles": phandles,
        "max_phandle": max_phandle,
        "symbols_props": symbols_props,
        "fixups_props": fixups_props,
        "local_fixups_nodes": local_fixups_nodes,
        "unique_prop_names": len(unique_prop_names),
        "null_delim_strings_in_blob": len(null_delim_strings),
        "struct_rebuilt_size": struct_rebuilt_size,
        "ufdt_strings_size": ufdt_strings_size,
        "strings_growth_no_suffix_dedup": ufdt_strings_size - size_strings,
        "ufdt_off_struct": ufdt_off_struct,
        "ufdt_needed_before_finish": ufdt_needed_before_finish,
        "ufdt_needed_with_finish": ufdt_needed_with_finish,
        "self_delta_vs_totalsize": ufdt_needed_with_finish - totalsize,
    }

files = [
    ("Stock base DTB (boot.img)", "/home/denissierra/KhajeCore-A23/first-boot/unpacked-boot/dtb"),
    ("Stock DTBO entry 0", "/home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/dtbo-entry-0.dtbo"),
    ("Stock DTBO entry 1 (rev09)", "/home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/dtbo-entry-1.dtbo"),
    ("Stock running.fdt", "/home/denissierra/KhajeCore-A23/first-boot/backup-live-2026-12-04/running.fdt"),
    ("E3 base DTB (boot-control-e3-419)", "/home/denissierra/KhajeCore-A23/first-boot/mission-7.18/cross-controls/candidate-e3/candidate-unpacked/dtb"),
    ("E3 DTBO entry 0", "/home/denissierra/KhajeCore-A23/first-boot/mission-7.22/e3-f/v2-entry-0.dtbo"),
    ("E3 DTBO entry 1", "/home/denissierra/KhajeCore-A23/first-boot/mission-7.22/e3-f/v2-entry-1.dtbo"),
    ("E3-F DTBO entry 1", "/home/denissierra/KhajeCore-A23/first-boot/mission-7.22/e3-f/e3-f-entry-1.dtbo"),
    ("Linux 6.6 baseline DTB (E4)", "/home/denissierra/KhajeCore-A23/first-boot/mission-7.22/e4-evaluation/merged-libfdt.dtb"),
]

for label, p in files:
    if not os.path.exists(p):
        print(f"MISSING: {label} ({p})")
        continue
    r = parse_fdt(p)
    print(f"\n=== {label} ===")
    for k, v in r.items():
        if k != "path":
            print(f"  {k:32s}: {v}")
