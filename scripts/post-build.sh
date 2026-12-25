#!/bin/sh
set -eu
T="$1"
mkdir -p "$T/proc" "$T/sys" "$T/dev" "$T/dev/pts" "$T/run" "$T/tmp" "$T/root"
chmod 1777 "$T/tmp"

# GitHub's file API creates new files as non-executable; restore the session bit.
if [ -f "$T/usr/bin/garrys-session" ]; then
    chmod 0755 "$T/usr/bin/garrys-session"
fi
# The desktop session is started by BusyBox init on tty1.
