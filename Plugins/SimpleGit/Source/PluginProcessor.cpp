#include "PluginProcessor.h"
#include "PluginEditor.h"

SimpleGitAudioProcessor::SimpleGitAudioProcessor()
    : AudioProcessor(BusesProperties()
                          .withInput("Input", juce::AudioChannelSet::stereo(), true)
                          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    gateThresholdParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("gateThreshold"));
    gainParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("gain"));
    lowEqParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("lowEq"));
    midEqParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("midEq"));
    highEqParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("highEq"));
    overdriveParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("overdrive"));
    fuzzParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("fuzz"));
    distortionParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("distortion"));
    cabEnabledParameter = dynamic_cast<juce::AudioParameterBool*>(parameters.getParameter("cabEnabled"));
    overallParameter = dynamic_cast<juce::AudioParameterFloat*>(parameters.getParameter("overall"));
}

SimpleGitAudioProcessor::~SimpleGitAudioProcessor() = default;

juce::AudioProcessorValueTreeState::ParameterLayout SimpleGitAudioProcessor::createParameterLayout()
{
    auto eqRange = juce::NormalisableRange<float>(-eqMaxGainDb, eqMaxGainDb, 0.01f);
    auto driveRange = juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f);

    return {
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"gateThreshold", 1}, "Gate",
            juce::NormalisableRange<float>(-80.0f, 0.0f, 0.1f), -80.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"gain", 1}, "Gain",
            juce::NormalisableRange<float>(0.0f, 2.0f, 0.001f), 1.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"lowEq", 1}, "Low", eqRange, 0.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"midEq", 1}, "Mid", eqRange, 0.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"highEq", 1}, "High", eqRange, 0.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"overdrive", 1}, "Overdrive", driveRange, 0.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"fuzz", 1}, "Fuzz", driveRange, 0.0f),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"distortion", 1}, "Distortion", driveRange, 0.0f),
        std::make_unique<juce::AudioParameterBool>(
            juce::ParameterID{"cabEnabled", 1}, "Cab", false),
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{"overall", 1}, "Overall",
            juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f)
    };
}

void SimpleGitAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32>(getTotalNumOutputChannels());

    noiseGate.prepare(spec);
    noiseGate.setRatio(10.0f);
    noiseGate.setAttack(1.0f);
    noiseGate.setRelease(100.0f);

    eqChain.prepare(spec);

    // Force the cached values to disagree with the parameters so the first
    // processBlock call computes real coefficients instead of skipping.
    lastLowEqDb = lastMidEqDb = lastHighEqDb = std::numeric_limits<float>::max();
    updateEqFilters();

    convolution.prepare(spec);
    hasPrepared = true;

    if (impulseResponseFile.existsAsFile() && ! impulseResponseLoaded)
    {
        convolution.loadImpulseResponse(impulseResponseFile,
                                         juce::dsp::Convolution::Stereo::yes,
                                         juce::dsp::Convolution::Trim::yes, 0);
        impulseResponseLoaded = true;
    }
}

void SimpleGitAudioProcessor::loadImpulseResponse(const juce::File& file)
{
    if (! file.existsAsFile())
        return;

    impulseResponseFile = file;
    impulseResponseLoaded = false;

    if (hasPrepared)
    {
        convolution.loadImpulseResponse(file,
                                         juce::dsp::Convolution::Stereo::yes,
                                         juce::dsp::Convolution::Trim::yes, 0);
        impulseResponseLoaded = true;
    }
}

void SimpleGitAudioProcessor::releaseResources()
{
}

bool SimpleGitAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo();
}

void SimpleGitAudioProcessor::updateEqFilters()
{
    const float lowDb = lowEqParameter->get();
    const float midDb = midEqParameter->get();
    const float highDb = highEqParameter->get();

    // Coefficient objects are heap-allocated, so only rebuild the ones whose
    // knob actually moved rather than doing it unconditionally every block.
    if (! juce::approximatelyEqual(lowDb, lastLowEqDb))
    {
        lastLowEqDb = lowDb;
        *eqChain.get<0>().state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(
            currentSampleRate, lowShelfFrequencyHz, eqQ, juce::Decibels::decibelsToGain(lowDb));
    }

    if (! juce::approximatelyEqual(midDb, lastMidEqDb))
    {
        lastMidEqDb = midDb;
        *eqChain.get<1>().state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(
            currentSampleRate, midPeakFrequencyHz, eqQ, juce::Decibels::decibelsToGain(midDb));
    }

    if (! juce::approximatelyEqual(highDb, lastHighEqDb))
    {
        lastHighEqDb = highDb;
        *eqChain.get<2>().state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
            currentSampleRate, highShelfFrequencyHz, eqQ, juce::Decibels::decibelsToGain(highDb));
    }
}

