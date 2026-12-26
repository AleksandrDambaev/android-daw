#include <jni.h>
#include <atomic>
#include <memory>
#include "engine/oboe_engine.h"

namespace {
struct Runtime {
    OboeEngine oboe;
    std::atomic<float> clean{0.5f};
    std::atomic<float> tune{0.25f};
    std::atomic<float> body{0.5f};
    std::atomic<float> space{0.2f};
};
std::unique_ptr<Runtime> g_rt;
}

extern "C" JNIEXPORT void JNICALL
Java_com_daw_mobile_NativeEngine_init(JNIEnv*, jobject, jint sample_rate) {
    g_rt = std::make_unique<Runtime>();
    g_rt->oboe.start(sample_rate);
}

extern "C" JNIEXPORT void JNICALL
Java_com_daw_mobile_NativeEngine_start(JNIEnv*, jobject) {
    if (g_rt) g_rt->oboe.start(48000);
}

extern "C" JNIEXPORT void JNICALL
Java_com_daw_mobile_NativeEngine_stop(JNIEnv*, jobject) {
    if (g_rt) g_rt->oboe.stop();
}

extern "C" JNIEXPORT void JNICALL
Java_com_daw_mobile_NativeEngine_setParam(JNIEnv*, jobject, jint, jint node_id, jfloat value) {
    if (!g_rt) return;
    if (node_id == 1) g_rt->clean.store(value, std::memory_order_relaxed);
    if (node_id == 2) g_rt->tune.store(value, std::memory_order_relaxed);
    if (node_id == 3) g_rt->body.store(value, std::memory_order_relaxed);
    if (node_id == 4) g_rt->space.store(value, std::memory_order_relaxed);
}

extern "C" JNIEXPORT jfloatArray JNICALL
Java_com_daw_mobile_NativeEngine_pollTelemetry(JNIEnv* env, jobject) {
    jfloatArray out = env->NewFloatArray(3);
    if (!g_rt) return out;
    float vals[3] = {
        g_rt->oboe.peakLevel(),
        static_cast<float>(g_rt->oboe.xrunCount()),
        static_cast<float>(g_rt->oboe.rtlSamples())
    };
    env->SetFloatArrayRegion(out, 0, 3, vals);
    return out;
}
