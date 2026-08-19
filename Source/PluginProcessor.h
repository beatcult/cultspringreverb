#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class CultSpringProcessor : public juce::AudioProcessor
{
public:
    CultSpringProcessor();
    ~CultSpringProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "CultSpring Reverb"; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 3.0; }  // spring reverb tail

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int index) override {}
    const juce::String getProgramName (int index) override { return {}; }
    void changeProgramName (int index, const juce::String& newName) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Load one of the 5 embedded IR presets (0=BX-20, 1=Fisher, 2=Grampian, 3=Orban, 4=Roland)
    void selectIR (int index);
    int  getCurrentIRIndex() const { return currentIRIndex; }

    // Load a custom IR from a file on disk
    void loadCustomIR (const juce::File& file);

    // Parameter layout creation helper
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // ValueTreeState to manage parameters
    juce::AudioProcessorValueTreeState apvts;

    // Metadata about each embedded IR
    struct IRPreset
    {
        const char* key;        // single letter shown in UI
        const char* fullName;   // tooltip / full name
    };

    static constexpr int numIRPresets = 5;
    static const IRPreset irPresets[numIRPresets];

private:
    // Reverb Engine
    juce::dsp::Convolution convolutionReverb;

    // State Variable TPT Filters for left & right wet channels
    juce::dsp::StateVariableTPTFilter<float> leftFilter;
    juce::dsp::StateVariableTPTFilter<float> rightFilter;

    // Track sample rate and currently selected IR
    double currentSampleRate = 44100.0;
    int    currentIRIndex    = 0;

    // Pre-allocated wet buffer (avoids heap allocation in processBlock)
    juce::AudioBuffer<float> wetBuffer;

    // Cached raw parameter pointers (set once in prepareToPlay)
    std::atomic<float>* driveParam      = nullptr;
    std::atomic<float>* mixParam        = nullptr;
    std::atomic<float>* cutoffParam     = nullptr;
    std::atomic<float>* resonanceParam  = nullptr;
    std::atomic<float>* filterTypeParam = nullptr;
    std::atomic<float>* volumeParam     = nullptr;

    // Last-seen parameter values — detect changes to avoid redundant work
    float lastDriveDB    = -999.0f;
    float lastMix        = -1.0f;
    float lastCutoff     = -1.0f;
    float lastResonance  = -1.0f;
    int   lastFilterType = -1;
    float lastVolumeDB   = -999.0f;

    // Cached computed values
    float cachedDriveGain  = 1.0f;
    float cachedDryGain    = 1.0f;
    float cachedWetGain    = 0.0f;
    float cachedVolumeGain = 1.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CultSpringProcessor)
};
