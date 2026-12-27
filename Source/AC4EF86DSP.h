#pragma once

#include <array>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo AC4 EF86 Custom v1.0 - Algorithmic 1961 Vox AC4 Tube Amp Head + Bias Tremolo + Split-Routed GE-7 & 666 Hz Shelf
 *
 * Pure white-box algorithmic modeling (NO cabinet IR - designed to feed GENOME / external Celestion IRs):
 *   1. Input Stage: HI (0 dB, 18 kHz) / LO (-6 dB, 13.5 kHz warmer loading for humbuckers & P90s).
 *   2. Mullard EF86 Preamp Stage (PENTODE / TRIODE + 3-Way BRILLIANCE FAT / NORM / CHIME):
 *        - Authentic high-headroom 250V B+ EF86 pentode transfer curve: crystalline chime at low
 *          Volume (1-3), huge single-stage voltage gain slamming the EL84 from Vol 5-12, and
 *          velvety pentode compression when pushed hard by hot pickups or Pre GE-7 boost.
 *        - 3-way Brilliance coupling capacitor selector: FAT (38 Hz), NORM (85 Hz, authentic AC4),
 *          CHIME (165 Hz + crisp British upper-mid presence).
 *   3. Interactive AC4 Volume (1-12, with low-volume Vox bright cap) & Passive Tone (1-12):
 *        - Sweeping Tone 11.5->12.0 smoothly lifts the passive tone load (No-Load Direct Bypass),
 *          recovering ~3 dB interstage push & raw EF86 upper-mid bite for effortless singing sustain.
 *   4. Single-Ended Class-A Mullard EL84 Power Stage (Zero NFB):
 *        - Authentic 1961 ECC83 Bias-Modulated Tremolo acting directly on the EL84 grid bias &
 *          transconductance: lush ~10 dB pulse on cleans, while hard pick attacks punch right
 *          through on driven tones and tremolo blooms behind decaying notes.
 *        - EZ80 tube rectifier (springy British sag: ~12ms attack / ~85ms snap-back, up to ~22%)
 *          vs SS RECT (tight, rock-solid rail).
 *        - Vox Output Transformer (tighter <140 Hz iron saturation, airy ~11.5 kHz top-end) +
 *          subtle electrical Celestion voice-coil impedance interaction (~95 Hz bump + 3.2 kHz
 *          inductive presence, NOT a cab IR).
 *   5. Independent Split-Routed EQ Blocks:
 *        - 7-Band ZDF Parallel Gyrator GE-7 (PRE / POST / OFF)
 *        - 666 Hz Complementary Butterworth Split Shelf <666 / 666> (PRE / POST / OFF)
 */

class AC4OnePoleF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLP (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (fc, fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float y = v + z;
        z = y + v;
        return y;
    }

    inline float processHP (float x, float fc, float fs) noexcept
    {
        return x - processLP (x, fc, fs);
    }

private:
    float z = 0.0f;
};

class AC4FirstOrderShelfF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processHighShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (fc / sqG, fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return lp + G * (x - lp);
    }

private:
    float z = 0.0f;
};

namespace AC4Math
{
// Mullard EF86 pentode transfer curve: crisper screen-grid knee with velvety upper-mid harmonics
static inline float pentodeSat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / cPos);

    const float un = u / cNeg;
    const float absUn = std::abs (un);
    return cNeg * (un / std::pow (1.0f + std::pow (absUn, 2.30f), 1.0f / 2.30f));
}

// Single-Ended Class-A Mullard EL84 power pentode curve: punchy British 'kerrang' + rich even harmonics
static inline float el84Sat (float u, float cPos, float cNeg) noexcept
{
    if (u >= 0.0f)
        return cPos * std::tanh (u / cPos);

    const float un = u / cNeg;
    return cNeg * (un / std::sqrt (1.0f + 0.85f * un * un));
}
} // namespace AC4Math

