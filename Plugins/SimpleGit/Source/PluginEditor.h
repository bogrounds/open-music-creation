#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class SimpleGitAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    SimpleGitAudioProcessorEditor(SimpleGitAudioProcessor&,
                                   juce::AudioProcessorValueTreeState&);
    ~SimpleGitAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    struct Knob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    SimpleGitAudioProcessor& audioProcessor;

    Knob gateKnob;
    Knob gainKnob;
    Knob lowKnob;
    Knob midKnob;
    Knob highKnob;
    Knob overdriveKnob;
    Knob fuzzKnob;
    Knob distortionKnob;
    Knob overallKnob;

    std::array<Knob*, 9> knobs { &gateKnob, &gainKnob, &lowKnob, &midKnob, &highKnob,
                                  &overdriveKnob, &fuzzKnob, &distortionKnob, &overallKnob };

    juce::TextButton loadIrButton { "Load IR..." };
    juce::ToggleButton cabToggleButton { "Cab" };
    juce::Label irFileLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> cabAttachment;
    std::unique_ptr<juce::FileChooser> fileChooser;

    void setupKnob(Knob& knob, juce::AudioProcessorValueTreeState& parameters,
                   const juce::String& paramId, const juce::String& labelText);
    void updateIrFileLabel();
    static void layoutKnobRow(juce::Rectangle<int> row, std::initializer_list<Knob*> rowKnobs);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SimpleGitAudioProcessorEditor)
};
