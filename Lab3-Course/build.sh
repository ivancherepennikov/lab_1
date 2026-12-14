#!/bin/sh
set -eu
cd "$(dirname "$0")"
sdk=${ECO_FRAMEWORK:?Set ECO_FRAMEWORK to the course Eco directory}
case "${LAB3_ARCH:-$(uname -m)}" in
    aarch64|arm64) arch=arm64-v8a; define=ECO_AARCH64 ;;
    x86_64) arch=x86_64; define=ECO_X86_64 ;;
    *) exit 2 ;;
esac
out="BuildFiles/Linux/$arch/StaticRelease"
mkdir -p "$out"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

compile() {
    "${CC:-cc}" -std=c89 -O2 -fms-extensions -fno-strict-aliasing \
        -DECO_LIB -DECO_LINUX -D"$define" -DUGUID_UTILITY \
        -IEco.PseudoRandom/SharedFiles -IEco.FibonacciLFSR1/SharedFiles -IEco.GaloisLFSR1/SharedFiles \
        -I"$sdk/Eco.Core1/SharedFiles" -I"$sdk/Eco.System1/SharedFiles" -I"$sdk/Eco.List1/SharedFiles" \
        -I"$sdk/Eco.MemoryManager1/SharedFiles" -I"$sdk/Eco.InterfaceBus1/SharedFiles" "$@"
}
for source in Eco.PseudoRandom/ConnectionPoints/*.c; do
    compile -c "$source" -o "$tmp/$(basename "$source" .c).o"
done
for component in Eco.FibonacciLFSR1 Eco.GaloisLFSR1; do
    for source in "$component"/SourceFiles/*.c; do
        compile -I"$component/HeaderFiles" -c "$source" -o "$tmp/$(basename "$source" .c).o"
    done
    "${AR:-ar}" rcs "$tmp/$component.a" "$tmp/PrngEvents.o" "$tmp"/CPrng*.o "$tmp/CEco${component#Eco.}".o "$tmp/CEco${component#Eco.}Factory".o
    mv "$tmp/$component.a" "$out/$component.a"
done
compile -c Eco.Lab1/UnitTestFiles/SourceFiles/CPrngSink.c -o "$tmp/sink.o"
compile -c Eco.Lab1/UnitTestFiles/SourceFiles/EcoPrngEventsTest.c -o "$tmp/test.o"
set -- "$tmp/test.o" "$tmp/sink.o" "$out/Eco.FibonacciLFSR1.a" "$out/Eco.GaloisLFSR1.a"
for module in System1 InterfaceBus1 MemoryManager1 FileSystemManagement1 List1; do
    set -- "$@" "$sdk/Eco.$module/$out"/lib*.a
done
"${CC:-cc}" -no-pie -Wl,--start-group "$@" -Wl,--end-group -ldl -lm -o "$out/EcoPrngEventsTest"
if [ "${LAB3_BUILD_ONLY:-0}" = 0 ]; then
    "$out/EcoPrngEventsTest"
fi
