
LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := extgrafikgl32

ifeq ($(TARGET_ARCH_ABI), armeabi-v7a)
    LOCAL_MODULE_FILENAME := libExtGrafikGL3.2_32
else ifeq ($(TARGET_ARCH_ABI), arm64-v8a)
    LOCAL_MODULE_FILENAME := libExtGrafikGL3.2_64
endif

LOCAL_SRC_FILES := \
    main.cpp \
    third_party/AndroidModLoader/mod/logger.cpp \
    third_party/AndroidModLoader/mod/config.cpp

LOCAL_C_INCLUDES += \
    $(LOCAL_PATH)/third_party/AndroidModLoader \
    $(LOCAL_PATH)/third_party/SAUtils

LOCAL_CPPFLAGS += -std=c++17 -O2 -DNDEBUG
LOCAL_LDLIBS += -llog -landroid -lEGL -lGLESv3

include $(BUILD_SHARED_LIBRARY)
