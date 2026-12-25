ARCH ?= x86_64
BR_DIR := buildroot
OUT := $(CURDIR)/output/$(ARCH)
EXT := $(CURDIR)/buildroot-external

.PHONY: help get-buildroot config x86_64 aarch64 iso test clean

help:
	@echo "Garry's OS: make get-buildroot, make x86_64, make aarch64, make iso ARCH=..., make test ARCH=..."

get-buildroot:
	sh ./scripts/get-buildroot.sh

config:
	@test -d "$(BR_DIR)" || (echo "Run make get-buildroot first"; exit 1)
	$(MAKE) -C $(BR_DIR) O=$(OUT) BR2_EXTERNAL=$(EXT) garrys_$(ARCH)_defconfig

x86_64:
	$(MAKE) ARCH=x86_64 config
	$(MAKE) -C $(BR_DIR) O=$(CURDIR)/output/x86_64 BR2_EXTERNAL=$(EXT)

aarch64:
	$(MAKE) ARCH=aarch64 config
	$(MAKE) -C $(BR_DIR) O=$(CURDIR)/output/aarch64 BR2_EXTERNAL=$(EXT)

iso:
	sh ./scripts/make-iso.sh $(ARCH)

test:
	sh ./scripts/test-qemu.sh $(ARCH)

clean:
	rm -rf output iso-root dist buildroot downloads
