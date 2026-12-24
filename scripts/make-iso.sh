#!/bin/sh
set -eu
ARCH="${1:-x86_64}"
IMG="output/${ARCH}/images"
ROOT="iso-root"
command -v grub-mkrescue >/dev/null 2>&1 || { echo "Need grub-mkrescue and xorriso."; exit 1; }
if [ "$ARCH" = "x86_64" ]; then
  KERNEL="$IMG/bzImage"; EFI="--modules=part_gpt"
  ISO="garrys-os-1.0-x86_64.iso"
elif [ "$ARCH" = "aarch64" ]; then
  KERNEL="$IMG/Image"; EFI="--modules=part_gpt"
  ISO="garrys-os-1.0-aarch64.iso"
else
  echo "Unsupported architecture: $ARCH"; exit 1
fi
[ -s "$KERNEL" ] || { echo "Kernel image missing: $KERNEL"; exit 1; }
[ -s "$IMG/rootfs.cpio.gz" ] || { echo "rootfs.cpio.gz missing"; exit 1; }
rm -rf "$ROOT"; mkdir -p "$ROOT/boot/grub"
cp "$KERNEL" "$ROOT/kernel"
cp "$IMG/rootfs.cpio.gz" "$ROOT/rootfs.cpio.gz"
cat > "$ROOT/boot/grub/grub.cfg" <<'GRUB'
set timeout=3
set default=0
menuentry "Garry's OS 1.0" {
  linux /kernel console=tty0 console=ttyS0,115200n8 rdinit=/sbin/init
  initrd /rootfs.cpio.gz
}
GRUB
mkdir -p dist
grub-mkrescue -o "dist/$ISO" "$ROOT"
echo "Created dist/$ISO"
