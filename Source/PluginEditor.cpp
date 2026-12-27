#include "PluginEditor.h"

void AC4EF86LookAndFeel::drawRotarySlider (juce::Graphics& g,
                                           int x, int y, int width, int height,
                                           float sliderPosProportional,
                                           float rotaryStartAngle,
                                           float rotaryEndAngle,
                                           juce::Slider& slider)
{
    const bool enabled = slider.isEnabled();
    const float alpha = enabled ? 1.0f : 0.30f;

    const float boundsSize = static_cast<float> (std::min (width, height));
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    const float radius = boundsSize * 0.33f;
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    // Vintage gold dial tick marks on claret Vox faceplate
    const bool isAmp12 = slider.getProperties().getWithDefault ("isAmp12", false);
    const int numTicks = isAmp12 ? 11 : 10;
    const float tickInner = radius + 5.5f;
    const float tickOuter = radius + 10.5f;

    for (int i = 0; i <= numTicks; ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (numTicks);
        const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == numTicks || i == numTicks / 2);
        g.setColour ((major ? juce::Colour (0xfff5d78e) : juce::Colour (0xffb59254)).withAlpha (alpha));
        g.drawLine (cx + std::cos (a) * tickInner,
                    cy + std::sin (a) * tickInner,
                    cx + std::cos (a) * (major ? tickOuter + 2.0f : tickOuter),
                    cy + std::sin (a) * (major ? tickOuter + 2.0f : tickOuter),
                    major ? 1.9f : 1.1f);
    }

    // Classic Vintage Vox Cream/Ivory Chicken-Head pointer knob (high contrast on claret plate!)
    const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
    const float cosA = std::cos (ptrAngle);
    const float sinA = std::sin (ptrAngle);
    const float perpX = -sinA;
    const float perpY =  cosA;

    g.setColour (juce::Colours::black.withAlpha (0.48f * alpha));
    g.fillEllipse (cx - radius * 0.90f + 2.0f, cy - radius * 0.90f + 3.5f, radius * 1.80f, radius * 1.80f);

    // Molded dark maroon/black skirt
    juce::ColourGradient baseGrad (juce::Colour (0xff36302d).withAlpha (alpha), cx - radius * 0.4f, cy - radius * 0.6f,
                                   juce::Colour (0xff12100f).withAlpha (alpha), cx + radius * 0.5f, cy + radius * 0.7f, false);
    g.setGradientFill (baseGrad);
    g.fillEllipse (cx - radius * 0.88f, cy - radius * 0.88f, radius * 1.76f, radius * 1.76f);
    g.setColour (juce::Colour (0xff6a5c4a).withAlpha (alpha));
    g.drawEllipse (cx - radius * 0.88f, cy - radius * 0.88f, radius * 1.76f, radius * 1.76f, 1.0f);

    // Tapered Vox cream chicken-head beak
    juce::Path beak;
    const float tipLen  = radius * 1.18f;
    const float tailLen = radius * 0.78f;
    const float halfW   = radius * 0.34f;
    const float tipW    = radius * 0.11f;

    beak.startNewSubPath (cx + cosA * tipLen + perpX * tipW,  cy + sinA * tipLen + perpY * tipW);
    beak.lineTo          (cx + cosA * tipLen - perpX * tipW,  cy + sinA * tipLen - perpY * tipW);
    beak.lineTo          (cx - cosA * tailLen - perpX * halfW, cy - sinA * tailLen - perpY * halfW);
    beak.lineTo          (cx - cosA * tailLen + perpX * halfW, cy - sinA * tailLen + perpY * halfW);
    beak.closeSubPath();

    g.setColour (juce::Colours::black.withAlpha (0.45f * alpha));
    g.fillPath (beak, juce::AffineTransform::translation (1.8f, 2.8f));

    juce::ColourGradient beakGrad (juce::Colour (0xfff6ecd4).withAlpha (alpha), cx - perpX * halfW, cy - perpY * halfW,
                                   juce::Colour (0xffbfb08e).withAlpha (alpha), cx + perpX * halfW, cy + perpY * halfW, false);
    g.setGradientFill (beakGrad);
    g.fillPath (beak);

    g.setColour (juce::Colour (0xff5c4e3a).withAlpha (alpha));
    g.strokePath (beak, juce::PathStrokeType (1.0f));

    // Dark oxblood pointer ridge on cream beak
    g.setColour (juce::Colour (0xff2c1210).withAlpha (alpha));
    g.drawLine (cx + cosA * (radius * 0.25f), cy + sinA * (radius * 0.25f),
                cx + cosA * (tipLen - 1.5f),  cy + sinA * (tipLen - 1.5f),
                2.4f);

    // Brass center cap
    g.setColour (juce::Colour (0xffd4ae5c).withAlpha (alpha));
    g.fillEllipse (cx - 4.0f, cy - 4.0f, 8.0f, 8.0f);
    g.setColour (juce::Colour (0xff6e5422).withAlpha (alpha));
    g.drawEllipse (cx - 4.0f, cy - 4.0f, 8.0f, 8.0f, 0.9f);
}

