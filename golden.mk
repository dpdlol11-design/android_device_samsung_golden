#
# Copyright (C) 2013 The Android Open Source Project
# Copyright (C) 2013 Óliver García Albertos (oliverarafo@gmail.com)
# Copyright (C) 2014 Jonathan Jason Dennis (theonejohnnyd@gmail.com)
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

DEVICE_PACKAGE_OVERLAYS += $(LOCAL_PATH)/overlay

# Inherit from those products. Most specific first.
$(call inherit-product, build/target/product/full_base_telephony.mk)
$(call inherit-product, build/target/product/languages_full.mk)

# Use the Dalvik VM specific for devices with 1024 MB of RAM
$(call inherit-product, frameworks/native/build/phone-xhdpi-1024-dalvik-heap.mk)

# Inherit the proprietary vendors blobs for all codinas.
$(call inherit-product-if-exists, vendor/samsung/golden/golden-vendor.mk)

# Janice stuff
$(call inherit-product-if-exists, vendor/samsung/janice/janice-vendor.mk)
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/prebuilt/updater-script-janice:updater-script-janice \
    $(LOCAL_PATH)/prebuilt/janice.img:janice.img \
    $(LOCAL_PATH)/prebuilt/modules/ac97_bus.ko:janice/lib/modules/ac97_bus.ko \
    $(LOCAL_PATH)/prebuilt/modules/auth_rpcgss.ko:janice/lib/modules/auth_rpcgss.ko \
    $(LOCAL_PATH)/prebuilt/modules/blowfish.ko:janice/lib/modules/blowfish.ko \
    $(LOCAL_PATH)/prebuilt/modules/bthid.ko:janice/lib/modules/bthid.ko \
    $(LOCAL_PATH)/prebuilt/modules/btrfs.ko:janice/lib/modules/btrfs.ko \
    $(LOCAL_PATH)/prebuilt/modules/cdc-acm.ko:janice/lib/modules/cdc-acm.ko \
    $(LOCAL_PATH)/prebuilt/modules/cifs.ko:janice/lib/modules/cifs.ko \
    $(LOCAL_PATH)/prebuilt/modules/configs.ko:janice/lib/modules/configs.ko \
    $(LOCAL_PATH)/prebuilt/modules/crc7.ko:janice/lib/modules/crc7.ko \
    $(LOCAL_PATH)/prebuilt/modules/crc-itu-t.ko:janice/lib/modules/crc-itu-t.ko \
    $(LOCAL_PATH)/prebuilt/modules/db8500-modem-trace.ko:janice/lib/modules/db8500-modem-trace.ko \
    $(LOCAL_PATH)/prebuilt/modules/dhd.ko:janice/lib/modules/dhd.ko \
    $(LOCAL_PATH)/prebuilt/modules/ext3.ko:janice/lib/modules/ext3.ko \
    $(LOCAL_PATH)/prebuilt/modules/frandom.ko:janice/lib/modules/frandom.ko \
    $(LOCAL_PATH)/prebuilt/modules/hwreg.ko:janice/lib/modules/hwreg.ko \
    $(LOCAL_PATH)/prebuilt/modules/isofs.ko:janice/lib/modules/isofs.ko \
    $(LOCAL_PATH)/prebuilt/modules/j4fs.ko:janice/lib/modules/j4fs.ko \
    $(LOCAL_PATH)/prebuilt/modules/jbd.ko:janice/lib/modules/jbd.ko \
    $(LOCAL_PATH)/prebuilt/modules/lib80211.ko:janice/lib/modules/lib80211.ko \
    $(LOCAL_PATH)/prebuilt/modules/lockd.ko:janice/lib/modules/lockd.ko \
    $(LOCAL_PATH)/prebuilt/modules/logfs.ko:janice/lib/modules/logfs.ko \
    $(LOCAL_PATH)/prebuilt/modules/logger.ko:janice/lib/modules/logger.ko \
    $(LOCAL_PATH)/prebuilt/modules/lz4hc_compress.ko:janice/lib/modules/lz4hc_compress.ko \
    $(LOCAL_PATH)/prebuilt/modules/lz4hc.ko:janice/lib/modules/lz4hc.ko \
    $(LOCAL_PATH)/prebuilt/modules/lz4.ko:janice/lib/modules/lz4.ko \
    $(LOCAL_PATH)/prebuilt/modules/lzo.ko:janice/lib/modules/lzo.ko \
    $(LOCAL_PATH)/prebuilt/modules/mac80211.ko:janice/lib/modules/mac80211.ko \
    $(LOCAL_PATH)/prebuilt/modules/mii.ko:janice/lib/modules/mii.ko \
    $(LOCAL_PATH)/prebuilt/modules/msdos.ko:janice/lib/modules/msdos.ko \
    $(LOCAL_PATH)/prebuilt/modules/nfs_acl.ko:janice/lib/modules/nfs_acl.ko \
    $(LOCAL_PATH)/prebuilt/modules/nfs.ko:janice/lib/modules/nfs.ko \
    $(LOCAL_PATH)/prebuilt/modules/nfs_layout_nfsv41_files.ko:janice/lib/modules/nfs_layout_nfsv41_files.ko \
    $(LOCAL_PATH)/prebuilt/modules/nilfs2.ko:janice/lib/modules/nilfs2.ko \
    $(LOCAL_PATH)/prebuilt/modules/nomadik-rng.ko:janice/lib/modules/nomadik-rng.ko \
    $(LOCAL_PATH)/prebuilt/modules/ntfs.ko:janice/lib/modules/ntfs.ko \
    $(LOCAL_PATH)/prebuilt/modules/param.ko:janice/lib/modules/param.ko \
    $(LOCAL_PATH)/prebuilt/modules/pn544.ko:janice/lib/modules/pn544.ko \
    $(LOCAL_PATH)/prebuilt/modules/pn547.ko:janice/lib/modules/pn547.ko \
    $(LOCAL_PATH)/prebuilt/modules/reiserfs.ko:janice/lib/modules/reiserfs.ko \
    $(LOCAL_PATH)/prebuilt/modules/rng-core.ko:janice/lib/modules/rng-core.ko \
    $(LOCAL_PATH)/prebuilt/modules/serpent.ko:janice/lib/modules/serpent.ko \
    $(LOCAL_PATH)/prebuilt/modules/snd-aaci.ko:janice/lib/modules/snd-aaci.ko \
    $(LOCAL_PATH)/prebuilt/modules/snd-ac97-codec.ko:janice/lib/modules/snd-ac97-codec.ko \
    $(LOCAL_PATH)/prebuilt/modules/sunrpc.ko:janice/lib/modules/sunrpc.ko \
    $(LOCAL_PATH)/prebuilt/modules/udf.ko:janice/lib/modules/udf.ko \
    $(LOCAL_PATH)/prebuilt/modules/usbhid.ko:janice/lib/modules/usbhid.ko \
    $(LOCAL_PATH)/prebuilt/modules/usbkbd.ko:janice/lib/modules/usbkbd.ko \
    $(LOCAL_PATH)/prebuilt/modules/usbmon.ko:janice/lib/modules/usbmon.ko \
    $(LOCAL_PATH)/prebuilt/modules/usbmouse.ko:janice/lib/modules/usbmouse.ko \
    $(LOCAL_PATH)/prebuilt/modules/usb-storage.ko:janice/lib/modules/usb-storage.ko \
    $(LOCAL_PATH)/prebuilt/modules/ux500_cryp.ko:janice/lib/modules/ux500_cryp.ko \
    $(LOCAL_PATH)/prebuilt/modules/ux500_hash.ko:janice/lib/modules/ux500_hash.ko \
    $(LOCAL_PATH)/prebuilt/modules/vpnclient.ko:janice/lib/modules/vpnclient.ko \
    $(LOCAL_PATH)/prebuilt/modules/xz_dec.ko:janice/lib/modules/xz_dec.ko \
    $(LOCAL_PATH)/prebuilt/modules/zlib.ko:janice/lib/modules/zlib.ko

