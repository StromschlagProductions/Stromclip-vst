#include "PluginEditor.h"
#include <BinaryData.h>
namespace {
constexpr float headerAxis=67.5f;
const auto latencyBadge=live::ZeroLatencyBadge::alignedRight(636,headerAxis);
const juce::Rectangle<float> monitorBox(24,144,612,234),plot(44,196,548,145);
float yFor(float sample) {return plot.getCentreY()-sample*(plot.getHeight()/2/1.6f);}
}
StromclipEditor::StromclipEditor(StromclipProcessor& p):AudioProcessorEditor(p),processor(p) {
    setLookAndFeel(&look); addAndMakeVisible(content);
    logo=juce::ImageCache::getFromMemory(BinaryData::stromschlaglogo_png,BinaryData::stromschlaglogo_pngSize);
    auto setup=[this](juce::Slider& s,const char* name,const char* tip) {
        content.addAndMakeVisible(s);s.setName(name);s.setTooltip(juce::String::fromUTF8(tip));
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setRotaryParameters(juce::MathConstants<float>::pi*1.25f,juce::MathConstants<float>::pi*2.75f,true);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow,false,140,34);
        s.setTextValueSuffix(" dB");s.setDoubleClickReturnValue(true,0);
    };
    setup(input,"Input Gain","Eingangsverstärkung vor dem Hard Clipper. -24 bis +24 dB. Doppelklick: 0 dB. Änderungen gelten ohne Glättung ab dem nächsten Audioblock.");
    setup(ceiling,"Ceiling","Absolute digitale Sample-Peak-Grenze. -24 bis 0 dBFS. Keine True-Peak-Garantie. Doppelklick: 0 dBFS.");
    ceiling.setTextValueSuffix(" dBFS");
    inputAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters,"inputGain",input);
    ceilingAttachment=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters,"ceiling",ceiling);
    content.addAndMakeVisible(reset);reset.setTooltip(juce::String::fromUTF8("Maximalwert der Clip-Aktivität löschen. Verändert das Audiosignal nicht."));
    reset.onClick=[this]{processor.engine.resetMaximum();content.repaint();};
    setResizable(true,true);
    setResizeLimits(live::EditorGeometry::minimum,live::EditorGeometry::minimum,live::EditorGeometry::maximum,live::EditorGeometry::maximum);
    getConstrainer()->setFixedAspectRatio(1.0);
    setSize(fitRestoredSize(processor.editorSide()),fitRestoredSize(processor.editorSide()));
    sizeReady=true;processor.rememberEditorSide(getWidth());
    stromclip::Frame stale;while(processor.engine.monitor.pop(stale)) {}
    processor.engine.monitor.enabled.store(true);startTimerHz(30);
}
StromclipEditor::~StromclipEditor() {stopTimer();processor.engine.monitor.enabled.store(false);setLookAndFeel(nullptr);}
int StromclipEditor::fitRestoredSize(int side) const {
    if(const auto* screen=juce::Desktop::getInstance().getDisplays().getDisplayForRect(getScreenBounds()))
        return live::EditorGeometry::fitToScreen(side,screen->userArea.getWidth(),screen->userArea.getHeight());
    return live::EditorGeometry::limit(side);
}
void StromclipEditor::resized() {
    uiScale=std::min(float(getWidth()),float(getHeight()))/live::EditorGeometry::base;
    content.setBounds(0,0,live::EditorGeometry::base,live::EditorGeometry::base);
    content.setTransform(juce::AffineTransform::scale(uiScale).translated((float(getWidth())-660*uiScale)/2,(float(getHeight())-660*uiScale)/2));
    input.setBounds(24,429,188,146);ceiling.setBounds(222,429,188,146);reset.setBounds(522,590,104,34);
    if(sizeReady)processor.rememberEditorSide(std::min(getWidth(),getHeight()));
    repaint();
}
void StromclipEditor::timerCallback() {
    if(getPeer()!=nullptr) {
        if(const auto* screen=juce::Desktop::getInstance().getDisplays().getDisplayForRect(getScreenBounds())) {
            if(screen->userArea!=lastUserArea) {
                lastUserArea=screen->userArea;
                const int fitted=fitRestoredSize(std::min(getWidth(),getHeight()));
                if(fitted<std::min(getWidth(),getHeight()))setSize(fitted,fitted);
            }
        }
    }
    if(processor.editorSide()!=std::min(getWidth(),getHeight())) {
        const int restored=fitRestoredSize(processor.editorSide());setSize(restored,restored);
        processor.rememberEditorSide(restored);
    }
    stromclip::Frame frame;float peak=0;bool received=false;
    while(processor.engine.monitor.pop(frame)) {history[cursor]=frame;cursor=(cursor+1)%history.size();peak=std::max(peak,frame.activity);received=true;}
    clipActivity=received?peak:0;
    if(!received) {history[cursor]={};cursor=(cursor+1)%history.size();}
    content.repaint();
}
void StromclipEditor::drawMonitor(juce::Graphics& g) {
    live::panel(g,monitorBox);
    g.saveState();g.reduceClipRegion(plot.toNearestInt());g.setColour(live::line.withAlpha(0.3f));
    for(int i=0;i<9;++i) {const auto x=plot.getX()+plot.getWidth()*float(i)/8;g.drawVerticalLine(int(x),plot.getY(),plot.getBottom());}
    for(int i=-2;i<=2;++i) {const auto y=plot.getCentreY()+i*plot.getHeight()/4;g.drawHorizontalLine(int(y),plot.getX(),plot.getRight());}
    for(unsigned i=0;i<history.size();++i) {
        const auto& f=history[(cursor+i)%history.size()];const float x=plot.getX()+float(i)*plot.getWidth()/float(history.size());
        g.setColour(live::input.withAlpha(0.55f));g.drawLine(x,yFor(f.inLow),x,yFor(f.inHigh),1.2f);
        g.setColour(live::signal.withAlpha(0.9f));g.drawLine(x,yFor(f.outLow),x,yFor(f.outHigh),1.2f);
    }
    const float threshold=std::pow(10.0f,float(ceiling.getValue())/20.0f);
    g.setColour(live::gold);
    for(float sign:{-1.0f,1.0f}) {
        const float y=yFor(sign*threshold);const float dashes[]{5,5};g.drawDashedLine({plot.getX(),y,plot.getRight(),y},dashes,2,1.0f);
    }
    g.restoreState();g.setColour(live::gold.withAlpha(0.65f));
    g.drawLine(plot.getRight()+2,yFor(threshold),607,std::min(yFor(threshold),plot.getCentreY()-12),1);
    g.drawLine(plot.getRight()+2,yFor(-threshold),607,std::max(yFor(-threshold),plot.getCentreY()+12),1);
}
std::vector<live::Caption> StromclipEditor::captions() const {
    using namespace live;constexpr int left=juce::Justification::centredLeft,centre=juce::Justification::centred,right=juce::Justification::centredRight;
    const float threshold=std::pow(10.0f,float(ceiling.getValue())/20.0f);
    const auto activityText=juce::String(clipActivity,1);
    const float activitySize=std::min(54.f,54.f*143.f/std::max(1.f,juce::GlyphArrangement::getStringWidth(font(54,true),activityText)));
    return {
        {"STROMCLIP",{163,35,285,65},38,text,left,true},
        {"ZERO LATENCY PEAK CLIPPER",{126,101,510,24},14,gold},
        ZeroLatencyBadge::captions(latencyBadge)[0],
        ZeroLatencyBadge::captions(latencyBadge)[1],
        {"SIGNAL MONITOR",{42,155,200,25},14,secondary,left,true},
        {"INPUT",{323,157,58,23},13,live::input}, {"OUTPUT",{394,157,70,23},13,live::signal}, {"CEILING",{489,157,96,23},13,gold},
        {"+",{608,int(std::min(yFor(threshold),plot.getCentreY()-12))-10,20,20},14,gold,centre},
        {"−",{608,int(std::max(yFor(-threshold),plot.getCentreY()+12))-10,20,20},14,gold,centre},
        {"PRE / POST CLIP · L + R",{44,350,284,22},12.5f,secondary},
        {juce::String("CEILING ")+juce::String(ceiling.getValue(),1)+" dBFS",{350,350,262,22},13,gold,right},
        {"INPUT GAIN",{24,397,188,25},15,text,centre,true}, {"CEILING",{222,397,188,25},15,text,centre,true},
        {"−24",{36,500,38,22},13,secondary}, {"+24",{164,500,40,22},13,secondary,right},
        {"−24",{234,500,38,22},13,secondary}, {"0",{362,500,40,22},13,secondary,right},
        {"CLIP ACTIVITY",{448,397,188,25},15,secondary,left,true},
        {activityText,{446,434,143,70},activitySize,clipActivity>0?activity:secondary,left,true},
        {"dB",{594,472,36,27},18,gold}, {"ABOVE CEILING",{448,512,184,23},13,secondary},
        {"MAX CLIP",{32,589,103,34},14,secondary,left,true},
        {juce::String(processor.engine.maximum(),2)+" dB",{144,585,170,40},26,gold,left,true},
        {"SAMPLE PEAK",{334,596,172,23},12.5f,secondary},
        {"LIVE SERIES",{24,635,140,22},12.5f,gold,left,true},
        {"1.0",{232,635,190,22},12.5f,secondary,centre}, {"VST3",{523,635,100,22},13,secondary,right}
    };
}
void StromclipEditor::paintContent(juce::Graphics& g) {
    g.fillAll(live::chassis);g.setGradientFill(juce::ColourGradient(juce::Colour(0xff222830),0,0,live::chassis,0,132,false));g.fillRect(0,0,660,132);
    g.setColour(live::line);g.drawHorizontalLine(131,24,636);g.drawImageWithin(logo,24,25,85,85,juce::RectanglePlacement::centred);
    live::waveformIcon(g,126,headerAxis-15,30);live::ZeroLatencyBadge::paintFrame(g,latencyBadge);
    drawMonitor(g);g.setColour(live::line);g.drawVerticalLine(427,398,575);
    for(int i=0;i<30;++i) {g.setColour(float(i)<std::min(clipActivity,24.0f)*30/24?live::activity:live::control);g.fillRoundedRectangle(448+float(i)*6,549,4,16,1);}
    g.setColour(live::line);g.drawHorizontalLine(580,24,636);g.drawHorizontalLine(631,24,636);
    for(const auto& c:captions())live::label(g,c.text,c.bounds,c.size,c.colour,c.align,c.bold);
}
juce::StringArray StromclipEditor::layoutProblems() const {
    juce::StringArray problems;const auto labels=captions();
    for(size_t i=0;i<labels.size();++i) {
        const auto& c=labels[i];
        if(!content.getLocalBounds().contains(c.bounds))problems.add("Outside canvas: "+c.text);
        if(juce::GlyphArrangement::getStringWidth(live::font(c.size,c.bold),c.text)>float(c.bounds.getWidth())+1)problems.add("Text truncated: "+c.text);
        if(c.size>float(c.bounds.getHeight()))problems.add("Text height: "+c.text);
        for(size_t j=i+1;j<labels.size();++j)if(c.bounds.intersects(labels[j].bounds))problems.add("Overlapping labels: "+c.text+" / "+labels[j].text);
    }
    if(input.getBounds().intersects(ceiling.getBounds())||input.getBounds().intersects(reset.getBounds())||ceiling.getBounds().intersects(reset.getBounds()))problems.add("Overlapping controls");
    for(const auto* c:{static_cast<const juce::Component*>(&input),static_cast<const juce::Component*>(&ceiling),static_cast<const juce::Component*>(&reset)})
        if(!content.getLocalBounds().contains(c->getBounds()))problems.add("Control outside canvas");
    return problems;
}
