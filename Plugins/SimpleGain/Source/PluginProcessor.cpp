#include "PluginProcessor.h"
#include "PluginEditor.h"

SimpleGainAudioProcessor::SimpleGainAudioProcessor()
    : AudioProcessor(BusesProperties()
                          .withInput("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    gainParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("gain"));
    brightParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("bright"));
}

SimpleGainAudioProcessor::~SimpleGainAudioProcessor() = default;

juce::AudioProcessorValueTreeState::ParameterLayout SimpleGainAudioProcessor::createParameterLayout()
{
    return {
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"gain", 1},
            "Gain",
            juce::NormalisableRange<float>(0.0f, 2.0f, 0.001f),
            1.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"bright", 1},
            "Bright",
            juce::NormalisableRange<float>(-1.0f, 1.0f, 0.001f),
            0.0f)
    };
}

void SimpleGainAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32>(getTotalNumOutputChannels());

    brightFilter.prepare(spec);
    updateBrightFilter();
}

void SimpleGainAudioProcessor::releaseResources()
{
}

bool SimpleGainAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo();
}

void SimpleGainAudioProcessor::updateBrightFilter()
{
    const float brightValue = brightParameter->get();

    // makeHighShelf() allocates a new Coefficients object, so only call it
    // when the knob has actually moved rather than on every block.
    if (juce::approximatelyEqual(brightValue, lastBrightValue))
        return;

    lastBrightValue = brightValue;

    const float gainDb = brightValue * brightShelfMaxGainDb;
    const float gainFactor = juce::Decibels::decibelsToGain(gainDb);

    *brightFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        currentSampleRate, brightShelfFrequencyHz, brightShelfQ, gainFactor);
}

void SimpleGainAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    updateBrightFilter();

    const float gain = gainParameter->get();
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        buffer.applyGain(channel, 0, buffer.getNumSamples(), gain);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    brightFilter.process(context);
}

juce::AudioProcessorEditor* SimpleGainAudioProcessor::createEditor()
{
    return new SimpleGainAudioProcessorEditor(*this, parameters);
}

bool SimpleGainAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String SimpleGainAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool SimpleGainAudioProcessor::acceptsMidi() const
{
    return false;
}

bool SimpleGainAudioProcessor::producesMidi() const
{
    return false;
}

bool SimpleGainAudioProcessor::isMidiEffect() const
{
    return false;
}

double SimpleGainAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int SimpleGainAudioProcessor::getNumPrograms()
{
    return 1;
}

int SimpleGainAudioProcessor::getCurrentProgram()
{
    return 0;
}

void SimpleGainAudioProcessor::setCurrentProgram(int)
{
}

const juce::String SimpleGainAudioProcessor::getProgramName(int)
{
    return {};
}

void SimpleGainAudioProcessor::changeProgramName(int, const juce::String&)
{
}

void SimpleGainAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (auto state = parameters.copyState(); state.isValid())
    {
        if (auto xml = state.createXml())
            copyXmlToBinary(*xml, destData);
    }
}

void SimpleGainAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SimpleGainAudioProcessor();
}
