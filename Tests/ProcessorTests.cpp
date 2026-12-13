#include "PluginProcessor.h"
#include "Test.h"
#include <cstring>
#include <cstdlib>
#include <new>
static thread_local bool track=false;static thread_local unsigned allocations=0;
void* operator new(std::size_t n){if(track)++allocations;if(auto* p=std::malloc(n?n:1))return p;throw std::bad_alloc();}
void* operator new[](std::size_t n){return ::operator new(n);}
void operator delete(void* p) noexcept{std::free(p);} void operator delete[](void* p) noexcept{std::free(p);}
void operator delete(void* p,std::size_t) noexcept{std::free(p);} void operator delete[](void* p,std::size_t) noexcept{std::free(p);}
void set(StromclipProcessor& p,const char* id,float value){auto* a=p.parameters.getParameter(id);a->setValueNotifyingHost(a->convertTo0to1(value));}
template<class T> void processing(StromclipProcessor& p) {
    for(int c:{1,2}) for(double sr:{44100.,48000.,96000.,192000.}) for(int n:{1,17,64,255,512,2048}) {
        auto layout=p.getBusesLayout();layout.inputBuses.set(0,juce::AudioChannelSet::canonicalChannelSet(c));layout.outputBuses=layout.inputBuses;CHECK(p.setBusesLayout(layout));
        p.setProcessingPrecision(std::is_same_v<T,double>?juce::AudioProcessor::doublePrecision:juce::AudioProcessor::singlePrecision);
        p.prepareToPlay(sr,n);CHECK(p.getLatencySamples()==0);CHECK(p.getTailLengthSeconds()==0);
        juce::AudioBuffer<T> b(c,n);juce::MidiBuffer midi;set(p,"inputGain",0);set(p,"ceiling",0);
        b.clear();const int k=n/2;b.setSample(0,k,T(0.2));
        allocations=0;track=true;p.processBlock(b,midi);track=false;CHECK(allocations==0);
        for(int i=0;i<n;++i)CHECK(b.getSample(0,i)==(i==k?T(0.2):T(0)));
        for(float db:{-24.f,-6.f,0.f}) {
            set(p,"ceiling",db);set(p,"inputGain",24);for(int ch=0;ch<c;++ch)for(int i=0;i<n;++i)b.setSample(ch,i,(i%2?T(-2):T(2)));
            p.processBlock(b,midi);const double ceiling=std::pow(10.,double(p.parameters.getRawParameterValue("ceiling")->load())/20.);
            for(int ch=0;ch<c;++ch)for(int i=0;i<n;++i)CHECK(std::abs(double(b.getSample(ch,i)))<=ceiling);
        }
        p.releaseResources();
    }
}
int main(){try{juce::ScopedJuceInitialiser_GUI gui;StromclipProcessor p;CHECK(p.getParameters().size()==2);CHECK(!p.acceptsMidi());processing<float>(p);processing<double>(p);
    set(p,"inputGain",7.25f);set(p,"ceiling",-9.5f);juce::MemoryBlock state;p.getStateInformation(state);StromclipProcessor restored;restored.setStateInformation(state.getData(),int(state.getSize()));
    near(restored.parameters.getRawParameterValue("inputGain")->load(),7.25,1e-4);near(restored.parameters.getRawParameterValue("ceiling")->load(),-9.5,1e-4);
    const char junk[]{1,2,3,4};restored.setStateInformation(junk,4);restored.setStateInformation(nullptr,0);near(restored.parameters.getRawParameterValue("ceiling")->load(),-9.5,1e-4);
    auto xml=juce::AudioProcessor::getXmlFromBinary(state.getData(),int(state.getSize()));CHECK(xml!=nullptr);xml->setAttribute("schema",999);juce::MemoryBlock bad;juce::AudioProcessor::copyXmlToBinary(*xml,bad);restored.setStateInformation(bad.getData(),int(bad.getSize()));near(restored.parameters.getRawParameterValue("ceiling")->load(),-9.5,1e-4);
    auto mono=p.getBusesLayout();mono.inputBuses.set(0,juce::AudioChannelSet::mono());mono.outputBuses.set(0,juce::AudioChannelSet::stereo());CHECK(!p.checkBusesLayoutSupported(mono));
    p.setProcessingPrecision(juce::AudioProcessor::singlePrecision);p.prepareToPlay(48000,512);
    for(int i=0;i<4;++i){std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditor());CHECK(editor&&editor->getWidth()==900&&editor->getHeight()==660);editor->createComponentSnapshot(editor->getLocalBounds());}
    std::cout<<"PASS: processor float/double impulse latency, host latency, layouts, automation, state, invalid state, audio allocation, editor lifecycle\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
