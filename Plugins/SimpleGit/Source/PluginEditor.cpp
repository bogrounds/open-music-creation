#include "PluginProcessor.h"
#include "PluginEditor.h"

SimpleGitAudioProcessorEditor::SimpleGitAudioProcessorEditor(
    SimpleGitAudioProcessor& proc,
    juce::AudioProcessorValueTreeState& parameters)
    : AudioProcessorEditor(&proc),
      audioProcessor(proc)
{
    setupKnob(gateKnob, parameters, "gateThreshold", "Gate");
    setupKnob(gainKnob, parameters, "gain", "Gain");
    setupKnob(lowKnob, parameters, "lowEq", "Low");
    setupKnob(midKnob, parameters, "midEq", "Mid");
    setupKnob(highKnob, parameters, "highEq", "High");
    setupKnob(overdriveKnob, parameters, "overdrive", "Overdrive");
    setupKnob(fuzzKnob, parameters, "fuzz", "Fuzz");
    setupKnob(distortionKnob, parameters, "distortion", "Distortion");

    addAndMakeVisible(loadIrButton);
    loadIrButton.onClick = [this]
    {
        fileChooser = std::make_unique<juce::FileChooser>(
            "Load an amp/cab impulse response",
            juce::File(),
            "*.wav;*.aif;*.aiff");

        const auto chooserFlags = juce::FileBrowserComponent::openMode
                                 | juce::FileBrowserComponent::canSelectFiles;

        fileChooser->launchAsync(chooserFlags, [this](const juce::FileChooser& chooser)
        {
            const auto file = chooser.getResult();
            if (file.existsAsFile())
            {
                audioProcessor.loadImpulseResponse(file);
                updateIrFileLabel();
            }
        });
    };

    addAndMakeVisible(cabToggleButton);
    cabAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        parameters, "cabEnabled", cabToggleButton);

    irFileLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(irFileLabel);
    updateIrFileLabel();

    setSize(140 * static_cast<int>(knobs.size()), 300);
}

SimpleGitAudioProcessorEditor::~SimpleGitAudioProcessorEditor() = default;

void SimpleGitAudioProcessorEditor::setupKnob(Knob& knob, juce::AudioProcessorValueTreeState& parameters,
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

void SimpleGitAudioProcessorEditor::updateIrFileLabel()
{
    const auto file = audioProcessor.getLoadedImpulseResponseFile();
    irFileLabel.setText(file.existsAsFile() ? file.getFileName() : "No IR loaded",
                         juce::dontSendNotification);
}

void SimpleGitAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void SimpleGitAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(10);

    auto cabRow = area.removeFromBottom(40);
    loadIrButton.setBounds(cabRow.removeFromLeft(120));
    cabToggleButton.setBounds(cabRow.removeFromLeft(80));
    irFileLabel.setBounds(cabRow.reduced(10, 0));

    const int columnWidth = area.getWidth() / static_cast<int>(knobs.size());

    for (auto* knob : knobs)
    {
        auto column = area.removeFromLeft(columnWidth);
        knob->label.setBounds(column.removeFromTop(20));
        knob->slider.setBounds(column.reduced(5));
    }
}
