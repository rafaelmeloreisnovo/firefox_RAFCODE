#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
clang -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined policy.c test.c -o "$tmp/test"
"$tmp/test"
for target in armv7a-none-eabi aarch64-none-elf x86_64-none-elf; do
  clang --target="$target" -std=c11 -Oz -ffreestanding -fno-builtin -Wall -Wextra -Werror -c policy.c -o "$tmp/$target.o"
  test -z "$(nm -u "$tmp/$target.o")"
  readelf -h "$tmp/$target.o"
done
