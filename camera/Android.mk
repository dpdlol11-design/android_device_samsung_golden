LOCAL_PATH := $(call my-dir)
include $(CLEAR_VARS)

LOCAL_SRC_FILES := \
    CameraWrapper.cpp

LOCAL_SHARED_LIBRARIES := \
    libhardware liblog libcamera_client libutils libcutils libbinder libbase

LOCAL_C_INCLUDES += \
    system/media/camera/include

LOCAL_CFLAGS := -Wno-unused-parameter -Wno-gnu-designator -Wno-parentheses -Wno-format -Wno-unused-variable

LOCAL_MODULE_RELATIVE_PATH := hw
LOCAL_MODULE := camera.$(TARGET_BOARD_PLATFORM)
LOCAL_MODULE_TAGS := optional

LOCAL_CFLAGS += -Wno-error # GOLDEN_NOWERROR
include $(BUILD_SHARED_LIBRARY)
