LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := hwcomposer.golden
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_PROPRIETARY_MODULE := true
LOCAL_SRC_FILES := hwc_golden.c
LOCAL_SHARED_LIBRARIES := liblog libcutils libhardware
LOCAL_CFLAGS := -Wall -Werror -Wno-unused-parameter
LOCAL_MODULE_TAGS := optional
include $(BUILD_SHARED_LIBRARY)
