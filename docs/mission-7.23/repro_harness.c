#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "libfdt.h"
#include "ufdt_overlay.h"

static void *read_entire_file(const char *path, size_t *out_len) {
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        perror(path);
        return NULL;
    }
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return NULL;
    }
    long sz = ftell(fp);
    if (sz <= 0) {
        fclose(fp);
        return NULL;
    }
    rewind(fp);
    void *buf = malloc((size_t)sz);
    if (!buf) {
        fclose(fp);
        return NULL;
    }
    if (fread(buf, 1, (size_t)sz, fp) != (size_t)sz) {
        free(buf);
        fclose(fp);
        return NULL;
    }
    fclose(fp);
    *out_len = (size_t)sz;
    return buf;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <base.dtb> <overlay.dtbo> [out.dtb]\n", argv[0]);
        return 2;
    }

    size_t main_file_len = 0, ov_file_len = 0;
    void *main_buf = read_entire_file(argv[1], &main_file_len);
    void *ov_buf = read_entire_file(argv[2], &ov_file_len);
    if (!main_buf || !ov_buf) return 2;

    uint32_t main_totalsize = fdt_totalsize(main_buf);
    uint32_t ov_totalsize = fdt_totalsize(ov_buf);
    printf("[harness] main=%s file=%zu fdt_totalsize=%u (struct=%u strings=%u)\n",
           argv[1], main_file_len, main_totalsize,
           fdt_size_dt_struct(main_buf), fdt_size_dt_strings(main_buf));
    printf("[harness] overlay=%s file=%zu fdt_totalsize=%u (struct=%u strings=%u)\n",
           argv[2], ov_file_len, ov_totalsize,
           fdt_size_dt_struct(ov_buf), fdt_size_dt_strings(ov_buf));
    printf("[harness] ABL out_fdt_size = %u + %u = %u\n",
           main_totalsize, ov_totalsize, main_totalsize + ov_totalsize);
    fflush(stdout);

    struct fdt_header *main_hdr = ufdt_install_blob(main_buf, main_totalsize);
    if (!main_hdr) {
        fprintf(stderr, "[harness] ufdt_install_blob(main) failed\n");
        free(main_buf);
        free(ov_buf);
        return 1;
    }

    struct fdt_header *out = ufdt_apply_overlay(main_hdr, main_totalsize, ov_buf, ov_totalsize);
    if (!out) {
        fprintf(stderr, "[harness] ufdt_apply_overlay returned NULL (clean error return)\n");
        free(main_buf);
        free(ov_buf);
        return 1;
    }

    printf("[harness] SUCCESS! out totalsize=%u off_struct=%u size_struct=%u off_strings=%u size_strings=%u used=%u slack=%u\n",
           fdt_totalsize(out),
           fdt_off_dt_struct(out), fdt_size_dt_struct(out),
           fdt_off_dt_strings(out), fdt_size_dt_strings(out),
           fdt_off_dt_strings(out) + fdt_size_dt_strings(out),
           fdt_totalsize(out) - (fdt_off_dt_strings(out) + fdt_size_dt_strings(out)));

    if (argc >= 4) {
        FILE *fp = fopen(argv[3], "wb");
        if (fp) {
            fwrite(out, 1, fdt_totalsize(out), fp);
            fclose(fp);
        }
    }

    free(out);
    free(main_buf);
    free(ov_buf);
    return 0;
}
