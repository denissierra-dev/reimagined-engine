# Khaje Core Linux 6.6 — E6 Interactive Diagnostic Initramfs Makefile
# Reproducible freestanding static AArch64 build + host unit/security test suite

CROSS_CC ?= aarch64-linux-gnu-gcc
CROSS_STRIP ?= aarch64-linux-gnu-strip
HOST_CC ?= gcc

ARM64_CFLAGS = -Os -Wall -Wextra -Werror -ffreestanding -fno-builtin \
               -fno-stack-protector -fno-asynchronous-unwind-tables \
               -fno-ident -DKHAJE_FREESTANDING
ARM64_LDFLAGS = -nostdlib -static -Wl,--build-id=none -Wl,-z,noexecstack

HOST_CFLAGS = -O2 -Wall -Wextra -Werror -DKHAJE_HOST_TEST

OUT_DIR ?= ../build
ROOTFS_DIR = $(OUT_DIR)/rootfs
INIT_BIN = $(ROOTFS_DIR)/init
INITRAMFS_CPIO_GZ = $(OUT_DIR)/initramfs-khaje-diag-e6.cpio.gz
TEST_BIN = $(OUT_DIR)/test_host

.PHONY: all arm64 initramfs test clean

all: test initramfs

$(OUT_DIR):
	mkdir -p $(OUT_DIR) $(ROOTFS_DIR)/dev $(ROOTFS_DIR)/proc $(ROOTFS_DIR)/sys

arm64: $(OUT_DIR)
	$(CROSS_CC) $(ARM64_CFLAGS) $(ARM64_LDFLAGS) \
		-o $(OUT_DIR)/init.unstripped \
		init_main.c diag_core.c security.c
	cp $(OUT_DIR)/init.unstripped $(INIT_BIN)
	$(CROSS_STRIP) --strip-all $(INIT_BIN)
	chmod 0755 $(INIT_BIN)

initramfs: arm64
	# Reproducible cpio newc archive (deterministic order, root:root 0:0, mtime=0)
	find $(ROOTFS_DIR) -exec touch -h -d '@0' {} +
	( cd $(ROOTFS_DIR) && find . | LC_ALL=C sort | \
	  cpio --quiet -o -H newc --reproducible -R 0:0 ) | \
	  gzip -n -9 > $(INITRAMFS_CPIO_GZ)

test: $(OUT_DIR)
	$(HOST_CC) $(HOST_CFLAGS) -o $(TEST_BIN) test_host.c diag_core.c security.c
	$(TEST_BIN)

clean:
	rm -rf $(OUT_DIR)
