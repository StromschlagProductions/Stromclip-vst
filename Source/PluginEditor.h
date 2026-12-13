#pragma once
#include "PluginProcessor.h"
#include "LiveSeries.h"
class StromclipEditor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit StromclipEditor(StromclipProcessor&);
    ~StromclipEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
    void refreshVisualisation() { timerCallback(); }
private:
    void timerCallback() override;
    void drawMonitor(juce::Graphics&);
    StromclipProcessor& processor;
    live::Look look;
    juce::Slider input,ceiling;
    juce::TextButton reset{"RESET"};
    juce::TooltipWindow tooltips{this,600};
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inputAttachment,ceilingAttachment;
    juce::Image logo;
    std::array<stromclip::Frame,560> history{};
    unsigned cursor=0;
    float clipActivity=0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StromclipEditor)
};
