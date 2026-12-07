#!/system/bin/sh
# GOLDEN_R_SENSPERM: let the sensor service switch the motion/compass/proximity sensors on.
# The sensor library writes e.g. /sys/class/input/inputN/device/acc_enable; on Android 11
# those files are root-only. Input numbers can change, so find the sensors by name.
for d in /sys/class/input/input*; do
  n=$(cat $d/name 2>/dev/null)
  case "$n" in
    mpu6050_input|alps_compass|proximity_sensor)
      for f in enable poll_delay acc_enable acc_delay gyro_enable gyro_delay self_test; do
        for p in $d/$f $d/device/$f; do
          if [ -e $p ]; then chown system:input $p; chmod 0666 $p; echo "ok: $p"; fi
        done
      done ;;
  esac
done
