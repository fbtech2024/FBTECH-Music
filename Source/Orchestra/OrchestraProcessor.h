#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <fluidsynth.h>
#include <array>
#include <vector>
namespace fbd {
class OrchestraProcessor final:public juce::AudioProcessor {
public: OrchestraProcessor();~OrchestraProcessor()override;void prepareToPlay(double,int)override;void releaseResources()override{};void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&)override;juce::AudioProcessorEditor* createEditor()override;bool hasEditor()const override{return true;}const juce::String getName()const override{return "FBTECH Orchestra";}bool acceptsMidi()const override{return true;}bool producesMidi()const override{return false;}bool isMidiEffect()const override{return false;}double getTailLengthSeconds()const override{return 8;}int getNumPrograms()override{return 128;}int getCurrentProgram()override;void setCurrentProgram(int)override;const juce::String getProgramName(int)override;void changeProgramName(int,const juce::String&)override{}void getStateInformation(juce::MemoryBlock&)override;void setStateInformation(const void*,int)override;bool loadSoundfont(const juce::File&);juce::String getSoundfontPath()const{return sfPath;}bool ready()const{return sfId>=0;}juce::AudioProcessorValueTreeState state;
private:static juce::AudioProcessorValueTreeState::ParameterLayout params();void initSynth(double);void render(juce::AudioBuffer<float>&,int,int);void midi(const juce::MidiMessage&);void addAccompNote(int,int,int,int,int);fluid_settings_t* settings=nullptr;fluid_synth_t* synth=nullptr;int sfId=-1,program=-1,drumMode=-1,lastTick=-1,lastStyle=0,chordRoot=48;bool held[128]{},minorChord=false;std::array<int,128> offRemaining{};juce::MidiBuffer generated,mixed;juce::String sfPath;juce::CriticalSection lock;std::vector<float> l,r;JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OrchestraProcessor)
};}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();
