#include "PluginProcessor.h"
#include "PluginEditor.h"

SimpleCompressorAudioProcessorEditor::SimpleCompressorAudioProcessorEditor(
    SimpleCompressorAudioProcessor& proc,
    juce::AudioProcessorValueTreeState& parameters)
    : AudioProcessorEditor(&proc),
      audioProcessor(proc)
{
    setupKnob(thresholdKnob, parameters, "threshold", "Threshold");
    setupKnob(ratioKnob, parameters, "ratio", "Ratio");
    setupKnob(attackKnob, parameters, "attack", "Attack");
    setupKnob(releaseKnob, parameters, "release", "Release");
    setupKnob(makeupKnob, parameters, "makeupGain", "Makeup");
    setupKnob(colorKnob, parameters, "color", "Color");

    setSize(140 * static_cast<int>(knobs.size()), 250);
}

SimpleCompressorAudioProcessorEditor::~SimpleCompressorAudioProcessorEditor() = default;

void SimpleCompressorAudioProcessorEditor::setupKnob(Knob& knob, juce::AudioProcessorValueTreeState& parameters,
                                                       const juce::String& paramId, const juce::String& labelText)
{
    knob.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    knob.slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(knob.slider);

    knob.label.setText(labelText, juce::dontSendNotification);
    knob.label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(knob.label);

    knob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        parameters, paramId, knob.slider);
}

void SimpleCompressorAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void SimpleCompressorAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(10);
    const int columnWidth = area.getWidth() / static_cast<int>(knobs.size());

    for (auto* knob : knobs)
    {
        auto column = area.removeFromLeft(columnWidth);
        knob->label.setBounds(column.removeFromTop(20));
        knob->slider.setBounds(column.reduced(5));
    }
}
