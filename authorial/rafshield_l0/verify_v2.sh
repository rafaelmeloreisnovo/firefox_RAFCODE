#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
clang -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined policy_v2.c test_v2.c -o "$tmp/test"
"$tmp/test"
for target in armv7a-none-eabi aarch64-none-elf x86_64-none-elf; do
  clang --target="$target" -std=c11 -Oz -ffreestanding -fno-builtin -Wall -Wextra -Werror -c policy_v2.c -o "$tmp/$target.o"
  test -z "$(nm -u "$tmp/$target.o")"
  readelf -h "$tmp/$target.o"
done
cat > "$tmp/GeckoSessionSettings.java" <<'STUB'
package org.mozilla.geckoview;
public final class GeckoSessionSettings {
    private boolean js=true, tracking=false;
    public boolean getAllowJavascript(){return js;}
    public boolean getUseTrackingProtection(){return tracking;}
    public static final class Builder {
        private final GeckoSessionSettings s=new GeckoSessionSettings();
        public Builder allowJavascript(boolean v){s.js=v;return this;}
        public Builder useTrackingProtection(boolean v){s.tracking=v;return this;}
        public GeckoSessionSettings build(){return s;}
    }
}
STUB
javac -d "$tmp/classes" "$tmp/GeckoSessionSettings.java" GeckoSessionGate.java GateTest.java
java -cp "$tmp/classes" rafcode.shield.GateTest