#Releasetools
#PRODUCT_COPY_FILES += \
#	$(LOCAL_PATH)/blobinstaller.sh:blobinstaller.sh \
#	$(LOCAL_PATH)/restorecon.sh:restorecon.sh

# Ramdisk
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/rootdir/init.samsunggolden.rc:root/init.samsunggolden.rc \
    $(LOCAL_PATH)/rootdir/ueventd.samsunggolden.rc:root/ueventd.samsunggolden.rc \
    $(LOCAL_PATH)/rootdir/fstab.samsunggolden:root/fstab.samsunggolden \
    $(LOCAL_PATH)/rootdir/fstab.firststage:$(TARGET_COPY_OUT_RAMDISK)/fstab.samsunggolden \
    $(LOCAL_PATH)/rootdir/init.ste.rc:root/init.ste.rc \
    $(LOCAL_PATH)/rootdir/init.samsunggolden.usb.rc:root/init.samsunggolden.usb.rc
#    $(LOCAL_PATH)/rootdir/lpm.rc:root/lpm.rc

# Recovery ramdisk, libraries and modules.
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/recovery/rootdir/init.recovery.samsungcodina.rc:root/init.recovery.samsungcodina.rc \
    $(LOCAL_PATH)/recovery/rootdir/etc/recovery.fstab:recovery/root/system/etc/recovery.fstab \
    $(LOCAL_PATH)/recovery/rootdir/etc/twrp.fstab:recovery/root/system/etc/twrp.fstab \
    $(LOCAL_PATH)/recovery/rootdir/sbin/libkeyutils.so:recovery/root/sbin/libkeyutils.so \
    $(LOCAL_PATH)/recovery/rootdir/sbin/libsec_km.so:recovery/root/sbin/libsec_km.so \
    $(LOCAL_PATH)/recovery/rootdir/sbin/libsec_ecryptfs.so:recovery/root/sbin/libsec_ecryptfs.so 

