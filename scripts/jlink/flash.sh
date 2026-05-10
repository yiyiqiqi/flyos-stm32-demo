#!/usr/bin/env sh
set -eu

PRESET="${1:-embedfire-debug}"
TARGET="${2:-STM32_Template.elf}"
ELF="$(dirname "$0")/../../build/${PRESET}/boards/embedfire_stm32f429/${TARGET}"

if ! command -v JLinkExe >/dev/null 2>&1; then
  echo "[ERROR] JLinkExe not found in PATH." >&2
  exit 1
fi

if [ ! -f "$ELF" ]; then
  echo "[ERROR] Firmware not found: $ELF" >&2
  echo "Run the Build task first." >&2
  exit 1
fi

SCRIPT="$(mktemp)"
cat >"$SCRIPT" <<EOF
 device STM32F429IG
 si SWD
 speed 4000
 r
 halt
 loadfile $ELF
 r
 g
 exit
EOF

JLinkExe -NoGui 1 -CommandFile "$SCRIPT"
RC=$?
rm -f "$SCRIPT"
exit $RC
