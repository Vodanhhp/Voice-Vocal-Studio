#pragma once

#include <JuceHeader.h>
#include <memory>
#include <vector>
#include <array>
#include <atomic>
#include <algorithm>
#include <cmath>

class StudioKnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider& slider) override;
};

class StudioToggleLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                          bool shouldDrawButtonAsHighlighted,
                          bool shouldDrawButtonAsDown) override;
};

class StudioButtonLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                              const juce::Colour& backgroundColour,
                              bool shouldDrawButtonAsHighlighted,
                              bool shouldDrawButtonAsDown) override;
    void drawButtonText(juce::Graphics& g, juce::TextButton& button,
                        bool shouldDrawButtonAsHighlighted,
                        bool shouldDrawButtonAsDown) override;
};

class StudioComboBoxLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                      int buttonX, int buttonY, int buttonW, int buttonH,
                      juce::ComboBox& box) override;
    juce::Font getComboBoxFont(juce::ComboBox&) override;
};

class MainComponent : public juce::AudioAppComponent, private juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics&) override;
    void resized() override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;
    void timerCallback() override;

private:
    struct BiquadFilter
    {
        float b0 { 1.0f }, b1 { 0.0f }, b2 { 0.0f };
        float a1 { 0.0f }, a2 { 0.0f };
        float z1 { 0.0f }, z2 { 0.0f };

        void setCoefficients(float newB0, float newB1, float newB2,
                             float newA1, float newA2) noexcept
        {
            b0 = newB0; b1 = newB1; b2 = newB2;
            a1 = newA1; a2 = newA2;
        }

        float process(float input) noexcept
        {
            const float output = b0 * input + z1;
            z1 = b1 * input - a1 * output + z2;
            z2 = b2 * input - a2 * output;
            return output;
        }

        void reset() noexcept { z1 = z2 = 0.0f; }
    };

    struct PitchShifter
    {
        static constexpr int bufferSize = 8192;
        std::array<float, bufferSize> delayLine {};
        int writePosition { 0 };
        float phase { 0.0f };
        float currentRatio { 1.0f };
        float wetMix { 0.0f };
        float cachedSampleRate { 0.0f };
        float cachedSmoothingMs { -1.0f };
        float ratioCoefficient { 0.0f };
        float mixCoefficient { 0.0f };

        void reset() noexcept
        {
            delayLine.fill(0.0f);
            writePosition = 0;
            phase = 0.0f;
            currentRatio = 1.0f;
            wetMix = 0.0f;
            cachedSampleRate = 0.0f;
            cachedSmoothingMs = -1.0f;
            ratioCoefficient = 0.0f;
            mixCoefficient = 0.0f;
        }

        float readDelay(float delaySamples) const noexcept
        {
            float position = (float)writePosition - delaySamples;
            while (position < 0.0f)
                position += (float)bufferSize;
            while (position >= (float)bufferSize)
                position -= (float)bufferSize;

            const int indexA = (int)position;
            const int indexB = (indexA + 1) % bufferSize;
            const float fraction = position - (float)indexA;
            const float a = delayLine[(size_t)indexA];
            const float b = delayLine[(size_t)indexB];
            return a + (b - a) * fraction;
        }

        float process(float input, float targetRatio, float sampleRate,
                      float smoothingMs, bool enabled) noexcept
        {
            delayLine[(size_t)writePosition] = input;

            const float safeRate = juce::jmax(8000.0f, sampleRate);
            targetRatio = juce::jlimit(0.943874f, 1.059463f, targetRatio);
            if (std::abs(cachedSampleRate - safeRate) > 0.5f
                || std::abs(cachedSmoothingMs - smoothingMs) > 0.01f)
            {
                const float smoothingSeconds = juce::jlimit(0.010f, 0.150f,
                                                            smoothingMs * 0.001f);
                ratioCoefficient = std::exp(-1.0f / (safeRate * smoothingSeconds));
                mixCoefficient = std::exp(-1.0f / (safeRate * 0.010f));
                cachedSampleRate = safeRate;
                cachedSmoothingMs = smoothingMs;
            }

            currentRatio = ratioCoefficient * currentRatio
                         + (1.0f - ratioCoefficient) * targetRatio;

            const float minimumDelay = safeRate * 0.003f;
            const float maximumDelay = safeRate * 0.018f;
            const float delayRange = maximumDelay - minimumDelay;
            const bool shiftingUp = currentRatio >= 1.0f;
            const float phaseIncrement = std::abs(1.0f - currentRatio) / delayRange;

            float phaseA = phase;
            float phaseB = phase + 0.5f;
            if (phaseB >= 1.0f)
                phaseB -= 1.0f;

            const float delayA = shiftingUp
                ? maximumDelay - phaseA * delayRange
                : minimumDelay + phaseA * delayRange;
            const float delayB = shiftingUp
                ? maximumDelay - phaseB * delayRange
                : minimumDelay + phaseB * delayRange;

            const float windowA = std::sin(juce::MathConstants<float>::pi * phaseA);
            const float windowB = std::sin(juce::MathConstants<float>::pi * phaseB);
            const float weightA = windowA * windowA;
            const float weightB = windowB * windowB;
            const float shifted = readDelay(delayA) * weightA
                                + readDelay(delayB) * weightB;

            phase += phaseIncrement;
            if (phase >= 1.0f)
                phase -= std::floor(phase);

            const float targetMix = enabled ? 1.0f : 0.0f;
            wetMix = mixCoefficient * wetMix + (1.0f - mixCoefficient) * targetMix;
            const float output = input * (1.0f - wetMix) + shifted * wetMix;

            writePosition = (writePosition + 1) % bufferSize;
            return output;
        }
    };

    struct YinPitchDetector
    {
        static constexpr int analysisSize = 1024;
        std::array<float, analysisSize> frame {};
        std::array<float, analysisSize / 2 + 1> difference {};
        std::array<float, analysisSize / 2 + 1> cumulativeMeanDifference {};

        void reset() noexcept
        {
            frame.fill(0.0f);
            difference.fill(0.0f);
            cumulativeMeanDifference.fill(1.0f);
        }

        // YIN F0 estimation. The 2048-sample input window is averaged in pairs
        // to reduce cost while retaining enough periods for low vocal notes.
        float estimate(const std::array<float, 2048>& ring,
                       int writePosition, float sampleRate,
                       float& confidence) noexcept
        {
            confidence = 0.0f;
            const float halfRate = sampleRate * 0.5f;
            if (halfRate < 4000.0f)
                return 0.0f;

            float mean = 0.0f;
            for (int i = 0; i < analysisSize; ++i)
            {
                const int source = (writePosition + i * 2) % 2048;
                const int next = (source + 1) % 2048;
                frame[(size_t)i] = 0.5f * (ring[(size_t)source] + ring[(size_t)next]);
                mean += frame[(size_t)i];
            }
            mean /= (float)analysisSize;

            float energy = 0.0f;
            for (auto& sample : frame)
            {
                sample -= mean;
                energy += sample * sample;
            }

            const float rms = std::sqrt(energy / (float)analysisSize);
            if (rms < 0.0012f)
                return 0.0f;

            const int minTau = juce::jmax(2, (int)(halfRate / 1000.0f));
            const int maxTau = juce::jmin(analysisSize / 2 - 1,
                                          (int)(halfRate / 65.0f));
            if (maxTau <= minTau + 2)
                return 0.0f;

            difference.fill(0.0f);
            cumulativeMeanDifference.fill(1.0f);
            double runningDifference = 0.0;

            for (int tau = 1; tau <= maxTau; ++tau)
            {
                double sum = 0.0;
                const int limit = analysisSize - tau;
                for (int i = 0; i < limit; ++i)
                {
                    const float delta = frame[(size_t)i] - frame[(size_t)(i + tau)];
                    sum += (double)delta * (double)delta;
                }

                difference[(size_t)tau] = (float)sum;
                runningDifference += sum;
                if (runningDifference > 1.0e-12)
                    cumulativeMeanDifference[(size_t)tau]
                        = (float)((double)sum * (double)tau / runningDifference);
            }

            int bestTau = 0;
            constexpr float yinThreshold = 0.20f;
            for (int tau = minTau; tau <= maxTau; ++tau)
            {
                if (cumulativeMeanDifference[(size_t)tau] < yinThreshold)
                {
                    bestTau = tau;
                    while (bestTau < maxTau
                           && cumulativeMeanDifference[(size_t)(bestTau + 1)]
                              < cumulativeMeanDifference[(size_t)bestTau])
                        ++bestTau;
                    break;
                }
            }

            // If no threshold crossing exists, use the global minimum only
            // when it still indicates a reasonably periodic voiced signal.
            if (bestTau == 0)
            {
                float lowest = 1.0f;
                for (int tau = minTau; tau <= maxTau; ++tau)
                {
                    const float value = cumulativeMeanDifference[(size_t)tau];
                    if (value < lowest)
                    {
                        lowest = value;
                        bestTau = tau;
                    }
                }
            }

            if (bestTau <= 0)
                return 0.0f;

            const float minimumValue = cumulativeMeanDifference[(size_t)bestTau];
            if (minimumValue > 0.32f)
                return 0.0f;

            float refinedTau = (float)bestTau;
            if (bestTau > minTau && bestTau < maxTau)
            {
                const float left = cumulativeMeanDifference[(size_t)(bestTau - 1)];
                const float centre = cumulativeMeanDifference[(size_t)bestTau];
                const float right = cumulativeMeanDifference[(size_t)(bestTau + 1)];
                const float denominator = left - 2.0f * centre + right;
                if (std::abs(denominator) > 1.0e-9f)
                {
                    const float offset = 0.5f * (left - right) / denominator;
                    refinedTau += juce::jlimit(-0.5f, 0.5f, offset);
                }
            }

            const float frequency = halfRate / refinedTau;
            if (frequency < 65.0f || frequency > 1000.0f)
                return 0.0f;

            confidence = juce::jlimit(0.0f, 1.0f, 1.0f - minimumValue);
            return frequency;
        }
    };

    struct ParameterControl
    {
        juce::Label label;
        StudioKnobLookAndFeel lookAndFeel;
        juce::Slider slider;
    };

    struct MonitorOutputSource final : juce::AudioSource
    {
        static constexpr int fifoCapacity = 32768;
        juce::AbstractFifo fifo { fifoCapacity };
        std::array<float, fifoCapacity> samples {};
        std::atomic<float> outputGain { 1.0f };

        void prepareToPlay(int, double) override {}
        void releaseResources() override {}

        void push(const float* source, int count) noexcept
        {
            if (source == nullptr || count <= 0)
                return;
            int start1 = 0, size1 = 0, start2 = 0, size2 = 0;
            fifo.prepareToWrite(count, start1, size1, start2, size2);
            if (size1 > 0) std::copy_n(source, size1, samples.data() + start1);
            if (size2 > 0) std::copy_n(source + size1, size2, samples.data() + start2);
            fifo.finishedWrite(size1 + size2);
        }

        void getNextAudioBlock(const juce::AudioSourceChannelInfo& info) override
        {
            if (info.buffer == nullptr || info.numSamples <= 0)
                return;
            auto& output = *info.buffer;
            output.clear(info.startSample, info.numSamples);
            int start1 = 0, size1 = 0, start2 = 0, size2 = 0;
            fifo.prepareToRead(info.numSamples, start1, size1, start2, size2);
            for (int channel = 0; channel < output.getNumChannels(); ++channel)
            {
                auto* destination = output.getWritePointer(channel, info.startSample);
                for (int i = 0; i < size1; ++i)
                    destination[i] = samples[(size_t)(start1 + i)];
                for (int i = 0; i < size2; ++i)
                    destination[size1 + i] = samples[(size_t)(start2 + i)];
            }
            fifo.finishedRead(size1 + size2);
        }
    };


    struct Input2CaptureCallback final : juce::AudioIODeviceCallback
    {
        static constexpr uint64_t capacity = 65536;
        static constexpr uint64_t mask = capacity - 1;
        std::array<float, capacity> samples {};
        std::atomic<uint64_t> writeIndex { 0 }, readIndex { 0 };
        std::atomic<double> sourceSampleRate { 44100.0 };
        std::atomic<float> peak { 0.0f };
        double fractionalRead = 0.0;

        void audioDeviceAboutToStart(juce::AudioIODevice* device) override
        {
            writeIndex.store(0, std::memory_order_relaxed);
            readIndex.store(0, std::memory_order_relaxed);
            fractionalRead = 0.0;
            if (device != nullptr)
                sourceSampleRate.store(device->getCurrentSampleRate(), std::memory_order_relaxed);
        }

        void audioDeviceIOCallbackWithContext(const float* const* inputData,
            int numInputChannels, float* const* outputData, int numOutputChannels,
            int numSamples, const juce::AudioIODeviceCallbackContext&) override
        {
            juce::ignoreUnused(outputData, numOutputChannels);
            if (inputData == nullptr || numInputChannels <= 0 || numSamples <= 0)
                return;

            auto write = writeIndex.load(std::memory_order_relaxed);
            const auto read = readIndex.load(std::memory_order_acquire);
            float blockPeak = 0.0f;
            for (int i = 0; i < numSamples; ++i)
            {
                float sample = 0.0f;
                int validChannels = 0;
                for (int ch = 0; ch < numInputChannels; ++ch)
                {
                    if (inputData[ch] != nullptr)
                    {
                        sample += inputData[ch][i];
                        ++validChannels;
                    }
                }
                if (validChannels > 0)
                    sample /= (float)validChannels;
                blockPeak = juce::jmax(blockPeak, std::abs(sample));

                if (write - read < capacity - 1)
                    samples[(size_t)(write++ & mask)] = sample;
            }
            writeIndex.store(write, std::memory_order_release);
            peak.store(blockPeak, std::memory_order_relaxed);
        }

        void audioDeviceStopped() override {}

        void popResampled(float* destination, int numSamples, double targetRate) noexcept
        {
            if (destination == nullptr || numSamples <= 0)
                return;
            const double sourceRate = sourceSampleRate.load(std::memory_order_relaxed);
            const double step = juce::jlimit(0.25, 4.0,
                sourceRate / juce::jmax(8000.0, targetRate));
            auto read = readIndex.load(std::memory_order_relaxed);
            const auto write = writeIndex.load(std::memory_order_acquire);

            for (int i = 0; i < numSamples; ++i)
            {
                const auto available = write - read;
                if (available >= 2)
                {
                    const float a = samples[(size_t)(read & mask)];
                    const float b = samples[(size_t)((read + 1) & mask)];
                    destination[i] = a + (b - a) * (float)fractionalRead;
                    fractionalRead += step;
                    const auto advance = (uint64_t)fractionalRead;
                    if (advance > 0)
                    {
                        read += juce::jmin<uint64_t>(advance, available - 1);
                        fractionalRead -= (double)advance;
                    }
                }
                else
                {
                    destination[i] = 0.0f;
                    fractionalRead = 0.0;
                }
            }
            readIndex.store(read, std::memory_order_release);
        }
    };

    using PanelBounds = std::array<juce::Rectangle<int>, 8>;

    ParameterControl* addParameter(const juce::String& name, double minimum,
                                   double maximum, double initial,
                                   const juce::String& suffix, int group);
    PanelBounds calculatePanelBounds() const;
    void styleToggle(juce::ToggleButton& toggle);
    void showAudioSettings();
    void showAbout();
    void refreshAudioOutputDevices();
    void selectAudioOutputDevice();
    void showReverbAdvanced();
    void showPitchCorrectionModule();
    void showVocalLevelingModule();
    void showVocalLimiterModule();
    void showVocalSmoothModule();
    void showWarmthBodyModule();
    void showVocalClarityModule();
    void showBreathControlModule();
    void showVocalExciterModule();
    void showPlannedVocalModule(const juce::String& moduleName);
    void applyBuiltInPreset(int presetId);
    void savePresetToFile(const juce::File& file);
    bool loadPresetFromFile(const juce::File& file);
    juce::File getUserPresetDirectory() const;
    void refreshUserPresets();
    void showPresetManager();

    juce::Label titleLabel;
    juce::Label subtitleLabel;
    juce::Label deviceLabel;
    juce::TextButton windowMinButton { "_" };
    juce::TextButton windowCloseButton { "X" };
    juce::Point<int> dragStartWindowPos;
    juce::Point<int> dragStartMousePos;
    juce::ComboBox deviceSelector;
    juce::ComboBox reverbTypeSelector;
    juce::TextButton reverbAdvancedButton { juce::String::fromUTF8("NÂNG CAO") };
    juce::ToggleButton echoEnabledToggle { juce::String::fromUTF8("ECHO: TẮT") };
    juce::Label echoMixLabel, echoDelayLabel, echoFeedbackLabel;
    // Declared before the sliders so the LookAndFeel outlives all three controls.
    StudioKnobLookAndFeel echoKnobLookAndFeel;
    juce::Slider echoMixSlider, echoDelaySlider, echoFeedbackSlider;
    juce::Label connectionLabel;
    juce::String lastAudioDeviceName;
    juce::StringArray lastAudioOutputNames;
    juce::Label statusLabel;

    StudioToggleLookAndFeel toggleLookAndFeel;
    StudioButtonLookAndFeel buttonLookAndFeel;
    StudioComboBoxLookAndFeel comboLookAndFeel;
    std::array<std::vector<std::unique_ptr<ParameterControl>>, 8> groups;
    std::array<juce::ToggleButton, 8> groupToggles {
        juce::ToggleButton(juce::String::fromUTF8("BẬT")), juce::ToggleButton(juce::String::fromUTF8("BẬT")),
        juce::ToggleButton(juce::String::fromUTF8("BẬT")), juce::ToggleButton(juce::String::fromUTF8("BẬT")),
        juce::ToggleButton(juce::String::fromUTF8("BẬT")), juce::ToggleButton(juce::String::fromUTF8("BẬT")),
        juce::ToggleButton(juce::String::fromUTF8("BẬT")), juce::ToggleButton(juce::String::fromUTF8("BẬT"))
    };

    juce::ToggleButton monitorToggle { juce::String::fromUTF8("THEO DÕI ÂM THANH: BẬT") };
    juce::TextButton processButton { juce::String::fromUTF8("BẬT XỬ LÝ") };
    juce::TextButton bypassButton { juce::String::fromUTF8("Bypass") };
    juce::TextButton resetButton { juce::String::fromUTF8("Reset") };
    juce::TextButton settingsButton { juce::String::fromUTF8("Cài đặt") };
    juce::TextButton aboutButton { juce::String::fromUTF8("Giới thiệu") };
    juce::TextButton pitchCorrectionButton { "AUTOTUNE" };
    juce::TextButton vocalLevelingButton { "VOCAL LEVELING" };
    juce::TextButton vocalLimiterButton { "VOCAL LIMITER" };
    juce::TextButton vocalSmoothButton { "VOCAL SMOOTH" };
    juce::TextButton warmthBodyButton { "WARMTH & BODY" };
    juce::TextButton vocalClarityButton { "VOCAL CLARITY" };
    juce::TextButton breathControlButton { "BREATH CONTROL" };
    juce::TextButton vocalExciterButton { "VOCAL EXCITER" };
    juce::TextButton savePresetButton { juce::String::fromUTF8("Lưu Preset") };
    juce::TextButton managePresetButton { juce::String::fromUTF8("QUẢN LÝ...") };
    juce::ComboBox presetSelector;
    std::unique_ptr<juce::FileChooser> presetFileChooser;
    std::vector<juce::File> userPresetFiles;
    juce::Slider masterVolumeSlider;
    juce::Label masterVolumeLabel;
    juce::Label masterValueLabel;

    std::array<std::atomic<float>, 7> eqGainDb;
    std::array<std::atomic<bool>, 8> groupEnabled;
    std::array<BiquadFilter, 7> eqFilters;
    std::array<float, 7> lastAppliedEqGainDb {
        999.0f, 999.0f, 999.0f, 999.0f, 999.0f, 999.0f, 999.0f
    };

    std::atomic<float> compressorThresholdDb { -18.0f };
    std::atomic<float> compressorRatio { 3.0f };
    std::atomic<float> compressorAttackMs { 10.0f };
    std::atomic<float> compressorReleaseMs { 150.0f };
    std::atomic<float> compressorGainReductionDb { 0.0f };
    float compressorEnvelope { 0.0f };

    std::atomic<float> deEsserThresholdDb { -30.0f };
    std::atomic<float> deEsserFrequencyHz { 6000.0f };
    float deEsserEnvelope { 0.0f };
    float lastDeEsserFrequencyHz { 0.0f };
    BiquadFilter deEsserDetectorFilter;
    BiquadFilter deEsserBandFilter;

    std::atomic<float> voicePresence { 60.0f };
    std::atomic<float> voiceWarmth { 58.0f };
    std::atomic<float> voiceAir { 60.0f };
    std::array<BiquadFilter, 3> voiceEnhanceFilters;
    std::array<float, 3> lastVoiceEnhanceGainDb { 999.0f, 999.0f, 999.0f };

    std::atomic<float> noiseGateThresholdDb { -50.0f };
    std::atomic<float> noiseGateHoldMs { 200.0f };
    std::atomic<float> noiseGateReleaseMs { 300.0f };
    float noiseGateEnvelope { 0.0f };
    float noiseGateGain { 1.0f };
    int noiseGateHoldCounter { 0 };

    std::atomic<float> toneBassDb { 2.0f };
    std::atomic<float> toneMidDb { 0.0f };
    std::atomic<float> toneTrebleDb { 2.0f };
    std::array<BiquadFilter, 3> toneFilters;
    std::array<float, 3> lastToneGainDb { 999.0f, 999.0f, 999.0f };

    std::atomic<float> reverbMixPercent { 20.0f };
    std::atomic<float> reverbRoomPercent { 50.0f };
    std::atomic<float> reverbTimeSeconds { 1.8f };
    std::atomic<int> reverbStyle { 0 }; // Room, Hall, Plate, Chamber, Spring, Studio, Vocal Studio, Warm Hall, Large Hall, Blend
    std::atomic<float> reverbDampingPercent { 48.0f };
    std::atomic<float> reverbWidthPercent { 88.0f };
    juce::Reverb reverb;
    float lastReverbMixPercent { -1.0f };
    float lastReverbRoomPercent { -1.0f };
    float lastReverbTimeSeconds { -1.0f };
    float lastReverbDampingPercent { -1.0f };
    float lastReverbWidthPercent { -1.0f };
    int lastReverbStyle { -1 };
    bool reverbWasActive { false };

    struct EchoProcessor
    {
        static constexpr int bufferSize = 192000; // 4 seconds at 48 kHz
        std::array<float, bufferSize> delayLine {};
        int writePosition { 0 };
        float wetGain { 0.0f };
        float currentDelaySamples { 12000.0f };
        float feedbackState { 0.0f };

        void reset() noexcept
        {
            delayLine.fill(0.0f);
            writePosition = 0;
            wetGain = 0.0f;
            currentDelaySamples = 12000.0f;
            feedbackState = 0.0f;
        }

        float process(float input, float mixPercent, float delayMs,
                      float feedbackPercent, float sampleRate,
                      bool enabled) noexcept
        {
            const float safeRate = juce::jmax(8000.0f, sampleRate);
            const float targetDelay = juce::jlimit(0.070f, 0.650f, delayMs * 0.001f)
                                    * safeRate;
            currentDelaySamples += (targetDelay - currentDelaySamples) * 0.0015f;

            float readPosition = (float)writePosition - currentDelaySamples;
            while (readPosition < 0.0f)
                readPosition += (float)bufferSize;
            while (readPosition >= (float)bufferSize)
                readPosition -= (float)bufferSize;

            const int indexA = (int)readPosition;
            const int indexB = (indexA + 1) % bufferSize;
            const float fraction = readPosition - (float)indexA;
            const float delayed = delayLine[(size_t)indexA]
                + (delayLine[(size_t)indexB] - delayLine[(size_t)indexA]) * fraction;

            const float targetWet = enabled
                ? std::pow(juce::jlimit(0.0f, 100.0f, mixPercent) / 100.0f, 0.78f) * 0.72f
                : 0.0f;
            const float wetCoefficient = std::exp(-1.0f / (safeRate * 0.012f));
            wetGain = wetCoefficient * wetGain + (1.0f - wetCoefficient) * targetWet;

            const float feedback = enabled
                ? juce::jlimit(0.0f, 75.0f, feedbackPercent) * 0.01f
                : 0.0f;
            const float writeSample = input + delayed * feedback;
            delayLine[(size_t)writePosition] = juce::jlimit(-2.0f, 2.0f, writeSample);
            writePosition = (writePosition + 1) % bufferSize;

            // Parallel wet path: the original dry vocal is never attenuated.
            return input + delayed * wetGain;
        }
    };

    std::atomic<float> echoMixPercent { 22.0f };
    std::atomic<float> echoDelayMs { 280.0f };
    std::atomic<float> echoFeedbackPercent { 28.0f };
    std::atomic<bool> echoEnabled { false };
    EchoProcessor echoProcessor;

    double currentSampleRate { 44100.0 };

    std::atomic<int> pitchSongKey { 0 };
    std::atomic<int> pitchQuickPreset { 1 }; // 1 Natural, 2 Smooth, 3 Hard Tune
    std::atomic<int> pitchStyle { 0 }; // 0 Natural, 1 Hard
    std::atomic<int> pitchScale { 1 };
    std::atomic<float> pitchCorrectionAmount { 50.0f };
    std::atomic<float> pitchCorrectionSpeed { 45.0f };
    std::atomic<int> pitchDetectedMidi { -1 };
    std::atomic<int> pitchTargetMidi { -1 };
    std::atomic<float> pitchDeviationCents { 0.0f };
    std::atomic<bool> pitchCorrectionEnabled { false };
    std::atomic<bool> vocalLevelingEnabled { false };
    std::atomic<bool> vocalLimiterEnabled { false };
    std::atomic<bool> vocalSmoothEnabled { false };
    std::atomic<float> vocalSmoothSensitivity { 45.0f };
    std::atomic<float> vocalSmoothIntensity { 35.0f };
    BiquadFilter vocalSmoothDetectorFilter;
    BiquadFilter vocalSmoothBandFilter;
    float vocalSmoothEnvelope { 0.0f };
    float vocalSmoothGain { 1.0f };
    std::atomic<float> vocalLimiterCeilingDb { -1.0f };
    std::atomic<float> vocalLimiterReleaseMs { 80.0f };
    float vocalLimiterGain { 1.0f };
    float monitorLimiterGain { 1.0f };
    std::array<float, 8192> monitorScratch {};
    std::atomic<bool> warmthBodyEnabled { false };
    std::atomic<float> warmthAmount { 50.0f };
    std::atomic<float> bodyAmount { 50.0f };
    BiquadFilter warmthFilter;
    BiquadFilter bodyFilter;
    float lastWarmthGainDb { 999.0f };
    float lastBodyGainDb { 999.0f };
    std::atomic<bool> vocalClarityEnabled { false };
    std::atomic<float> clarityAmount { 50.0f };
    std::atomic<float> clarityAir { 50.0f };
    std::atomic<bool> breathControlEnabled { false };
    std::atomic<float> breathSensitivity { 50.0f };
    std::atomic<float> breathReduction { 35.0f };
    BiquadFilter breathDetectorFilter;
    BiquadFilter breathBandFilter;
    float breathDetectorEnvelope { 0.0f };
    float breathVoiceEnvelope { 0.0f };
    float breathReductionGain { 1.0f };
    BiquadFilter clarityFilter;
    BiquadFilter clarityAirFilter;
    std::atomic<bool> vocalExciterEnabled { false };
    std::atomic<float> vocalExciterAmount { 25.0f };
    std::atomic<float> vocalExciterMix { 25.0f };
    BiquadFilter vocalExciterFilter;
    float vocalExciterMixGain { 0.0f };
    float lastClarityGainDb { 999.0f };
    float lastClarityAirGainDb { 999.0f };
    std::atomic<float> vocalLevelTargetDb { -18.0f };
    std::atomic<float> vocalLevelMaxBoostDb { 6.0f };
    std::atomic<float> vocalLevelMaxCutDb { 4.0f };
    float vocalLevelEnvelope { 0.0f };
    float vocalLevelGain { 1.0f };
    PitchShifter pitchShifter;
    YinPitchDetector pitchDetector;
    std::array<float, 2048> pitchAnalysisBuffer {};
    int pitchAnalysisWritePosition { 0 };
    int pitchAnalysisSamplesSinceUpdate { 0 };
    int pitchAnalysisSamplesWritten { 0 };
    int pitchInvalidSamples { 0 };

    MonitorOutputSource monitorOutputSource;
    juce::AudioSourcePlayer monitorOutputPlayer;
    juce::AudioDeviceManager monitorDeviceManager;
    Input2CaptureCallback input2Capture;
    juce::AudioDeviceManager input2DeviceManager;
    std::atomic<float> input2GainLinear { 1.0f };
    std::atomic<bool> input2Muted { true };
    std::array<float, 8192> input2Scratch {};


    std::atomic<float> inputGainLinear { 1.0f };
    std::atomic<float> outputGainLinear { 1.0f };
    std::atomic<float> masterVolumeLinear { 1.0f };
    std::atomic<float> inputPeak { 0.0f };
    std::atomic<bool> processingEnabled { false };
    std::atomic<bool> monitorEnabled { false };
    std::atomic<bool> bypassEnabled { false };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
