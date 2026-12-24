#!/bin/sh
set -eu
ARCH="${1:-x86_64}"
if [ "$ARCH" = "x86_64" ]; then
  QEMU=qemu-system-x86_64
  ISO=dist/garrys-os-1.0-x86_64.iso
else
  QEMU=qemu-system-aarch64
  ISO=dist/garrys-os-1.0-aarch64.iso
fi
command -v "$QEMU" >/dev/null 2>&1 || { echo "$QEMU not installed"; exit 1; }
[ -s "$ISO" ] || { echo "$ISO missing"; exit 1; }
echo "Launching $ISO. This smoke test requires manual graphical confirmation for now."
if [ "$ARCH" = "x86_64" ]; then
  "$QEMU" -machine q35 -m 1024 -cdrom "$ISO" -boot d -serial mon:stdio
else
  "$QEMU" -machine virt -cpu cortex-a57 -m 1024 -cdrom "$ISO" -boot d -serial mon:stdio
fi
