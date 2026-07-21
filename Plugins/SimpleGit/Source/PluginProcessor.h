#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class SimpleGitAudioProcessor : public juce::AudioProcessor
{
public:
    SimpleGitAudioProcessor();
    ~SimpleGitAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioParameterFloat* gateThresholdParameter = nullptr;
    juce::AudioParameterFloat* gainParameter = nullptr;
    juce::AudioParameterFloat* lowEqParameter = nullptr;
    juce::AudioParameterFloat* midEqParameter = nullptr;
    juce::AudioParameterFloat* highEqParameter = nullptr;
    juce::AudioParameterFloat* overdriveParameter = nullptr;
    juce::AudioParameterFloat* fuzzParameter = nullptr;
    juce::AudioParameterFloat* distortionParameter = nullptr;
    juce::AudioParameterBool* cabEnabledParameter = nullptr;
    juce::AudioParameterFloat* overallParameter = nullptr;

    // Loads an impulse response (e.g. an amp/cab capture) for the convolution
    // cab-sim stage. Safe to call from the message thread at any time; if the
    // processor hasn't been prepared yet, the load is deferred until it is.
    void loadImpulseResponse(const juce::File& file);
    juce::File getLoadedImpulseResponseFile() const { return impulseResponseFile; }

private:
    static constexpr float lowShelfFrequencyHz = 150.0f;
    static constexpr float midPeakFrequencyHz = 800.0f;
    static constexpr float highShelfFrequencyHz = 3500.0f;
    static constexpr float eqQ = 0.9f;
    static constexpr float eqMaxGainDb = 12.0f;

    using ShelfOrPeakFilter = juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,
                                                              juce::dsp::IIR::Coefficients<float>>;

    juce::AudioProcessorValueTreeState parameters;

    juce::dsp::NoiseGate<float> noiseGate;

    juce::dsp::ProcessorChain<ShelfOrPeakFilter, ShelfOrPeakFilter, ShelfOrPeakFilter> eqChain;
    double currentSampleRate = 44100.0;

    float lastLowEqDb = 0.0f;
    float lastMidEqDb = 0.0f;
    float lastHighEqDb = 0.0f;

    juce::dsp::Convolution convolution;
    juce::File impulseResponseFile;
    bool impulseResponseLoaded = false;
    bool hasPrepared = false;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void updateEqFilters();

    static float applyOverdrive(float sample, float amount);
    static float applyFuzz(float sample, float amount);
    static float applyDistortion(float sample, float amount);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SimpleGitAudioProcessor)
};