# Inputs
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/usr/keylayout/gpio-keys.kl:system/usr/keylayout/gpio-keys.kl \
    $(LOCAL_PATH)/configs/usr/keylayout/sec_touchkey.kl:system/usr/keylayout/sec_touchkey.kl

# Graphics
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/lib/egl/egl.cfg:system/lib/egl/egl.cfg

PRODUCT_PROPERTY_OVERRIDES += \
    debug.sf.hw=1 \
    ro.zygote.disable_gl_preload=true \
    ro.bq.gpu_to_cpu_unsupported=1 \
    ro.opengles.version=131072 \
    debug.hwui.render_dirty_regions=false \
    persist.sys.use_dithering=2 \
    persist.sys.strictmode.disable=1

# Ril
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/etc/spn-conf.xml:system/etc/spn-conf.xml

# Media
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/etc/media_profiles.xml:system/etc/media_profiles.xml \
    $(LOCAL_PATH)/configs/etc/media_codecs.xml:system/etc/media_codecs.xml \
    $(LOCAL_PATH)/configs/omxloaders:system/omxloaders \
    frameworks/av/media/libstagefright/data/media_codecs_google_audio.xml:system/etc/media_codecs_google_audio.xml \
    frameworks/av/media/libstagefright/data/media_codecs_google_telephony.xml:system/etc/media_codecs_google_telephony.xml \
    frameworks/av/media/libstagefright/data/media_codecs_google_video.xml:system/etc/media_codecs_google_video.xml

PRODUCT_PROPERTY_OVERRIDES += \
    ste.nmf.autoidle=1 \
    ste.video.dec.mpeg4.in.size=8192 \
    ste.video.enc.out.buffercnt=5 \
    ste.video.dec.recycle.delay=1 \
    ste.omx.ctx=0

PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/bin/usbid_init.sh:system/bin/usbid_init.sh \

# Media
PRODUCT_PROPERTY_OVERRIDES += \
    media.stagefright.use-awesome=1

# Screen
PRODUCT_PROPERTY_OVERRIDES += \
    ro.sf.lcd_density=240 \
    ro.sf.display_rotation=0 \
    ro.lcd_brightness=170 \
    ro.lcd_min_brightness=30

# Camera
PRODUCT_PROPERTY_OVERRIDES += \
    ste.cam.front.orientation=270 \
    ste.cam.back.orientation=90 \
    ste.cam.ext.cfg.path.secondary=/system/usr/share/camera/config_file/aptina_mt9v113.dat
# enable Snap
PRODUCT_PACKAGES += \
    Snap

