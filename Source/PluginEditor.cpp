#include "PluginEditor.h"
#include <BinaryData.h>
StromclipEditor::StromclipEditor(StromclipProcessor& p):AudioProcessorEditor(p),processor(p) {
    setLookAndFeel(&look);
    logo=juce::ImageCache::getFromMemory(BinaryData::stromschlaglogo_png,BinaryData::stromschlaglogo_pngSize);
    auto setup=[this](juce::Slider& s,const char* name,const char* tip) {
        addAndMakeVisible(s); s.setName(name); s.setTooltip(juce::String::fromUTF8(tip));
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setRotaryParameters(juce::MathConstants<float>::pi*1.25f,juce::MathConstants<float>::pi*2.75f,true);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,112,28);
        s.setTextValueSuffix(" dB"); s.setDoubleClickReturnValue(true,0);
    };
    setup(input,"Input Gain","Eingangsverstärkung vor dem Hard Clipper. -24 bis +24 dB. Doppelklick: 0 dB. Änderungen gelten ohne Glättung ab dem nächsten Audioblock.");
    setup(ceiling,"Ceiling","Absolute digitale Sample-Peak-Grenze. -24 bis 0 dBFS. Keine True-Peak-Garantie. Doppelklick: 0 dBFS.");
    ceiling.setTextValueSuffix(" dBFS");
    inputAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters,"inputGain",input);
    ceilingAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters,"ceiling",ceiling);
    addAndMakeVisible(reset); reset.setTooltip(juce::String::fromUTF8("Maximalwert der Clip-Aktivität löschen. Verändert das Audiosignal nicht."));
    reset.onClick=[this]{processor.engine.resetMaximum();repaint();};
    setSize(900,660);
    stromclip::Frame stale; while(processor.engine.monitor.pop(stale)) {}
    processor.engine.monitor.enabled.store(true);
    startTimerHz(30);
}
StromclipEditor::~StromclipEditor() { stopTimer();processor.engine.monitor.enabled.store(false);setLookAndFeel(nullptr); }
void StromclipEditor::resized() { input.setBounds(69,430,190,144);ceiling.setBounds(324,430,190,144);reset.setBounds(748,590,96,28); }
void StromclipEditor::timerCallback() {
    stromclip::Frame frame; float peak=0; bool received=false;
    while(processor.engine.monitor.pop(frame)) {history[cursor]=frame;cursor=(cursor+1)%history.size();peak=std::max(peak,frame.activity);received=true;}
    // Visual persistence only; no attack/release or smoothing in the audio path.
    clipActivity=received?peak:0;
    if(!received) {history[cursor]={};cursor=(cursor+1)%history.size();}
    repaint();
}
void StromclipEditor::drawMonitor(juce::Graphics& g) {
    const juce::Rectangle<float> box(28,154,844,235); live::panel(g,box);
    const juce::Rectangle<float> plot(49,193,792,164);
    g.saveState();g.reduceClipRegion(plot.toNearestInt());
    g.setColour(live::line.withAlpha(0.3f));
    for(int i=0;i<13;++i) {const auto x=plot.getX()+plot.getWidth()*float(i)/12;g.drawVerticalLine(int(x),plot.getY(),plot.getBottom());}
    for(int i=-2;i<=2;++i) {const auto y=plot.getCentreY()+i*plot.getHeight()/4;g.drawHorizontalLine(int(y),plot.getX(),plot.getRight());}
    auto yFor=[plot](float sample){return plot.getCentreY()-sample*(plot.getHeight()/2/1.6f);};
    for(unsigned i=0;i<history.size();++i) {
        const auto& f=history[(cursor+i)%history.size()];const float x=plot.getX()+float(i)*plot.getWidth()/float(history.size());
        g.setColour(live::input.withAlpha(0.55f));g.drawLine(x,yFor(f.inLow),x,yFor(f.inHigh),1.2f);
        g.setColour(live::signal.withAlpha(0.9f));g.drawLine(x,yFor(f.outLow),x,yFor(f.outHigh),1.2f);
    }
    const float threshold=std::pow(10.0f,float(ceiling.getValue())/20.0f);
    g.setColour(live::gold);
    for(float sign:{-1.0f,1.0f}) {
        const float y=yFor(sign*threshold); const float dashes[]{5,5};g.drawDashedLine({plot.getX(),y,plot.getRight(),y},dashes,2,1.0f);
    }
    g.restoreState();
    live::label(g,"+",{847,int(yFor(threshold))-8,15,16},11,live::gold,juce::Justification::centred);
    live::label(g,"−",{847,int(yFor(-threshold))-8,15,16},11,live::gold,juce::Justification::centred);
    live::label(g,"SIGNAL MONITOR",{48,165,200,20},11,live::secondary,juce::Justification::centredLeft,true);
    live::label(g,"INPUT",{568,165,55,20},10,live::input);
    live::label(g,"OUTPUT",{637,165,62,20},10,live::signal);
    live::label(g,"CEILING",{714,165,80,20},10,live::gold);
    live::label(g,"PRE / POST CLIP  ·  L + R PEAK ENVELOPE",{49,363,500,17},10,live::secondary);
    live::label(g,juce::String("CEILING ") + juce::String(ceiling.getValue(),1)+" dBFS",{657,363,184,17},10,live::gold,juce::Justification::centredRight);
}
void StromclipEditor::paint(juce::Graphics& g) {
    g.fillAll(live::chassis);
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff222830),0,0,live::chassis,0,150,false));g.fillRect(0,0,900,144);
    g.setColour(live::line);g.drawHorizontalLine(143,28,872);
    g.drawImageWithin(logo,29,25,85,85,juce::RectanglePlacement::centred);
    live::label(g,"STROMSCHLAG AUDIO",{132,25,320,18},11,live::secondary,juce::Justification::centredLeft,true);
    live::waveformIcon(g,133,61,34);
    live::label(g,"STROMCLIP",{181,49,430,54},38,live::text,juce::Justification::centredLeft,true);
    live::label(g,"ZERO LATENCY PEAK CLIPPER",{133,106,450,20},12,live::gold);
    live::panel(g,{683,38,188,65},live::display);
    g.setColour(live::status);g.fillEllipse(699,54,6,6);
    live::label(g,"ZERO LATENCY",{713,46,149,20},12,live::status,juce::Justification::centredLeft,true);
    live::label(g,"0 SAMPLES  /  0.00 ms",{699,71,160,20},11,live::secondary);
    drawMonitor(g);
    live::label(g,"INPUT GAIN",{69,405,190,22},12,live::text,juce::Justification::centred,true);
    live::label(g,"CEILING",{324,405,190,22},12,live::text,juce::Justification::centred,true);
    live::label(g,"−24",{62,508,45,20},10,live::secondary);
    live::label(g,"+24",{221,508,45,20},10,live::secondary,juce::Justification::centredRight);
    live::label(g,"−24",{317,508,45,20},10,live::secondary);
    live::label(g,"0",{476,508,45,20},10,live::secondary,juce::Justification::centredRight);
    g.setColour(live::line);g.drawVerticalLine(562,412,569);
    live::label(g,"CLIP ACTIVITY",{603,405,240,22},12,live::secondary,juce::Justification::centredLeft,true);
    live::label(g,juce::String(clipActivity,1),{600,434,177,71},53,clipActivity>0?live::activity:live::secondary,juce::Justification::centredLeft,true);
    live::label(g,"dB",{782,470,55,25},15,live::gold);
    live::label(g,"ABOVE CEILING",{604,511,220,18},10,live::secondary);
    for(int i=0;i<30;++i) {g.setColour(float(i)<std::min(clipActivity,24.0f)*30/24?live::activity:live::control);g.fillRoundedRectangle(604+float(i)*8,545,5,14,1);}
    g.setColour(live::line);g.drawHorizontalLine(580,48,852);
    live::label(g,"MAX CLIP",{57,591,105,24},11,live::secondary,juce::Justification::centredLeft,true);
    live::label(g,juce::String(processor.engine.maximum(),2)+" dB",{170,588,280,29},21,live::gold,juce::Justification::centredLeft,true);
    live::label(g,"SAMPLE PEAK  ·  NO LOOKAHEAD",{450,593,280,20},10,live::secondary);
    g.setColour(live::line);g.drawHorizontalLine(632,28,872);
    live::label(g,"LIVE SERIES",{29,636,200,20},10,live::gold,juce::Justification::centredLeft,true);
    live::label(g,"0.1 DEV",{360,636,180,20},10,live::secondary,juce::Justification::centred);
    live::label(g,"VST3  /  STROMSCHLAG AUDIO",{620,636,252,20},10,live::secondary,juce::Justification::centredRight);
}
