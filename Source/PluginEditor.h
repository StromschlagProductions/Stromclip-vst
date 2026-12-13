#pragma once
#include "PluginProcessor.h"
#include "LiveSeries.h"
class StromclipEditor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit StromclipEditor(StromclipProcessor&);
    ~StromclipEditor() override;
    void paint(juce::Graphics& g) override {g.fillAll(live::chassis);}
    void resized() override;
    void refreshVisualisation() {timerCallback();}
    juce::StringArray layoutProblems() const;
    float contentScale() const noexcept {return uiScale;}
private:
    struct Content final : juce::Component {
        explicit Content(StromclipEditor& e):owner(e) {}
        void paint(juce::Graphics& g) override {owner.paintContent(g);}
        StromclipEditor& owner;
    };
    void timerCallback() override;
    void paintContent(juce::Graphics&);
    void drawMonitor(juce::Graphics&);
    std::vector<live::Caption> captions() const;
    int fitRestoredSize(int) const;
    StromclipProcessor& processor;
    live::Look look;
    Content content{*this};
    juce::Slider input,ceiling;
    juce::TextButton reset{"RESET"};
    juce::TooltipWindow tooltips{this,600};
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inputAttachment,ceilingAttachment;
    juce::Image logo;
    std::array<stromclip::Frame,560> history{};
    unsigned cursor=0;
    float clipActivity=0,uiScale=1;
    juce::Rectangle<int> lastUserArea;
    bool sizeReady=false;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StromclipEditor)
};
