#pragma once
#include <oboe/Oboe.h>
#include <atomic>
#include <cstdint>
#include <memory>

class OboeEngine : public oboe::AudioStreamDataCallback,
                   public oboe::AudioStreamErrorCallback {
public:
    bool start(int32_t sampleRate = 48000);
    void stop();

    oboe::DataCallbackResult onAudioReady(
        oboe::AudioStream* stream,
        void* audioData,
        int32_t numFrames) override;

    void onErrorAfterClose(oboe::AudioStream* stream, oboe::Result error) override;

    uint64_t xrunCount() const noexcept { return xruns_.load(std::memory_order_relaxed); }
    int64_t rtlSamples() const noexcept { return rtl_samples_.load(std::memory_order_relaxed); }
    float peakLevel() const noexcept { return peak_.load(std::memory_order_relaxed); }

private:
    bool openStreams(int32_t sampleRate);
    void updateRtlEstimate();

    int32_t sample_rate_ = 48000;
    std::shared_ptr<oboe::AudioStream> play_stream_;
    std::shared_ptr<oboe::AudioStream> record_stream_;

    std::atomic<uint64_t> xruns_{0};
    std::atomic<int64_t> rtl_samples_{0};
    std::atomic<float> peak_{0.0f};
    std::atomic<bool> running_{false};
};
