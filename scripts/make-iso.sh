#!/bin/sh
set -eu

ARCH="${1:-x86_64}"
IMG="output/${ARCH}/images"
ROOT="iso-root"
mkdir -p dist

case "$ARCH" in
  x86_64)
    KERNEL="$IMG/bzImage"
    ISO="garrys-os-1.0-x86_64.iso"
    VIDEO_ARGS="nomodeset video=vesafb:mtrr:3"
    ;;
  aarch64)
    KERNEL="$IMG/Image"
    ISO="garrys-os-1.0-aarch64.iso"
    VIDEO_ARGS="video=efifb"
    ;;
  *)
    echo "Unsupported architecture: $ARCH" >&2
    exit 1
    ;;
esac

[ -s "$KERNEL" ] || { echo "Kernel image missing: $KERNEL" >&2; exit 1; }
[ -s "$IMG/rootfs.cpio.gz" ] || { echo "rootfs.cpio.gz missing" >&2; exit 1; }

rm -rf "$ROOT"
mkdir -p "$ROOT/boot/grub"
cp "$KERNEL" "$ROOT/kernel"
cp "$IMG/rootfs.cpio.gz" "$ROOT/rootfs.cpio.gz"

cat > "$ROOT/boot/grub/grub.cfg" <<GRUB
set timeout=3
set default=0
insmod all_video
set gfxmode=1024x768x32
set gfxpayload=keep
menuentry "Garry's OS 1.0" {
  linux /kernel console=tty0 ${VIDEO_ARGS} rdinit=/sbin/init
  initrd /rootfs.cpio.gz
}
GRUB

if [ "$ARCH" = "x86_64" ]; then
  command -v grub-mkrescue >/dev/null 2>&1 || {
    echo "grub-mkrescue is required (install grub-pc-bin, grub-common and xorriso)." >&2
    exit 1
  }
  grub-mkrescue -o "dist/$ISO" "$ROOT"
else
  command -v grub-mkstandalone >/dev/null 2>&1 || {
    echo "grub-mkstandalone is required for the ARM64 UEFI image." >&2
    exit 1
  }
  command -v xorriso >/dev/null 2>&1 || { echo "xorriso is required." >&2; exit 1; }
  command -v mformat >/dev/null 2>&1 || { echo "mtools (mformat/mcopy) is required." >&2; exit 1; }

  GRUB_MODULES="/usr/lib/grub/arm64-efi"
  [ -d "$GRUB_MODULES" ] || {
    echo "ARM64 GRUB modules not found at $GRUB_MODULES (install grub-efi-arm64-bin)." >&2
    exit 1
  }

  mkdir -p "$ROOT/EFI/BOOT"
  grub-mkstandalone --directory="$GRUB_MODULES" --format=arm64-efi \
    --output="$ROOT/EFI/BOOT/BOOTAA64.EFI" \
    "boot/grub/grub.cfg=$ROOT/boot/grub/grub.cfg"

  EFI_IMG="$ROOT/EFI/BOOT/efiboot.img"
  dd if=/dev/zero of="$EFI_IMG" bs=1M count=16 status=none
  mformat -i "$EFI_IMG" -F ::
  mmd -i "$EFI_IMG" ::/EFI
  mmd -i "$EFI_IMG" ::/EFI/BOOT
  mcopy -i "$EFI_IMG" "$ROOT/EFI/BOOT/BOOTAA64.EFI" ::/EFI/BOOT/

  xorriso -as mkisofs -R -J -V "GARRYS_OS_ARM64" \
    -o "dist/$ISO" -e EFI/BOOT/efiboot.img -no-emul-boot "$ROOT"
fi

echo "Created dist/$ISO"
