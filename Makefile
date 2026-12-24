ARCH ?= x86_64
BR_DIR := buildroot
OUT := $(CURDIR)/output/$(ARCH)
EXT := $(CURDIR)/buildroot-external

.PHONY: help get-buildroot x86_64 aarch64 config iso test clean
help:
	@echo "Garry's OS 1.0: get-buildroot, x86_64, aarch64, iso ARCH=..., test ARCH=..."

get-buildroot:
	./scripts/get-buildroot.sh

config:
	@test -d "$(BR_DIR)" || (echo "Run make get-buildroot first"; exit 1)
	$(MAKE) -C $(BR_DIR) O=$(OUT) BR2_EXTERNAL=$(EXT) garrys_$(ARCH)_defconfig

x86_64:
	$(MAKE) ARCH=x86_64 config
	$(MAKE) -C $(BR_DIR) O=$(OUT) BR2_EXTERNAL=$(EXT)

aarch64:
	$(MAKE) ARCH=aarch64 config
	$(MAKE) -C $(BR_DIR) O=$(OUT) BR2_EXTERNAL=$(EXT)

iso:
	./scripts/make-iso.sh $(ARCH)

test:
	./scripts/test-qemu.sh $(ARCH)

clean:
	rm -rf output iso-root dist buildroot downloads
