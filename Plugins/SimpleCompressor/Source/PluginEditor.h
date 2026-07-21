#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class SimpleCompressorAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    SimpleCompressorAudioProcessorEditor(SimpleCompressorAudioProcessor&,
                                          juce::AudioProcessorValueTreeState&);
    ~SimpleCompressorAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    struct Knob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    SimpleCompressorAudioProcessor& audioProcessor;

    Knob thresholdKnob;
    Knob ratioKnob;
    Knob attackKnob;
    Knob releaseKnob;
    Knob makeupKnob;
    Knob colorKnob;

    std::array<Knob*, 6> knobs { &thresholdKnob, &ratioKnob, &attackKnob, &releaseKnob, &makeupKnob, &colorKnob };

    void setupKnob(Knob& knob, juce::AudioProcessorValueTreeState& parameters,
                   const juce::String& paramId, const juce::String& labelText);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SimpleCompressorAudioProcessorEditor)
};