void AC4EF86LookAndFeel::drawLinearSlider (juce::Graphics& g,
                                           int x, int y, int width, int height,
                                           float sliderPos,
                                           float minSliderPos,
                                           float maxSliderPos,
                                           const juce::Slider::SliderStyle style,
                                           juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style);

    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.35f : 1.0f;

    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float trackTop = static_cast<float> (y) - 3.0f;
    const float trackBottom = static_cast<float> (y + height) + 3.0f;

    g.setColour (juce::Colour (0xff0b0c0e).withAlpha (alpha));
    g.fillRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f);

    g.setColour (juce::Colour (0xff2e3238).withAlpha (alpha));
    g.drawRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f, 1.0f);

    const float midY = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    g.setColour (juce::Colour (0xffb8bec7).withAlpha (alpha));
    g.drawLine (cx - 12.0f, midY, cx - 5.0f, midY, 1.2f);
    g.drawLine (cx + 5.0f, midY, cx + 12.0f, midY, 1.2f);

    const float capW = 24.0f;
    const float capH = 16.0f;
    const float capX = cx - capW * 0.5f;
    const float capY = sliderPos - capH * 0.5f;

    g.setColour (juce::Colours::black.withAlpha (0.55f * alpha));
    g.fillRoundedRectangle (capX + 1.5f, capY + 2.5f, capW, capH, 2.5f);

    juce::ColourGradient capGrad (juce::Colour (0xff3c4046).withAlpha (alpha), capX, capY,
                                  juce::Colour (0xff17191c).withAlpha (alpha), capX, capY + capH, false);
    g.setGradientFill (capGrad);
    g.fillRoundedRectangle (capX, capY, capW, capH, 2.5f);

    g.setColour (juce::Colour (0xff5a6069).withAlpha (alpha));
    g.drawRoundedRectangle (capX, capY, capW, capH, 2.5f, 1.0f);

    const auto accentHex = slider.getProperties().getWithDefault ("capLineColour", juce::String ("fff4f1e6")).toString();
    g.setColour (juce::Colour::fromString (accentHex).withAlpha (alpha));
    g.fillRect (capX + 2.0f, sliderPos - 1.1f, capW - 4.0f, 2.2f);
}

BarloAC4EF86AudioProcessorEditor::BarloAC4EF86AudioProcessorEditor (BarloAC4EF86AudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lnf);
    setSize (700, 716);

    auto& apvts = audioProcessor.getAPVTS();

    // 5 Vox Chicken-Head Knobs
    configureChickenHead (volKnob, 6.0, "");
    volKnob.getProperties().set ("isAmp12", true);
    configureChickenHead (toneKnob, 7.5, "");
    toneKnob.getProperties().set ("isAmp12", true);
    configureChickenHead (tremSpeedKnob, 4.5, "");
    tremSpeedKnob.getProperties().set ("isAmp12", false);
    configureChickenHead (tremDepthKnob, 6.5, "");
    tremDepthKnob.getProperties().set ("isAmp12", false);
    configureChickenHead (outKnob, 0.0, " dB");
    outKnob.getProperties().set ("isAmp12", false);

    addAndMakeVisible (volKnob);
    addAndMakeVisible (toneKnob);
    addAndMakeVisible (tremSpeedKnob);
    addAndMakeVisible (tremDepthKnob);
    addAndMakeVisible (outKnob);

    volAttach       = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "volume",    volKnob);
    toneAttach      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "tone",      toneKnob);
    tremSpeedAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "tremSpeed", tremSpeedKnob);
    tremDepthAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "tremDepth", tremDepthKnob);
    outAttach       = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "outDb",     outKnob);

    // Top bar & Brilliance buttons
    const juce::Colour goldOn  (0xffb8861e);
    const juce::Colour blueOn  (0xff1b5e91);
    const juce::Colour redOn   (0xffa62626);
    const juce::Colour greenOn (0xff237a43);

    stylePillButton (os2xBtn, goldOn);
    stylePillButton (os4xBtn, goldOn);
    stylePillButton (os8xBtn, goldOn);
    stylePillButton (autoHqBtn, greenOn);
    stylePillButton (powerBtn, redOn);

    stylePillButton (brillFatBtn,   goldOn, juce::Colour (0xff14100a));
    stylePillButton (brillNormBtn,  goldOn, juce::Colour (0xff14100a));
    stylePillButton (brillChimeBtn, goldOn, juce::Colour (0xff14100a));

    auto setOsMode = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("osMode"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    os2xBtn.onClick = [setOsMode]() { setOsMode (0); };
    os4xBtn.onClick = [setOsMode]() { setOsMode (1); };
    os8xBtn.onClick = [setOsMode]() { setOsMode (2); };

    autoHqBtn.onClick = [this]()
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("autoHqRender"))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue ("autoHqRender")->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncButtonsFromParams();
    };

    powerBtn.onClick = [this]()
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("active"))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue ("active")->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncButtonsFromParams();
    };

    auto setBrill = [this] (int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("brilliance"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncButtonsFromParams();
    };
    brillFatBtn.onClick   = [setBrill]() { setBrill (0); };
    brillNormBtn.onClick  = [setBrill]() { setBrill (1); };
    brillChimeBtn.onClick = [setBrill]() { setBrill (2); };

    for (auto* b : { &os2xBtn, &os4xBtn, &os8xBtn, &autoHqBtn, &powerBtn,
                     &brillFatBtn, &brillNormBtn, &brillChimeBtn })
        addAndMakeVisible (*b);

    // Split-routed EQ route buttons
    stylePillButton (ge7PreBtn, greenOn);
    stylePillButton (ge7PostBtn, blueOn);
    stylePillButton (ge7OffBtn, juce::Colour (0xff565b63));
    stylePillButton (ge7FlatBtn, juce::Colour (0xff494e57));

    stylePillButton (shelfPreBtn, greenOn);
    stylePillButton (shelfPostBtn, blueOn);
    stylePillButton (shelfOffBtn, juce::Colour (0xff565b63));
    stylePillButton (shelfFlatBtn, juce::Colour (0xff494e57));

    auto setGe7Route = [this] (int r)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("ge7Route"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (r)));
        syncButtonsFromParams();
    };
    ge7PreBtn.onClick  = [setGe7Route]() { setGe7Route (BarloAC4EF86AudioProcessor::kRoutePre); };
    ge7PostBtn.onClick = [setGe7Route]() { setGe7Route (BarloAC4EF86AudioProcessor::kRoutePost); };
    ge7OffBtn.onClick  = [setGe7Route]() { setGe7Route (BarloAC4EF86AudioProcessor::kRouteOff); };
    ge7FlatBtn.onClick = [this]() { resetGe7Flat(); };

    auto setShelfRoute = [this] (int r)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter ("shelfRoute"))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (r)));
        syncButtonsFromParams();
    };
    shelfPreBtn.onClick  = [setShelfRoute]() { setShelfRoute (BarloAC4EF86AudioProcessor::kRoutePre); };
    shelfPostBtn.onClick = [setShelfRoute]() { setShelfRoute (BarloAC4EF86AudioProcessor::kRoutePost); };
    shelfOffBtn.onClick  = [setShelfRoute]() { setShelfRoute (BarloAC4EF86AudioProcessor::kRouteOff); };
    shelfFlatBtn.onClick = [this]() { resetShelfFlat(); };

    for (auto* b : { &ge7PreBtn, &ge7PostBtn, &ge7OffBtn, &ge7FlatBtn,
                     &shelfPreBtn, &shelfPostBtn, &shelfOffBtn, &shelfFlatBtn })
        addAndMakeVisible (*b);

    // 7-Band Gyrator GE-7 + Level + 666 Hz Split Shelves
    const juce::Colour bandCapCol  (0xfff4f1e6);
    const juce::Colour levelCapCol (0xff56ccff);
    const juce::Colour shelfCapCol (0xffffb84d);

    for (int i = 0; i < BarloAC4EF86AudioProcessor::kNumBands; ++i)
    {
        auto& s = bandSliders[static_cast<size_t> (i)];
        configureFader (s, bandCapCol);
        addAndMakeVisible (s);
        bandAttachments[static_cast<size_t> (i)] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
                apvts, BarloAC4EF86AudioProcessor::kBandParamIDs[static_cast<size_t> (i)], s);
    }

    configureFader (ge7LevelSlider, levelCapCol);
    addAndMakeVisible (ge7LevelSlider);
    ge7LevelAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "ge7Level", ge7LevelSlider);

    configureFader (shelfLowSlider, shelfCapCol);
    addAndMakeVisible (shelfLowSlider);
    shelfLowAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfLow666", shelfLowSlider);

    configureFader (shelfHighSlider, shelfCapCol);
    addAndMakeVisible (shelfHighSlider);
    shelfHighAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfHigh666", shelfHighSlider);

    syncButtonsFromParams();
    startTimerHz (30);
}

