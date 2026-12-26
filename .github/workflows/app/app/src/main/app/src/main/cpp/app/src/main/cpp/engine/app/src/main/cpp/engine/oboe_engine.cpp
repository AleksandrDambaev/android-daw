#include "engine/oboe_engine.h"
#include <algorithm>
#include <cmath>

bool OboeEngine::start(int32_t sampleRate) {
    sample_rate_ = sampleRate;
    running_.store(true, std::memory_order_release);
    return openStreams(sample_rate_);
}

void OboeEngine::stop() {
    running_.store(false, std::memory_order_release);
    if (record_stream_) {
        record_stream_->stop();
        record_stream_->close();
        record_stream_.reset();
    }
    if (play_stream_) {
        play_stream_->stop();
        play_stream_->close();
        play_stream_.reset();
    }
}

bool OboeEngine::openStreams(int32_t sampleRate) {
    oboe::AudioStreamBuilder outBuilder;
    outBuilder.setDirection(oboe::Direction::Output)
        ->setPerformanceMode(oboe::PerformanceMode::LowLatency)
        ->setSharingMode(oboe::SharingMode::Exclusive)
        ->setFormat(oboe::AudioFormat::Float)
        ->setChannelCount(1)
        ->setSampleRate(sampleRate)
        ->setDataCallback(this)
        ->setErrorCallback(this);

    if (outBuilder.openStream(play_stream_) != oboe::Result::OK) {
        return false;
    }

    oboe::AudioStreamBuilder inBuilder;
    inBuilder.setDirection(oboe::Direction::Input)
        ->setPerformanceMode(oboe::PerformanceMode::LowLatency)
        ->setSharingMode(oboe::SharingMode::Exclusive)
        ->setFormat(oboe::AudioFormat::Float)
        ->setChannelCount(1)
        ->setSampleRate(play_stream_->getSampleRate())
        ->setInputPreset(oboe::InputPreset::VoicePerformance);

    inBuilder.openStream(record_stream_);

    if (record_stream_) record_stream_->requestStart();
    if (play_stream_->requestStart() != oboe::Result::OK) {
        return false;
    }

    updateRtlEstimate();
    return true;
}

void OboeEngine::updateRtlEstimate() {
    double total_ms = 0.0;
    if (play_stream_) {
        auto lat = play_stream_->calculateLatencyMillis();
        if (lat) total_ms += lat.value();
    }
    if (record_stream_) {
        auto lat = record_stream_->calculateLatencyMillis();
        if (lat) total_ms += lat.value();
    }
    const auto samples = static_cast<int64_t>(total_ms * 0.001 * sample_rate_);
    rtl_samples_.store(std::max<int64_t>(0, samples), std::memory_order_relaxed);
}

oboe::DataCallbackResult OboeEngine::onAudioReady(
    oboe::AudioStream* stream, void* audioData, int32_t numFrames) {
    auto* out = static_cast<float*>(audioData);
    std::fill_n(out, numFrames, 0.0f);

    if (record_stream_) {
        auto res = record_stream_->read(out, numFrames, 0);
        if (!res) {
            xruns_.fetch_add(1, std::memory_order_relaxed);
        }
    }

    float local_peak = 0.0f;
    for (int32_t i = 0; i < numFrames; ++i) {
        local_peak = std::max(local_peak, std::fabs(out[i]));
    }
    peak_.store(local_peak, std::memory_order_relaxed);

    auto xrun = stream->getXRunCount();
    if (xrun) xruns_.store(static_cast<uint64_t>(xrun.value()), std::memory_order_relaxed);

    return oboe::DataCallbackResult::Continue;
}

void OboeEngine::onErrorAfterClose(oboe::AudioStream*, oboe::Result error) {
    if (!running_.load(std::memory_order_acquire)) return;
    if (error == oboe::Result::ErrorDisconnected) {
        openStreams(sample_rate_);
    }
}