class MullardEF86Stage
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        atkCoeff = 1.0f - std::exp (-1.0f / (0.007f * fs));
        relCoeff = 1.0f - std::exp (-1.0f / (0.065f * fs));
        reset();
    }

    void reset() noexcept
    {
        biasEnv = 0.0f;
        couplingHp.reset();
        millerLp.reset();
        chimeShelf.reset();
    }

    // brillianceMode: 0 = FAT (38 Hz), 1 = NORM (85 Hz, authentic AC4), 2 = CHIME (165 Hz)
    inline float process (float x, bool isPentode, int brillianceMode) noexcept
    {
        const float gThresh = isPentode ? 0.72f : 0.90f;
        float xGrid = x;
        float gCur = 0.0f;
        if (x > gThresh)
        {
            const float over = x - gThresh;
            xGrid = gThresh + 0.55f * (over / (1.0f + over / 0.55f));
            gCur = over;
        }

        const float coeff = (gCur > biasEnv) ? atkCoeff : relCoeff;
        biasEnv += coeff * (gCur - biasEnv);
        const float biasShift = (isPentode ? 0.28f : 0.16f) * std::tanh (biasEnv * 1.2f);

        // Huge single-stage EF86 pentode voltage gain (vs open, high-headroom triode wiring)
        const float gain = isPentode ? 5.05f : 2.65f;
        const float u = (xGrid - biasShift) * gain;

        // Wide 250V B+ linear plate swing -> sparkling clean Strat at Vol 1-3, velvety grind when pushed
        const float cPos = isPentode ? 2.15f : 2.45f;
        const float cNeg = isPentode ? 2.85f : 2.95f;
        float y = -AC4Math::pentodeSat (u, cPos, cNeg);

        const float hpFc = (brillianceMode == 0) ? 38.0f : ((brillianceMode == 1) ? 85.0f : 165.0f);
        y = couplingHp.processHP (y, hpFc, fs);

        // Ultra-low EF86 Miller capacitance preserves airy chime
        y = millerLp.processLP (y, isPentode ? 14800.0f : 12200.0f, fs);

        // Signature Vox EF86 upper-mid sparkle contour
        const float chimeDb = (brillianceMode == 0) ? 0.8f : ((brillianceMode == 1) ? 1.8f : 3.2f);
        y = chimeShelf.processHighShelf (y, 2100.0f, chimeDb, fs);
        return y;
    }

private:
    float fs = 88200.0f;
    float atkCoeff = 0.001f;
    float relCoeff = 0.0001f;
    float biasEnv = 0.0f;

    AC4OnePoleF couplingHp;
    AC4OnePoleF millerLp;
    AC4FirstOrderShelfF chimeShelf;
};

