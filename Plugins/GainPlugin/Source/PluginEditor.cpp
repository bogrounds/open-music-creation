#include "PluginProcessor.h"
#include "PluginEditor.h"

GainPluginAudioProcessorEditor::GainPluginAudioProcessorEditor(
    GainPluginAudioProcessor& proc,
    juce::AudioProcessorValueTreeState& parameters)
    : AudioProcessorEditor(&proc),
      audioProcessor(proc),
      gainAttachment(parameters, "gain", gainSlider)
{
    gainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    gainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(gainSlider);

    gainLabel.setText("Gain", juce::dontSendNotification);
    gainLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(gainLabel);

    setSize(300, 250);
}

GainPluginAudioProcessorEditor::~GainPluginAudioProcessorEditor() = default;

void GainPluginAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void GainPluginAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(20);
    gainLabel.setBounds(area.removeFromTop(20));
    gainSlider.setBounds(area);
}