BarloAC4EF86AudioProcessorEditor::~BarloAC4EF86AudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void BarloAC4EF86AudioProcessorEditor::configureChickenHead (juce::Slider& knob, double defaultVal, const juce::String& suffix)
{
    knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    knob.setDoubleClickReturnValue (true, defaultVal);
    knob.setPopupDisplayEnabled (true, true, this);
    if (suffix.isNotEmpty())
        knob.setTextValueSuffix (suffix);
    knob.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                              juce::MathConstants<float>::pi * 2.75f,
                              true);
}

void BarloAC4EF86AudioProcessorEditor::configureFader (juce::Slider& fader, juce::Colour capColour)
{
    fader.setSliderStyle (juce::Slider::LinearVertical);
    fader.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    fader.setDoubleClickReturnValue (true, 0.0);
    fader.setPopupDisplayEnabled (true, true, this);
    fader.setTextValueSuffix (" dB");
    fader.setVelocityBasedMode (false);
    fader.getProperties().set ("capLineColour", capColour.toString());
}

void BarloAC4EF86AudioProcessorEditor::stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText)
{
    btn.setClickingTogglesState (false);
    btn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff262220));
    btn.setColour (juce::TextButton::buttonOnColourId, onBg);
    btn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffc2b8a8));
    btn.setColour (juce::TextButton::textColourOnId, onText);
}

void BarloAC4EF86AudioProcessorEditor::resetGe7Flat()
{
    auto& apvts = audioProcessor.getAPVTS();
    for (int i = 0; i < BarloAC4EF86AudioProcessor::kNumBands; ++i)
    {
        if (auto* p = apvts.getParameter (BarloAC4EF86AudioProcessor::kBandParamIDs[static_cast<size_t> (i)]))
            p->setValueNotifyingHost (p->convertTo0to1 (0.0f));
    }
    if (auto* lvl = apvts.getParameter ("ge7Level"))
        lvl->setValueNotifyingHost (lvl->convertTo0to1 (0.0f));
}

void BarloAC4EF86AudioProcessorEditor::resetShelfFlat()
{
    auto& apvts = audioProcessor.getAPVTS();
    if (auto* lo = apvts.getParameter ("shelfLow666"))
        lo->setValueNotifyingHost (lo->convertTo0to1 (0.0f));
    if (auto* hi = apvts.getParameter ("shelfHigh666"))
        hi->setValueNotifyingHost (hi->convertTo0to1 (0.0f));
}