class MullardEL84PowerStage
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        // EZ80 springy British rectifier sag (~12ms attack, ~85ms quick snap-back)
        sagAtkCoeff  = 1.0f - std::exp (-1.0f / (0.012f * fs));
        sagRelCoeff  = 1.0f - std::exp (-1.0f / (0.085f * fs));
        biasAtkCoeff = 1.0f - std::exp (-1.0f / (0.010f * fs));
        biasRelCoeff = 1.0f - std::exp (-1.0f / (0.080f * fs));
        reset();
    }

    void reset() noexcept
    {
        sagEnv = 0.0f;
        biasEnv = 0.0f;
        lastSagFraction = 0.0f;
        dcHp.reset();
        otBassLp.reset();
        otTopLp.reset();
        spkResLp1.reset();
        spkResLp2.reset();
        voxPresence.reset();
    }

    inline float process (float x,
                          bool isEZ80Rectifier,
                          float tremActiveAmt,
                          float tremLfoM1P1) noexcept
    {
        // High-transconductance EL84 driven hard by EF86 (calibrated to match/exceed 5E2 v1.1 sustain!)
        constexpr float kDriveScale = 7.60f;
        const float uRaw = x * kDriveScale;

        // Authentic 1961 AC4 ECC83 Bias-Modulated Tremolo inside EL84 stage:
        // Modulates grid bias & effective gm so clean chords throb deeply (~10 dB),
        // while hard pick attacks on driven tones punch right through & tremolo blooms on decay!
        float tremGmScale    = 1.0f;
        float tremBiasOffset = 0.0f;
        float tremCeilScale  = 1.0f;

        if (tremActiveAmt > 0.0005f)
        {
            const float pinch = 0.5f * (1.0f - tremLfoM1P1) * tremActiveAmt;
            tremGmScale    = 1.0f - 0.78f * pinch;
            tremBiasOffset = 0.36f * pinch;
            tremCeilScale  = 1.0f - 0.32f * pinch;
        }

        const float uScaled = uRaw * tremGmScale;

        // Positive EL84 grid conduction
        float uGrid = uScaled;
        float gCur = 0.0f;
        if (uScaled > 0.50f)
        {
            const float over = uScaled - 0.50f;
            uGrid = 0.50f + 0.62f * (over / (1.0f + over / 0.62f));
            gCur = over;
        }

        const float bCoeff = (gCur > biasEnv) ? biasAtkCoeff : biasRelCoeff;
        biasEnv += bCoeff * (gCur - biasEnv);
        // Asymmetric EL84 operating point shift keeps Class-A 2nd harmonics gloriously alive at Vol 12!
        const float uBiased = uGrid - 0.32f * std::tanh (biasEnv * 1.1f) - tremBiasOffset;

        // EZ80 tube rectifier vs stiff SS rectifier B+ power-supply sag
        const float curDraw = std::max (0.0f, std::abs (uScaled) - 0.35f);
        const float sCoeff = (curDraw > sagEnv) ? sagAtkCoeff : sagRelCoeff;
        sagEnv += sCoeff * (curDraw - sagEnv);

        const float sagDepth = isEZ80Rectifier ? 0.095f : 0.014f;
        const float bPlus = 1.0f / (1.0f + sagDepth * std::min (sagEnv, 3.0f));
        lastSagFraction = 1.0f - bPlus;

        // Single-Ended Class-A Mullard EL84 asymmetric saturation (inverting plate restores non-inverted polarity!)
        const float effCeil = bPlus * tremCeilScale;
        float y = -AC4Math::el84Sat (uBiased, 0.70f * effCeil, 1.50f * effCeil);

        // Remove asymmetric DC & slow tremolo bias DC shift cleanly (zero sub-bass thump)
        y = dcHp.processHP (y, 48.0f, fs);

        // Vox Output Transformer: tighter low-end iron core (<140 Hz) + airy British top-end (~11.5 kHz)
        const float lowFlux = otBassLp.processLP (y, 140.0f, fs);
        const float highPart = y - lowFlux;
        const float satLow = 0.80f * std::tanh (lowFlux / 0.80f);
        float yOt = satLow + highPart;
        yOt = otTopLp.processLP (yOt, 11500.0f, fs);

        // Subtle Celestion Alnico/Greenback voice-coil reactive load interaction (~95 Hz + 3.2 kHz, NOT a cab IR)
        const float resLp = spkResLp1.processLP (yOt, 120.0f, fs);
        const float resBp = resLp - spkResLp2.processLP (resLp, 72.0f, fs);
        float yOut = yOt + 0.14f * resBp;
        yOut = voxPresence.processHighShelf (yOut, 3200.0f, 1.4f, fs);

        return yOut;
    }

    inline float getLastSagFraction() const noexcept { return lastSagFraction; }

private:
    float fs = 88200.0f;
    float sagAtkCoeff  = 0.001f;
    float sagRelCoeff  = 0.0001f;
    float biasAtkCoeff = 0.001f;
    float biasRelCoeff = 0.0001f;
    float sagEnv = 0.0f;
    float biasEnv = 0.0f;
    float lastSagFraction = 0.0f;

    AC4OnePoleF dcHp;
    AC4OnePoleF otBassLp;
    AC4OnePoleF otTopLp;
    AC4OnePoleF spkResLp1;
    AC4OnePoleF spkResLp2;
    AC4FirstOrderShelfF voxPresence;
};

