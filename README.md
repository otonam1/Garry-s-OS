# Garry's OS 1.0 — desktop system project

Garry's OS 1.0 is a small desktop Linux distribution prototype for **x86_64** and
**ARM64 (AArch64)**. It is built with Buildroot, Linux LTS, BusyBox and musl.
The first desktop prototype uses SDL2 with a simple retro desktop shell.

> This repository is a buildable project scaffold, not a pre-tested release ISO.
> A successful CI build and QEMU boot test are required before calling an image verified.

## 1.0 goals

- Linux LTS kernel, BusyBox userland and musl.
- Two separately built targets: x86_64 and AArch64.
- Simple graphical desktop shell with a panel, app shortcuts and keyboard controls.
- Persistent ext4 root filesystem on an installed virtual disk.
- Guided installer prototype.
- GRUB boot media for BIOS/UEFI on x86_64 and UEFI on AArch64.
- GitHub Actions build and QEMU boot smoke tests.

## About Garry Kernel

A new kernel is **not** used as the boot kernel in 1.0. A usable kernel needs CPU
initialization, memory management, interrupts, schedulers, storage, filesystems,
USB, graphics and drivers for each architecture. Replacing Linux now would make
the desktop and installer unreliable. The repository reserves `kernel/garry-kernel`
for future research; it is not part of the boot path.

## Build targets

Build one architecture at a time:

```sh
make get-buildroot
make x86_64
make iso ARCH=x86_64
make test ARCH=x86_64

make aarch64
make iso ARCH=aarch64
make test ARCH=aarch64
```

Required host packages (Ubuntu/Debian):

```sh
sudo apt-get update
sudo apt-get install -y build-essential bc bison flex cpio file rsync unzip wget curl \
  libncurses-dev python3 xorriso grub-pc-bin grub-efi-amd64-bin grub-efi-arm64-bin \
  mtools qemu-system-x86 qemu-system-arm
```

Buildroot downloads kernel and toolchain sources and needs several GB of temporary
disk space. The first build can take a long time.

## Desktop controls

- Click **Terminal** to open a terminal when one is available.
- Click **Install** to open the guided text installer.
- `Esc` exits the desktop shell.
- This is an early shell, not a full-featured desktop environment yet.

## Installer safety

The installer is intentionally a guided prototype. It must only be tested against
an empty virtual disk. It erases the selected target disk after an explicit typed
confirmation. Do not point it at a computer's everyday system disk.

## Current limitations

- No Wi-Fi manager, browser, package manager GUI, audio settings or full file manager yet.
- ARM64 is a separate build/image, not one universal ISO.
- Hardware support depends on the Linux kernel and the device's firmware.
- No successful build or VM boot is claimed until CI produces a green build and QEMU log.
