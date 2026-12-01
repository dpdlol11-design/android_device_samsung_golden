LOCAL_PATH := $(my-dir)
include $(CLEAR_VARS)
LOCAL_CFLAGS := -Wno-unused-parameter
LOCAL_SRC_FILES := exif.c gpsinfo.c iptc.c jhead.c jpgfile.c makernote.c
LOCAL_MODULE := libjhead
LOCAL_MODULE_TAGS := optional
LOCAL_SHARED_LIBRARIES := libcutils libutils liblog
include $(BUILD_SHARED_LIBRARY)