void BarloAC4EF86AudioProcessorEditor::syncButtonsFromParams()
{
    auto& apvts = audioProcessor.getAPVTS();

    isHiInput    = (apvts.getRawParameterValue ("inputHi")->load() > 0.5f);
    isPentode    = (apvts.getRawParameterValue ("pentode")->load() > 0.5f);
    brillMode    = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("brilliance")->load())));
    isEZ80       = (apvts.getRawParameterValue ("rectEZ80")->load() > 0.5f);
    isTremOn     = (apvts.getRawParameterValue ("tremOn")->load() > 0.5f);
    isActive     = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    isToneNoLoad = (apvts.getRawParameterValue ("tone")->load() >= 11.75f);
    osMode       = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    autoHq       = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);
    ge7Route     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Route")->load())));
    shelfRoute   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfRoute")->load())));

    os2xBtn.setToggleState (osMode == 0, juce::dontSendNotification);
    os4xBtn.setToggleState (osMode == 1, juce::dontSendNotification);
    os8xBtn.setToggleState (osMode == 2, juce::dontSendNotification);
    autoHqBtn.setToggleState (autoHq, juce::dontSendNotification);

    powerBtn.setToggleState (isActive, juce::dontSendNotification);
    powerBtn.setButtonText (isActive ? "ACTIVE" : "BYPASS");

    brillFatBtn.setToggleState   (brillMode == 0, juce::dontSendNotification);
    brillNormBtn.setToggleState  (brillMode == 1, juce::dontSendNotification);
    brillChimeBtn.setToggleState (brillMode == 2, juce::dontSendNotification);

    tremSpeedKnob.setEnabled (isTremOn);
    tremDepthKnob.setEnabled (isTremOn);

    ge7PreBtn.setToggleState  (ge7Route == BarloAC4EF86AudioProcessor::kRoutePre, juce::dontSendNotification);
    ge7PostBtn.setToggleState (ge7Route == BarloAC4EF86AudioProcessor::kRoutePost, juce::dontSendNotification);
    ge7OffBtn.setToggleState  (ge7Route == BarloAC4EF86AudioProcessor::kRouteOff, juce::dontSendNotification);

    shelfPreBtn.setToggleState  (shelfRoute == BarloAC4EF86AudioProcessor::kRoutePre, juce::dontSendNotification);
    shelfPostBtn.setToggleState (shelfRoute == BarloAC4EF86AudioProcessor::kRoutePost, juce::dontSendNotification);
    shelfOffBtn.setToggleState  (shelfRoute == BarloAC4EF86AudioProcessor::kRouteOff, juce::dontSendNotification);

    const bool ge7Enabled = (ge7Route != BarloAC4EF86AudioProcessor::kRouteOff);
    for (auto& s : bandSliders)
        s.setEnabled (ge7Enabled);
    ge7LevelSlider.setEnabled (ge7Enabled);

    const bool shelfEnabled = (shelfRoute != BarloAC4EF86AudioProcessor::kRouteOff);
    shelfLowSlider.setEnabled (shelfEnabled);
    shelfHighSlider.setEnabled (shelfEnabled);

    repaint();
}

void BarloAC4EF86AudioProcessorEditor::timerCallback()
{
    auto& apvts = audioProcessor.getAPVTS();

    const bool pHi     = (apvts.getRawParameterValue ("inputHi")->load() > 0.5f);
    const bool pPent   = (apvts.getRawParameterValue ("pentode")->load() > 0.5f);
    const int  pBrill  = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("brilliance")->load())));
    const bool pEZ80   = (apvts.getRawParameterValue ("rectEZ80")->load() > 0.5f);
    const bool pTrem   = (apvts.getRawParameterValue ("tremOn")->load() > 0.5f);
    const bool pAct    = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    const bool pNoLoad = (apvts.getRawParameterValue ("tone")->load() >= 11.75f);
    const int  pOs     = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    const bool pHq     = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);
    const int  pGe7R   = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("ge7Route")->load())));
    const int  pShR    = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("shelfRoute")->load())));

    bool needsRepaint = false;

    if (pHi != isHiInput || pPent != isPentode || pBrill != brillMode || pEZ80 != isEZ80 ||
        pTrem != isTremOn || pAct != isActive || pNoLoad != isToneNoLoad ||
        pOs != osMode || pHq != autoHq || pGe7R != ge7Route || pShR != shelfRoute)
    {
        syncButtonsFromParams();
        needsRepaint = true;
    }

    const float rawSag = audioProcessor.getCurrentSagLevel();
    const float nextSag = (rawSag > displaySag) ? (displaySag + 0.45f * (rawSag - displaySag))
                                                : (displaySag * 0.86f);
    if (std::abs (nextSag - displaySag) > 0.004f)
    {
        displaySag = nextSag;
        needsRepaint = true;
    }

    const float rawTrem = audioProcessor.getTremLfoDisplay01();
    if (std::abs (rawTrem - displayTrem) > 0.015f)
    {
        displayTrem = rawTrem;
        needsRepaint = true;
    }

    if (needsRepaint)
        repaint();
}

void BarloAC4EF86AudioProcessorEditor::mouseDown (const juce::MouseEvent& e)
{
    auto& apvts = audioProcessor.getAPVTS();
    const auto pos = e.getPosition();

    auto flipBoolParam = [&] (const char* paramId)
    {
        if (auto* p = apvts.getParameter (paramId))
        {
            const bool next = ! (apvts.getRawParameterValue (paramId)->load() > 0.5f);
            p->setValueNotifyingHost (next ? 1.0f : 0.0f);
            syncButtonsFromParams();
        }
    };

    if (inputToggleBounds.contains (pos))        flipBoolParam ("inputHi");
    else if (pentodeToggleBounds.contains (pos)) flipBoolParam ("pentode");
    else if (rectToggleBounds.contains (pos))    flipBoolParam ("rectEZ80");
    else if (tremToggleBounds.contains (pos))    flipBoolParam ("tremOn");
}

