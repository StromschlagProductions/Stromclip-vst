#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
// Shared LIVE SERIES palette and controls for STROMVOICE / STROMFINAL.
namespace live {
inline const juce::Colour chassis{0xff15191e},display{0xff090d11},control{0xff272d34},gold{0xffe0aa5a},
    selected{0xff76542c},signal{0xff77c4a2},status{0xff79d5a0},activity{0xffd6a057},
    secondary{0xffaab4be},text{0xffeeeeee},line{0xff39434d},ivory{0xffc6b99b},input{0xff8296a8};
inline void label(juce::Graphics& g,juce::String s,juce::Rectangle<int> r,float size,juce::Colour c,
                  int align=juce::Justification::centredLeft,bool bold=false) {
    g.setColour(c); g.setFont(juce::Font(juce::FontOptions(size,bold?juce::Font::bold:juce::Font::plain)));
    g.drawText(s,r,align);
}
inline void label(juce::Graphics& g,const char* s,juce::Rectangle<int> r,float size,juce::Colour c,
                  int align=juce::Justification::centredLeft,bool bold=false) {
    label(g,juce::String::fromUTF8(s),r,size,c,align,bold);
}
inline void panel(juce::Graphics& g,juce::Rectangle<float> r,juce::Colour c=display) {
    g.setColour(c); g.fillRoundedRectangle(r,9); g.setColour(line); g.drawRoundedRectangle(r,9,1);
}
// Lucide audio-waveform path, ISC notice in Assets/LUCIDE-LICENSE.
inline void waveformIcon(juce::Graphics& g,float x,float y,float size) {
    const float s=size/24;
    for(auto linePair: {std::pair<float,float>{2,10},{6,6},{10,3},{14,8},{18,5},{22,10}}) {
        g.setColour(gold);
        g.drawLine(x+linePair.first*s,y+linePair.second*s,x+linePair.first*s,y+(24-linePair.second)*s,1.8f*s);
    }
}
class Look final : public juce::LookAndFeel_V4 {
public:
    Look() {
        setColour(juce::Slider::textBoxTextColourId,text);
        setColour(juce::Slider::textBoxBackgroundColourId,display);
        setColour(juce::Slider::textBoxOutlineColourId,line);
        setColour(juce::TextButton::buttonColourId,control);
        setColour(juce::TextButton::textColourOffId,text);
        setColour(juce::TooltipWindow::backgroundColourId,control);
        setColour(juce::TooltipWindow::textColourId,text);
    }
    void drawRotarySlider(juce::Graphics& g,int x,int y,int w,int h,float pos,float start,float end,juce::Slider&) override {
        auto r=juce::Rectangle<float>(float(x),float(y),float(w),float(h)).withSizeKeepingCentre(104,104).reduced(8);
        auto centre=r.getCentre(); const float radius=r.getWidth()/2;
        juce::Path track; track.addCentredArc(centre.x,centre.y,radius+6,radius+6,0,start,end,true);
        g.setColour(line); g.strokePath(track,juce::PathStrokeType(2));
        juce::Path arc; arc.addCentredArc(centre.x,centre.y,radius+6,radius+6,0,start,start+pos*(end-start),true);
        g.setColour(gold.withAlpha(0.7f)); g.strokePath(arc,juce::PathStrokeType(2));
        g.setColour(juce::Colours::black.withAlpha(0.45f)); g.fillEllipse(r.translated(0,4));
        g.setGradientFill(juce::ColourGradient(juce::Colour(0xff424a53),r.getX(),r.getY(),control,r.getRight(),r.getBottom(),false));
        g.fillEllipse(r); g.setColour(line.brighter(0.1f)); g.drawEllipse(r,1);
        g.setColour(chassis); g.fillEllipse(r.reduced(7));
        g.setColour(control); g.drawEllipse(r.reduced(9),1);
        const float angle=start+pos*(end-start);
        auto a=centre+juce::Point<float>(std::sin(angle),-std::cos(angle))*(radius-16);
        auto b=centre+juce::Point<float>(std::sin(angle),-std::cos(angle))*(radius-5);
        g.setColour(gold); g.drawLine({a,b},3.5f);
        g.setColour(secondary.withAlpha(0.2f)); g.fillEllipse(centre.x-2,centre.y-2,4,4);
    }
};
}