# Wifi
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/etc/wifi/wpa_supplicant.conf:system/etc/wifi/wpa_supplicant.conf \
    $(LOCAL_PATH)/configs/etc/wifi/wpa_supplicant_overlay.conf:system/etc/wifi/wpa_supplicant_overlay.conf \
    $(LOCAL_PATH)/configs/etc/wifi/p2p_supplicant_overlay.conf:system/etc/wifi/p2p_supplicant_overlay.conf

PRODUCT_PACKAGES += \
    dhcpcd.conf \
    hostapd \
    hostapd_default.conf \
    libnetcmdiface \
    wpa_supplicant \
    wpa_supplicant.conf

PRODUCT_PROPERTY_OVERRIDES += \
    wifi.interface=wlan0 \
    wifi.supplicant_scan_interval=150 \
    ro.wifihal.screenstate=0

# Bluetooth
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/etc/bluetooth/bt_vendor.conf:system/etc/bluetooth/bt_vendor.conf

# RIL
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/etc/ste_modem.sh:system/etc/ste_modem.sh \
    $(LOCAL_PATH)/configs/etc/cspsa.conf:system/etc/cspsa.conf

PRODUCT_PACKAGES += \
    libstlport \
    libjhead
    # libjhead_jni removed

PRODUCT_PROPERTY_OVERRIDES += \
    ro.telephony.call_ring.multiple=false \
    ro.telephony.ril_class=SamsungU8500RIL \
    ro.telephony.sends_barcount=1 \
    ro.telephony.default_network=0 \
    ro.telephony.ipasgatew=1


# GPS
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/etc/sirfgps.conf:system/etc/sirfgps.conf \
    $(LOCAL_PATH)/configs/etc/gps.conf:system/etc/gps.conf

# Audio
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/etc/audio_policy.conf:system/etc/audio_policy.conf \
    $(LOCAL_PATH)/configs/etc/asound.conf:system/etc/asound.conf

PRODUCT_PACKAGES += \
    audio.a2dp.default \
    audio.r_submix.default \
    audio.usb.default 

# Enable repeatable keys in cwm
PRODUCT_PROPERTY_OVERRIDES += \
    ro.cwm.enable_key_repeat=true \
    ro.cwm.repeatable_keys=114,115

# USB
PRODUCT_PROPERTY_OVERRIDES += \
    persist.sys.usb.config=mtp,adb \
    persist.service.adb.enable=1 \
    ste.special_fast_dormancy=false

# Charger
# Charger Prebuilt (temporary solution for lollipop)
# Use prebuilt charger and images from KitKat
#PRODUCT_COPY_FILES += \
#    $(LOCAL_PATH)/prebuilt/charger/charger:root/sbin/charger \
#    $(LOCAL_PATH)/prebuilt/charger/images/battery_0.png:root/res/images/charger/battery_0.png \
#    $(LOCAL_PATH)/prebuilt/charger/images/battery_1.png:root/res/images/charger/battery_1.png \
#    $(LOCAL_PATH)/prebuilt/charger/images/battery_2.png:root/res/images/charger/battery_2.png \
#    $(LOCAL_PATH)/prebuilt/charger/images/battery_3.png:root/res/images/charger/battery_3.png \
#    $(LOCAL_PATH)/prebuilt/charger/images/battery_4.png:root/res/images/charger/battery_4.png \
#    $(LOCAL_PATH)/prebuilt/charger/images/battery_5.png:root/res/images/charger/battery_5.png \
#    $(LOCAL_PATH)/prebuilt/charger/images/battery_charge.png:root/res/images/charger/battery_charge.png \
#    $(LOCAL_PATH)/prebuilt/charger/images/battery_fail.png:root/res/images/charger/battery_fail.png \

