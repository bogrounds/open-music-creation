#include "PluginProcessor.h"
#include "PluginEditor.h"

GainPluginAudioProcessor::GainPluginAudioProcessor()
    : AudioProcessor(BusesProperties()
                          .withInput("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    gainParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("gain"));
}

GainPluginAudioProcessor::~GainPluginAudioProcessor() = default;

juce::AudioProcessorValueTreeState::ParameterLayout GainPluginAudioProcessor::createParameterLayout()
{
    return {
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"gain", 1},
            "Gain",
            juce::NormalisableRange<float>(0.0f, 2.0f, 0.001f),
            1.0f)
    };
}

void GainPluginAudioProcessor::prepareToPlay(double, int)
{
}

void GainPluginAudioProcessor::releaseResources()
{
}

bool GainPluginAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo();
}

void GainPluginAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const float gain = gainParameter->get();

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        buffer.applyGain(channel, 0, buffer.getNumSamples(), gain);
}

juce::AudioProcessorEditor* GainPluginAudioProcessor::createEditor()
{
    return new GainPluginAudioProcessorEditor(*this, parameters);
}

bool GainPluginAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String GainPluginAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool GainPluginAudioProcessor::acceptsMidi() const
{
    return false;
}

bool GainPluginAudioProcessor::producesMidi() const
{
    return false;
}

bool GainPluginAudioProcessor::isMidiEffect() const
{
    return false;
}

double GainPluginAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int GainPluginAudioProcessor::getNumPrograms()
{
    return 1;
}

int GainPluginAudioProcessor::getCurrentProgram()
{
    return 0;
}

void GainPluginAudioProcessor::setCurrentProgram(int)
{
}

const juce::String GainPluginAudioProcessor::getProgramName(int)
{
    return {};
}

void GainPluginAudioProcessor::changeProgramName(int, const juce::String&)
{
}

void GainPluginAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (auto state = parameters.copyState(); state.isValid())
    {
        if (auto xml = state.createXml())
            copyXmlToBinary(*xml, destData);
    }
}

void GainPluginAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GainPluginAudioProcessor();
}
