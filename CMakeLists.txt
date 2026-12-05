cmake_minimum_required(VERSION 3.22.1)
project(gorillavr LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Android's NativeActivity glue is provided by the NDK.
set(NATIVE_APP_GLUE_DIR ${ANDROID_NDK}/sources/android/native_app_glue)
add_library(native_app_glue STATIC ${NATIVE_APP_GLUE_DIR}/android_native_app_glue.c)
target_include_directories(native_app_glue PUBLIC ${NATIVE_APP_GLUE_DIR})

# OpenXR loader comes from the Maven AAR through Android Gradle Prefab.
find_package(OpenXR REQUIRED CONFIG)

add_library(gorillavr SHARED main.cpp)
target_compile_definitions(gorillavr PRIVATE XR_USE_PLATFORM_ANDROID)
target_include_directories(gorillavr PRIVATE ${NATIVE_APP_GLUE_DIR})

target_link_libraries(gorillavr
    native_app_glue
    OpenXR::openxr_loader
    android
    log
)
