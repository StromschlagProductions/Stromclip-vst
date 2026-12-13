#include "PluginProcessor.h"
#include "PluginEditor.h"
namespace {
juce::AudioProcessorValueTreeState::ParameterLayout layout() {
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    auto attributes=juce::AudioParameterFloatAttributes().withLabel("dB")
        .withStringFromValueFunction([](float v,int){return juce::String(v,1);})
        .withValueFromStringFunction([](const juce::String& s){return s.getFloatValue();});
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"inputGain",1},"Input Gain",juce::NormalisableRange<float>(-24,24,0.01f),0,attributes));
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"ceiling",1},"Ceiling",juce::NormalisableRange<float>(-24,0,0.01f),0,attributes));
    return p;
}
}
StromclipProcessor::StromclipProcessor()
    : AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)),
      parameters(*this,nullptr,"STROMCLIP_STATE",layout()) {
    input=parameters.getRawParameterValue("inputGain"); ceiling=parameters.getRawParameterValue("ceiling"); setLatencySamples(0);
}
void StromclipProcessor::prepareToPlay(double sr,int) { engine.prepare(sr); setLatencySamples(0); }
bool StromclipProcessor::isBusesLayoutSupported(const BusesLayout& l) const {
    const auto out=l.getMainOutputChannelSet();
    return (out==juce::AudioChannelSet::mono()||out==juce::AudioChannelSet::stereo())&&out==l.getMainInputChannelSet();
}
void StromclipProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&) { process(b); }
void StromclipProcessor::processBlock(juce::AudioBuffer<double>& b,juce::MidiBuffer&) { process(b); }
juce::AudioProcessorEditor* StromclipProcessor::createEditor() { return new StromclipEditor(*this); }
void StromclipProcessor::getStateInformation(juce::MemoryBlock& b) {
    auto state=parameters.copyState(); state.setProperty("schema",1,nullptr);
    const int side=editorSide();
    state.setProperty("uiW",side,nullptr);
    state.setProperty("uiH",side,nullptr);
    if(auto xml=state.createXml()) copyXmlToBinary(*xml,b);
}
void StromclipProcessor::setStateInformation(const void* data,int bytes) {
    if(data==nullptr||bytes<=0||bytes>1048576) return;
    auto xml=getXmlFromBinary(data,bytes);
    if(!xml||!xml->hasTagName("STROMCLIP_STATE")||xml->getIntAttribute("schema",1)!=1) return;
    auto state=juce::ValueTree::fromXml(*xml);
    // Accept only complete, finite, in-range parameter states.
    bool hasInput=false,hasCeiling=false;
    for(auto child:state) {
        const auto id=child["id"].toString();
        const float value=static_cast<float>(child["value"]);
        if(!std::isfinite(value)) return;
        if(id=="inputGain") { if(hasInput||value < -24 || value > 24) return; hasInput=true; }
        else if(id=="ceiling") { if(hasCeiling||value < -24 || value > 0) return; hasCeiling=true; }
    }
    if(hasInput&&hasCeiling) {
        parameters.replaceState(state);
        const int saved=static_cast<int>(state.getProperty("uiW",live::EditorGeometry::base));
        uiSide.store(saved>0?live::EditorGeometry::limit(saved):live::EditorGeometry::base,std::memory_order_relaxed);
    }
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new StromclipProcessor(); }
