#!/usr/bin/env bash
# Build the demo firmware for both targets and smoke-run the QEMU image.
# Expects arm-none-eabi-gcc and qemu-system-arm on PATH.
set -euo pipefail
cd "$(dirname "$0")/.."

# Fall back to the local xPack toolchain when arm-none-eabi-gcc is not on PATH.
if ! command -v arm-none-eabi-gcc >/dev/null 2>&1; then
  for d in "$HOME"/tmp/armgcc/xpack-arm-none-eabi-gcc-*/bin; do
    [ -x "$d/arm-none-eabi-gcc" ] && export PATH="$d:$PATH" && break
  done
fi

command -v arm-none-eabi-gcc >/dev/null 2>&1 \
  || { echo "arm-none-eabi-gcc not found"; exit 1; }
command -v qemu-system-arm >/dev/null 2>&1 \
  || { echo "qemu-system-arm not found"; exit 1; }

echo "== Building QEMU (mps2-an500, Cortex-M7) firmware =="
make qemu

echo "== Building STM32H743 reference firmware =="
make stm32h743

echo "== QEMU smoke run =="
LOG=$(mktemp /tmp/skapion-demo.XXXXXX.log)
if timeout 20 qemu-system-arm -M mps2-an500 -cpu cortex-m7 -nographic \
     -kernel build/qemu/firmware.elf \
     -semihosting-config enable=on,target=native >"$LOG" 2>&1; then
  : # exited on its own; fine
fi

if ! grep -q "mission end, state=3" "$LOG"; then
  echo "QEMU smoke run FAILED: scenario did not complete"
  cat "$LOG"
  exit 1
fi

echo "QEMU smoke run PASSED:"
grep -E "mission (start|end)|level=3 mission=2|rejected" "$LOG" | head -6
echo "== Firmware build + QEMU smoke run OK =="
