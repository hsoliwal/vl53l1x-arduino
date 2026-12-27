#!/bin/sh
# SPDX-License-Identifier: Apache-2.0
set -eu
here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
sdk=$(CDPATH= cd -- "${1:-$here/../..}" && pwd)
(cd "$sdk" && sha256sum -c -) <<'PINS'
b345d33b8b5fa4558e27a8f7fa8cdbd4f83a832743e24be7918b62740437c43e  VL53L1X.h
PINS
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
printf '%s\n' '#include <stdint.h>' 'unsigned long millis();' > "$tmp/Arduino.h"
printf '%s\n' 'class TwoWire;' > "$tmp/Wire.h"
c++ -std=c++17 -Wall -Wextra -Werror -I"$tmp" -isystem "$sdk" "$here/test.cpp" -o "$tmp/check"
"$tmp/check"
echo "PASS POLOLU synthetic host checks"
