#include "PluginProcessor.h"
#include "PluginEditor.h"

SimpleGainAudioProcessorEditor::SimpleGainAudioProcessorEditor(
    SimpleGainAudioProcessor& proc,
    juce::AudioProcessorValueTreeState& parameters)
    : AudioProcessorEditor(&proc),
      audioProcessor(proc),
      gainAttachment(parameters, "gain", gainSlider),
      brightAttachment(parameters, "bright", brightSlider)
{
    gainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    gainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(gainSlider);

    gainLabel.setText("Gain", juce::dontSendNotification);
    gainLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(gainLabel);

    brightSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    brightSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(brightSlider);

    brightLabel.setText("Bright", juce::dontSendNotification);
    brightLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(brightLabel);

    setSize(400, 250);
}

SimpleGainAudioProcessorEditor::~SimpleGainAudioProcessorEditor() = default;

void SimpleGainAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void SimpleGainAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(20);
    auto gainArea = area.removeFromLeft(area.getWidth() / 2);
    auto brightArea = area;

    gainLabel.setBounds(gainArea.removeFromTop(20));
    gainSlider.setBounds(gainArea);

    brightLabel.setBounds(brightArea.removeFromTop(20));
    brightSlider.setBounds(brightArea);
}
