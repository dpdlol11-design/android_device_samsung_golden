#!/bin/bash
# Apply the golden Android 9 changes to a fresh LineageOS 16.0 source tree.
# Run from the top of the source tree:  bash device/samsung/golden/patches-pie/apply_patches.sh
T=$(pwd); P=$T/device/samsung/golden/patches-pie
for f in $(cd $P && find . -name golden.patch | sed 's|^\./||'); do
  d=$(dirname $f)
  echo "== $d"
  git -C "$T/$d" apply --whitespace=nowarn "$P/$f" || echo "   FAILED - apply manually"
done
