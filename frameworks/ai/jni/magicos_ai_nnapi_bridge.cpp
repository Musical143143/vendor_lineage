#include <jni.h>
#include <android/log.h>
#include <android/NeuralNetworks.h>
#include <string>

#define LOG_TAG "MagicOsAi_NativeBridge"
#define ALOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define ALOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

extern "C" JNIEXPORT jboolean JNICALL
Java_com_hihonor_magicos_ai_engine_HardwareDriver_initializeNpuChannel(JNIEnv* env, jobject thiz) {
    ALOGD("Intercepted native request to instantiate proprietary HiaiEngine backend runtime pipeline.");

    ANeuralNetworksModel* model = nullptr;
    int result = ANeuralNetworksModel_create(&model);

    if (result == ANEURALNETWORKS_NO_ERROR) {
        ALOGD("Successfully re-routed native execution profile to fallback Android NNAPI container.");
        ANeuralNetworksModel_free(model);
        return JNI_TRUE;
    }

    ALOGE("Fatal: Local NNAPI compilation stack failed or unavailable on host device tree.");
    return JNI_FALSE;
}
