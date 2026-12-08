LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_SRC_FILES := golden_r_memheap.cpp camera_shim.cpp
LOCAL_SHARED_LIBRARIES := libbinder libcutils liblog libui libutils
LOCAL_CFLAGS := -Wno-unused-parameter -Wno-unused-function -Wno-return-type-c-linkage
LOCAL_MODULE := libcamera_shim
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_CLASS := SHARED_LIBRARIES
LOCAL_CFLAGS += -Wno-error # GOLDEN_NOWERROR
include $(BUILD_SHARED_LIBRARY)
