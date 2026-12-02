LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := sensors.goldenwrap
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_PROPRIETARY_MODULE := true
LOCAL_SRC_FILES := sensors_wrapper.c
LOCAL_SHARED_LIBRARIES := liblog libdl libhardware
LOCAL_HEADER_LIBRARIES := libhardware_headers
LOCAL_CFLAGS := -Wno-error -Wno-unused-parameter
include $(BUILD_SHARED_LIBRARY)
