#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class AC4EF86LookAndFeel : public juce::LookAndFeel_V4
{
public:
    static constexpr int kThumbRadius = 12;

    int getSliderThumbRadius (juce::Slider&) override { return kThumbRadius; }

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           const juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;
};

class BarloAC4EF86AudioProcessorEditor : public juce::AudioProcessorEditor,
                                         private juce::Timer
{
public:
    explicit BarloAC4EF86AudioProcessorEditor (BarloAC4EF86AudioProcessor&);
    ~BarloAC4EF86AudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& e) override;

private:
    void timerCallback() override;
    void configureChickenHead (juce::Slider& knob, double defaultVal, const juce::String& suffix);
    void configureFader (juce::Slider& fader, juce::Colour capColour);
    void stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText = juce::Colours::white);
    void syncButtonsFromParams();
    void resetGe7Flat();
    void resetShelfFlat();
    void drawMiniToggle (juce::Graphics& g,
                         juce::Rectangle<int> area,
                         const juce::String& topLabel,
                         const juce::String& bottomLabel,
                         bool isBottomSelected,
                         juce::Colour activeCol);

    BarloAC4EF86AudioProcessor& audioProcessor;
    AC4EF86LookAndFeel lnf;

    // 5 Vox Chicken-Head Knobs
    juce::Slider volKnob;
    juce::Slider toneKnob;
    juce::Slider tremSpeedKnob;
    juce::Slider tremDepthKnob;
    juce::Slider outKnob;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> toneAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> tremSpeedAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> tremDepthAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outAttach;

    // Top bar controls (Oversampling + Auto HQ + Power)
    juce::TextButton os2xBtn { "2x" };
    juce::TextButton os4xBtn { "4x" };
    juce::TextButton os8xBtn { "8x" };
    juce::TextButton autoHqBtn { "AUTO 8x MIXDOWN" };
    juce::TextButton powerBtn { "ACTIVE" };

    // 3-Way EF86 Brilliance Selector Buttons
    juce::TextButton brillFatBtn   { "FAT" };
    juce::TextButton brillNormBtn  { "NORM" };
    juce::TextButton brillChimeBtn { "CHIME" };

    // Split-routed EQ controls
    juce::TextButton ge7PreBtn  { "PRE" };
    juce::TextButton ge7PostBtn { "POST" };
    juce::TextButton ge7OffBtn  { "OFF" };
    juce::TextButton ge7FlatBtn { "FLAT" };

    juce::TextButton shelfPreBtn  { "PRE" };
    juce::TextButton shelfPostBtn { "POST" };
    juce::TextButton shelfOffBtn  { "OFF" };
    juce::TextButton shelfFlatBtn { "FLAT" };

    std::array<juce::Slider, BarloAC4EF86AudioProcessor::kNumBands> bandSliders;
    juce::Slider ge7LevelSlider;
    juce::Slider shelfLowSlider;
    juce::Slider shelfHighSlider;

    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>,
               BarloAC4EF86AudioProcessor::kNumBands> bandAttachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ge7LevelAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfLowAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfHighAttach;

    // Tactile chrome mini-toggle hitboxes on the Claret & Gold Vox faceplate
    juce::Rectangle<int> inputToggleBounds;
    juce::Rectangle<int> pentodeToggleBounds;
    juce::Rectangle<int> rectToggleBounds;
    juce::Rectangle<int> tremToggleBounds;

    // Cached UI state
    bool isHiInput    = true;
    bool isPentode    = true;
    int  brillMode    = 1;
    bool isEZ80       = true;
    bool isTremOn     = false;
    bool isActive     = true;
    bool isToneNoLoad = false;
    int  ge7Route     = BarloAC4EF86AudioProcessor::kRoutePre;
    int  shelfRoute   = BarloAC4EF86AudioProcessor::kRoutePost;
    int  osMode       = 0;
    bool autoHq       = true;
    float displaySag  = 0.0f;
    float displayTrem = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloAC4EF86AudioProcessorEditor)
};
