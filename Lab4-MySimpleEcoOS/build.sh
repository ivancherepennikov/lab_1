#!/bin/sh
set -eu
cd "$(dirname "$0")"
sdk=${ECO_FRAMEWORK:?Set ECO_FRAMEWORK to the course Eco directory}
kernel=MySimpleEcoOS
assembly=$kernel/AssemblyFiles/EcoOS/aarch64_gcc_13_2_1
manager=Eco.MemoryManager1Lab
release=BuildFiles/EcoOS/arm64-v8a/StaticRelease
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

compile() {
    "${CC:-clang}" --target=aarch64-none-elf -mcpu=cortex-a53 -mstrict-align \
        -ffreestanding -fno-builtin -fno-stack-protector -mno-outline-atomics -O2 \
        -DECO_OS -DECO_AARCH64 -DECO_BCM283X -DECO_LIB -DUGUID_UTILITY \
        -I "$manager/HeaderFiles" -I "$manager/SharedFiles" \
        -I Eco.Mutex1Lab/SharedFiles -I Eco.Semaphore1Lab/SharedFiles -I Eco.TaskScheduler1Lab/SharedFiles \
        -I "$sdk/Eco.Core1/SharedFiles" -I "$sdk/Eco.InterfaceBus1/SharedFiles" \
        -I "$sdk/Eco.IPCC.Mailbox1/SharedFiles" -I "$sdk/Eco.MemoryManager1/SharedFiles" \
        -I "$sdk/Eco.FileSystemManagement1/SharedFiles" -I "$sdk/Eco.Timer1/SharedFiles" \
        -I "$sdk/Eco.VFB1/SharedFiles" "$@"
}

compile -c "$kernel/SourceFiles/entry.S" -o "$tmp/entry.o"
compile -c "$kernel/SourceFiles/MySimpleEcoOS.c" -o "$tmp/os.o"
set --
for source in "$manager"/SourceFiles/*.c; do
    obj="$tmp/$(basename "$source" .c).o"
    compile -c "$source" -o "$obj"
    set -- "$@" "$obj"
done
"${ZIG:-zig}" ar rcsD "$tmp/lib81589BFED0B84B1194524BEE623E1838.a" "$@"
mkdir -p "$manager/$release"
cp "$tmp/lib81589BFED0B84B1194524BEE623E1838.a" "$manager/$release/"

# lld не разрешает /DISCARD/ *(*) из startup.ld; GCC преподавателя собирает с исходным файлом
sed 's/\*(\*)/*(.comment .note* .eh_frame*)/' "$assembly/startup.ld" > "$tmp/startup.ld"

set -- "$tmp/entry.o" "$tmp/os.o" "$manager/$release/lib81589BFED0B84B1194524BEE623E1838.a"
for module in Eco.InterfaceBus1 Eco.MemoryManager1 Eco.VFB1 Eco.IPCC.Mailbox1 Eco.Timer1; do
    set -- "$@" "$sdk/$module/$release"/lib*.a
done
for module in Eco.Mutex1Lab Eco.Semaphore1Lab Eco.TaskScheduler1Lab; do
    set -- "$@" "$module/$release"/lib*.a
done
"${ZIG:-zig}" ld.lld -T "$tmp/startup.ld" -o "$assembly/kernel.elf" "$@"
"${ZIG:-zig}" ld.lld --oformat=binary -T "$tmp/startup.ld" -o "$assembly/kernel8.img" "$@"