void BarloAC4EF86AudioProcessorEditor::drawMiniToggle (juce::Graphics& g,
                                                       juce::Rectangle<int> area,
                                                       const juce::String& topLabel,
                                                       const juce::String& bottomLabel,
                                                       bool isBottomSelected,
                                                       juce::Colour activeCol)
{
    const auto f = area.toFloat();
    const float cx = f.getCentreX();
    const float cy = f.getCentreY();

    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.setColour (! isBottomSelected ? activeCol : juce::Colour (0xff9d8078));
    g.drawText (topLabel, area.getX(), area.getY() + 1, area.getWidth(), 15, juce::Justification::centred);

    g.setColour (isBottomSelected ? activeCol : juce::Colour (0xff9d8078));
    g.drawText (bottomLabel, area.getX(), area.getBottom() - 16, area.getWidth(), 15, juce::Justification::centred);

    // Chrome hex nut
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillEllipse (cx - 11.0f, cy - 9.5f, 22.0f, 22.0f);

    juce::ColourGradient nutGrad (juce::Colour (0xffe8eaed), cx - 8.5f, cy - 8.5f,
                                  juce::Colour (0xff6f757d), cx + 8.5f, cy + 8.5f, false);
    g.setGradientFill (nutGrad);
    g.fillEllipse (cx - 10.5f, cy - 10.5f, 21.0f, 21.0f);

    g.setColour (juce::Colour (0xff1a1615));
    g.fillEllipse (cx - 6.0f, cy - 6.0f, 12.0f, 12.0f);

    // Chrome bat lever
    const float tipY = isBottomSelected ? (cy + 10.5f) : (cy - 10.5f);
    juce::ColourGradient batGrad (juce::Colour (0xfffafbfd), cx - 3.2f, cy,
                                  juce::Colour (0xff788088), cx + 3.2f, tipY, false);
    g.setGradientFill (batGrad);
    g.drawLine (cx, cy, cx, tipY, 4.8f);
    g.fillEllipse (cx - 3.6f, tipY - 3.6f, 7.2f, 7.2f);
}

