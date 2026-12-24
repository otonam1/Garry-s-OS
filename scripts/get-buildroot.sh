#!/bin/sh
set -eu
VERSION="2025.02.1"
URL="https://github.com/buildroot/buildroot/archive/refs/tags/${VERSION}.tar.gz"
mkdir -p downloads
if [ ! -d buildroot ]; then
  curl -fL "$URL" -o "downloads/buildroot-${VERSION}.tar.gz"
  mkdir -p buildroot
  tar -xzf "downloads/buildroot-${VERSION}.tar.gz" --strip-components=1 -C buildroot
fi
