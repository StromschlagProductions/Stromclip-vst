#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <iostream>
int main(int argc,char** argv) {
    juce::ScopedJuceInitialiser_GUI gui;if(argc!=2)return 1;
    juce::File output(juce::String::fromUTF8(argv[1]));output.createDirectory();
    StromclipProcessor processor;processor.prepareToPlay(48000,512);
    auto set=[&](const char* id,float v){auto* p=processor.parameters.getParameter(id);p->setValueNotifyingHost(p->convertTo0to1(v));};
    set("inputGain",6);set("ceiling",-6);
    std::unique_ptr<juce::AudioProcessorEditor> editor(processor.createEditor());auto* actual=static_cast<StromclipEditor*>(editor.get());
    juce::AudioBuffer<float> buffer(2,512);juce::MidiBuffer midi;juce::Array<juce::var> images;
    for(int percent:{75,100,125,150,200}) {
        const int side=live::EditorGeometry::base*percent/100;editor->setSize(side,side);
        for(int block=0;block<72;++block) {
            for(int i=0;i<512;++i){double t=double(block*512+i)/48000.;float v=float(0.52*std::sin(juce::MathConstants<double>::twoPi*73*t)*(0.65+0.35*std::sin(juce::MathConstants<double>::twoPi*3*t)));buffer.setSample(0,i,v);buffer.setSample(1,i,-v*0.8f);}
            processor.processBlock(buffer,midi);if(block%3==0)actual->refreshVisualisation();
        }
        actual->refreshVisualisation();const auto issues=actual->layoutProblems();if(!issues.isEmpty()){std::cerr<<issues.joinIntoString("\n")<<'\n';return 3;}
        const auto name="Stromclip-0.2-DEV-"+juce::String(percent)+".png";
        auto file=output.getChildFile(name);file.deleteFile();juce::FileOutputStream stream(file);
        if(!stream.openedOk()||!juce::PNGImageFormat().writeImageToStream(editor->createComponentSnapshot(editor->getLocalBounds(),true,1.0f),stream))return 2;
        images.add(name);std::cout<<name<<": "<<side<<" x "<<side<<"; layout passed\n";
    }
    editor->setSize(660,660);auto hi=output.getChildFile("Stromclip-0.2-DEV-100-HiDPI.png");hi.deleteFile();juce::FileOutputStream hiStream(hi);
    if(!hiStream.openedOk()||!juce::PNGImageFormat().writeImageToStream(editor->createComponentSnapshot(editor->getLocalBounds(),true,2.0f),hiStream))return 2;
    auto* manifest=new juce::DynamicObject();manifest->setProperty("version","0.2.0");manifest->setProperty("images",images);manifest->setProperty("hidpi",hi.getFileName());
    if(!output.getChildFile("screenshots.json").replaceWithText(juce::JSON::toString(juce::var(manifest))))return 4;
    std::cout<<"Real editors at 75/100/125/150/200%; additional 2x HiDPI capture. Synthetic signal +6 / -6 dBFS.\n";return 0;
}
