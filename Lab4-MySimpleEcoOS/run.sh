#!/bin/sh
set -eu
cd "$(dirname "$0")"
# Результаты проверки Best Fit выводятся в UART0, то есть в этот терминал. Выход: Ctrl+C.
exec "${QEMU:-qemu-system-aarch64}" -M raspi3b -display none -monitor none -serial stdio \
  -kernel MySimpleEcoOS/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1/kernel8.img
