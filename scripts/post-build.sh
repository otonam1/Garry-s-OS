#!/bin/sh
set -eu
T="$1"
mkdir -p "$T/proc" "$T/sys" "$T/dev" "$T/dev/pts" "$T/run" "$T/tmp" "$T/root"
chmod 1777 "$T/tmp"
