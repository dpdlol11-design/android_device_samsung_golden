#!/system/bin/sh
# Runs once per build after boot: compile the UI apps fully (instead of the
# partial first-boot compile), set faster animations on the very first run.
STAMP=/data/system/golden_tune.stamp
BUILD=$(getprop ro.build.date.utc)
[ "$(cat $STAMP 2>/dev/null)" = "$BUILD" ] && exit 0
sleep 60
for p in org.lineageos.trebuchet com.android.systemui com.android.settings com.android.inputmethod.latin; do
    cmd package compile -m speed -f $p
done
if [ ! -f $STAMP ]; then
    settings put global window_animation_scale 0.5
    settings put global transition_animation_scale 0.5
    settings put global animator_duration_scale 0.5
fi
pm disable org.lineageos.updater > /dev/null 2>&1
echo $BUILD > $STAMP
log -t golden_tune "UI apps compiled for speed"