# Permissions
PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/android.hardware.telephony.gsm.xml:system/etc/permissions/android.hardware.telephony.gsm.xml \
    frameworks/native/data/etc/android.hardware.bluetooth_le.xml:system/etc/permissions/android.hardware.bluetooth_le.xml \
    frameworks/native/data/etc/android.hardware.wifi.direct.xml:system/etc/permissions/android.hardware.wifi.direct.xml \
    frameworks/native/data/etc/handheld_core_hardware.xml:system/etc/permissions/handheld_core_hardware.xml \
    frameworks/native/data/etc/android.hardware.bluetooth.xml:system/etc/permissions/android.hardware.bluetooth.xml \
    frameworks/native/data/etc/android.hardware.camera.flash-autofocus.xml:system/etc/permissions/android.hardware.camera.flash-autofocus.xml \
    frameworks/native/data/etc/android.hardware.camera.front.xml:system/etc/permissions/android.hardware.camera.front.xml \
    frameworks/native/data/etc/android.hardware.location.gps.xml:system/etc/permissions/android.hardware.location.gps.xml \
    frameworks/native/data/etc/android.hardware.sensor.accelerometer.xml:system/etc/permissions/android.hardware.sensor.accelerometer.xml \
    frameworks/native/data/etc/android.hardware.sensor.compass.xml:system/etc/permissions/android.hardware.sensor.compass.xml \
    frameworks/native/data/etc/android.hardware.sensor.gyroscope.xml:system/etc/permissions/android.hardware.sensor.gyroscope.xml \
    frameworks/native/data/etc/android.hardware.sensor.proximity.xml:system/etc/permissions/android.hardware.sensor.proximity.xml \
    frameworks/native/data/etc/android.hardware.sensor.light.xml:system/etc/permissions/android.hardware.sensor.light.xml \
    frameworks/native/data/etc/android.hardware.touchscreen.multitouch.jazzhand.xml:system/etc/permissions/android.hardware.touchscreen.multitouch.jazzhand.xml \
    frameworks/native/data/etc/android.hardware.usb.accessory.xml:system/etc/permissions/android.hardware.usb.accessory.xml \
    frameworks/native/data/etc/android.hardware.usb.host.xml:system/etc/permissions/android.hardware.usb.host.xml \
    frameworks/native/data/etc/android.hardware.wifi.xml:system/etc/permissions/android.hardware.wifi.xml \
    frameworks/native/data/etc/android.software.sip.voip.xml:system/etc/permissions/android.software.sip.voip.xml \
    packages/wallpapers/LivePicker/android.software.live_wallpaper.xml:system/etc/permissions/android.software.live_wallpaper.xml

# Filesystem management tools
PRODUCT_PACKAGES += \
    make_ext4fs \
    setup_fs

# Misc packages
PRODUCT_PACKAGES += \
    Torch \
    com.android.future.usb.accessory

# Non-device-specific props
PRODUCT_PROPERTY_OVERRIDES += \
    ro.com.google.locationfeatures=1 \
    ro.setupwizard.mode=OPTIONAL \
    ro.setupwizard.enable_bypass=1 \
    ro.config.sync=yes

# Define kind of DPI
PRODUCT_AAPT_CONFIG := normal hdpi
PRODUCT_AAPT_PREF_CONFIG := hdpi

# We have enough storage space to hold precise GC data
PRODUCT_TAGS += dalvik.gc.type-precise

# HIDL
PRODUCT_COPY_FILES += \
$(LOCAL_PATH)/manifest.xml:system/vendor/manifest.xml

# Bluetooth
PRODUCT_PACKAGES += \
libbt-vendor

#
PRODUCT_PACKAGES += \
android.hardware.keymaster@3.0-service \
android.hardware.keymaster@3.0-impl

# Bluetooth HAL
PRODUCT_PACKAGES += \
android.hardware.bluetooth@1.0-impl

# wificond
PRODUCT_PACKAGES += \
wificond

# Wifi
PRODUCT_PACKAGES += \
android.hardware.wifi@1.0-service

# USB HAL
PRODUCT_PACKAGES += \
android.hardware.usb@1.0-service

# Power
PRODUCT_PACKAGES += \
android.hardware.power@1.0-impl

# vibrato
PRODUCT_PACKAGES += \
android.hardware.vibrator@1.0-impl

# Sensors
#PRODUCT_PACKAGES += \
#android.hardware.sensors@1.0-impl

# GNSS HAL
PRODUCT_PACKAGES += \
android.hardware.gnss@1.0-impl

# RenderScript HAL
PRODUCT_PACKAGES += \
android.hardware.renderscript@1.0-impl

