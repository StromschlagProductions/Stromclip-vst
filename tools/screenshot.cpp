#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <iostream>
int main(int argc,char** argv) {
    juce::ScopedJuceInitialiser_GUI gui;
    if(argc!=2) return 1;
    juce::File output(juce::String::fromUTF8(argv[1]));output.createDirectory();
    StromclipProcessor processor;processor.prepareToPlay(48000,512);
    auto set=[&](const char* id,float v){auto* p=processor.parameters.getParameter(id);p->setValueNotifyingHost(p->convertTo0to1(v));};
    set("inputGain",6);set("ceiling",-6);
    std::unique_ptr<juce::AudioProcessorEditor> editor(processor.createEditor());
    juce::AudioBuffer<float> buffer(2,512);juce::MidiBuffer midi;
    // Deterministic demo signal, through the real DSP and real GUI queue.
    for(int block=0;block<90;++block) {
        for(int i=0;i<512;++i) {double t=double(block*512+i)/48000.;float v=float(0.52*std::sin(juce::MathConstants<double>::twoPi*73*t)*(0.65+0.35*std::sin(juce::MathConstants<double>::twoPi*3*t)));buffer.setSample(0,i,v);buffer.setSample(1,i,-v*0.8f);}
        processor.processBlock(buffer,midi);
        if(block%3==0) static_cast<StromclipEditor*>(editor.get())->refreshVisualisation();
    }
    static_cast<StromclipEditor*>(editor.get())->refreshVisualisation();
    auto image=editor->createComponentSnapshot(editor->getLocalBounds(),true,1.5f);
    auto path=output.getChildFile("STROMCLIP-0.1-DEV.png");path.deleteFile();juce::FileOutputStream stream(path);
    if(!stream.openedOk()||!juce::PNGImageFormat().writeImageToStream(image,stream))return 2;
    std::cout<<path.getFullPathName()<<"\nReal editor; deterministic synthetic test signal; gain +6, ceiling -6 dBFS\n";return 0;
}
