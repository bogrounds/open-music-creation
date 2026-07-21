#include "PluginProcessor.h"
#include "PluginEditor.h"

SimpleCompressorAudioProcessor::SimpleCompressorAudioProcessor()
    : AudioProcessor(BusesProperties()
                          .withInput("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    thresholdParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("threshold"));
    ratioParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("ratio"));
    attackParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("attack"));
    releaseParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("release"));
    makeupGainParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("makeupGain"));
}

SimpleCompressorAudioProcessor::~SimpleCompressorAudioProcessor() = default;

juce::AudioProcessorValueTreeState::ParameterLayout SimpleCompressorAudioProcessor::createParameterLayout()
{
    return {
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"threshold", 1}, "Threshold",
            juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f), -12.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"ratio", 1}, "Ratio",
            juce::NormalisableRange<float>(1.0f, 20.0f, 0.1f, 0.5f), 4.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"attack", 1}, "Attack",
            juce::NormalisableRange<float>(0.1f, 100.0f, 0.1f, 0.4f), 10.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"release", 1}, "Release",
            juce::NormalisableRange<float>(10.0f, 1000.0f, 1.0f, 0.4f), 100.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"makeupGain", 1}, "Makeup",
            juce::NormalisableRange<float>(0.0f, 24.0f, 0.1f), 0.0f)
    };
}

void SimpleCompressorAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32>(getTotalNumOutputChannels());

    compressor.prepare(spec);
}

void SimpleCompressorAudioProcessor::releaseResources()
{
}

bool SimpleCompressorAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo();
}

void SimpleCompressorAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    // Compressor's setters just assign member state (no allocation), so it's
    // fine to call these every block to track live knob movement.
    compressor.setThreshold(thresholdParameter->get());
    compressor.setRatio(ratioParameter->get());
    compressor.setAttack(attackParameter->get());
    compressor.setRelease(releaseParameter->get());

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    compressor.process(context);

    const float makeupGain = juce::Decibels::decibelsToGain(makeupGainParameter->get());
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        buffer.applyGain(channel, 0, buffer.getNumSamples(), makeupGain);
}

juce::AudioProcessorEditor* SimpleCompressorAudioProcessor::createEditor()
{
    return new SimpleCompressorAudioProcessorEditor(*this, parameters);
}

bool SimpleCompressorAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String SimpleCompressorAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool SimpleCompressorAudioProcessor::acceptsMidi() const
{
    return false;
}

bool SimpleCompressorAudioProcessor::producesMidi() const
{
    return false;
}

bool SimpleCompressorAudioProcessor::isMidiEffect() const
{
    return false;
}

double SimpleCompressorAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int SimpleCompressorAudioProcessor::getNumPrograms()
{
    return 1;
}

int SimpleCompressorAudioProcessor::getCurrentProgram()
{
    return 0;
}

void SimpleCompressorAudioProcessor::setCurrentProgram(int)
{
}

const juce::String SimpleCompressorAudioProcessor::getProgramName(int)
{
    return {};
}

void SimpleCompressorAudioProcessor::changeProgramName(int, const juce::String&)
{
}

void SimpleCompressorAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (auto state = parameters.copyState(); state.isValid())
    {
        if (auto xml = state.createXml())
            copyXmlToBinary(*xml, destData);
    }
}

void SimpleCompressorAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SimpleCompressorAudioProcessor();
}
