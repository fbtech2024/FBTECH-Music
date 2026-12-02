#pragma once
#include "VocalFXProcessor.h"
#include <array>
namespace fbd {class VocalFXEditor final:public juce::AudioProcessorEditor{public:explicit VocalFXEditor(VocalFXProcessor&);void paint(juce::Graphics&)override;void resized()override;private:juce::Label title;std::array<juce::Slider,6>sliders;std::array<juce::Label,6>labels;std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>>attachments;};}