float SimpleGitAudioProcessor::applyOverdrive(float sample, float amount)
{
    if (amount <= 0.0f)
        return sample;

    const float drive = 1.0f + amount * 9.0f;
    const float shaped = std::tanh(sample * drive) / std::tanh(drive);
    return sample + amount * (shaped - sample);
}

float SimpleGitAudioProcessor::applyFuzz(float sample, float amount)
{
    if (amount <= 0.0f)
        return sample;

    const float drive = 1.0f + amount * 29.0f;
    const float shaped = juce::jlimit(-1.0f, 1.0f, sample * drive);
    return sample + amount * (shaped - sample);
}

float SimpleGitAudioProcessor::applyDistortion(float sample, float amount)
{
    if (amount <= 0.0f)
        return sample;

    const float drive = 1.0f + amount * 19.0f;
    // A small positive bias before clipping makes the curve asymmetric
    // (odd + even harmonics), giving a grittier tone than the symmetric
    // overdrive/fuzz stages; subtracting tanh(bias) removes the DC offset
    // the bias would otherwise add.
    const float bias = 0.35f * amount;
    const float shaped = juce::jlimit(-1.0f, 1.0f, std::tanh(sample * drive + bias) - std::tanh(bias));
    return sample + amount * (shaped - sample);
}

void SimpleGitAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    updateEqFilters();

    noiseGate.setThreshold(gateThresholdParameter->get());

    {
        juce::dsp::AudioBlock<float> gateBlock(buffer);
        juce::dsp::ProcessContextReplacing<float> gateContext(gateBlock);
        noiseGate.process(gateContext);
    }

    const float gain = gainParameter->get();
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        buffer.applyGain(channel, 0, buffer.getNumSamples(), gain);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    eqChain.process(context);

    const float overdriveAmount = overdriveParameter->get();
    const float fuzzAmount = fuzzParameter->get();
    const float distortionAmount = distortionParameter->get();

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
    {
        auto* data = buffer.getWritePointer(channel);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float sample = data[i];
            sample = applyOverdrive(sample, overdriveAmount);
            sample = applyFuzz(sample, fuzzAmount);
            sample = applyDistortion(sample, distortionAmount);
            data[i] = sample;
        }
    }

    if (impulseResponseLoaded)
    {
        juce::dsp::AudioBlock<float> cabBlock(buffer);
        juce::dsp::ProcessContextReplacing<float> cabContext(cabBlock);
        cabContext.isBypassed = ! cabEnabledParameter->get();
        convolution.process(cabContext);
    }

    const float overallGain = juce::Decibels::decibelsToGain(overallParameter->get());
    for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        buffer.applyGain(channel, 0, buffer.getNumSamples(), overallGain);
}

juce::AudioProcessorEditor* SimpleGitAudioProcessor::createEditor()
{
    return new SimpleGitAudioProcessorEditor(*this, parameters);
}

bool SimpleGitAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String SimpleGitAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool SimpleGitAudioProcessor::acceptsMidi() const
{
    return false;
}

bool SimpleGitAudioProcessor::producesMidi() const
{
    return false;
}

bool SimpleGitAudioProcessor::isMidiEffect() const
{
    return false;
}

double SimpleGitAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int SimpleGitAudioProcessor::getNumPrograms()
{
    return 1;
}

int SimpleGitAudioProcessor::getCurrentProgram()
{
    return 0;
}

void SimpleGitAudioProcessor::setCurrentProgram(int)
{
}

const juce::String SimpleGitAudioProcessor::getProgramName(int)
{
    return {};
}

void SimpleGitAudioProcessor::changeProgramName(int, const juce::String&)
{
}

void SimpleGitAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (auto state = parameters.copyState(); state.isValid())
    {
        if (auto xml = state.createXml())
        {
            xml->setAttribute("irFilePath", impulseResponseFile.getFullPathName());
            copyXmlToBinary(*xml, destData);
        }
    }
}

void SimpleGitAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
    {
        if (xml->hasTagName(parameters.state.getType()))
        {
            parameters.replaceState(juce::ValueTree::fromXml(*xml));

            const auto path = xml->getStringAttribute("irFilePath");
            if (path.isNotEmpty())
                loadImpulseResponse(juce::File(path));
        }
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SimpleGitAudioProcessor();
}
