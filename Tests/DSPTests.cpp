#include "Clipper.h"
#include "Test.h"
#include <random>
#include <vector>
#include <cstring>
#include <chrono>
#include <cstdlib>
#include <new>
#include <thread>
static thread_local bool track=false;
static thread_local unsigned allocations=0;
void* operator new(std::size_t n) {if(track)++allocations;if(auto* p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void* operator new[](std::size_t n) {return ::operator new(n);}
void operator delete(void* p) noexcept {std::free(p);}
void operator delete[](void* p) noexcept {std::free(p);}
void operator delete(void* p,std::size_t) noexcept {std::free(p);}
void operator delete[](void* p,std::size_t) noexcept {std::free(p);}
template<class T> void run() {
    stromclip::Engine engine; std::mt19937 rng(31);
    for(double rate:{8000.,44100.,48000.,88200.,96000.,192000.,384000.})
    for(int size:{1,7,32,63,64,127,512,1024,4096})
    for(int channels:{1,2}) {
        engine.prepare(rate);
        std::vector<T> a(size),b(size),original(size); T* ptr[]{a.data(),b.data()};
        for(int i=0;i<size;++i) a[i]=T((double(rng())/rng.max()-0.5)*1.8);
        original=a; b=a;
        engine.process(ptr,channels,size,0,0);
        CHECK(std::memcmp(a.data(),original.data(),size*sizeof(T))==0);
        if(channels==2) CHECK(a==b);
        // Both signs and gain extremes, parameter jumps at each block.
        for(float gain:{-24.f,-6.f,0.f,6.f,24.f}) for(float ceiling:{-24.f,-12.37f,-6.f,0.f}) {
            stromclip::Settings s(gain,ceiling);
            for(int i=0;i<size;++i) {a[i]=original[i]*T(4);b[i]=-a[i];}
            engine.process(ptr,channels,size,gain,ceiling);
            for(int i=0;i<size;++i) {
                CHECK(std::isfinite(a[i])); CHECK(std::abs(double(a[i]))<=s.ceiling);
                const auto expected=std::clamp(double(original[i]*T(4))*s.gain,-double(stromclip::safeCeiling<T>(s.ceiling)),double(stromclip::safeCeiling<T>(s.ceiling)));
                near(a[i],expected,1e-6);
                if(channels==2) CHECK(b[i]==-a[i]);
            }
        }
        // Measure an actual impulse location, independently from host latency.
        std::fill(a.begin(),a.end(),T(0));const int location=size/2;a[location]=T(0.25);
        engine.process(ptr,1,size,0,0);
        for(int i=0;i<size;++i) CHECK(a[i]==(i==location?T(0.25):T(0)));
    }
    engine.prepare(48000);T invalid[]{std::numeric_limits<T>::quiet_NaN(),std::numeric_limits<T>::infinity(),-std::numeric_limits<T>::infinity(),std::numeric_limits<T>::max(),-std::numeric_limits<T>::max(),-T(0),std::numeric_limits<T>::denorm_min()};T* p[]{invalid};
    engine.process(p,1,7,0,0);CHECK(invalid[0]==0&&invalid[1]==0&&invalid[2]==0);CHECK(invalid[3]==1&&invalid[4]==-1);CHECK(std::signbit(invalid[5]));CHECK(invalid[6]==std::numeric_limits<T>::denorm_min());
    engine.process(p,1,7,std::numeric_limits<float>::quiet_NaN(),std::numeric_limits<float>::infinity());
    for(auto x:invalid) CHECK(std::isfinite(x)&&std::abs(x)<=1);
    T huge[]{std::numeric_limits<T>::max()};p[0]=huge;engine.process(p,1,1,24,-24);CHECK(std::isfinite(engine.maximum()));CHECK(std::isfinite(huge[0]));
    engine.prepare(48000);T signal[]{T(0.8),T(-0.9)};p[0]=signal;engine.process(p,1,2,6,-6);near(engine.maximum(),20*std::log10(0.9)+12,2e-5);
    engine.resetMaximum();CHECK(engine.maximum()==0);signal[0]=signal[1]=0;engine.process(p,1,2,0,0);CHECK(engine.maximum()==0);
    // Bounded full queue, with no GUI consumption; audio keeps running.
    engine.monitor.enabled.store(true);T block[128]{};p[0]=block;
    allocations=0;track=true;
    for(int i=0;i<10000;++i) engine.process(p,1,128,0,-12);
    track=false;CHECK(allocations==0);
    stromclip::Frame f;unsigned popped=0;while(engine.monitor.pop(f))++popped;CHECK(popped==stromclip::Monitor::capacity-1);
}
void blockInvarianceAndActivity() {
    stromclip::Engine whole,split;whole.prepare(48000);split.prepare(48000);
    float a[257],b[257];for(int i=0;i<257;++i)a[i]=b[i]=float(std::sin(i*0.17)*1.5);
    float* p[]{a};whole.process(p,1,257,3.7f,-8.2f);
    int offset=0;for(int n:{1,7,32,63,64,90}) {float* q[]{b+offset};split.process(q,1,n,3.7f,-8.2f);offset+=n;}
    CHECK(offset==257);CHECK(std::memcmp(a,b,sizeof(a))==0);
    // An envelope may span two blocks with different parameters. Preserve
    // the actual overhang for each segment rather than reusing new settings.
    stromclip::Engine monitor;monitor.prepare(48000);monitor.monitor.enabled.store(true);
    float first[32],second[32];std::fill_n(first,32,1.f);std::fill_n(second,32,0.01f);
    float* x[]{first};monitor.process(x,1,32,0,-12);x[0]=second;monitor.process(x,1,32,0,0);
    stromclip::Frame frame;CHECK(monitor.monitor.pop(frame));near(frame.activity,12,1e-5);near(monitor.maximum(),12,1e-5);
}
void queueConcurrency() {
    stromclip::Monitor q;std::atomic<bool> done{false};
    std::thread producer([&]{for(int i=1;i<=200000;++i){stromclip::Frame f;f.inLow=float(i);f.outHigh=-float(i);q.push(f);}done.store(true);});
    float last=0;stromclip::Frame f;
    while(!done.load()){while(q.pop(f)){CHECK(f.inLow>last);CHECK(f.outHigh==-f.inLow);last=f.inLow;}}
    producer.join();while(q.pop(f)){CHECK(f.inLow>last);CHECK(f.outHigh==-f.inLow);last=f.inLow;}
}
int main() {try {run<float>();run<double>();blockInvarianceAndActivity();queueConcurrency();
    stromclip::Engine e;e.prepare(48000);float a[512]{},b[512]{},source[512];float* p[]{a,b};
    for(int i=0;i<512;++i)source[i]=float(1.2*std::sin(i*0.17));
    auto t=std::chrono::steady_clock::now();for(int i=0;i<48000*60/512;++i){std::memcpy(a,source,sizeof(a));std::memcpy(b,source,sizeof(b));e.process(p,2,512,6,-6);}
    const auto ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();
    std::cout<<"PASS: float/double, 7 sample rates, 9 block sizes, mono/stereo, ceiling/gain/impulse/invalid/allocation/SPSC\n";
    std::cout<<"Impulse displacement: 0 samples (all cases). Stereo 60 s active DSP benchmark (including buffer copy): "<<ms<<" ms wall time\n";
    return 0;
} catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
