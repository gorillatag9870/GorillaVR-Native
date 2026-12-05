#include <android/log.h>
#include <android_native_app_glue.h>
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>

#include <cstring>

#define LOG_TAG "GorillaVR"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

static XrInstance g_instance = XR_NULL_HANDLE;

static bool InitializeOpenXR(android_app* app) {
    if (app == nullptr || app->activity == nullptr) {
        LOGE("Android activity context is missing.");
        return false;
    }

    PFN_xrInitializeLoaderKHR initializeLoader = nullptr;
    XrResult result = xrGetInstanceProcAddr(
        XR_NULL_HANDLE,
        "xrInitializeLoaderKHR",
        reinterpret_cast<PFN_xrVoidFunction*>(&initializeLoader));

    if (XR_FAILED(result) || initializeLoader == nullptr) {
        LOGE("OpenXR loader initialization function unavailable: %d", result);
        return false;
    }

    XrLoaderInitInfoAndroidKHR loaderInfo{XR_TYPE_LOADER_INIT_INFO_ANDROID_KHR};
    loaderInfo.applicationVM = app->activity->vm;
    loaderInfo.applicationContext = app->activity->clazz;

    result = initializeLoader(
        reinterpret_cast<const XrLoaderInitInfoBaseHeaderKHR*>(&loaderInfo));
    if (XR_FAILED(result)) {
        LOGE("xrInitializeLoaderKHR failed: %d", result);
        return false;
    }

    const char* extensions[] = {XR_KHR_ANDROID_CREATE_INSTANCE_EXTENSION_NAME};

    XrInstanceCreateInfoAndroidKHR androidCreateInfo{
        XR_TYPE_INSTANCE_CREATE_INFO_ANDROID_KHR};
    androidCreateInfo.applicationVM = app->activity->vm;
    androidCreateInfo.applicationActivity = app->activity->clazz;

    XrInstanceCreateInfo createInfo{XR_TYPE_INSTANCE_CREATE_INFO};
    createInfo.next = &androidCreateInfo;
    std::strncpy(createInfo.applicationInfo.applicationName,
                 "Gorilla VR", XR_MAX_APPLICATION_NAME_SIZE - 1);
    createInfo.applicationInfo.applicationVersion = 1;
    std::strncpy(createInfo.applicationInfo.engineName,
                 "GorillaVR Native", XR_MAX_ENGINE_NAME_SIZE - 1);
    createInfo.applicationInfo.engineVersion = 1;
    createInfo.applicationInfo.apiVersion = XR_MAKE_VERSION(1, 0, 34);
    createInfo.enabledExtensionCount = 1;
    createInfo.enabledExtensionNames = extensions;

    result = xrCreateInstance(&createInfo, &g_instance);
    if (XR_FAILED(result)) {
        LOGE("xrCreateInstance failed: %d", result);
        g_instance = XR_NULL_HANDLE;
        return false;
    }

    LOGI("OpenXR instance created successfully. Stage 0 smoke test passed.");
    return true;
}

static void ShutdownOpenXR() {
    if (g_instance != XR_NULL_HANDLE) {
        xrDestroyInstance(g_instance);
        g_instance = XR_NULL_HANDLE;
        LOGI("OpenXR instance destroyed cleanly.");
    }
}

static void HandleAppCommand(android_app* app, int32_t command) {
    switch (command) {
        case APP_CMD_INIT_WINDOW:
            LOGI("Android window initialized.");
            break;
        case APP_CMD_TERM_WINDOW:
            LOGI("Android window terminating.");
            break;
        case APP_CMD_LOST_FOCUS:
            LOGI("App lost focus; pause game work here in later stages.");
            break;
        case APP_CMD_GAINED_FOCUS:
            LOGI("App gained focus.");
            break;
        default:
            (void)app;
            break;
    }
}

void android_main(android_app* app) {
    app_dummy();
    app->onAppCmd = HandleAppCommand;

    const bool xrReady = InitializeOpenXR(app);
    if (!xrReady) {
        LOGE("OpenXR startup failed. App will remain idle and exit cleanly.");
    }

    int events = 0;
    android_poll_source* source = nullptr;
    while (app->destroyRequested == 0) {
        const int timeoutMillis = (app->window != nullptr) ? 0 : 100;
        while (ALooper_pollOnce(timeoutMillis, nullptr, &events,
                                reinterpret_cast<void**>(&source)) >= 0) {
            if (source != nullptr) source->process(app, source);
            if (app->destroyRequested != 0) break;
        }
    }

    ShutdownOpenXR();
}
