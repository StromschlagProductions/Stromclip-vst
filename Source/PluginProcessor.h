#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "Clipper.h"
#include "EditorGeometry.h"
class StromclipProcessor final : public juce::AudioProcessor {
public:
    StromclipProcessor();
    void prepareToPlay(double,int) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout&) const override;
    void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
    void processBlock(juce::AudioBuffer<double>&,juce::MidiBuffer&) override;
    bool supportsDoublePrecisionProcessing() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Stromclip"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Default"; }
    void changeProgramName(int,const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*,int) override;
    juce::AudioProcessorValueTreeState parameters;
    stromclip::Engine engine;
    int editorSide() const noexcept { return uiSide.load(std::memory_order_relaxed); }
    void rememberEditorSide(int side) {
        side=live::EditorGeometry::limit(side);
        if(uiSide.exchange(side,std::memory_order_relaxed)!=side)
            updateHostDisplay(juce::AudioProcessorListener::ChangeDetails{}.withNonParameterStateChanged(true));
    }
private:
    std::atomic<int> uiSide{live::EditorGeometry::base};
    std::atomic<float>* input=nullptr;
    std::atomic<float>* ceiling=nullptr;
    template<class T> void process(juce::AudioBuffer<T>& b) noexcept {
        // No ScopedNoDenormals: preserve neutral subnormal samples exactly.
        for(int c=getTotalNumInputChannels();c<b.getNumChannels();++c) b.clear(c,0,b.getNumSamples());
        engine.process(b.getArrayOfWritePointers(),std::min(getTotalNumInputChannels(),b.getNumChannels()),
                       b.getNumSamples(),input->load(),ceiling->load());
    }
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StromclipProcessor)
};