class VoxAC4AmpChannel
{
public:
    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        ef86.prepare (sampleRate);
        el84.prepare (sampleRate);
        reset();
    }

    void reset() noexcept
    {
        inHp.reset();
        inLp.reset();
        brightHp.reset();
        toneLp.reset();
        noLoadBiteShelf.reset();
        ef86.reset();
        el84.reset();
    }

    inline float processSample (float input,
                                float vol01,
                                float tone01,
                                bool isHiInput,
                                bool isPentode,
                                int brillianceMode,
                                bool isEZ80Rectifier,
                                float tremActiveAmt,
                                float tremLfoM1P1) noexcept
    {
        // Calibrated to vintage single-coil Strat DI (HI) & humbuckers/P90s (LO -6dB)
        const float inPad = isHiInput ? 1.0f : 0.50f;
        float x = input * 1.95f * inPad;
        x = inHp.processHP (x, 28.0f, fs);
        x = inLp.processLP (x, isHiInput ? 18000.0f : 13500.0f, fs);

        // Mullard EF86 Preamp Stage (inverting)
        const float y1 = ef86.process (x, isPentode, brillianceMode);

        // Authentic AC4 Volume taper + low-volume Vox bright-cap sparkle
        const float volGain = 0.013f + std::pow (vol01, 2.90f) * 3.45f;
        float yVol = y1 * volGain;
        const float bleedAmt = (1.0f - vol01) * 0.09f;
        yVol += bleedAmt * brightHp.processHP (y1, 2800.0f, fs);

        // AC4 Passive Tone (1.0..11.5) with smooth No-Load Direct Bypass (11.5..12.0)
        const float toneVal = 1.0f + tone01 * 11.0f;
        const float noLoadMix = std::clamp ((toneVal - 11.5f) * 2.0f, 0.0f, 1.0f);

        const float toneFc = 680.0f * std::pow (18.0f, std::min (tone01, 0.96f));
        float yToneNorm = toneLp.processLP (yVol, toneFc, fs) * 0.72f;
        if (tone01 > 0.5f)
            yToneNorm *= (1.0f + 0.15f * (tone01 - 0.5f));

        // Always keep noLoadBiteShelf warm for clickless sweep into 12.0
        const float yNoLoad = noLoadBiteShelf.processHighShelf (yVol, 1600.0f, 2.0f, fs) * 1.24f;
        const float yTone = yToneNorm * (1.0f - noLoadMix) + yNoLoad * noLoadMix;

        // Single-Ended Class-A Mullard EL84 + Bias Tremolo + EZ80/SS + Vox OT (inverting -> overall non-inverted)
        const float yPwr = el84.process (yTone, isEZ80Rectifier, tremActiveAmt, tremLfoM1P1);

        // Calibrated nominal head output level (feeds GENOME / Celestion IRs cleanly at 0 dB OUT)
        return yPwr * 0.42f;
    }

    inline float getLastSagFraction() const noexcept { return el84.getLastSagFraction(); }

private:
    float fs = 88200.0f;
    AC4OnePoleF inHp;
    AC4OnePoleF inLp;
    AC4OnePoleF brightHp;
    AC4OnePoleF toneLp;
    AC4FirstOrderShelfF noLoadBiteShelf;
    MullardEF86Stage ef86;
    MullardEL84PowerStage el84;
};

class AC4GyratorGE7Block
{
public:
    static constexpr int kNumBands = 7;
    static constexpr std::array<float, kNumBands> kBandFreqs = {
        100.0f, 200.0f, 400.0f, 800.0f, 1600.0f, 3200.0f, 6400.0f
    };

    void prepare (double sampleRate) noexcept
    {
        fs = std::max (sampleRate, 8000.0);
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float kBaseQ = 2.20f;

        for (int i = 0; i < kNumBands; ++i)
        {
            const float fc = std::min (kBandFreqs[static_cast<size_t> (i)],
                                       static_cast<float> (fs * 0.45));
            const float g = std::tan (kPi * fc / static_cast<float> (fs));
            const float k = 1.0f / kBaseQ;
            const float a1Val = 1.0f / (1.0f + g * (g + k));
            const float a2Val = g * a1Val;
            const float a3Val = g * a2Val;

            kDamp[static_cast<size_t> (i)] = k;
            a1[static_cast<size_t> (i)] = a1Val;
            a2[static_cast<size_t> (i)] = a2Val;
            a3[static_cast<size_t> (i)] = a3Val;
            gInst[static_cast<size_t> (i)] = k * a2Val;
        }
        reset();
    }

    void reset() noexcept
    {
        ic1Pos.fill (0.0f);
        ic2Pos.fill (0.0f);
        ic1Neg.fill (0.0f);
        ic2Neg.fill (0.0f);
    }

