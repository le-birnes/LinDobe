#!/usr/bin/env bash
# Maintainers: build the prebuilt release tarball for the lindobe-bin package.
#   cd packaging/aur/lindobe && makepkg -f && ../../../scripts/make-release.sh
set -euo pipefail
cd "$(dirname "$0")/../packaging/aur/lindobe"
ver="$(grep -m1 '^pkgver=' PKGBUILD | cut -d= -f2)"
out="$PWD/lindobe-$ver-x86_64.tar.zst"
# The release must run on any x86-64 CPU: refuse host-only instructions (GFNI, AVX-512) in the native modules.
bad=0
for so in pkg/lindobe/opt/lindobe/runtime/lib/wine/x86_64-unix/*.so; do
  n=$(objdump -d "$so" | grep -cE 'gf2p8|%zmm' || true)
  [ "$n" -eq 0 ] || { echo "$so: $n GFNI/AVX-512 instructions (built with -march=native?)" >&2; bad=1; }
done
[ "$bad" -eq 0 ] || exit 1
# opt/adobewine (a link for 0.6 menu entries) stays out: unpacked over a 0.6 install it would meet a real folder.
tar -C pkg/lindobe -I 'zstd -19 -T0' -cf "$out" opt/lindobe
sha256sum "$out"
echo "upload $out to the v$ver GitHub release, then put its sha256 in packaging/aur/lindobe-bin/PKGBUILD"
