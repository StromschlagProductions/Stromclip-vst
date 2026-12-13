#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <limits>

namespace stromclip {
static_assert(std::atomic<unsigned>::is_always_lock_free && std::atomic<float>::is_always_lock_free,
              "STROMCLIP requires lock-free native atomics");
inline float parameter(float v, float low, float high, float fallback) noexcept {
    return std::isfinite(v) ? std::clamp(v, low, high) : fallback;
}
struct Settings {
    double gain = 1.0, ceiling = 1.0;
    Settings(float inputDb, float ceilingDb) noexcept
        : gain(std::pow(10.0, double(parameter(inputDb,-24,24,0))/20.0)),
          ceiling(std::pow(10.0, double(parameter(ceilingDb,-24,0,0))/20.0)) {}
};
template<class T> T safeCeiling(double value) noexcept {
    T limit = static_cast<T>(value);
    if (static_cast<double>(limit) > value) limit = std::nextafter(limit,T(0));
    return limit;
}
template<class T> T clip(T sample, const Settings& s, double& pre, T limit) noexcept {
    // Invalid source values are deliberately silenced, before multiplication.
    pre = std::isfinite(sample) ? static_cast<double>(sample)*s.gain : 0.0;
    if (!std::isfinite(pre)) return std::signbit(pre) ? -limit : limit;
    // Keep neutral in-range samples bit-identical, including signed zero/subnormals.
    if (s.gain == 1.0 && std::abs(sample) <= limit) return sample;
    return static_cast<T>(std::clamp(pre, -static_cast<double>(limit), static_cast<double>(limit)));
}
struct Frame { float inLow=0, inHigh=0, outLow=0, outHigh=0, activity=0; };
// One audio producer, one GUI consumer. Full queue drops visual frames only.
class Monitor {
public:
    static constexpr unsigned capacity=2048;
    void push(const Frame& f) noexcept {
        const auto w=write.load(std::memory_order_relaxed);
        const auto next=(w+1)%capacity;
        if(next==read.load(std::memory_order_acquire)) return;
        frames[w]=f; write.store(next,std::memory_order_release);
    }
    bool pop(Frame& f) noexcept {
        const auto r=read.load(std::memory_order_relaxed);
        if(r==write.load(std::memory_order_acquire)) return false;
        f=frames[r]; read.store((r+1)%capacity,std::memory_order_release); return true;
    }
    std::atomic<bool> enabled{false};
private:
    std::array<Frame,capacity> frames{};
    std::atomic<unsigned> write{0},read{0};
};
class Engine {
public:
    void prepare(double sampleRate) noexcept {
        stride=static_cast<unsigned>(std::clamp(sampleRate/750.0,1.0,2048.0));
        count=0; aggregate={}; envelopePeak=0; heldAudio=0; held.store(0); resetRequested.store(false);
    }
    void resetMaximum() noexcept { resetRequested.store(true); held.store(0); }
    float maximum() const noexcept { return held.load(std::memory_order_relaxed); }
    template<class T> void process(T* const* channels,int channelCount,int samples,float gainDb,float ceilingDb) noexcept {
        const Settings settings(gainDb,ceilingDb);
        const T limit=safeCeiling<T>(settings.ceiling);
        const bool display=monitor.enabled.load(std::memory_order_relaxed);
        if(resetRequested.exchange(false,std::memory_order_relaxed)) heldAudio=0;
        double peak=0;
        const double gainLog=std::log10(settings.gain),ceilingLog=std::log10(settings.ceiling);
        const auto activityDb=[&](double rawPeak) noexcept {
            return rawPeak>0 ? static_cast<float>(std::max(0.0,20*(std::log10(rawPeak)+gainLog-ceilingLog))) : 0.0f;
        };
        for(int i=0;i<samples;++i) {
            for(int c=0;c<channelCount;++c) {
                double pre=0;
                const T source=channels[c][i];
                const double rawMagnitude=std::isfinite(source)?std::abs(static_cast<double>(source)):0.0;
                const T out=clip(source,settings,pre,limit);
                channels[c][i]=out;
                peak=std::max(peak,rawMagnitude);
                if(display) {
                    const float visible=static_cast<float>(std::clamp(pre,-32.0,32.0));
                    aggregate.inLow=std::min(aggregate.inLow,visible); aggregate.inHigh=std::max(aggregate.inHigh,visible);
                    aggregate.outLow=std::min(aggregate.outLow,float(out)); aggregate.outHigh=std::max(aggregate.outHigh,float(out));
                    envelopePeak=std::max(envelopePeak,rawMagnitude);
                }
            }
            if(display && ++count>=stride) { aggregate.activity=std::max(aggregate.activity,activityDb(envelopePeak)); monitor.push(aggregate); aggregate={}; envelopePeak=0; count=0; }
        }
        if(display) { aggregate.activity=std::max(aggregate.activity,activityDb(envelopePeak)); envelopePeak=0; }
        heldAudio=std::max(heldAudio,activityDb(peak));
        held.store(heldAudio,std::memory_order_relaxed);
        if(!display) { aggregate={}; envelopePeak=0; count=0; }
    }
    Monitor monitor;
private:
    unsigned stride=64,count=0;
    Frame aggregate;
    double envelopePeak=0;
    float heldAudio=0;
    std::atomic<float> held{0};
    std::atomic<bool> resetRequested{false};
};
}
