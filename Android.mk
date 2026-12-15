LOCAL_PATH := $(call my-dir)

COMMON_CPPFLAGS := -O2 -DNDEBUG -std=c++17
COMMON_INCLUDES := $(LOCAL_PATH) $(LOCAL_PATH)/src $(LOCAL_PATH)/aml-psdk

# Shared config & AML logger static library linked into each mod .so
include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := realismcommon
LOCAL_SRC_FILES := src/common/mod_config.cpp mod/logger.cpp mod/config.cpp
LOCAL_CXXFLAGS += $(COMMON_CPPFLAGS)
LOCAL_CPPFLAGS += -std=c++17
LOCAL_C_INCLUDES += $(COMMON_INCLUDES)
include $(BUILD_STATIC_LIBRARY)

# 1. Helmet
include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := RealismHelmet
LOCAL_SRC_FILES := src/mods/helmet/mod_entry.cpp src/mods/helmet/helmet_system.cpp
LOCAL_CXXFLAGS += $(COMMON_CPPFLAGS)
LOCAL_CPPFLAGS += -std=c++17
LOCAL_C_INCLUDES += $(COMMON_INCLUDES)
LOCAL_STATIC_LIBRARIES := realismcommon
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)

# 2. NPC Rescue
include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := RealismNpcRescue
LOCAL_SRC_FILES := src/mods/npc_rescue/mod_entry.cpp src/mods/npc_rescue/npc_rescue_system.cpp
LOCAL_CXXFLAGS += $(COMMON_CPPFLAGS)
LOCAL_CPPFLAGS += -std=c++17
LOCAL_C_INCLUDES += $(COMMON_INCLUDES)
LOCAL_STATIC_LIBRARIES := realismcommon
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)

# 3. Crash Response
include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := RealismCrashResponse
LOCAL_SRC_FILES := src/mods/crash_response/mod_entry.cpp src/mods/crash_response/crash_response_system.cpp
LOCAL_CXXFLAGS += $(COMMON_CPPFLAGS)
LOCAL_CPPFLAGS += -std=c++17
LOCAL_C_INCLUDES += $(COMMON_INCLUDES)
LOCAL_STATIC_LIBRARIES := realismcommon
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)

# 4. Rain Umbrella
include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := RealismRainUmbrella
LOCAL_SRC_FILES := src/mods/rain_umbrella/mod_entry.cpp src/mods/rain_umbrella/rain_umbrella_system.cpp
LOCAL_CXXFLAGS += $(COMMON_CPPFLAGS)
LOCAL_CPPFLAGS += -std=c++17
LOCAL_C_INCLUDES += $(COMMON_INCLUDES)
LOCAL_STATIC_LIBRARIES := realismcommon
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)

# 5. Truck Air Brake
include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := RealismTruckAirBrake
LOCAL_SRC_FILES := src/mods/truck_air_brake/mod_entry.cpp src/mods/truck_air_brake/truck_air_brake_system.cpp
LOCAL_CXXFLAGS += $(COMMON_CPPFLAGS)
LOCAL_CPPFLAGS += -std=c++17
LOCAL_C_INCLUDES += $(COMMON_INCLUDES)
LOCAL_STATIC_LIBRARIES := realismcommon
LOCAL_LDLIBS += -llog -lOpenSLES
include $(BUILD_SHARED_LIBRARY)

# 6. Beach Life
include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := RealismBeachLife
LOCAL_SRC_FILES := src/mods/beach_life/mod_entry.cpp src/mods/beach_life/beach_life_system.cpp
LOCAL_CXXFLAGS += $(COMMON_CPPFLAGS)
LOCAL_CPPFLAGS += -std=c++17
LOCAL_C_INCLUDES += $(COMMON_INCLUDES)
LOCAL_STATIC_LIBRARIES := realismcommon
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)

# 7. Blood Stain
include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := RealismBloodStain
LOCAL_SRC_FILES := src/mods/blood_stain/mod_entry.cpp src/mods/blood_stain/blood_stain_system.cpp
LOCAL_CXXFLAGS += $(COMMON_CPPFLAGS)
LOCAL_CPPFLAGS += -std=c++17
LOCAL_C_INCLUDES += $(COMMON_INCLUDES)
LOCAL_STATIC_LIBRARIES := realismcommon
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)

# 8. Camera Garage
include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := RealismCameraGarage
LOCAL_SRC_FILES := src/mods/camera_garage/mod_entry.cpp src/mods/camera_garage/camera_garage_system.cpp
LOCAL_CXXFLAGS += $(COMMON_CPPFLAGS)
LOCAL_CPPFLAGS += -std=c++17
LOCAL_C_INCLUDES += $(COMMON_INCLUDES)
LOCAL_STATIC_LIBRARIES := realismcommon
LOCAL_LDLIBS += -llog
include $(BUILD_SHARED_LIBRARY)

# 9. Dynamic Vehicle Light + Dynamic World Light + Complex/Sun Shadow (shared GLES3 pass)
include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc
LOCAL_MODULE := RealismLightShadow
LOCAL_SRC_FILES := \
	src/mods/light_shadow/mod_entry.cpp \
	src/mods/light_shadow/dynamic_vehicle_light_system.cpp \
	src/mods/light_shadow/dynamic_light_system.cpp \
	src/mods/light_shadow/complex_shadow_system.cpp \
	src/mods/light_shadow/vehicle_light_gl.cpp \
	src/mods/light_shadow/screen_shadow_gl.cpp
LOCAL_CXXFLAGS += $(COMMON_CPPFLAGS)
LOCAL_CPPFLAGS += -std=c++17
LOCAL_C_INCLUDES += $(COMMON_INCLUDES)
LOCAL_STATIC_LIBRARIES := realismcommon
LOCAL_LDLIBS += -llog -lEGL -lGLESv3
include $(BUILD_SHARED_LIBRARY)