# DRM
PRODUCT_PACKAGES += \
android.hardware.drm@1.0-impl

# Gatekeeper HAL
#PRODUCT_PACKAGES += \
#android.hardware.gatekeeper@1.0-service \
#android.hardware.gatekeeper@1.0-impl

# graphics HIDL interfaces
PRODUCT_PACKAGES += \
android.hardware.graphics.bufferqueue@1.0_hal \
android.hardware.configstore@1.0_hal \
android.hardware.configstore@1.0-service \
android.hardware.configstore-utils \
android.hardware.graphics.allocator@2.0 \
android.hardware.graphics.composer@2.1-impl \
android.hardware.graphics.mapper@2.0-impl


# Hardware repo
$(call inherit-product, hardware/u8500/Android.mk)

PRODUCT_PACKAGES += \
    gralloc.montblanc \
    hwcomposer.montblanc \
    copybit.montblanc \
    libstelpcutils \
    libste_omxil-interface \
    libnmf \
    libasound \
    lights.montblanc \
    power.montblanc \
    libblt_hw \
    libomxil-bellagio \
    camera.montblanc \
    gps.montblanc \
    libsecril-shim \
    android.hardware.camera.provider@2.4-impl-legacy \
    camera.device@1.0-impl-legacy \

# GOLDEN_AUDIO_HIDL
PRODUCT_PACKAGES += \
    android.hardware.audio@2.0-impl \
    android.hardware.audio.effect@2.0-impl

# GOLDEN_AUDIO_WRAPPER
PRODUCT_PACKAGES += audio.primary.wrapper

# GOLDEN_CAMERA_PKGS
PRODUCT_PACKAGES += libcamera_shim libjhead camera.montblanc

# GOLDEN_TUNE
PRODUCT_COPY_FILES += $(LOCAL_PATH)/configs/etc/golden_tune.sh:system/etc/golden_tune.sh

# GOLDEN_HWC
PRODUCT_PACKAGES += hwcomposer.golden

# GOLDEN_ALLOCATOR
PRODUCT_PACKAGES += \
    android.hardware.graphics.allocator@2.0-impl

# GOLDEN_PIE_WIFI
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/etc/wifi/wpa_supplicant_overlay.conf:$(TARGET_COPY_OUT_VENDOR)/etc/wifi/wpa_supplicant_overlay.conf \
    $(LOCAL_PATH)/configs/etc/wifi/p2p_supplicant_overlay.conf:$(TARGET_COPY_OUT_VENDOR)/etc/wifi/p2p_supplicant_overlay.conf

# GOLDEN_SENSORS_SVC: sensor HAL as its own service (Android 9)
PRODUCT_PACKAGES += \
    android.hardware.sensors@1.0-impl \
    android.hardware.sensors@1.0-service

# GOLDEN_SENSORS_WRAP: v0 -> v1.3 sensors wrapper
PRODUCT_PACKAGES += sensors.goldenwrap

# GOLDEN_R: debug logger
PRODUCT_COPY_FILES +=

# GOLDEN_R: Android 11 needs the EGL driver name
PRODUCT_PROPERTY_OVERRIDES += \
    ro.hardware.egl=mali

# GOLDEN_R: Android 11 audio HAL service (wraps our legacy audio.primary HAL)
PRODUCT_PACKAGES += \
    android.hardware.audio.service \
    android.hardware.audio@6.0-impl \
    android.hardware.audio.effect@6.0-impl

# GOLDEN_R: SurfaceFlinger config service
PRODUCT_PACKAGES += \
    android.hardware.configstore@1.1-service

# GOLDEN_R_HWC: Android 11 display composer service (+ gralloc HIDL wrappers)
PRODUCT_PACKAGES += \
    android.hardware.graphics.composer@2.1-impl \
    android.hardware.graphics.allocator@2.0-impl \
    android.hardware.graphics.mapper@2.0-impl

# GOLDEN_R_HWC_IMPL: composer library loaded inside SurfaceFlinger
PRODUCT_PACKAGES += android.hardware.graphics.composer@2.1-impl-golden

# GOLDEN_R_HEALTH: battery/charger info service required by Android 11
PRODUCT_PACKAGES += \
    android.hardware.health@2.1-impl \
    android.hardware.health@2.1-service