    inline float processSample (float x,
                                const std::array<float, kNumBands>& wPos,
                                const std::array<float, kNumBands>& wNeg,
                                float levelGain) noexcept
    {
        float num = x;
        float denom = 1.0f;

        for (int i = 0; i < kNumBands; ++i)
        {
            const auto idx = static_cast<size_t> (i);
            const float wp = wPos[idx];
            const float wn = wNeg[idx];

            if (wp > 1.0e-6f)
            {
                const float sPos = kDamp[idx] * (a1[idx] * ic1Pos[idx] - a2[idx] * ic2Pos[idx]);
                num += wp * (gInst[idx] * x + sPos);
            }

            if (wn > 1.0e-6f)
            {
                const float sNeg = kDamp[idx] * (a1[idx] * ic1Neg[idx] - a2[idx] * ic2Neg[idx]);
                num -= wn * sNeg;
                denom += wn * gInst[idx];
            }
        }

        const float y = num / denom;

        for (int i = 0; i < kNumBands; ++i)
        {
            const auto idx = static_cast<size_t> (i);

            const float v3p = x - ic2Pos[idx];
            const float v1p = a1[idx] * ic1Pos[idx] + a2[idx] * v3p;
            const float v2p = ic2Pos[idx] + a2[idx] * ic1Pos[idx] + a3[idx] * v3p;
            ic1Pos[idx] = 2.0f * v1p - ic1Pos[idx];
            ic2Pos[idx] = 2.0f * v2p - ic2Pos[idx];

            const float v3n = y - ic2Neg[idx];
            const float v1n = a1[idx] * ic1Neg[idx] + a2[idx] * v3n;
            const float v2n = ic2Neg[idx] + a2[idx] * ic1Neg[idx] + a3[idx] * v3n;
            ic1Neg[idx] = 2.0f * v1n - ic1Neg[idx];
            ic2Neg[idx] = 2.0f * v2n - ic2Neg[idx];
        }

        float out = y * levelGain;
        constexpr float kCeiling = 3.8f;
        return kCeiling * std::tanh (out / kCeiling);
    }

private:
    double fs = 88200.0;
    std::array<float, kNumBands> kDamp {};
    std::array<float, kNumBands> a1 {};
    std::array<float, kNumBands> a2 {};
    std::array<float, kNumBands> a3 {};
    std::array<float, kNumBands> gInst {};
    std::array<float, kNumBands> ic1Pos {};
    std::array<float, kNumBands> ic2Pos {};
    std::array<float, kNumBands> ic1Neg {};
    std::array<float, kNumBands> ic2Neg {};
};

class AC4SplitShelf666Block
{
public:
    static constexpr double kPivotHz = 666.0;

    void prepare (double sampleRate) noexcept
    {
        constexpr double kPi = 3.14159265358979323846;
        const double clampedFs = std::max (sampleRate, 8000.0);
        const double clampedFc = std::min (kPivotHz, clampedFs * 0.45);
        g0 = std::tan (kPi * clampedFc / clampedFs);
        reset();
    }

    void reset() noexcept
    {
        loIc1 = 0.0; loIc2 = 0.0;
        hiIc1 = 0.0; hiIc2 = 0.0;
    }

    inline float processSample (float xIn, float lowDb, float highDb) noexcept
    {
        constexpr double k = 1.4142135623730950488; // Butterworth Q = 1/sqrt(2)

        double y = static_cast<double> (xIn);
        {
            const double A = std::pow (10.0, static_cast<double> (lowDb) * 0.025);
            const double g = g0 / std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - loIc2;
            const double v1 = a1 * loIc1 + a2 * v3;
            const double v2 = loIc2 + a2 * loIc1 + a3 * v3;
            loIc1 = 2.0 * v1 - loIc1;
            loIc2 = 2.0 * v2 - loIc2;
            y = y + k * (A - 1.0) * v1 + (A * A - 1.0) * v2;
        }
        {
            const double A = std::pow (10.0, static_cast<double> (highDb) * 0.025);
            const double g = g0 * std::sqrt (A);
            const double a1 = 1.0 / (1.0 + g * (g + k));
            const double a2 = g * a1;
            const double a3 = g * a2;
            const double v3 = y - hiIc2;
            const double v1 = a1 * hiIc1 + a2 * v3;
            const double v2 = hiIc2 + a2 * hiIc1 + a3 * v3;
            hiIc1 = 2.0 * v1 - hiIc1;
            hiIc2 = 2.0 * v2 - hiIc2;
            y = (A * A) * y + k * (1.0 - A) * A * v1 + (1.0 - A * A) * v2;
        }

        return static_cast<float> (y);
    }

private:
    double g0 = 0.02;
    double loIc1 = 0.0, loIc2 = 0.0;
    double hiIc1 = 0.0, hiIc2 = 0.0;
};

struct AC4ChannelEngine
{
    VoxAC4AmpChannel amp;
    AC4GyratorGE7Block ge7;
    AC4SplitShelf666Block shelf666;

    void prepare (double sampleRate) noexcept
    {
        amp.prepare (sampleRate);
        ge7.prepare (sampleRate);
        shelf666.prepare (sampleRate);
    }

    void reset() noexcept
    {
        amp.reset();
        ge7.reset();
        shelf666.reset();
    }
};
