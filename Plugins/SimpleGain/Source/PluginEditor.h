#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class SimpleGainAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    SimpleGainAudioProcessorEditor(SimpleGainAudioProcessor&,
                                    juce::AudioProcessorValueTreeState&);
    ~SimpleGainAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    SimpleGainAudioProcessor& audioProcessor;

    juce::Slider gainSlider;
    juce::Label gainLabel;
    juce::AudioProcessorValueTreeState::SliderAttachment gainAttachment;

    juce::Slider brightSlider;
    juce::Label brightLabel;
    juce::AudioProcessorValueTreeState::SliderAttachment brightAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SimpleGainAudioProcessorEditor)
};
