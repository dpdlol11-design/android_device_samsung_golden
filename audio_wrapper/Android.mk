LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)
LOCAL_MODULE := audio.primary.wrapper
LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_SRC_FILES := audio_wrapper.c
LOCAL_SHARED_LIBRARIES := liblog libdl
LOCAL_CFLAGS := -Wno-unused-parameter -Wno-unused-function
LOCAL_MODULE_TAGS := optional
LOCAL_CFLAGS += -Wno-error # GOLDEN_NOWERROR
include $(BUILD_SHARED_LIBRARY)
