#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "AC4EF86DSP.h"
#include <array>
#include <atomic>
#include <memory>

class BarloAC4EF86AudioProcessor : public juce::AudioProcessor
{
public:
    static constexpr int kNumBands = AC4GyratorGE7Block::kNumBands;
    static constexpr int kRouteOff  = 0;
    static constexpr int kRoutePre  = 1;
    static constexpr int kRoutePost = 2;

    BarloAC4EF86AudioProcessor();
    ~BarloAC4EF86AudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.02; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    float getCurrentSagLevel() const noexcept { return sagMeterAtomic.load (std::memory_order_relaxed); }
    float getTremLfoDisplay01() const noexcept { return tremDisplayAtomic.load (std::memory_order_relaxed); }

    static const std::array<const char*, kNumBands> kBandParamIDs;
    static const std::array<const char*, kNumBands> kBandLabels;

private:
    void resetSmoothersForRate (double osRate);

    juce::AudioProcessorValueTreeState apvts;

    // Amp parameters
    std::atomic<float>* volParam        = nullptr;
    std::atomic<float>* toneParam       = nullptr;
    std::atomic<float>* outDbParam      = nullptr;
    std::atomic<float>* inputHiParam    = nullptr; // 1 = HI, 0 = LO -6dB
    std::atomic<float>* pentodeParam    = nullptr; // 1 = PENTODE, 0 = TRIODE
    std::atomic<float>* brillianceParam = nullptr; // 0 = FAT, 1 = NORM, 2 = CHIME
    std::atomic<float>* rectEZ80Param   = nullptr; // 1 = EZ80, 0 = SS
    std::atomic<float>* tremOnParam     = nullptr; // 1 = ON, 0 = OFF
    std::atomic<float>* tremSpeedParam  = nullptr; // 0..10
    std::atomic<float>* tremDepthParam  = nullptr; // 0..10
    std::atomic<float>* activeParam     = nullptr; // 1 = Active, 0 = Bypass

    // Oversampling parameters
    std::atomic<float>* osModeParam     = nullptr; // 0 = 2x, 1 = 4x, 2 = 8x
    std::atomic<float>* autoHqParam     = nullptr; // 1 = Auto 8x offline render

    // Split-routed EQ parameters
    std::atomic<float>* ge7RouteParam   = nullptr;
    std::atomic<float>* shelfRouteParam = nullptr;
    std::array<std::atomic<float>*, kNumBands> bandParams {};
    std::atomic<float>* ge7LevelParam   = nullptr;
    std::atomic<float>* shelfLowParam   = nullptr;
    std::atomic<float>* shelfHighParam  = nullptr;

    // Parameter smoothers
    juce::SmoothedValue<float> smoothVol;
    juce::SmoothedValue<float> smoothTone;
    juce::SmoothedValue<float> smoothOutGain;
    juce::SmoothedValue<float> smoothTremSpeed;
    juce::SmoothedValue<float> smoothTremActiveAmt;
    std::array<juce::SmoothedValue<float>, kNumBands> smoothBandDb;
    juce::SmoothedValue<float> smoothGe7LevelGain;
    juce::SmoothedValue<float> smoothShelfLowDb;
    juce::SmoothedValue<float> smoothShelfHighDb;
    juce::SmoothedValue<float> smoothBypassMix;

    // Pre-allocated triple oversampling banks (0 = 2x, 1 = 4x, 2 = 8x)
    std::array<std::unique_ptr<juce::dsp::Oversampling<float>>, 3> oversamplers;
    std::array<std::array<AC4ChannelEngine, 2>, 3> engines;
    std::array<double, 3> osRates { 88200.0, 176400.0, 352800.0 };

    int activeOsIndex  = 0;
    int lastGe7Route   = kRoutePre;
    int lastShelfRoute = kRoutePost;
    double tremPhase   = 0.0;

    juce::AudioBuffer<float> dryBuffer;
    std::atomic<float> sagMeterAtomic { 0.0f };
    std::atomic<float> tremDisplayAtomic { 0.5f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloAC4EF86AudioProcessor)
};
