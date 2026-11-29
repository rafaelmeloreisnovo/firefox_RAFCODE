#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
for opt in -O0 -O2 -Oz; do
  clang -std=c11 "$opt" -Wall -Wextra -Werror -fsanitize=address,undefined raf_http_scan.c raf_http_scan_host_test.c -o "$tmp/legacy"
  "$tmp/legacy"
  clang -std=c11 "$opt" -Wall -Wextra -Werror -fsanitize=address,undefined raf_http_scan.c stream_test.c -o "$tmp/stream"
  "$tmp/stream"
done
for target in armv7a-none-eabi aarch64-none-elf x86_64-none-elf; do
  clang --target="$target" -std=c11 -Oz -ffreestanding -fno-builtin -Wall -Wextra -Werror -c raf_http_scan.c -o "$tmp/$target.o"
  test -z "$(nm -u "$tmp/$target.o")"
  readelf -h "$tmp/$target.o" | grep -E 'Class:|Machine:'
  size "$tmp/$target.o"
done
