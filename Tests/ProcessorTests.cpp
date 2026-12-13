#include "PluginProcessor.h"
#include "PluginEditor.h"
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
        CHECK(p.parameters.getRawParameterValue("inputGain")->load()==0.0f);
        CHECK(p.parameters.getRawParameterValue("ceiling")->load()==0.0f);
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
int main(){try{juce::ScopedJuceInitialiser_GUI gui;
    const auto titleFont=live::productFont();
    CHECK(titleFont.getTypefacePtr()!=nullptr);CHECK(titleFont.getTypefacePtr()->getName()=="Selawik");
    CHECK(titleFont.getTypefaceStyle()=="Bold");CHECK(!titleFont.getFallbackEnabled());near(titleFont.getHeight(),38);
    CHECK(titleFont.getTypefacePtr()==live::productFont(76).getTypefacePtr());
    for(const char* title:{"STROMCLIP","STROMVOICE","STROMSPACER","STROMFINAL"}) {
        juce::GlyphArrangement glyphs;glyphs.addLineOfText(titleFont,title,0,0);
        CHECK(glyphs.getNumGlyphs()==int(std::strlen(title)));
        for(int i=0;i<glyphs.getNumGlyphs();++i)CHECK(glyphs.getGlyph(i).getGlyphIndex()!=0);
    }
    juce::GlyphArrangement capitalI;capitalI.addLineOfText(titleFont,"I",0,0);
    juce::Path outline;capitalI.createPath(outline);const auto ink=outline.getBounds();
    CHECK(!outline.isEmpty());CHECK(ink.getWidth()/ink.getHeight()<0.25f);
    std::cout<<"PASS: embedded Selawik Bold 1.01, product height 38, cached face, OS fallback disabled, four LIVE SERIES titles and barless capital I\n";
    StromclipProcessor p;CHECK(p.getParameters().size()==2);CHECK(!p.acceptsMidi());processing<float>(p);processing<double>(p);
    set(p,"inputGain",7.25f);set(p,"ceiling",-9.5f);juce::MemoryBlock state;p.getStateInformation(state);StromclipProcessor restored;restored.setStateInformation(state.getData(),int(state.getSize()));
    near(restored.parameters.getRawParameterValue("inputGain")->load(),7.25,1e-4);near(restored.parameters.getRawParameterValue("ceiling")->load(),-9.5,1e-4);
    const char junk[]{1,2,3,4};restored.setStateInformation(junk,4);restored.setStateInformation(nullptr,0);near(restored.parameters.getRawParameterValue("ceiling")->load(),-9.5,1e-4);
    auto xml=juce::AudioProcessor::getXmlFromBinary(state.getData(),int(state.getSize()));CHECK(xml!=nullptr);xml->setAttribute("schema",999);juce::MemoryBlock bad;juce::AudioProcessor::copyXmlToBinary(*xml,bad);restored.setStateInformation(bad.getData(),int(bad.getSize()));near(restored.parameters.getRawParameterValue("ceiling")->load(),-9.5,1e-4);
    auto mono=p.getBusesLayout();mono.inputBuses.set(0,juce::AudioChannelSet::mono());mono.outputBuses.set(0,juce::AudioChannelSet::stereo());CHECK(!p.checkBusesLayoutSupported(mono));
    p.setProcessingPrecision(juce::AudioProcessor::singlePrecision);p.prepareToPlay(48000,512);
    const auto* screen=juce::Desktop::getInstance().getDisplays().getPrimaryDisplay();
    const int expectedDefault=screen?live::EditorGeometry::fitToScreen(660,screen->userArea.getWidth(),screen->userArea.getHeight()):660;
    const int recalledSide=std::min(528,expectedDefault);
    std::cout<<"GUI work area: "<<(screen?screen->userArea.toString():"none")<<"; fitted default "<<expectedDefault<<"; recall size "<<recalledSide<<"\n";
    for(int i=0;i<4;++i){std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditor());CHECK(editor&&editor->getWidth()==expectedDefault&&editor->getHeight()==expectedDefault);editor->createComponentSnapshot(editor->getLocalBounds());}
    CHECK(p.getName()=="Stromclip");
    CHECK(p.parameters.getParameter("inputGain")->getParameterID()=="inputGain");
    CHECK(p.parameters.getParameter("ceiling")->getParameterID()=="ceiling");
    CHECK(p.parameters.getParameter("inputGain")->getVersionHint()==1);
    CHECK(p.parameters.getParameter("ceiling")->getVersionHint()==1);
    // Legacy 0.1 schema: same root/IDs/parameter values, no GUI-size properties.
    auto legacy=juce::AudioProcessor::getXmlFromBinary(state.getData(),int(state.getSize()));
    legacy->removeAttribute("uiW");legacy->removeAttribute("uiH");
    juce::MemoryBlock legacyBytes;juce::AudioProcessor::copyXmlToBinary(*legacy,legacyBytes);
    restored.rememberEditorSide(825);restored.setStateInformation(legacyBytes.getData(),int(legacyBytes.getSize()));
    CHECK(restored.editorSide()==660);near(restored.parameters.getRawParameterValue("inputGain")->load(),7.25,1e-4);
    CHECK(live::EditorGeometry::fitToScreen(1320,1366,768)==704);
    CHECK(live::EditorGeometry::fitToScreen(1320,3840,2160)==1320);
    CHECK(live::EditorGeometry::fitToScreen(660,1280,720)==656);
    {
        std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditor());auto* actual=static_cast<StromclipEditor*>(editor.get());
        CHECK(editor->isResizable());CHECK(editor->resizableCorner!=nullptr);CHECK(editor->resizableCorner->isVisible());
        near(editor->getConstrainer()->getFixedAspectRatio(),1.0);
        stromclip::Engine legacyAudio;legacyAudio.prepare(48000);
        juce::AudioBuffer<float> signal(2,16),expected(2,16);juce::MidiBuffer guiMidi;
        const float gainBefore=p.parameters.getRawParameterValue("inputGain")->load();
        for(int side:{495,528,660,731,825,990,1320}) {
            editor->setBoundsConstrained({0,0,side,side});CHECK(editor->getWidth()==side&&editor->getHeight()==side);
            near(actual->contentScale(),double(side)/660,1e-6);
            for(float db:{-24.f,-6.f,0.f}) {
                set(p,"ceiling",db);
                auto errors=actual->layoutProblems();if(!errors.isEmpty())std::cerr<<errors.joinIntoString("\n")<<'\n';CHECK(errors.isEmpty());
                CHECK(editor->createComponentSnapshot(editor->getLocalBounds()).isValid());
                CHECK(p.parameters.getRawParameterValue("inputGain")->load()==gainBefore);
                for(int ch=0;ch<2;++ch)for(int i=0;i<16;++i)signal.setSample(ch,i,float(i-8)*0.25f);
                expected.makeCopyOf(signal);
                legacyAudio.process(expected.getArrayOfWritePointers(),2,16,gainBefore,p.parameters.getRawParameterValue("ceiling")->load());
                allocations=0;track=true;p.processBlock(signal,guiMidi);track=false;CHECK(allocations==0);
                for(int ch=0;ch<2;++ch)CHECK(std::memcmp(signal.getReadPointer(ch),expected.getReadPointer(ch),16*sizeof(float))==0);
                CHECK(p.getLatencySamples()==0);
            }
        }
        editor->setSize(660,660);
        auto* grip=editor->resizableCorner.get();const auto time=juce::Time::getCurrentTime();
        const auto source=juce::Desktop::getInstance().getMainMouseSource();
        juce::MouseEvent down(source,{5,5},juce::ModifierKeys::leftButtonModifier,1,0,0,0,0,grip,grip,time,{5,5},time,1,false);
        juce::MouseEvent drag(source,{128,128},juce::ModifierKeys::leftButtonModifier,1,0,0,0,0,grip,grip,time,{5,5},time,1,true);
        auto* eventTarget=static_cast<juce::Component*>(grip);
        eventTarget->mouseDown(down);eventTarget->mouseDrag(drag);eventTarget->mouseUp(drag);
        CHECK(editor->getWidth()==783&&editor->getHeight()==783);CHECK(p.editorSide()==783);
        editor->setBoundsConstrained({0,0,900,740});CHECK(editor->getWidth()==editor->getHeight());
        editor->setBoundsConstrained({0,0,50,50});CHECK(editor->getWidth()==495);
        editor->setBoundsConstrained({0,0,4000,4000});CHECK(editor->getWidth()==1320);
        editor->setSize(recalledSide,recalledSide);CHECK(p.editorSide()==recalledSide);
        juce::MemoryBlock sized;p.getStateInformation(sized);restored.setStateInformation(sized.getData(),int(sized.getSize()));CHECK(restored.editorSide()==recalledSide);
        // Recall while the editor is open is applied on the GUI thread.
        p.rememberEditorSide(660);actual->refreshVisualisation();CHECK(editor->getWidth()==expectedDefault);CHECK(p.editorSide()==expectedDefault);
        p.setStateInformation(sized.getData(),int(sized.getSize()));actual->refreshVisualisation();CHECK(editor->getWidth()==recalledSide);
    }
    {std::unique_ptr<juce::AudioProcessorEditor> reopened(p.createEditor());CHECK(reopened->getWidth()==recalledSide);}
    {std::unique_ptr<juce::AudioProcessorEditor> recalled(restored.createEditor());CHECK(recalled->getWidth()==recalledSide);}
    std::cout<<"PASS: GUI 495..1320, intermediate sizes, aspect ratio, visible grip and actual drag events, layout font metrics/overlaps, screen fitting, size recall, GUI-active bit-identical legacy audio, legacy 0.1 schema and parameter IDs\n";
    std::cout<<"PASS: processor float/double impulse latency, host latency, layouts, automation, state, invalid state, audio allocation, editor lifecycle\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