void BarloAC4EF86AudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());

    // 1. Classic Vintage 1961 Vox Espresso-Black Basketweave Tolex Cabinet Background
    juce::ColourGradient cabGrad (juce::Colour (0xff262220), 0.0f, 0.0f,
                                  juce::Colour (0xff12100f), 0.0f, h, false);
    g.setGradientFill (cabGrad);
    g.fillAll();

    // Subtle Vox diamond/basketweave texture lines
    g.setColour (juce::Colour (0xffd8b468).withAlpha (0.045f));
    for (int d = -static_cast<int> (h); d < static_cast<int> (w + h); d += 14)
    {
        g.drawLine (static_cast<float> (d), 0.0f, static_cast<float> (d + h), h, 1.0f);
        g.drawLine (static_cast<float> (d), h, static_cast<float> (d + h), 0.0f, 1.0f);
    }

    // Vintage Vox Gold Piping Cabinet Border
    g.setColour (juce::Colour (0xff0a0908));
    g.drawRoundedRectangle (5.0f, 5.0f, w - 10.0f, h - 10.0f, 12.0f, 4.0f);
    g.setColour (juce::Colour (0xffd4ae5c).withAlpha (0.72f));
    g.drawRoundedRectangle (8.0f, 8.0f, w - 16.0f, h - 16.0f, 10.0f, 1.6f);

    // 2. Top Utility Header Bar
    const auto topBar = juce::Rectangle<float> (18.0f, 16.0f, w - 36.0f, 40.0f);
    g.setColour (juce::Colour (0xff151211).withAlpha (0.95f));
    g.fillRoundedRectangle (topBar, 7.0f);
    g.setColour (juce::Colour (0xff8a6d36));
    g.drawRoundedRectangle (topBar, 7.0f, 1.2f);

    g.setColour (juce::Colour (0xfff6dfa8));
    g.setFont (juce::Font (juce::FontOptions (16.5f, juce::Font::bold)));
    g.drawText ("DR. BARLO  AC4 EF86 CUSTOM", 30, 16, 290, 40, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xffb5a385));
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.drawText ("OS:", 326, 16, 28, 40, juce::Justification::centredRight);

    // 3. Vintage 1961 Vox Claret & Gold Control Faceplate (y = 66..314)
    const auto voxPlate = juce::Rectangle<float> (18.0f, 66.0f, w - 36.0f, 248.0f);
    juce::ColourGradient claretGrad (juce::Colour (0xff6e1f22), 0.0f, voxPlate.getY(),
                                     juce::Colour (0xff3c0e11), 0.0f, voxPlate.getBottom(), false);
    g.setGradientFill (claretGrad);
    g.fillRoundedRectangle (voxPlate, 8.0f);

    g.setColour (juce::Colour (0xffd8b262));
    g.drawRoundedRectangle (voxPlate, 8.0f, 2.0f);
    g.setColour (juce::Colour (0xff26090b));
    g.drawRoundedRectangle (voxPlate.reduced (2.0f), 6.5f, 1.0f);

    // Top Dark Brass Info Strip inside Vox Faceplate
    g.setColour (juce::Colour (0xff1c0a0b));
    g.fillRoundedRectangle (voxPlate.getX() + 10.0f, voxPlate.getY() + 10.0f, voxPlate.getWidth() - 20.0f, 24.0f, 4.0f);
    g.setColour (juce::Colour (0xffa6843d).withAlpha (0.75f));
    g.drawRoundedRectangle (voxPlate.getX() + 10.0f, voxPlate.getY() + 10.0f, voxPlate.getWidth() - 20.0f, 24.0f, 4.0f, 0.9f);

    const juce::String brillStr = (brillMode == 0) ? "FAT" : ((brillMode == 1) ? "NORM" : "CHIME");
    const juce::String modeStr  = isToneNoLoad ? "AC4 EF86 (NO-LOAD)" : "1961 AC4 EF86";
    const juce::String circuitBadge = modeStr
                                    + "   |   " + (isPentode ? "PENTODE" : "TRIODE")
                                    + " (" + brillStr + ")"
                                    + "   |   CLASS-A EL84   |   "
                                    + (isEZ80 ? "EZ80" : "SS RECT")
                                    + "   |   AMP HEAD (NO CAB)";
    g.setColour (juce::Colour (0xfff6dfa8));
    g.setFont (juce::Font (juce::FontOptions (11.2f, juce::Font::bold)));
    g.drawText (circuitBadge, voxPlate.getX() + 14.0f, voxPlate.getY() + 10.0f,
                voxPlate.getWidth() - 28.0f, 24.0f, juce::Justification::centred);

    // Left Indicator Column (cx = 55): Red Vox Pilot Lamp + Amber Bias Tremolo LED + 5-seg B+ SAG Meter
    const float jewelX = 55.0f;
    const float jewelY = 132.0f;
    if (isActive)
    {
        juce::ColourGradient glow (juce::Colour (0xffff3820).withAlpha (0.75f), jewelX, jewelY,
                                   juce::Colour (0xffff3820).withAlpha (0.0f), jewelX + 22.0f, jewelY, true);
        g.setGradientFill (glow);
        g.fillEllipse (jewelX - 22.0f, jewelY - 22.0f, 44.0f, 44.0f);
    }
    g.setColour (juce::Colour (0xffd4ae5c));
    g.fillEllipse (jewelX - 11.5f, jewelY - 11.5f, 23.0f, 23.0f);
    g.setColour (juce::Colour (0xff261010));
    g.fillEllipse (jewelX - 9.0f, jewelY - 9.0f, 18.0f, 18.0f);
    g.setColour (isActive ? juce::Colour (0xffff3b22) : juce::Colour (0xff591a14));
    g.fillEllipse (jewelX - 7.5f, jewelY - 7.5f, 15.0f, 15.0f);
    if (isActive)
    {
        g.setColour (juce::Colour (0xffffcfa8).withAlpha (0.90f));
        g.fillEllipse (jewelX - 3.0f, jewelY - 3.8f, 4.8f, 4.8f);
    }
    g.setColour (juce::Colour (0xfff5d78e));
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.drawText ("PILOT", 28, 148, 54, 14, juce::Justification::centred);

    // Pulsing Amber Bias Tremolo LED (cy = 186)
    const float tremLedY = 186.0f;
    if (isActive && isTremOn)
    {
        const float tGlow = 0.25f + 0.60f * displayTrem;
        juce::ColourGradient glow (juce::Colour (0xffffb830).withAlpha (tGlow), jewelX, tremLedY,
                                   juce::Colour (0xffffb830).withAlpha (0.0f), jewelX + 18.0f, tremLedY, true);
        g.setGradientFill (glow);
        g.fillEllipse (jewelX - 18.0f, tremLedY - 18.0f, 36.0f, 36.0f);
    }
    g.setColour (juce::Colour (0xffb59254));
    g.fillEllipse (jewelX - 8.0f, tremLedY - 8.0f, 16.0f, 16.0f);
    g.setColour (juce::Colour (0xff1a1210));
    g.fillEllipse (jewelX - 6.2f, tremLedY - 6.2f, 12.4f, 12.4f);
    const juce::Colour tremCore = (isActive && isTremOn)
        ? juce::Colour (0xffffb830).withMultipliedBrightness (0.55f + 0.55f * displayTrem)
        : juce::Colour (0xff4a3318);
    g.setColour (tremCore);
    g.fillEllipse (jewelX - 5.0f, tremLedY - 5.0f, 10.0f, 10.0f);
    g.setColour (isTremOn ? juce::Colour (0xffffd370) : juce::Colour (0xffa6857c));
    g.drawText ("TREM", 28, 198, 54, 14, juce::Justification::centred);

    // 5-segment Live EZ80 B+ SAG Meter Box (y = 236..290)
    const auto sagBox = juce::Rectangle<float> (30.0f, 236.0f, 50.0f, 54.0f);
    g.setColour (juce::Colour (0xff1a0d0e));
    g.fillRoundedRectangle (sagBox, 5.0f);
    g.setColour (juce::Colour (0xffa6843d).withAlpha (0.75f));
    g.drawRoundedRectangle (sagBox, 5.0f, 1.0f);

    g.setColour (juce::Colour (0xfff5d78e));
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    g.drawText ("B+ SAG", sagBox.getX(), sagBox.getY() + 3.0f, sagBox.getWidth(), 13.0f, juce::Justification::centred);

    const int numSegs = 5;
    for (int s = 0; s < numSegs; ++s)
    {
        const float segW = 6.2f;
        const float segH = 24.0f;
        const float sx = sagBox.getX() + 6.5f + static_cast<float> (s) * 7.8f;
        const float sy = sagBox.getY() + 21.0f;
        const float thresh = (static_cast<float> (s) + 0.5f) / static_cast<float> (numSegs);
        const bool lit = (displaySag >= thresh);
        const juce::Colour litCol = (s >= 3) ? juce::Colour (0xffff6b2b) : juce::Colour (0xffffc642);
        g.setColour (lit ? litCol : juce::Colour (0xff3a2224));
        g.fillRoundedRectangle (sx, sy, segW, segH, 1.5f);
    }

    // Subtle vertical gold pinstripe separating indicator bay from main amp controls
    g.setColour (juce::Colour (0xffd4ae5c).withAlpha (0.35f));
    g.drawVerticalLine (94, voxPlate.getY() + 42.0f, voxPlate.getBottom() - 12.0f);

    // Subtle horizontal divider between 5 Chicken-Head Knobs & Bottom Toggle Strip
    g.setColour (juce::Colour (0xffd4ae5c).withAlpha (0.28f));
    g.drawHorizontalLine (221, 104.0f, voxPlate.getRight() - 14.0f);

    // 5 Vox Chicken-Head Knob Labels
    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.setColour (juce::Colour (0xfff6dfa8));
    g.drawText ("VOLUME", volKnob.getX() - 4, volKnob.getBottom() + 2, volKnob.getWidth() + 8, 16, juce::Justification::centred);

    g.setColour (isToneNoLoad ? juce::Colour (0xffffdf6e) : juce::Colour (0xfff6dfa8));
    g.drawText (isToneNoLoad ? "TONE (NO-LOAD)" : "TONE",
                toneKnob.getX() - 14, toneKnob.getBottom() + 2, toneKnob.getWidth() + 28, 16, juce::Justification::centred);

    g.setColour (isTremOn ? juce::Colour (0xffffd370) : juce::Colour (0xff9d7f78));
    g.drawText ("TREM SPD", tremSpeedKnob.getX() - 6, tremSpeedKnob.getBottom() + 2, tremSpeedKnob.getWidth() + 12, 16, juce::Justification::centred);
    g.drawText ("TREM DEP", tremDepthKnob.getX() - 6, tremDepthKnob.getBottom() + 2, tremDepthKnob.getWidth() + 12, 16, juce::Justification::centred);

    g.setColour (juce::Colour (0xfff6dfa8));
    g.drawText ("OUT LVL", outKnob.getX() - 4, outKnob.getBottom() + 2, outKnob.getWidth() + 8, 16, juce::Justification::centred);

    // 4 Chrome Mini-Toggles + Center Brilliance Label
    const juce::Colour goldInk (0xfff7e3b2);
    drawMiniToggle (g, inputToggleBounds,   "HI IN",   "LO -6dB", ! isHiInput, goldInk);
    drawMiniToggle (g, pentodeToggleBounds, "PENTODE", "TRIODE",  ! isPentode, goldInk);
    drawMiniToggle (g, rectToggleBounds,    "EZ80",    "SS RECT", ! isEZ80,    goldInk);
    drawMiniToggle (g, tremToggleBounds,    "TREM ON", "TREM OFF", ! isTremOn, isTremOn ? juce::Colour (0xffffd370) : goldInk);

    // Center Brilliance Header above FAT / NORM / CHIME buttons
    g.setColour (juce::Colour (0xfff5d78e));
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.drawText ("BRILLIANCE", 336, 226, 94, 14, juce::Justification::centred);

    // 4. Recessed Charcoal Split-Routed EQ Bay (7-Band GE-7 + 666 Hz Split Shelf, y = 326..668)
    const auto eqPanel = juce::Rectangle<float> (18.0f, 326.0f, w - 36.0f, 342.0f);
    g.setColour (juce::Colour (0xff1a1c20));
    g.fillRoundedRectangle (eqPanel, 8.0f);
    g.setColour (juce::Colour (0xff48443d));
    g.drawRoundedRectangle (eqPanel, 8.0f, 1.5f);

    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.setColour (ge7Route == BarloAC4EF86AudioProcessor::kRouteOff ? juce::Colour (0xff656a73) : juce::Colour (0xfff4f1e6));
    g.drawText ("7-BAND GYRATOR GE-7", 30, 338, 175, 22, juce::Justification::centredLeft);

    const int eqDivX = 500;
    g.setColour (juce::Colour (0xff4c515c));
    g.drawVerticalLine (eqDivX, eqPanel.getY() + 12.0f, eqPanel.getBottom() - 12.0f);

    g.setColour (shelfRoute == BarloAC4EF86AudioProcessor::kRouteOff ? juce::Colour (0xff656a73) : juce::Colour (0xffffb84d));
    g.drawText ("666 Hz SHELF", eqDivX + 12, 338, 108, 22, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xff2e3239));
    g.drawHorizontalLine (396, eqPanel.getX() + 12.0f, eqPanel.getRight() - 12.0f);

    // Pixel-exact dB Grid for all EQ faders (+15 .. -15 dB)
    const float gridTop    = static_cast<float> (bandSliders[0].getY() + AC4EF86LookAndFeel::kThumbRadius);
    const float gridBottom = static_cast<float> (bandSliders[0].getBottom() - AC4EF86LookAndFeel::kThumbRadius);
    const float scaleLeft  = 58.0f;
    const float scaleRight = eqPanel.getRight() - 14.0f;

    const std::array<int, 7> dbMarks = { 15, 10, 5, 0, -5, -10, -15 };
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));

    for (size_t i = 0; i < dbMarks.size(); ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (dbMarks.size() - 1);
        const float yPos = gridTop + frac * (gridBottom - gridTop);
        const bool isZero = (dbMarks[i] == 0);

        g.setColour (isZero ? juce::Colour (0xff838995) : juce::Colour (0xff2f333b));
        g.drawHorizontalLine (static_cast<int> (std::round (yPos)), scaleLeft, scaleRight);

        g.setColour (isZero ? juce::Colour (0xfff4f1e6) : juce::Colour (0xff9da3ae));
        const juce::String txt = (dbMarks[i] > 0 ? "+" : "") + juce::String (dbMarks[i]);
        g.drawText (txt, 22, static_cast<int> (std::round (yPos)) - 7, 30, 14, juce::Justification::centredRight);
    }

    const int ge7LvlDivX = bandSliders[6].getRight() + 9;
    g.setColour (juce::Colour (0xff3a3e47));
    g.drawVerticalLine (ge7LvlDivX, 408.0f, 646.0f);

    const int labelY = bandSliders[0].getBottom() + 10;
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));

    const float ge7LblAlpha = (ge7Route == BarloAC4EF86AudioProcessor::kRouteOff) ? 0.35f : 1.0f;
    g.setColour (juce::Colour (0xfff4f1e6).withAlpha (ge7LblAlpha));
    for (int i = 0; i < BarloAC4EF86AudioProcessor::kNumBands; ++i)
    {
        const auto& s = bandSliders[static_cast<size_t> (i)];
        g.drawText (BarloAC4EF86AudioProcessor::kBandLabels[static_cast<size_t> (i)],
                    s.getX() - 4, labelY, s.getWidth() + 8, 20, juce::Justification::centred);
    }
    g.setColour (juce::Colour (0xff56ccff).withAlpha (ge7LblAlpha));
    g.drawText ("LVL", ge7LevelSlider.getX() - 4, labelY, ge7LevelSlider.getWidth() + 8, 20, juce::Justification::centred);

    const float shLblAlpha = (shelfRoute == BarloAC4EF86AudioProcessor::kRouteOff) ? 0.35f : 1.0f;
    g.setColour (juce::Colour (0xffffb84d).withAlpha (shLblAlpha));
    g.drawText ("<666", shelfLowSlider.getX() - 4, labelY, shelfLowSlider.getWidth() + 8, 20, juce::Justification::centred);
    g.drawText ("666>", shelfHighSlider.getX() - 4, labelY, shelfHighSlider.getWidth() + 8, 20, juce::Justification::centred);

    // 5. Dynamic Live Signal Flow Footer Bar (y = 678..704)
    const auto flowBar = juce::Rectangle<float> (18.0f, 678.0f, w - 36.0f, 26.0f);
    g.setColour (juce::Colour (0xff151211).withAlpha (0.95f));
    g.fillRoundedRectangle (flowBar, 6.0f);
    g.setColour (juce::Colour (0xff8a6d36));
    g.drawRoundedRectangle (flowBar, 6.0f, 1.0f);

    juce::String flowStr = "SIGNAL FLOW:   IN";
    if (ge7Route == BarloAC4EF86AudioProcessor::kRoutePre)    flowStr += "  ->  [GE-7 PRE]";
    if (shelfRoute == BarloAC4EF86AudioProcessor::kRoutePre)  flowStr += "  ->  [666 PRE]";
    flowStr += isToneNoLoad ? "  ->  [AC4 EF86 NO-LOAD" : "  ->  [AC4 EF86 HEAD";
    flowStr += isTremOn ? " + BIAS TREM]" : "]";
    if (ge7Route == BarloAC4EF86AudioProcessor::kRoutePost)   flowStr += "  ->  [GE-7 POST]";
    if (shelfRoute == BarloAC4EF86AudioProcessor::kRoutePost) flowStr += "  ->  [666 POST]";
    flowStr += "  ->  OUT (TO CAB / IR)";

    g.setColour (isActive ? juce::Colour (0xfff6dfa8) : juce::Colour (0xff888074));
    g.setFont (juce::Font (juce::FontOptions (10.8f, juce::Font::bold)));
    g.drawText (isActive ? flowStr : "TRUE BYPASS  (CLICK ACTIVE TO ENGAGE)",
                flowBar.toNearestInt(), juce::Justification::centred);
}

