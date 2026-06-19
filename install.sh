#!/bin/sh
set -eu

CC="${1:-gcc}"
CFLAGS="-O3 -march=native -Wall -Wextra"

$CC $CFLAGS noise.c -o noise

echo "Installing to /usr/bin/noise -- Add /usr/bin to PATH if not already"
install -m 755 noise /usr/bin/noise

echo "Run with: noise"
echo "Uninstall with \"sudo rm /usr/bin/noise\""
