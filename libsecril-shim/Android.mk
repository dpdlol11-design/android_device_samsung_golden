LOCAL_PATH:= $(call my-dir)

include $(CLEAR_VARS)

LOCAL_SRC_FILES:= secril-shim.c
LOCAL_SHARED_LIBRARIES := liblog libbinder
LOCAL_MODULE:= libsecril-shim

LOCAL_CFLAGS += -Wno-error # GOLDEN_NOWERROR
include $(BUILD_SHARED_LIBRARY)
