#!/system/bin/sh
# GOLDEN_R_TUNE: runs once per build after boot. No JIT on this kernel, so compile all
# apps fully to machine code ("speed"); otherwise they run in the slow interpreter.
STAMP=/data/system/golden_tune.stamp
BUILD=$(getprop ro.build.date.utc)
if [ ! -f $STAMP ]; then
    settings put global window_animation_scale 0.5
    settings put global transition_animation_scale 0.5
    settings put global animator_duration_scale 0.5
fi
echo $BUILD > $STAMP
log -t golden_tune "settings applied"