# GOLDEN_R_NOJIT: ART JIT needs memfd_create (Linux 3.17+)
PRODUCT_PROPERTY_OVERRIDES += \
    dalvik.vm.usejit=true

# GOLDEN_R_C2BLOB: no ION on this kernel - Codec2 uses gralloc blob buffers
PRODUCT_PROPERTY_OVERRIDES += \
    debug.stagefright.c2-poolmask=786432

# GOLDEN_R_AUDIO_XML: Android 11 audio policy configuration
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/audio/audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_configuration.xml \
    frameworks/av/services/audiopolicy/config/a2dp_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/a2dp_audio_policy_configuration.xml \
    frameworks/av/services/audiopolicy/config/usb_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/usb_audio_policy_configuration.xml \
    frameworks/av/services/audiopolicy/config/r_submix_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/r_submix_audio_policy_configuration.xml \
    frameworks/av/services/audiopolicy/config/audio_policy_volumes.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_volumes.xml \
    frameworks/av/services/audiopolicy/config/default_volume_tables.xml:$(TARGET_COPY_OUT_VENDOR)/etc/default_volume_tables.xml

# GOLDEN_R_OMX: use OMX codecs (Codec2 needs ION memory this kernel lacks)
PRODUCT_PROPERTY_OVERRIDES += \
    debug.stagefright.ccodec=0

# GOLDEN_R_SPEED: no JIT on this kernel -> compile apps fully (speed) instead of interpreting
PRODUCT_PROPERTY_OVERRIDES += \
    pm.dexopt.install=speed \
    pm.dexopt.install-fast=speed \
    pm.dexopt.install-bulk=speed \
    pm.dexopt.bg-dexopt=speed \
    pm.dexopt.shared=speed \
    dalvik.vm.dex2oat-threads=2

# GOLDEN_R_LOWRAM: Android 11 on ~820 MB RAM -> Android Go style low-RAM mode
PRODUCT_PROPERTY_OVERRIDES += \
    ro.config.low_ram=true

# GOLDEN_R_SPEEDAPPS: no JIT on this kernel -> most-used apps compiled fully at build time
PRODUCT_DEXPREOPT_SPEED_APPS += \
    SystemUI \
    TrebuchetQuickStep \
    Settings \
    LatinIME \
    Dialer \
    messaging \
    Contacts

# GOLDEN_R_NOBUFAGE: Mali-400 driver reports wrong buffer age -> old frame content shows
PRODUCT_PROPERTY_OVERRIDES += \
    debug.hwui.use_buffer_age=false \
    debug.hwui.use_partial_updates=false

# GOLDEN_R_WIFIONLY: release 1 without SIM/modem (remove for SIM support)
PRODUCT_PROPERTY_OVERRIDES += \
    ro.radio.noril=yes \
    ro.audio.flinger_standbytime_ms=10000

# GOLDEN_R_SENSPERM: sensor on/off file permissions
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/etc/golden_sensperm.sh:system/etc/golden_sensperm.sh

# GOLDEN_R_CAMPROVIDER: the camera provider service (loads the legacy HAL1 camera)
# (round 85: provider runs inside the media server instead - service removed)

# GOLDEN_R_MEDIAPROFILES: Android 11 reads the recording profiles from this name
PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/etc/media_profiles.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_profiles_V1_0.xml

# GOLDEN_R_CAMLOGS: the ST camera driver logs ~100 debug lines per second - keep warnings only
PRODUCT_PROPERTY_OVERRIDES += \
    log.tag.CameraHal=W \
    log.tag.OSI-Trace=W \
    log.tag.CameraParams=W \
    log.tag.CameraWrapper=W \
    log.tag.MMHWBuffer=W

# GOLDEN_R_LIGHTIMPL: Android 11 needs this to talk to lights.montblanc.so (brightness)
PRODUCT_PACKAGES += \
    android.hardware.light@2.0-impl

# GOLDEN_R_JIT: JIT works on the 3.0 kernel (ART falls back to ashmem / plain memory without memfd)
PRODUCT_PROPERTY_OVERRIDES += \
    dalvik.vm.usejit=true
