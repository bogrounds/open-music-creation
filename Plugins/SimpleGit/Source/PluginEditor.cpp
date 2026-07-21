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
    setupKnob(overallKnob, parameters, "overall", "Overall");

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

    setSize(450, 380);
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

void SimpleGitAudioProcessorEditor::layoutKnobRow(juce::Rectangle<int> row, std::initializer_list<Knob*> rowKnobs)
{
    const int columnWidth = row.getWidth() / static_cast<int>(rowKnobs.size());

    for (auto* knob : rowKnobs)
    {
        auto column = row.removeFromLeft(columnWidth);
        knob->label.setBounds(column.removeFromTop(20));
        knob->slider.setBounds(column.reduced(5));
    }
}

void SimpleGitAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(10);
    constexpr int rowHeight = 90;

    layoutKnobRow(area.removeFromTop(rowHeight), { &gateKnob, &gainKnob });
    layoutKnobRow(area.removeFromTop(rowHeight), { &lowKnob, &midKnob, &highKnob });
    layoutKnobRow(area.removeFromTop(rowHeight), { &overdriveKnob, &fuzzKnob, &distortionKnob });

    // Bottom row: IR loader/Cab toggle on the left, Overall trim on the right.
    auto bottomRow = area;
    auto overallColumn = bottomRow.removeFromRight(140);
    overallKnob.label.setBounds(overallColumn.removeFromTop(20));
    overallKnob.slider.setBounds(overallColumn.reduced(5));

    loadIrButton.setBounds(bottomRow.removeFromLeft(120).reduced(0, 25));
    cabToggleButton.setBounds(bottomRow.removeFromLeft(80).reduced(0, 30));
    irFileLabel.setBounds(bottomRow.reduced(10, 30));
}
