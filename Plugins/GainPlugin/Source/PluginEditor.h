#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class GainPluginAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    GainPluginAudioProcessorEditor(GainPluginAudioProcessor&,
                                           juce::AudioProcessorValueTreeState&);
    ~GainPluginAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    GainPluginAudioProcessor& audioProcessor;

    juce::Slider gainSlider;
    juce::Label gainLabel;
    juce::AudioProcessorValueTreeState::SliderAttachment gainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GainPluginAudioProcessorEditor)
};