void BarloAC4EF86AudioProcessorEditor::resized()
{
    // Top bar controls (y = 24, height = 24)
    os2xBtn.setBounds   (358, 24, 34, 24);
    os4xBtn.setBounds   (394, 24, 34, 24);
    os8xBtn.setBounds   (430, 24, 34, 24);
    autoHqBtn.setBounds (472, 24, 128, 24);
    powerBtn.setBounds  (608, 24, 62, 24);

    // 5 Vox Chicken-Head Knobs evenly spaced across x = 104..670 (step = 114 px, size = 84 px)
    const int knobSize = 84;
    const int knobY = 116;
    volKnob.setBounds       (112, knobY, knobSize, knobSize);
    toneKnob.setBounds      (226, knobY, knobSize, knobSize);
    tremSpeedKnob.setBounds (340, knobY, knobSize, knobSize);
    tremDepthKnob.setBounds (454, knobY, knobSize, knobSize);
    outKnob.setBounds       (568, knobY, knobSize, knobSize);

    // Bottom Toggle Strip aligned under the 5 knob columns (y = 228..304)
    const int togY = 228;
    const int togW = 92;
    const int togH = 76;
    inputToggleBounds   = juce::Rectangle<int> (108, togY, togW, togH);
    pentodeToggleBounds = juce::Rectangle<int> (222, togY, togW, togH);
    rectToggleBounds    = juce::Rectangle<int> (450, togY, togW, togH);
    tremToggleBounds    = juce::Rectangle<int> (564, togY, togW, togH);

    // Center Column: 3-Way EF86 Brilliance Selector Buttons stacked neatly (FAT / NORM / CHIME)
    brillFatBtn.setBounds   (342, 242, 82, 18);
    brillNormBtn.setBounds  (342, 263, 82, 18);
    brillChimeBtn.setBounds (342, 284, 82, 18);

    // Symmetric EQ Header & Routing Bars (y = 338 FLAT, y = 364 PRE/POST/OFF)
    ge7FlatBtn.setBounds   (434, 338, 52, 22);
    ge7PreBtn.setBounds    (62,  364, 56, 22);
    ge7PostBtn.setBounds   (122, 364, 60, 22);
    ge7OffBtn.setBounds    (186, 364, 52, 22);

    shelfFlatBtn.setBounds (622, 338, 48, 22);
    shelfPreBtn.setBounds  (512, 364, 48, 22);
    shelfPostBtn.setBounds (564, 364, 54, 22);
    shelfOffBtn.setBounds  (622, 364, 48, 22);

    // EQ Faders: height = 204 px, kThumbRadius = 12 -> exact 180 px travel (30 px per 5 dB)
    const int faderY = 416;
    const int faderH = 204;
    const int bandW  = 50;
    const int startX = 62;

    for (int i = 0; i < BarloAC4EF86AudioProcessor::kNumBands; ++i)
        bandSliders[static_cast<size_t> (i)].setBounds (startX + i * bandW, faderY, bandW, faderH);

    ge7LevelSlider.setBounds (startX + BarloAC4EF86AudioProcessor::kNumBands * bandW + 20, faderY, 52, faderH);

    shelfLowSlider.setBounds  (526, faderY, 58, faderH);
    shelfHighSlider.setBounds (598, faderY, 58, faderH);
}
