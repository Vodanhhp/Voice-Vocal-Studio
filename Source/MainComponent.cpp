#include "MainComponent.h"
#include <cmath>
#include <functional>

namespace
{
    const juce::Colour bgTop { 15, 21, 32 };
    const juce::Colour bgBottom { 4, 7, 12 };
    const juce::Colour panelTop { 38, 50, 66 };
    const juce::Colour panelBottom { 11, 17, 26 };
    const juce::Colour edge { 86, 110, 136 };
    const juce::Colour bright { 240, 246, 253 };
    const juce::Colour muted { 148, 166, 186 };
    const juce::Colour blue { 36, 144, 255 };
    const juce::Colour cyan { 62, 220, 255 };
    const juce::Colour green { 54, 226, 148 };

    void drawPanel(juce::Graphics& g, juce::Rectangle<int> area,
                   const juce::String& title, juce::Colour accent = cyan)
    {
        const auto r = area.toFloat();
        if (r.getWidth() < 24.0f || r.getHeight() < 44.0f)
            return;

        const float corner = 14.0f;

        // Soft ambient drop shadow below the chassis.
        for (int i = 0; i < 4; ++i)
        {
            g.setColour(juce::Colour(0, 0, 0).withAlpha(0.18f - 0.035f * (float)i));
            g.fillRoundedRectangle(r.translated(0.0f, 3.0f + (float)i).expanded((float)i * 1.5f),
                                   corner + (float)i);
        }

        // Brushed graphite chassis with a gentle diagonal sheen.
        g.setGradientFill(juce::ColourGradient(
            juce::Colour(38, 50, 66), r.getX(), r.getY(),
            juce::Colour(10, 15, 23), r.getRight(), r.getBottom(), false));
        g.fillRoundedRectangle(r, corner);

        g.setGradientFill(juce::ColourGradient(
            juce::Colours::white.withAlpha(0.06f), r.getX(), r.getY(),
            juce::Colours::white.withAlpha(0.0f),
            r.getX() + r.getWidth() * 0.35f, r.getY() + r.getHeight() * 0.60f, false));
        g.fillRoundedRectangle(r.reduced(1.0f), corner - 1.0f);

        // Fine horizontal brushed-metal lines.
        {
            juce::Graphics::ScopedSaveState saved(g);
            juce::Path clip;
            clip.addRoundedRectangle(r.reduced(1.5f), corner - 1.5f);
            g.reduceClipRegion(clip);
            int lineIndex = 0;
            for (float y = r.getY() + 4.0f; y < r.getBottom(); y += 3.0f, ++lineIndex)
            {
                g.setColour(juce::Colours::white.withAlpha((lineIndex % 3) == 0 ? 0.020f : 0.010f));
                g.drawHorizontalLine((int)y, r.getX(), r.getRight());
            }
        }

        // Outer machined rim and deep inner seam.
        g.setGradientFill(juce::ColourGradient(
            juce::Colour(172, 194, 216).withAlpha(0.85f), r.getX(), r.getY(),
            juce::Colour(60, 78, 98).withAlpha(0.62f), r.getX(), r.getBottom(), false));
        g.drawRoundedRectangle(r.reduced(0.6f), corner, 1.3f);
        g.setColour(juce::Colour(2, 5, 10).withAlpha(0.92f));
        g.drawRoundedRectangle(r.reduced(2.6f), corner - 2.0f, 1.0f);
        g.setColour(juce::Colours::white.withAlpha(0.10f));
        g.drawHorizontalLine((int)r.getY() + 2, r.getX() + corner, r.getRight() - corner);

        // Header fascia ribbon.
        const float headerHeight = 28.0f;
        auto header = juce::Rectangle<float>(r.getX() + 3.0f, r.getY() + 3.0f,
                                              r.getWidth() - 6.0f, headerHeight);
        g.setGradientFill(juce::ColourGradient(
            accent.withAlpha(0.14f).overlaidWith(juce::Colour(40, 54, 72)),
            header.getX(), header.getY(),
            juce::Colour(13, 20, 30), header.getX(), header.getBottom(), false));
        g.fillRoundedRectangle(header, corner - 4.0f);
        g.setColour(juce::Colours::white.withAlpha(0.06f));
        g.drawHorizontalLine((int)header.getY() + 1, header.getX() + 8.0f, header.getRight() - 8.0f);

        // Glowing accent rail at the left of the header.
        const juce::Rectangle<float> rail(r.getX() + 10.0f, r.getY() + 9.0f, 3.0f, 16.0f);
        g.setColour(accent.withAlpha(0.22f));
        g.fillRoundedRectangle(rail.expanded(3.0f, 2.0f), 4.0f);
        g.setColour(accent);
        g.fillRoundedRectangle(rail, 1.5f);

        // Title.
        const float titleFont = r.getWidth() < 230.0f ? 10.5f : 12.0f;
        g.setColour(juce::Colour(243, 248, 254));
        g.setFont(juce::FontOptions(titleFont, juce::Font::bold));
        g.drawFittedText(title, area.getX() + 20, area.getY() + 4,
                         juce::jmax(24, area.getWidth() - 64), 22,
                         juce::Justification::centredLeft, 1, 0.72f);

        // Status jewel with soft halo.
        const float jewelX = r.getRight() - 20.0f;
        const float jewelY = r.getY() + 16.5f;
        g.setColour(accent.withAlpha(0.10f));
        g.fillEllipse(jewelX - 8.0f, jewelY - 8.0f, 16.0f, 16.0f);
        g.setColour(accent.withAlpha(0.24f));
        g.fillEllipse(jewelX - 5.0f, jewelY - 5.0f, 10.0f, 10.0f);
        g.setColour(accent);
        g.fillEllipse(jewelX - 2.2f, jewelY - 2.2f, 4.4f, 4.4f);
        g.setColour(juce::Colours::white.withAlpha(0.55f));
        g.fillEllipse(jewelX - 1.2f, jewelY - 1.6f, 1.6f, 1.6f);

        // Divider under header.
        g.setColour(juce::Colour(104, 128, 152).withAlpha(0.38f));
        g.drawHorizontalLine((int)(r.getY() + 31.0f), r.getX() + 10.0f, r.getRight() - 10.0f);

        // Small recessed corner fasteners.
        const float screwInset = 7.5f;
        const juce::Point<float> screws[] {
            { r.getX() + screwInset, r.getY() + screwInset },
            { r.getRight() - screwInset, r.getY() + screwInset },
            { r.getX() + screwInset, r.getBottom() - screwInset },
            { r.getRight() - screwInset, r.getBottom() - screwInset }
        };
        for (const auto& p : screws)
        {
            g.setColour(juce::Colour(4, 8, 14).withAlpha(0.85f));
            g.fillEllipse(p.x - 2.1f, p.y - 2.1f, 4.2f, 4.2f);
            g.setColour(juce::Colour(140, 160, 180).withAlpha(0.55f));
            g.drawEllipse(p.x - 2.1f, p.y - 2.1f, 4.2f, 4.2f, 0.6f);
            g.setColour(juce::Colour(150, 170, 190).withAlpha(0.58f));
            g.drawLine(p.x - 1.1f, p.y, p.x + 1.1f, p.y, 0.6f);
        }
    }

    using BiquadCoefficients = std::array<float, 5>;

    BiquadCoefficients normaliseBiquad(float b0, float b1, float b2,
                                       float a0, float a1, float a2)
    {
        if (std::abs(a0) < 1.0e-9f)
            return { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

        return { b0 / a0, b1 / a0, b2 / a0, a1 / a0, a2 / a0 };
    }

    BiquadCoefficients makePeakingCoefficients(float sampleRate, float frequency,
                                                float gainDb, float q)
    {
        if (std::abs(gainDb) < 0.001f)
            return { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

        const float safeRate = juce::jmax(8000.0f, sampleRate);
        const float f = juce::jlimit(20.0f, safeRate * 0.45f, frequency);
        const float A = std::pow(10.0f, gainDb / 40.0f);
        const float w0 = juce::MathConstants<float>::twoPi * f / safeRate;
        const float cosine = std::cos(w0);
        const float alpha = std::sin(w0) / (2.0f * q);

        return normaliseBiquad(1.0f + alpha * A, -2.0f * cosine,
                               1.0f - alpha * A,
                               1.0f + alpha / A, -2.0f * cosine,
                               1.0f - alpha / A);
    }

    BiquadCoefficients makeLowShelfCoefficients(float sampleRate, float frequency,
                                                 float gainDb)
    {
        if (std::abs(gainDb) < 0.001f)
            return { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

        const float safeRate = juce::jmax(8000.0f, sampleRate);
        const float f = juce::jlimit(20.0f, safeRate * 0.45f, frequency);
        const float A = std::pow(10.0f, gainDb / 40.0f);
        const float w0 = juce::MathConstants<float>::twoPi * f / safeRate;
        const float cosine = std::cos(w0);
        const float sine = std::sin(w0);
        const float alpha = sine * 0.5f * std::sqrt(2.0f);
        const float beta = 2.0f * std::sqrt(A) * alpha;

        return normaliseBiquad(
            A * ((A + 1.0f) - (A - 1.0f) * cosine + beta),
            2.0f * A * ((A - 1.0f) - (A + 1.0f) * cosine),
            A * ((A + 1.0f) - (A - 1.0f) * cosine - beta),
            (A + 1.0f) + (A - 1.0f) * cosine + beta,
            -2.0f * ((A - 1.0f) + (A + 1.0f) * cosine),
            (A + 1.0f) + (A - 1.0f) * cosine - beta);
    }

    BiquadCoefficients makeHighShelfCoefficients(float sampleRate, float frequency,
                                                  float gainDb)
    {
        if (std::abs(gainDb) < 0.001f)
            return { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

        const float safeRate = juce::jmax(8000.0f, sampleRate);
        const float f = juce::jlimit(20.0f, safeRate * 0.45f, frequency);
        const float A = std::pow(10.0f, gainDb / 40.0f);
        const float w0 = juce::MathConstants<float>::twoPi * f / safeRate;
        const float cosine = std::cos(w0);
        const float sine = std::sin(w0);
        const float alpha = sine * 0.5f * std::sqrt(2.0f);
        const float beta = 2.0f * std::sqrt(A) * alpha;

        return normaliseBiquad(
            A * ((A + 1.0f) + (A - 1.0f) * cosine + beta),
            -2.0f * A * ((A - 1.0f) + (A + 1.0f) * cosine),
            A * ((A + 1.0f) + (A - 1.0f) * cosine - beta),
            (A + 1.0f) - (A - 1.0f) * cosine + beta,
            2.0f * ((A - 1.0f) - (A + 1.0f) * cosine),
            (A + 1.0f) - (A - 1.0f) * cosine - beta);
    }

    BiquadCoefficients makeBandPassCoefficients(float sampleRate, float frequency, float q)
    {
        const float safeRate = juce::jmax(8000.0f, sampleRate);
        const float f = juce::jlimit(500.0f, safeRate * 0.45f, frequency);
        const float safeQ = juce::jmax(0.1f, q);
        const float w0 = juce::MathConstants<float>::twoPi * f / safeRate;
        const float alpha = std::sin(w0) / (2.0f * safeQ);
        const float cosine = std::cos(w0);

        return normaliseBiquad(alpha, 0.0f, -alpha,
                               1.0f + alpha, -2.0f * cosine,
                               1.0f - alpha);
    }


class ReverbAdvancedContent final : public juce::Component
{
public:
    ReverbAdvancedContent(std::atomic<float>& damping, std::atomic<float>& width,
                          std::atomic<int>& style)
        : dampingParameter(damping), widthParameter(width)
    {
        static const char* modeNames[] {
            "ROOM", "HALL", "PLATE", "CHAMBER", "SPRING",
            "STUDIO", "VOCAL STUDIO", "WARM HALL", "LARGE HALL", "BLEND"
        };
        static const char* modeDescriptions[] {
            "Vang phòng nhỏ, gần gũi và tự nhiên.",
            "Không gian hội trường rộng, đuôi vang sâu.",
            "Màu vang sáng, dày và nổi bật cho giọng hát.",
            "Vang mềm, mượt với cảm giác không gian tinh tế.",
            "Màu vang kiểu lò xo cổ điển, có độ ngân đặc trưng.",
            "Vang gọn, rõ, phù hợp thu âm trong phòng kiểm soát.",
            "Vang cân bằng, ưu tiên độ rõ và sự tự nhiên của giọng.",
            "Vang ấm, sâu, phù hợp chất giọng nam.",
            "Không gian lớn, rộng và ngân dài.",
            "Cấu hình pha trộn giữa độ rộng và độ sáng của nhiều kiểu vang."
        };
        const int mode = juce::jlimit(0, 9, style.load());
        title.setText(juce::String::fromUTF8("REVERB - ")
                      + modeNames[mode] + juce::String::fromUTF8(" - CÀI ĐẶT NÂNG CAO"),
                      juce::dontSendNotification);
        title.setFont(juce::FontOptions(22.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId, juce::Colour(235, 244, 252));
        addAndMakeVisible(title);

        description.setText(juce::String::fromUTF8(modeDescriptions[mode]),
            juce::dontSendNotification);
        description.setFont(juce::FontOptions(12.0f));
        description.setColour(juce::Label::textColourId, juce::Colour(157, 177, 197));
        addAndMakeVisible(description);

        configure(dampingLabel, dampingSlider,
                  juce::String::fromUTF8("HẤP THỤ ÂM CAO"),
                  dampingParameter.load());
        configure(widthLabel, widthSlider,
                  juce::String::fromUTF8("ĐỘ RỘNG KHÔNG GIAN STEREO"),
                  widthParameter.load());

        dampingSlider.onValueChange = [this]
        {
            dampingParameter.store((float)dampingSlider.getValue());
        };
        widthSlider.onValueChange = [this]
        {
            widthParameter.store((float)widthSlider.getValue());
        };
        setSize(540, 330);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(11, 17, 26));
        auto area = getLocalBounds().toFloat().reduced(1.0f);
        g.setGradientFill(juce::ColourGradient(juce::Colour(27, 40, 55), 0.0f, 0.0f,
                                               juce::Colour(9, 15, 23), 0.0f,
                                               (float)getHeight(), false));
        g.fillRoundedRectangle(area, 12.0f);
        g.setColour(juce::Colour(73, 101, 127));
        g.drawRoundedRectangle(area, 12.0f, 1.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(28);
        title.setBounds(area.removeFromTop(36));
        description.setBounds(area.removeFromTop(38));
        area.removeFromTop(14);
        dampingLabel.setBounds(area.removeFromTop(20));
        dampingSlider.setBounds(area.removeFromTop(58));
        area.removeFromTop(12);
        widthLabel.setBounds(area.removeFromTop(20));
        widthSlider.setBounds(area.removeFromTop(58));
    }

private:
    void configure(juce::Label& label, juce::Slider& slider,
                   const juce::String& caption, float initial)
    {
        label.setText(caption, juce::dontSendNotification);
        label.setFont(juce::FontOptions(11.0f, juce::Font::bold));
        label.setColour(juce::Label::textColourId, juce::Colour(195, 212, 228));
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 58, 22);
        slider.setRange(0.0, 100.0, 1.0);
        slider.setValue(initial, juce::dontSendNotification);
        slider.setTextValueSuffix(" %");
        slider.setColour(juce::Slider::trackColourId, juce::Colour(35, 183, 218));
        slider.setColour(juce::Slider::thumbColourId, juce::Colour(229, 245, 255));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(226, 239, 250));
        slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(15, 24, 35));
        slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(58, 82, 105));
        addAndMakeVisible(slider);
    }

    std::atomic<float>& dampingParameter;
    std::atomic<float>& widthParameter;
    juce::Label title, description, dampingLabel, widthLabel;
    juce::Slider dampingSlider, widthSlider;
};

class PitchCorrectionModuleContent final : public juce::Component, private juce::Timer
{
public:
    PitchCorrectionModuleContent(std::atomic<int>& songKey,
                                 std::atomic<int>& scale,
                                 std::atomic<float>& amount,
                                 std::atomic<float>& speed,
                                 std::atomic<int>& detectedMidi,
                                 std::atomic<int>& targetMidi,
                                 std::atomic<float>& deviationCents,
                                 std::atomic<bool>& enabled,
                                 std::atomic<int>& style,
                                 std::atomic<int>& quickPreset)
        : songKeyParameter(songKey), scaleParameter(scale),
          amountParameter(amount), speedParameter(speed),
          detectedMidiParameter(detectedMidi), targetMidiParameter(targetMidi),
          deviationCentsParameter(deviationCents), enabledParameter(enabled),
          styleParameter(style), quickPresetParameter(quickPreset)
    {
        title.setText("AUTOTUNE STUDIO", juce::dontSendNotification);
        juce::Font titleFont(juce::FontOptions(22.0f, juce::Font::bold));
        titleFont.setTypefaceName("Segoe UI");
        title.setFont(titleFont);
        title.setColour(juce::Label::textColourId, juce::Colour(238, 246, 255));
        addAndMakeVisible(title);

        subtitle.setText(juce::String::fromUTF8("THEO DÕI VÀ HIỆU CHỈNH CAO ĐỘ GIỌNG HÁT TRỰC TIẾP"),
                         juce::dontSendNotification);
        juce::Font subtitleFont(juce::FontOptions(11.5f, juce::Font::bold));
        subtitleFont.setTypefaceName("Segoe UI");
        subtitle.setFont(subtitleFont);
        subtitle.setColour(juce::Label::textColourId, juce::Colour(94, 196, 235));
        addAndMakeVisible(subtitle);

        enableToggle.setClickingTogglesState(true);
        enableToggle.setToggleState(enabledParameter.load(), juce::dontSendNotification);
        enableToggle.setColour(juce::ToggleButton::textColourId, juce::Colour(238, 246, 255));
        enableToggle.setColour(juce::ToggleButton::tickColourId, juce::Colour(35, 205, 180));
        enableToggle.onClick = [this]
        {
            enabledParameter.store(enableToggle.getToggleState());
            updateEnableText();
            updateStatus();
            repaint();
        };
        addAndMakeVisible(enableToggle);
        updateEnableText();

        setupLabel(presetLabel, juce::String::fromUTF8("GỢI Ý NHANH"));
        setupLabel(keyLabel, juce::String::fromUTF8("TÔNG / KEY"));
        setupLabel(scaleLabel, juce::String::fromUTF8("THANG ÂM"));
        setupLabel(styleLabel, juce::String::fromUTF8("KIỂU CHỈNH"));
        setupLabel(amountLabel, juce::String::fromUTF8("MỨC HIỆU CHỈNH"));
        setupLabel(speedLabel, juce::String::fromUTF8("TỐC ĐỘ BẮT NỐT"));
        setupLabel(currentCaption, juce::String::fromUTF8("GIỌNG ĐANG HÁT"));
        setupLabel(targetCaption, juce::String::fromUTF8("NỐT MỤC TIÊU"));

        presetSelector.addItem(juce::String::fromUTF8("Tự nhiên"), 1);
        presetSelector.addItem(juce::String::fromUTF8("Mượt nhẹ"), 2);
        presetSelector.addItem("Hard Tune", 3);
        presetSelector.setSelectedId(quickPresetParameter.load(), juce::dontSendNotification);
        presetSelector.onChange = [this]
        {
            const int selected = presetSelector.getSelectedId();
            quickPresetParameter.store(selected);
            if (selected == 1)
            {
                amountParameter.store(65.0f);
                speedParameter.store(38.0f);
                styleParameter.store(0);
            }
            else if (selected == 2)
            {
                amountParameter.store(45.0f);
                speedParameter.store(22.0f);
                styleParameter.store(0);
            }
            else if (selected == 3)
            {
                amountParameter.store(100.0f);
                speedParameter.store(95.0f);
                styleParameter.store(1);
            }
            amountSlider.setValue(amountParameter.load(), juce::sendNotificationSync);
            speedSlider.setValue(speedParameter.load(), juce::sendNotificationSync);
            styleSelector.setSelectedId(styleParameter.load() + 1, juce::dontSendNotification);
        };
        addAndMakeVisible(presetSelector);

        const char* keys[] { "C", "C#", "D", "D#", "E", "F",
                             "F#", "G", "G#", "A", "A#", "B" };
        for (int i = 0; i < 12; ++i)
            keySelector.addItem(keys[i], i + 1);
        keySelector.setSelectedId(songKeyParameter.load() + 1, juce::dontSendNotification);
        keySelector.onChange = [this]
        {
            songKeyParameter.store(keySelector.getSelectedId() - 1);
        };
        addAndMakeVisible(keySelector);

        scaleSelector.addItem(juce::String::fromUTF8("Trưởng / Major"), 1);
        scaleSelector.addItem(juce::String::fromUTF8("Thứ tự nhiên / Minor"), 2);
        scaleSelector.addItem("Chromatic", 3);
        scaleSelector.setSelectedId(scaleParameter.load(), juce::dontSendNotification);
        scaleSelector.onChange = [this]
        {
            scaleParameter.store(scaleSelector.getSelectedId());
        };
        addAndMakeVisible(scaleSelector);

        styleSelector.addItem("Natural Tune", 1);
        styleSelector.addItem("Hard Tune", 2);
        styleSelector.setSelectedId(styleParameter.load() + 1, juce::dontSendNotification);
        styleSelector.onChange = [this]
        {
            styleParameter.store(styleSelector.getSelectedId() - 1);
        };
        addAndMakeVisible(styleSelector);

        setupKnob(amountSlider, 0.0, 100.0, amountParameter.load(), "%");
        amountSlider.onValueChange = [this]
        {
            amountParameter.store((float)amountSlider.getValue());
        };
        setupKnob(speedSlider, 5.0, 100.0, speedParameter.load(), "%");
        speedSlider.onValueChange = [this]
        {
            speedParameter.store((float)speedSlider.getValue());
        };

        juce::Font currentFont(juce::FontOptions(23.0f, juce::Font::bold));
        currentFont.setTypefaceName("Segoe UI");
        currentValue.setFont(currentFont);
        currentValue.setColour(juce::Label::textColourId, juce::Colour(48, 218, 255));
        currentValue.setJustificationType(juce::Justification::centred);
        currentValue.setText("--", juce::dontSendNotification);
        addAndMakeVisible(currentValue);

        juce::Font targetFont(juce::FontOptions(23.0f, juce::Font::bold));
        targetFont.setTypefaceName("Segoe UI");
        targetValue.setFont(targetFont);
        targetValue.setColour(juce::Label::textColourId, juce::Colour(78, 232, 181));
        targetValue.setJustificationType(juce::Justification::centred);
        targetValue.setText("--", juce::dontSendNotification);
        addAndMakeVisible(targetValue);

        juce::Font centsFont(juce::FontOptions(15.0f, juce::Font::bold));
        centsFont.setTypefaceName("Segoe UI");
        centsValue.setFont(centsFont);
        centsValue.setColour(juce::Label::textColourId, juce::Colour(220, 235, 248));
        centsValue.setJustificationType(juce::Justification::centredRight);
        centsValue.setText("-- cent", juce::dontSendNotification);
        addAndMakeVisible(centsValue);

        juce::Font statusFont(juce::FontOptions(11.5f));
        statusFont.setTypefaceName("Segoe UI");
        status.setFont(statusFont);
        status.setColour(juce::Label::textColourId, juce::Colour(167, 184, 202));
        status.setJustificationType(juce::Justification::centredLeft);
        addAndMakeVisible(status);
        updateStatus();

        detectedHistory.fill(-1);
        targetHistory.fill(-1);
        setSize(780, 620);
        startTimerHz(15);
    }

    ~PitchCorrectionModuleContent() override { stopTimer(); }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(9, 15, 23));
        const auto bounds = getLocalBounds().toFloat().reduced(1.0f);
        g.setGradientFill(juce::ColourGradient(juce::Colour(25, 37, 52), 0.0f, 0.0f,
                                               juce::Colour(8, 14, 22), 0.0f,
                                               (float)getHeight(), false));
        g.fillRoundedRectangle(bounds, 14.0f);
        g.setColour(juce::Colour(74, 101, 128));
        g.drawRoundedRectangle(bounds, 14.0f, 1.0f);

        auto header = juce::Rectangle<float>(20.0f, 16.0f, (float)getWidth() - 40.0f, 76.0f);
        g.setColour(juce::Colour(28, 164, 255).withAlpha(0.12f));
        g.fillRoundedRectangle(header, 10.0f);
        g.setColour(juce::Colour(44, 194, 245).withAlpha(0.8f));
        g.fillRoundedRectangle(header.removeFromLeft(3.0f), 1.5f);

        const auto leftPanel = juce::Rectangle<float>(20.0f, 108.0f, 278.0f,
                                                       (float)getHeight() - 132.0f);
        const auto rightPanel = juce::Rectangle<float>(310.0f, 108.0f,
                                                        (float)getWidth() - 330.0f,
                                                        (float)getHeight() - 132.0f);
        drawCard(g, leftPanel, juce::String::fromUTF8("ĐIỀU KHIỂN"), juce::Colour(49, 185, 231));
        drawCard(g, rightPanel, juce::String::fromUTF8("PHÂN TÍCH CAO ĐỘ"), juce::Colour(55, 218, 184));

        drawPitchGraph(g);
        drawPiano(g);

        const float cents = juce::jlimit(-100.0f, 100.0f, deviationCentsParameter.load());
        const float gaugeX = 340.0f;
        const float gaugeWidth = (float)getWidth() - 380.0f;
        const float gaugeY = (float)getHeight() - 72.0f;
        g.setColour(juce::Colour(47, 66, 84));
        g.fillRoundedRectangle(gaugeX, gaugeY, gaugeWidth, 7.0f, 3.5f);
        g.setColour(juce::Colour(53, 211, 190));
        g.drawLine(gaugeX + gaugeWidth * 0.5f, gaugeY - 5.0f,
                   gaugeX + gaugeWidth * 0.5f, gaugeY + 12.0f, 1.5f);
        const float markerX = gaugeX + gaugeWidth * 0.5f + gaugeWidth * 0.5f * cents / 100.0f;
        g.setColour(juce::Colour(82, 229, 190));
        g.fillEllipse(markerX - 5.0f, gaugeY - 4.0f, 10.0f, 10.0f);
        g.setColour(juce::Colour(145, 164, 184));
        g.setFont(10.0f);
        g.drawText("-100", (int)gaugeX, (int)gaugeY + 8, 34, 14, juce::Justification::left);
        g.drawText("0", (int)(gaugeX + gaugeWidth * 0.5f - 8.0f),
                   (int)gaugeY + 8, 16, 14, juce::Justification::centred);
        g.drawText("+100 cent", (int)(gaugeX + gaugeWidth - 66.0f),
                   (int)gaugeY + 8, 66, 14, juce::Justification::right);
    }

    void resized() override
    {
        title.setBounds(30, 16, 330, 30);
        subtitle.setBounds(32, 47, 460, 18);
        enableToggle.setBounds(getWidth() - 205, 25, 175, 28);

        const int leftX = 28;
        const int leftWidth = 248;
        presetLabel.setBounds(leftX, 112, leftWidth, 17);
        presetSelector.setBounds(leftX, 130, leftWidth, 27);
        keyLabel.setBounds(leftX, 164, leftWidth, 17);
        keySelector.setBounds(leftX, 182, leftWidth, 27);
        scaleLabel.setBounds(leftX, 216, leftWidth, 17);
        scaleSelector.setBounds(leftX, 234, leftWidth, 27);
        styleLabel.setBounds(leftX, 268, leftWidth, 17);
        styleSelector.setBounds(leftX, 286, leftWidth, 27);

        amountLabel.setBounds(leftX, 326, leftWidth, 17);
        amountSlider.setBounds(leftX, 344, leftWidth, 78);
        speedLabel.setBounds(leftX, 432, leftWidth, 17);
        speedSlider.setBounds(leftX, 450, leftWidth, 78);

        const int rightX = 320;
        const int rightWidth = getWidth() - 348;
        currentCaption.setBounds(rightX, 116, rightWidth / 2, 18);
        targetCaption.setBounds(rightX + rightWidth / 2, 116, rightWidth / 2, 18);
        currentValue.setBounds(rightX, 134, rightWidth / 2, 34);
        targetValue.setBounds(rightX + rightWidth / 2, 134, rightWidth / 2, 34);
        centsValue.setBounds(rightX, 170, rightWidth, 20);
        status.setBounds(28, getHeight() - 25, getWidth() - 56, 16);
    }

private:
    static void drawCard(juce::Graphics& g, juce::Rectangle<float> area,
                         const juce::String& heading, juce::Colour accent)
    {
        g.setColour(juce::Colour(0, 0, 0).withAlpha(0.45f));
        g.fillRoundedRectangle(area.translated(0.0f, 3.0f), 10.0f);
        g.setGradientFill(juce::ColourGradient(juce::Colour(29, 42, 57), area.getX(),
                                               area.getY(), juce::Colour(12, 19, 28),
                                               area.getX(), area.getBottom(), false));
        g.fillRoundedRectangle(area, 10.0f);
        g.setColour(juce::Colour(72, 96, 119));
        g.drawRoundedRectangle(area, 10.0f, 1.0f);
        g.setColour(accent);
        g.fillRoundedRectangle(area.getX() + 12.0f, area.getY() + 10.0f, 3.0f, 18.0f, 1.5f);
        g.setColour(juce::Colour(200, 218, 235));
        g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
        g.drawText(heading, area.getX() + 22.0f, area.getY() + 8.0f,
                   area.getWidth() - 38.0f, 22.0f, juce::Justification::centredLeft);
    }

    void drawPitchGraph(juce::Graphics& g)
    {
        const juce::Rectangle<float> graph(328.0f, 224.0f,
                                           (float)getWidth() - 346.0f, 226.0f);
        g.setColour(juce::Colour(7, 13, 20));
        g.fillRoundedRectangle(graph, 7.0f);
        g.setColour(juce::Colour(48, 69, 88));
        g.drawRoundedRectangle(graph, 7.0f, 1.0f);

        const float plotTop = graph.getY() + 16.0f;
        const float plotBottom = graph.getBottom() - 18.0f;
        const float plotLeft = graph.getX() + 38.0f;
        const float plotRight = graph.getRight() - 12.0f;
        for (int midi = 36; midi <= 84; midi += 12)
        {
            const float y = plotBottom - (float)(midi - 36) / 48.0f * (plotBottom - plotTop);
            g.setColour(juce::Colour(49, 67, 84).withAlpha(0.7f));
            g.drawHorizontalLine((int)y, plotLeft, plotRight);
            g.setColour(juce::Colour(119, 143, 164));
            g.setFont(9.0f);
            g.drawText(noteName(midi), (int)graph.getX() + 5, (int)y - 7, 29, 14,
                       juce::Justification::centredLeft);
        }
        for (int i = 1; i < 8; ++i)
        {
            const float x = plotLeft + (plotRight - plotLeft) * (float)i / 8.0f;
            g.setColour(juce::Colour(34, 51, 67).withAlpha(0.65f));
            g.drawVerticalLine((int)x, plotTop, plotBottom);
        }

        juce::Path detectedPath;
        juce::Path targetPath;
        bool detectedStarted = false;
        bool targetStarted = false;
        const int count = (int)detectedHistory.size();
        for (int i = 0; i < count; ++i)
        {
            const int index = (historyWritePosition + i) % count;
            const float x = plotLeft + (plotRight - plotLeft) * (float)i / (float)(count - 1);
            const int detected = detectedHistory[(size_t)index];
            const int target = targetHistory[(size_t)index];
            if (detected >= 36 && detected <= 84)
            {
                const float y = plotBottom - (float)(detected - 36) / 48.0f * (plotBottom - plotTop);
                if (!detectedStarted) { detectedPath.startNewSubPath(x, y); detectedStarted = true; }
                else detectedPath.lineTo(x, y);
            }
            else detectedStarted = false;

            if (target >= 36 && target <= 84)
            {
                const float y = plotBottom - (float)(target - 36) / 48.0f * (plotBottom - plotTop);
                if (!targetStarted) { targetPath.startNewSubPath(x, y); targetStarted = true; }
                else targetPath.lineTo(x, y);
            }
            else targetStarted = false;
        }
        g.setColour(juce::Colour(47, 190, 238).withAlpha(0.28f));
        g.strokePath(detectedPath, juce::PathStrokeType(5.0f));
        g.setColour(juce::Colour(54, 211, 246));
        g.strokePath(detectedPath, juce::PathStrokeType(1.8f));
        g.setColour(juce::Colour(74, 230, 178));
        g.strokePath(targetPath, juce::PathStrokeType(1.5f));
    }

    void drawPiano(juce::Graphics& g)
    {
        const juce::Rectangle<float> keyboard(328.0f, 466.0f,
                                              (float)getWidth() - 346.0f, 112.0f);
        g.setColour(juce::Colour(7, 13, 20));
        g.fillRoundedRectangle(keyboard, 7.0f);
        g.setColour(juce::Colour(48, 69, 88));
        g.drawRoundedRectangle(keyboard, 7.0f, 1.0f);

        const float x0 = keyboard.getX() + 12.0f;
        const float y0 = keyboard.getY() + 24.0f;
        const float keyHeight = 68.0f;
        const float keyWidth = (keyboard.getWidth() - 24.0f) / 14.0f;
        const int firstMidi = 48;
        int whiteIndex = 0;
        for (int midi = firstMidi; midi < firstMidi + 24; ++midi)
        {
            const int pitchClass = midi % 12;
            const bool black = pitchClass == 1 || pitchClass == 3 || pitchClass == 6
                            || pitchClass == 8 || pitchClass == 10;
            if (!black)
            {
                const float x = x0 + (float)whiteIndex * keyWidth;
                const bool detected = midi == detectedMidiParameter.load();
                const bool target = midi == targetMidiParameter.load();
                g.setColour(target ? juce::Colour(63, 205, 158)
                           : detected ? juce::Colour(45, 171, 218)
                           : juce::Colour(205, 218, 229));
                g.fillRoundedRectangle(x, y0, keyWidth - 1.0f, keyHeight, 2.0f);
                g.setColour(juce::Colour(51, 70, 88));
                g.drawRoundedRectangle(x, y0, keyWidth - 1.0f, keyHeight, 2.0f, 0.8f);
                if (pitchClass == 0 || pitchClass == 4 || pitchClass == 7)
                {
                    g.setColour(juce::Colour(31, 48, 63));
                    g.setFont(9.0f);
                    g.drawText(noteName(midi), (int)x, (int)(y0 + keyHeight - 15.0f),
                               (int)keyWidth - 1, 12, juce::Justification::centred);
                }
                ++whiteIndex;
            }
        }

        whiteIndex = 0;
        for (int midi = firstMidi; midi < firstMidi + 24; ++midi)
        {
            const int pitchClass = midi % 12;
            const bool black = pitchClass == 1 || pitchClass == 3 || pitchClass == 6
                            || pitchClass == 8 || pitchClass == 10;
            if (black)
            {
                const float x = x0 + (float)whiteIndex * keyWidth - keyWidth * 0.31f;
                const bool detected = midi == detectedMidiParameter.load();
                const bool target = midi == targetMidiParameter.load();
                g.setColour(target ? juce::Colour(45, 174, 136)
                           : detected ? juce::Colour(25, 132, 177)
                           : juce::Colour(24, 34, 46));
                g.fillRoundedRectangle(x, y0, keyWidth * 0.62f, keyHeight * 0.62f, 2.0f);
                g.setColour(juce::Colour(82, 104, 126));
                g.drawRoundedRectangle(x, y0, keyWidth * 0.62f, keyHeight * 0.62f, 2.0f, 0.8f);
            }
            else
                ++whiteIndex;
        }
    }

    static void setupLabel(juce::Label& label, const juce::String& text)
    {
        label.setText(text, juce::dontSendNotification);
        juce::Font labelFont(juce::FontOptions(11.0f, juce::Font::bold));
        labelFont.setTypefaceName("Segoe UI");
        label.setFont(labelFont);
        label.setColour(juce::Label::textColourId, juce::Colour(181, 199, 216));
        label.setJustificationType(juce::Justification::centredLeft);
    }

    static void setupKnob(juce::Slider& slider, double minimum, double maximum,
                          double initial, const juce::String& suffix)
    {
        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 66, 17);
        slider.setRange(minimum, maximum, 1.0);
        slider.setValue(initial, juce::dontSendNotification);
        slider.setTextValueSuffix(juce::String(" ") + suffix);
        slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(32, 190, 235));
        slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(56, 75, 94));
        slider.setColour(juce::Slider::thumbColourId, juce::Colour(225, 244, 255));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(226, 239, 250));
        slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(17, 27, 39));
        slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(54, 77, 99));
    }

    static juce::String noteName(int midi)
    {
        static const char* names[] { "C", "C#", "D", "D#", "E", "F",
                                     "F#", "G", "G#", "A", "A#", "B" };
        if (midi < 0)
            return "--";
        return juce::String(names[(midi % 12 + 12) % 12]) + juce::String(midi / 12 - 1);
    }

    void updateEnableText()
    {
        enableToggle.setButtonText(enabledParameter.load()
            ? juce::String::fromUTF8("AUTOTUNE ĐANG BẬT")
            : juce::String::fromUTF8("AUTOTUNE ĐANG TẮT"));
    }

    void updateStatus()
    {
        status.setText(enabledParameter.load()
            ? juce::String::fromUTF8("Đang hiệu chỉnh theo Key/Scale đã chọn. Biểu đồ lấy dữ liệu từ bộ dò cao độ hiện tại.")
            : juce::String::fromUTF8("AutoTune đang tắt; phần theo dõi cao độ vẫn hoạt động."),
            juce::dontSendNotification);
    }

    void timerCallback() override
    {
        const int detected = detectedMidiParameter.load();
        const int target = targetMidiParameter.load();
        detectedHistory[(size_t)historyWritePosition] = detected;
        targetHistory[(size_t)historyWritePosition] = target;
        historyWritePosition = (historyWritePosition + 1) % (int)detectedHistory.size();

        currentValue.setText(noteName(detected), juce::dontSendNotification);
        targetValue.setText(noteName(target), juce::dontSendNotification);
        const float cents = deviationCentsParameter.load();
        centsValue.setText(juce::String(cents, 1) + " cent",
                           juce::dontSendNotification);
        updateStatus();
        repaint();
    }

    std::atomic<int>& songKeyParameter;
    std::atomic<int>& scaleParameter;
    std::atomic<float>& amountParameter;
    std::atomic<float>& speedParameter;
    std::atomic<int>& detectedMidiParameter;
    std::atomic<int>& targetMidiParameter;
    std::atomic<float>& deviationCentsParameter;
    std::atomic<bool>& enabledParameter;
    std::atomic<int>& styleParameter;
    std::atomic<int>& quickPresetParameter;

    std::array<int, 80> detectedHistory {};
    std::array<int, 80> targetHistory {};
    int historyWritePosition { 0 };

    juce::Label title, subtitle, presetLabel, keyLabel, scaleLabel, styleLabel;
    juce::Label amountLabel, speedLabel, currentCaption, targetCaption;
    juce::Label currentValue, targetValue, centsValue, status;
    juce::ComboBox presetSelector, keySelector, scaleSelector, styleSelector;
    juce::Slider amountSlider, speedSlider;
    juce::ToggleButton enableToggle { "AUTOTUNE OFF" };
};

class VocalLevelingModuleContent final : public juce::Component
{
public:
    VocalLevelingModuleContent(std::atomic<bool>& enabled,
                               std::atomic<float>& targetDb,
                               std::atomic<float>& maxBoostDb,
                               std::atomic<float>& maxCutDb)
        : enabledParameter(enabled), targetParameter(targetDb),
          boostParameter(maxBoostDb), cutParameter(maxCutDb)
    {
        title.setText("VOCAL LEVELING", juce::dontSendNotification);
        title.setFont(juce::FontOptions(20.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId, juce::Colour(235, 243, 252));
        addAndMakeVisible(title);

        description.setText(juce::String::fromUTF8("Tự động cân bằng âm lượng giọng hát, giúp giọng đều và ổn định hơn."),
                            juce::dontSendNotification);
        description.setFont(juce::FontOptions(11.0f));
        description.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(description);

        configureSlider(targetLabel, targetSlider, juce::String::fromUTF8("MỨC ÂM LƯỢNG MỤC TIÊU"), -30.0, -12.0,
                        targetParameter.load(), " dB",
                        [this](double v) { targetParameter.store((float)v); });
        configureSlider(boostLabel, boostSlider, juce::String::fromUTF8("TĂNG ÂM TỐI ĐA"), 0.0, 12.0,
                        boostParameter.load(), " dB",
                        [this](double v) { boostParameter.store((float)v); });
        configureSlider(cutLabel, cutSlider, juce::String::fromUTF8("GIẢM ÂM TỐI ĐA"), 0.0, 12.0,
                        cutParameter.load(), " dB",
                        [this](double v) { cutParameter.store((float)v); });

        enableToggle.setToggleState(enabledParameter.load(), juce::dontSendNotification);
        enableToggle.setButtonText(enabledParameter.load()
            ? juce::String::fromUTF8("BẬT CÂN BẰNG ÂM LƯỢNG") : juce::String::fromUTF8("TẮT CÂN BẰNG ÂM LƯỢNG"));
        enableToggle.setColour(juce::ToggleButton::textColourId,
                               juce::Colour(235, 243, 252));
        enableToggle.onClick = [this]
        {
            const bool on = enableToggle.getToggleState();
            enabledParameter.store(on);
            enableToggle.setButtonText(on ? juce::String::fromUTF8("BẬT CÂN BẰNG ÂM LƯỢNG")
                                          : juce::String::fromUTF8("TẮT CÂN BẰNG ÂM LƯỢNG"));
        };
        addAndMakeVisible(enableToggle);

        note.setText(juce::String::fromUTF8("Tự động hạn chế khuếch đại trong lúc ngừng hát để tránh làm tiếng ồn nền tăng lên."),
                     juce::dontSendNotification);
        note.setFont(juce::FontOptions(10.0f));
        note.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(note);
        setSize(500, 330);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(13, 19, 28));
        auto area = getLocalBounds().toFloat().reduced(1.0f);
        g.setColour(juce::Colour(74, 94, 116));
        g.drawRoundedRectangle(area, 12.0f, 1.0f);
        g.setColour(juce::Colour(28, 164, 255).withAlpha(0.16f));
        g.fillRoundedRectangle(18.0f, 18.0f, (float)getWidth() - 36.0f, 72.0f, 10.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(18);
        title.setBounds(area.removeFromTop(30));
        description.setBounds(area.removeFromTop(26));
        area.removeFromTop(5);
        targetLabel.setBounds(area.removeFromTop(18));
        targetSlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(4);
        boostLabel.setBounds(area.removeFromTop(18));
        boostSlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(4);
        cutLabel.setBounds(area.removeFromTop(18));
        cutSlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(5);
        enableToggle.setBounds(area.removeFromTop(26));
        note.setBounds(area.removeFromTop(26));
    }

private:
    void configureSlider(juce::Label& label, juce::Slider& slider,
                         const juce::String& caption, double minimum,
                         double maximum, double initial, const juce::String& suffix,
                         std::function<void(double)> onChange)
    {
        label.setText(caption, juce::dontSendNotification);
        label.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        label.setColour(juce::Label::textColourId, juce::Colour(210, 222, 235));
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 58, 20);
        slider.setRange(minimum, maximum, 0.5);
        slider.setValue(initial, juce::dontSendNotification);
        slider.setTextValueSuffix(suffix);
        slider.setColour(juce::Slider::trackColourId, juce::Colour(28, 164, 255));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(235, 243, 252));
        auto* sliderPointer = &slider;
        slider.onValueChange = [sliderPointer, onChange]
        {
            onChange(sliderPointer->getValue());
        };
        addAndMakeVisible(slider);
    }

    std::atomic<bool>& enabledParameter;
    std::atomic<float>& targetParameter;
    std::atomic<float>& boostParameter;
    std::atomic<float>& cutParameter;
    juce::Label title, description, targetLabel, boostLabel, cutLabel, note;
    juce::Slider targetSlider, boostSlider, cutSlider;
    juce::ToggleButton enableToggle { juce::String::fromUTF8("TẮT CÂN BẰNG ÂM LƯỢNG") };
};


class WarmthBodyModuleContent final : public juce::Component
{
public:
    WarmthBodyModuleContent(std::atomic<bool>& enabled,
                            std::atomic<float>& warmth,
                            std::atomic<float>& body)
        : enabledParameter(enabled), warmthParameter(warmth), bodyParameter(body)
    {
        title.setText("WARMTH & BODY", juce::dontSendNotification);
        title.setFont(juce::FontOptions(20.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId, juce::Colour(235, 243, 252));
        addAndMakeVisible(title);

        description.setText(juce::String::fromUTF8("Bổ sung độ ấm và độ dày cho giọng hát, hạn chế làm âm trầm bị ù hoặc nặng."),
                            juce::dontSendNotification);
        description.setFont(juce::FontOptions(11.0f));
        description.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(description);

        configureSlider(warmthLabel, warmthSlider, juce::String::fromUTF8("ĐỘ ẤM"), warmthParameter.load(),
                        [this](double value) { warmthParameter.store((float)value); });
        configureSlider(bodyLabel, bodySlider, juce::String::fromUTF8("ĐỘ DÀY"), bodyParameter.load(),
                        [this](double value) { bodyParameter.store((float)value); });

        enableToggle.setToggleState(enabledParameter.load(), juce::dontSendNotification);
        updateToggleText();
        enableToggle.setColour(juce::ToggleButton::textColourId,
                               juce::Colour(235, 243, 252));
        enableToggle.onClick = [this]
        {
            enabledParameter.store(enableToggle.getToggleState());
            updateToggleText();
        };
        addAndMakeVisible(enableToggle);

        note.setText(juce::String::fromUTF8("Nên bắt đầu khoảng 50%. Tăng giá trị để giọng dày và ấm hơn; giảm xuống nếu âm thanh bị ù hoặc nặng."),
                     juce::dontSendNotification);
        note.setFont(juce::FontOptions(10.0f));
        note.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(note);
        setSize(500, 280);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(13, 19, 28));
        auto area = getLocalBounds().toFloat().reduced(1.0f);
        g.setColour(juce::Colour(74, 94, 116));
        g.drawRoundedRectangle(area, 12.0f, 1.0f);
        g.setColour(juce::Colour(28, 164, 255).withAlpha(0.16f));
        g.fillRoundedRectangle(18.0f, 18.0f, (float)getWidth() - 36.0f, 72.0f, 10.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(18);
        title.setBounds(area.removeFromTop(30));
        description.setBounds(area.removeFromTop(30));
        area.removeFromTop(5);
        warmthLabel.setBounds(area.removeFromTop(18));
        warmthSlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(4);
        bodyLabel.setBounds(area.removeFromTop(18));
        bodySlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(5);
        enableToggle.setBounds(area.removeFromTop(26));
        note.setBounds(area.removeFromTop(30));
    }

private:
    void configureSlider(juce::Label& label, juce::Slider& slider,
                         const juce::String& caption, double initial,
                         std::function<void(double)> onChange)
    {
        label.setText(caption, juce::dontSendNotification);
        label.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        label.setColour(juce::Label::textColourId, juce::Colour(210, 222, 235));
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 58, 20);
        slider.setRange(0.0, 100.0, 1.0);
        slider.setValue(initial, juce::dontSendNotification);
        slider.setTextValueSuffix(" %");
        slider.setColour(juce::Slider::trackColourId, juce::Colour(28, 164, 255));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(235, 243, 252));
        auto* sliderPointer = &slider;
        slider.onValueChange = [sliderPointer, onChange]
        {
            onChange(sliderPointer->getValue());
        };
        addAndMakeVisible(slider);
    }

    void updateToggleText()
    {
        enableToggle.setButtonText(enabledParameter.load()
            ? juce::String::fromUTF8("BẬT TĂNG ĐỘ ẤM VÀ ĐỘ DÀY") : juce::String::fromUTF8("TẮT TĂNG ĐỘ ẤM VÀ ĐỘ DÀY"));
    }

    std::atomic<bool>& enabledParameter;
    std::atomic<float>& warmthParameter;
    std::atomic<float>& bodyParameter;
    juce::Label title, description, warmthLabel, bodyLabel, note;
    juce::Slider warmthSlider, bodySlider;
    juce::ToggleButton enableToggle { juce::String::fromUTF8("TẮT TĂNG ĐỘ ẤM VÀ ĐỘ DÀY") };
};


class VocalClarityModuleContent final : public juce::Component
{
public:
    VocalClarityModuleContent(std::atomic<bool>& enabled,
                              std::atomic<float>& clarity,
                              std::atomic<float>& air)
        : enabledParameter(enabled), clarityParameter(clarity), airParameter(air)
    {
        title.setText("VOCAL CLARITY", juce::dontSendNotification);
        title.setFont(juce::FontOptions(20.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId, juce::Colour(235, 243, 252));
        addAndMakeVisible(title);

        description.setText(juce::String::fromUTF8("Làm lời hát rõ và nổi bật hơn, đồng thời bổ sung độ thoáng sáng một cách có kiểm soát."),
                            juce::dontSendNotification);
        description.setFont(juce::FontOptions(11.0f));
        description.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(description);

        configureSlider(clarityLabel, claritySlider, juce::String::fromUTF8("ĐỘ RÕ"), clarityParameter.load(),
                        [this](double value) { clarityParameter.store((float)value); });
        configureSlider(airLabel, airSlider, juce::String::fromUTF8("ĐỘ THOÁNG SÁNG"), airParameter.load(),
                        [this](double value) { airParameter.store((float)value); });

        enableToggle.setToggleState(enabledParameter.load(), juce::dontSendNotification);
        updateToggleText();
        enableToggle.setColour(juce::ToggleButton::textColourId,
                               juce::Colour(235, 243, 252));
        enableToggle.onClick = [this]
        {
            enabledParameter.store(enableToggle.getToggleState());
            updateToggleText();
        };
        addAndMakeVisible(enableToggle);

        note.setText(juce::String::fromUTF8("Nên bắt đầu khoảng 50% và tăng từ từ. Quá nhiều độ rõ hoặc độ sáng có thể khiến âm xì, âm S bị gắt."),
                     juce::dontSendNotification);
        note.setFont(juce::FontOptions(10.0f));
        note.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(note);
        setSize(500, 280);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(13, 19, 28));
        auto area = getLocalBounds().toFloat().reduced(1.0f);
        g.setColour(juce::Colour(74, 94, 116));
        g.drawRoundedRectangle(area, 12.0f, 1.0f);
        g.setColour(juce::Colour(50, 213, 255).withAlpha(0.15f));
        g.fillRoundedRectangle(18.0f, 18.0f, (float)getWidth() - 36.0f, 72.0f, 10.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(18);
        title.setBounds(area.removeFromTop(30));
        description.setBounds(area.removeFromTop(30));
        area.removeFromTop(5);
        clarityLabel.setBounds(area.removeFromTop(18));
        claritySlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(4);
        airLabel.setBounds(area.removeFromTop(18));
        airSlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(5);
        enableToggle.setBounds(area.removeFromTop(26));
        note.setBounds(area.removeFromTop(30));
    }

private:
    void configureSlider(juce::Label& label, juce::Slider& slider,
                         const juce::String& caption, double initial,
                         std::function<void(double)> onChange)
    {
        label.setText(caption, juce::dontSendNotification);
        label.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        label.setColour(juce::Label::textColourId, juce::Colour(210, 222, 235));
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 58, 20);
        slider.setRange(0.0, 100.0, 1.0);
        slider.setValue(initial, juce::dontSendNotification);
        slider.setTextValueSuffix(" %");
        slider.setColour(juce::Slider::trackColourId, juce::Colour(50, 213, 255));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(235, 243, 252));
        auto* sliderPointer = &slider;
        slider.onValueChange = [sliderPointer, onChange]
        {
            onChange(sliderPointer->getValue());
        };
        addAndMakeVisible(slider);
    }

    void updateToggleText()
    {
        enableToggle.setButtonText(enabledParameter.load()
            ? juce::String::fromUTF8("BẬT LÀM RÕ GIỌNG HÁT") : juce::String::fromUTF8("TẮT LÀM RÕ GIỌNG HÁT"));
    }

    std::atomic<bool>& enabledParameter;
    std::atomic<float>& clarityParameter;
    std::atomic<float>& airParameter;
    juce::Label title, description, clarityLabel, airLabel, note;
    juce::Slider claritySlider, airSlider;
    juce::ToggleButton enableToggle { juce::String::fromUTF8("TẮT LÀM RÕ GIỌNG HÁT") };
};

class BreathControlModuleContent final : public juce::Component
{
public:
    BreathControlModuleContent(std::atomic<bool>& enabled,
                               std::atomic<float>& sensitivity,
                               std::atomic<float>& reduction)
        : enabledParameter(enabled), sensitivityParameter(sensitivity),
          reductionParameter(reduction)
    {
        title.setText("BREATH CONTROL", juce::dontSendNotification);
        title.setFont(juce::FontOptions(20.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId, juce::Colour(235, 243, 252));
        addAndMakeVisible(title);

        description.setText(juce::String::fromUTF8("Giảm tiếng hơi thở gây mất tập trung nhưng vẫn giữ được độ tự nhiên của giọng hát."),
                            juce::dontSendNotification);
        description.setFont(juce::FontOptions(11.0f));
        description.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(description);

        configureSlider(sensitivityLabel, sensitivitySlider, juce::String::fromUTF8("ĐỘ NHẠY"),
                        sensitivityParameter.load(),
                        [this](double value) { sensitivityParameter.store((float)value); });
        configureSlider(reductionLabel, reductionSlider, juce::String::fromUTF8("MỨC GIẢM TIẾNG HƠI"),
                        reductionParameter.load(),
                        [this](double value) { reductionParameter.store((float)value); });

        enableToggle.setToggleState(enabledParameter.load(), juce::dontSendNotification);
        updateToggleText();
        enableToggle.setColour(juce::ToggleButton::textColourId,
                               juce::Colour(235, 243, 252));
        enableToggle.onClick = [this]
        {
            enabledParameter.store(enableToggle.getToggleState());
            updateToggleText();
        };
        addAndMakeVisible(enableToggle);

        note.setText(juce::String::fromUTF8("Nên bắt đầu với mức giảm thấp. Thiết lập quá mạnh có thể làm mất các phụ âm nhẹ và độ thoáng tự nhiên của giọng."),
                     juce::dontSendNotification);
        note.setFont(juce::FontOptions(10.0f));
        note.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(note);
        setSize(500, 280);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(13, 19, 28));
        auto area = getLocalBounds().toFloat().reduced(1.0f);
        g.setColour(juce::Colour(74, 94, 116));
        g.drawRoundedRectangle(area, 12.0f, 1.0f);
        g.setColour(juce::Colour(125, 145, 205).withAlpha(0.16f));
        g.fillRoundedRectangle(18.0f, 18.0f, (float)getWidth() - 36.0f, 72.0f, 10.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(18);
        title.setBounds(area.removeFromTop(30));
        description.setBounds(area.removeFromTop(30));
        area.removeFromTop(5);
        sensitivityLabel.setBounds(area.removeFromTop(18));
        sensitivitySlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(4);
        reductionLabel.setBounds(area.removeFromTop(18));
        reductionSlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(5);
        enableToggle.setBounds(area.removeFromTop(26));
        note.setBounds(area.removeFromTop(30));
    }

private:
    void configureSlider(juce::Label& label, juce::Slider& slider,
                         const juce::String& caption, double initial,
                         std::function<void(double)> onChange)
    {
        label.setText(caption, juce::dontSendNotification);
        label.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        label.setColour(juce::Label::textColourId, juce::Colour(210, 222, 235));
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 58, 20);
        slider.setRange(0.0, 100.0, 1.0);
        slider.setValue(initial, juce::dontSendNotification);
        slider.setTextValueSuffix(" %");
        slider.setColour(juce::Slider::trackColourId, juce::Colour(125, 145, 205));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(235, 243, 252));
        auto* sliderPointer = &slider;
        slider.onValueChange = [sliderPointer, onChange]
        {
            onChange(sliderPointer->getValue());
        };
        addAndMakeVisible(slider);
    }

    void updateToggleText()
    {
        enableToggle.setButtonText(enabledParameter.load()
            ? juce::String::fromUTF8("BẬT KIỂM SOÁT TIẾNG HƠI") : juce::String::fromUTF8("TẮT KIỂM SOÁT TIẾNG HƠI"));
    }

    std::atomic<bool>& enabledParameter;
    std::atomic<float>& sensitivityParameter;
    std::atomic<float>& reductionParameter;
    juce::Label title, description, sensitivityLabel, reductionLabel, note;
    juce::Slider sensitivitySlider, reductionSlider;
    juce::ToggleButton enableToggle { juce::String::fromUTF8("TẮT KIỂM SOÁT TIẾNG HƠI") };
};



class VocalExciterModuleContent final : public juce::Component
{
public:
    VocalExciterModuleContent(std::atomic<bool>& enabled,
                              std::atomic<float>& amount,
                              std::atomic<float>& mix)
        : enabledParameter(enabled), amountParameter(amount), mixParameter(mix)
    {
        title.setText("VOCAL EXCITER", juce::dontSendNotification);
        title.setFont(juce::FontOptions(20.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId, juce::Colour(235, 243, 252));
        addAndMakeVisible(title);

        description.setText(juce::String::fromUTF8("Bổ sung hài âm ở dải cao để giọng hát sáng, rõ và có sức sống hơn."),
                            juce::dontSendNotification);
        description.setFont(juce::FontOptions(11.0f));
        description.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(description);

        configureSlider(amountLabel, amountSlider, juce::String::fromUTF8("MỨC TẠO HÀI ÂM"),
                        amountParameter.load(),
                        [this](double value) { amountParameter.store((float)value); });
        configureSlider(mixLabel, mixSlider, juce::String::fromUTF8("TỶ LỆ HIỆU ỨNG"),
                        mixParameter.load(),
                        [this](double value) { mixParameter.store((float)value); });

        enableToggle.setToggleState(enabledParameter.load(), juce::dontSendNotification);
        updateToggleText();
        enableToggle.setColour(juce::ToggleButton::textColourId,
                               juce::Colour(235, 243, 252));
        enableToggle.onClick = [this]
        {
            enabledParameter.store(enableToggle.getToggleState());
            updateToggleText();
        };
        addAndMakeVisible(enableToggle);

        note.setText(juce::String::fromUTF8("Hãy bắt đầu ở mức thấp. Tăng quá nhiều có thể khiến âm S, âm xì và tiếng gió trở nên chói gắt."),
                     juce::dontSendNotification);
        note.setFont(juce::FontOptions(10.0f));
        note.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(note);
        setSize(500, 280);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(13, 19, 28));
        auto area = getLocalBounds().toFloat().reduced(1.0f);
        g.setColour(juce::Colour(74, 94, 116));
        g.drawRoundedRectangle(area, 12.0f, 1.0f);
        g.setColour(juce::Colour(175, 105, 220).withAlpha(0.16f));
        g.fillRoundedRectangle(18.0f, 18.0f, (float)getWidth() - 36.0f, 72.0f, 10.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(18);
        title.setBounds(area.removeFromTop(30));
        description.setBounds(area.removeFromTop(30));
        area.removeFromTop(5);
        amountLabel.setBounds(area.removeFromTop(18));
        amountSlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(4);
        mixLabel.setBounds(area.removeFromTop(18));
        mixSlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(5);
        enableToggle.setBounds(area.removeFromTop(26));
        note.setBounds(area.removeFromTop(30));
    }

private:
    void configureSlider(juce::Label& label, juce::Slider& slider,
                         const juce::String& caption, double initial,
                         std::function<void(double)> onChange)
    {
        label.setText(caption, juce::dontSendNotification);
        label.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        label.setColour(juce::Label::textColourId, juce::Colour(210, 222, 235));
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 58, 20);
        slider.setRange(0.0, 100.0, 1.0);
        slider.setValue(initial, juce::dontSendNotification);
        slider.setTextValueSuffix(" %");
        slider.setColour(juce::Slider::trackColourId, juce::Colour(175, 105, 220));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(235, 243, 252));
        auto* sliderPointer = &slider;
        slider.onValueChange = [sliderPointer, onChange]
        {
            onChange(sliderPointer->getValue());
        };
        addAndMakeVisible(slider);
    }

    void updateToggleText()
    {
        enableToggle.setButtonText(enabledParameter.load()
            ? juce::String::fromUTF8("BẬT TẠO HÀI ÂM") : juce::String::fromUTF8("TẮT TẠO HÀI ÂM"));
    }

    std::atomic<bool>& enabledParameter;
    std::atomic<float>& amountParameter;
    std::atomic<float>& mixParameter;
    juce::Label title, description, amountLabel, mixLabel, note;
    juce::Slider amountSlider, mixSlider;
    juce::ToggleButton enableToggle { juce::String::fromUTF8("TẮT TẠO HÀI ÂM") };
};




class VocalSmoothModuleContent final : public juce::Component
{
public:
    VocalSmoothModuleContent(std::atomic<bool>& enabled,
                             std::atomic<float>& sensitivity,
                             std::atomic<float>& intensity)
        : enabledParameter(enabled), sensitivityParameter(sensitivity),
          intensityParameter(intensity)
    {
        title.setText("VOCAL SMOOTH", juce::dontSendNotification);
        title.setFont(juce::FontOptions(20.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId, juce::Colour(235, 243, 252));
        addAndMakeVisible(title);

        description.setText(juce::String::fromUTF8("Làm dịu những vùng âm trung cao bị chói gắt, đồng thời giữ lại chi tiết tự nhiên của giọng hát."),
                            juce::dontSendNotification);
        description.setFont(juce::FontOptions(11.0f));
        description.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(description);

        configureSlider(sensitivityLabel, sensitivitySlider, juce::String::fromUTF8("ĐỘ NHẠY"),
                         sensitivityParameter.load(),
                         [this](double value) { sensitivityParameter.store((float)value); });
        configureSlider(intensityLabel, intensitySlider, juce::String::fromUTF8("CƯỜNG ĐỘ LÀM MƯỢT"),
                         intensityParameter.load(),
                         [this](double value) { intensityParameter.store((float)value); });

        enableToggle.setToggleState(enabledParameter.load(), juce::dontSendNotification);
        updateToggleText();
        enableToggle.setColour(juce::ToggleButton::textColourId,
                               juce::Colour(235, 243, 252));
        enableToggle.onClick = [this]
        {
            enabledParameter.store(enableToggle.getToggleState());
            updateToggleText();
        };
        addAndMakeVisible(enableToggle);

        note.setText(juce::String::fromUTF8("Nên bắt đầu với cường độ thấp. Giảm quá mạnh có thể khiến giọng hát bị tối và thiếu sức sống."),
                     juce::dontSendNotification);
        note.setFont(juce::FontOptions(10.0f));
        note.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(note);
        setSize(500, 280);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(13, 19, 28));
        auto area = getLocalBounds().toFloat().reduced(1.0f);
        g.setColour(juce::Colour(74, 94, 116));
        g.drawRoundedRectangle(area, 12.0f, 1.0f);
        g.setColour(juce::Colour(105, 155, 210).withAlpha(0.16f));
        g.fillRoundedRectangle(18.0f, 18.0f, (float)getWidth() - 36.0f, 72.0f, 10.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(18);
        title.setBounds(area.removeFromTop(30));
        description.setBounds(area.removeFromTop(30));
        area.removeFromTop(5);
        sensitivityLabel.setBounds(area.removeFromTop(18));
        sensitivitySlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(4);
        intensityLabel.setBounds(area.removeFromTop(18));
        intensitySlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(5);
        enableToggle.setBounds(area.removeFromTop(26));
        note.setBounds(area.removeFromTop(30));
    }

private:
    void configureSlider(juce::Label& label, juce::Slider& slider,
                         const juce::String& caption, double initial,
                         std::function<void(double)> onChange)
    {
        label.setText(caption, juce::dontSendNotification);
        label.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        label.setColour(juce::Label::textColourId, juce::Colour(210, 222, 235));
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 58, 20);
        slider.setRange(0.0, 100.0, 1.0);
        slider.setValue(initial, juce::dontSendNotification);
        slider.setTextValueSuffix(" %");
        slider.setColour(juce::Slider::trackColourId, juce::Colour(105, 155, 210));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(235, 243, 252));
        auto* sliderPointer = &slider;
        slider.onValueChange = [sliderPointer, onChange]
        {
            onChange(sliderPointer->getValue());
        };
        addAndMakeVisible(slider);
    }

    void updateToggleText()
    {
        enableToggle.setButtonText(enabledParameter.load()
            ? juce::String::fromUTF8("BẬT LÀM MƯỢT GIỌNG") : juce::String::fromUTF8("TẮT LÀM MƯỢT GIỌNG"));
    }

    std::atomic<bool>& enabledParameter;
    std::atomic<float>& sensitivityParameter;
    std::atomic<float>& intensityParameter;
    juce::Label title, description, sensitivityLabel, intensityLabel, note;
    juce::Slider sensitivitySlider, intensitySlider;
    juce::ToggleButton enableToggle { juce::String::fromUTF8("TẮT LÀM MƯỢT GIỌNG") };
};


class VocalLimiterModuleContent final : public juce::Component
{
public:
    VocalLimiterModuleContent(std::atomic<bool>& enabled,
                              std::atomic<float>& ceiling,
                              std::atomic<float>& release)
        : enabledParameter(enabled), ceilingParameter(ceiling),
          releaseParameter(release)
    {
        title.setText("VOCAL LIMITER", juce::dontSendNotification);
        title.setFont(juce::FontOptions(20.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId, juce::Colour(235, 243, 252));
        addAndMakeVisible(title);

        description.setText(juce::String::fromUTF8("Kiểm soát những đỉnh âm lượng đột ngột, giúp hạn chế hiện tượng vỡ tiếng ở đầu ra."),
                            juce::dontSendNotification);
        description.setFont(juce::FontOptions(11.0f));
        description.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(description);

        configureSlider(ceilingLabel, ceilingSlider, juce::String::fromUTF8("GIỚI HẠN MỨC ĐẦU RA"),
                        ceilingParameter.load(), -6.0, -0.1, 0.1, " dBFS",
                        [this](double value) { ceilingParameter.store((float)value); });
        configureSlider(releaseLabel, releaseSlider, juce::String::fromUTF8("THỜI GIAN NHẢ"),
                        releaseParameter.load(), 20.0, 300.0, 1.0, " ms",
                        [this](double value) { releaseParameter.store((float)value); });

        enableToggle.setToggleState(enabledParameter.load(), juce::dontSendNotification);
        updateToggleText();
        enableToggle.setColour(juce::ToggleButton::textColourId,
                               juce::Colour(235, 243, 252));
        enableToggle.onClick = [this]
        {
            enabledParameter.store(enableToggle.getToggleState());
            updateToggleText();
        };
        addAndMakeVisible(enableToggle);

        note.setText(juce::String::fromUTF8("Có thể bắt đầu ở -1,0 dBFS và 80 ms. Bộ giới hạn theo đỉnh mẫu, không sử dụng cơ chế dự đoán trước."),
                     juce::dontSendNotification);
        note.setFont(juce::FontOptions(10.0f));
        note.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        addAndMakeVisible(note);
        setSize(500, 280);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(13, 19, 28));
        auto area = getLocalBounds().toFloat().reduced(1.0f);
        g.setColour(juce::Colour(74, 94, 116));
        g.drawRoundedRectangle(area, 12.0f, 1.0f);
        g.setColour(juce::Colour(80, 155, 220).withAlpha(0.16f));
        g.fillRoundedRectangle(18.0f, 18.0f, (float)getWidth() - 36.0f, 72.0f, 10.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(18);
        title.setBounds(area.removeFromTop(30));
        description.setBounds(area.removeFromTop(30));
        area.removeFromTop(5);
        ceilingLabel.setBounds(area.removeFromTop(18));
        ceilingSlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(4);
        releaseLabel.setBounds(area.removeFromTop(18));
        releaseSlider.setBounds(area.removeFromTop(34));
        area.removeFromTop(5);
        enableToggle.setBounds(area.removeFromTop(26));
        note.setBounds(area.removeFromTop(26));
    }

private:
    void configureSlider(juce::Label& label, juce::Slider& slider,
                         const juce::String& caption, double initial,
                         double minimum, double maximum, double interval,
                         const juce::String& suffix,
                         std::function<void(double)> onChange)
    {
        label.setText(caption, juce::dontSendNotification);
        label.setFont(juce::FontOptions(10.5f, juce::Font::bold));
        label.setColour(juce::Label::textColourId, juce::Colour(210, 222, 235));
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 58, 20);
        slider.setRange(minimum, maximum, interval);
        slider.setValue(initial, juce::dontSendNotification);
        slider.setTextValueSuffix(suffix);
        slider.setColour(juce::Slider::trackColourId, juce::Colour(80, 155, 220));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(235, 243, 252));
        auto* sliderPointer = &slider;
        slider.onValueChange = [sliderPointer, onChange]
        {
            onChange(sliderPointer->getValue());
        };
        addAndMakeVisible(slider);
    }

    void updateToggleText()
    {
        enableToggle.setButtonText(enabledParameter.load()
            ? juce::String::fromUTF8("BẬT GIỚI HẠN ÂM LƯỢNG") : juce::String::fromUTF8("TẮT GIỚI HẠN ÂM LƯỢNG"));
    }

    std::atomic<bool>& enabledParameter;
    std::atomic<float>& ceilingParameter;
    std::atomic<float>& releaseParameter;
    juce::Label title, description, ceilingLabel, releaseLabel, note;
    juce::Slider ceilingSlider, releaseSlider;
    juce::ToggleButton enableToggle { juce::String::fromUTF8("TẮT GIỚI HẠN ÂM LƯỢNG") };
};


class PlannedVocalModuleContent final : public juce::Component
{
public:
    explicit PlannedVocalModuleContent(const juce::String& moduleName)
    {
        title.setText(moduleName, juce::dontSendNotification);
        title.setFont(juce::FontOptions(24.0f, juce::Font::bold));
        title.setColour(juce::Label::textColourId, juce::Colour(235, 243, 252));
        addAndMakeVisible(title);

        description.setText(juce::String::fromUTF8("Mô-đun này có cửa sổ điều khiển riêng. Chức năng xử lý âm thanh và các nút điều khiển hiện chưa được kết nối."),
                            juce::dontSendNotification);
        description.setFont(juce::FontOptions(14.0f));
        description.setColour(juce::Label::textColourId, juce::Colour(153, 169, 187));
        description.setJustificationType(juce::Justification::centredLeft);
        addAndMakeVisible(description);

        setSize(560, 250);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(13, 19, 28));
        g.setColour(juce::Colour(74, 94, 116));
        g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.0f), 12.0f, 1.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(28);
        title.setBounds(area.removeFromTop(48));
        area.removeFromTop(18);
        description.setBounds(area.removeFromTop(70));
    }

private:
    juce::Label title, description;
};
}

void StudioToggleLookAndFeel::drawToggleButton(
    juce::Graphics& g, juce::ToggleButton& button,
    bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    juce::ignoreUnused(shouldDrawButtonAsDown);
    const auto bounds = button.getLocalBounds().toFloat();
    const bool enabled = button.getToggleState();
    const bool wide = bounds.getWidth() > 110.0f;

    if (wide)
    {
        g.setColour(bright);
        g.setFont(juce::FontOptions(10.0f, juce::Font::bold));
        g.drawText(juce::String::fromUTF8("THEO DÕI ÂM THANH"),
                   bounds.withTrimmedRight(52.0f), juce::Justification::centredLeft);
    }

    const float pillW = wide ? 44.0f : juce::jmin(56.0f, bounds.getWidth() - 4.0f);
    const float pillH = 17.0f;
    const float pillX = wide ? bounds.getRight() - pillW - 2.0f
                             : (bounds.getWidth() - pillW) * 0.5f;
    const float pillY = (bounds.getHeight() - pillH) * 0.5f;
    const auto pill = juce::Rectangle<float>(pillX, pillY, pillW, pillH);
    const float pillCorner = pillH * 0.5f;

    // Soft glow around an active pill.
    if (enabled)
    {
        g.setColour(cyan.withAlpha(0.16f));
        g.fillRoundedRectangle(pill.expanded(2.5f, 2.0f), pillCorner + 2.0f);
    }

    g.setGradientFill(juce::ColourGradient(
        enabled ? juce::Colour(28, 150, 235) : juce::Colour(48, 60, 76),
        pill.getX(), pill.getY(),
        enabled ? juce::Colour(10, 86, 170) : juce::Colour(22, 30, 42),
        pill.getX(), pill.getBottom(), false));
    g.fillRoundedRectangle(pill, pillCorner);
    g.setColour(enabled ? cyan.withAlpha(0.92f) : juce::Colour(118, 136, 156).withAlpha(0.70f));
    g.drawRoundedRectangle(pill.reduced(0.5f), pillCorner, 1.05f);
    g.setColour(juce::Colours::white.withAlpha(0.20f));
    g.drawHorizontalLine((int)pill.getY() + 1, pill.getX() + 5.0f, pill.getRight() - 5.0f);

    // Machined thumb with highlight and small drop shadow.
    const float knobD = 12.5f;
    const float knobX = enabled ? pill.getRight() - knobD - 2.0f : pill.getX() + 2.0f;
    const float knobY = pill.getY() + (pillH - knobD) * 0.5f;
    g.setColour(juce::Colour(0, 0, 0).withAlpha(0.35f));
    g.fillEllipse(knobX, knobY + 1.0f, knobD, knobD);
    g.setGradientFill(juce::ColourGradient(
        juce::Colours::white, knobX, knobY,
        juce::Colour(178, 202, 224), knobX, knobY + knobD, false));
    g.fillEllipse(knobX, knobY, knobD, knobD);

    if (!wide)
    {
        g.setColour(juce::Colours::white.withAlpha(0.96f));
        g.setFont(juce::FontOptions(7.5f, juce::Font::bold));
        g.drawText(enabled ? "ON" : "OFF",
                   pill.withTrimmedLeft(enabled ? 2.0f : 18.0f)
                       .withTrimmedRight(enabled ? 18.0f : 2.0f),
                   juce::Justification::centred);
    }

    if (shouldDrawButtonAsHighlighted)
    {
        g.setColour(cyan.withAlpha(0.16f));
        g.drawRoundedRectangle(bounds.reduced(1.0f), 6.0f, 1.0f);
    }
}

void StudioKnobLookAndFeel::drawRotarySlider(
    juce::Graphics& g, int x, int y, int width, int height,
    float sliderPos, float startAngle, float endAngle, juce::Slider& slider)
{
    juce::ignoreUnused(slider);

    const float diameter = (float)juce::jmin(width, height) - 15.0f;
    if (diameter < 18.0f)
        return;

    const float radius = diameter * 0.5f;
    const float cx = (float)x + (float)width * 0.5f;
    const float cy = (float)y + radius + 4.0f;
    const float angle = startAngle + sliderPos * (endAngle - startAngle);
    const float safePosition = juce::jlimit(0.0f, 1.0f, sliderPos);

    // Layered soft shadow under the knob assembly.
    for (int i = 3; i >= 1; --i)
    {
        g.setColour(juce::Colour(0, 0, 0).withAlpha(0.16f));
        g.fillEllipse(cx - radius - 5.0f - (float)i,
                      cy - radius - 3.0f + (float)i,
                      diameter + 10.0f + (float)i * 2.0f,
                      diameter + 10.0f + (float)i * 2.0f);
    }

    // Machined outer bezel with brushed steel gradient.
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(188, 208, 226), cx - radius * 0.7f, cy - radius,
        juce::Colour(32, 46, 62), cx + radius * 0.7f, cy + radius, false));
    g.fillEllipse(cx - radius - 2.4f, cy - radius - 2.4f,
                  diameter + 4.8f, diameter + 4.8f);
    g.setColour(juce::Colour(4, 9, 16).withAlpha(0.95f));
    g.drawEllipse(cx - radius - 1.2f, cy - radius - 1.2f,
                  diameter + 2.4f, diameter + 2.4f, 1.2f);
    g.setColour(juce::Colour(255, 255, 255).withAlpha(0.30f));
    juce::Path bezelHighlight;
    bezelHighlight.addCentredArc(cx, cy, radius + 0.3f, radius + 0.3f, 0.0f,
                                 3.60f, 5.70f, true);
    g.strokePath(bezelHighlight, juce::PathStrokeType(1.1f));

    // Recessed scale channel.
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(10, 17, 26), cx - radius, cy - radius,
        juce::Colour(22, 33, 47), cx + radius, cy + radius, false));
    g.fillEllipse(cx - radius + 1.5f, cy - radius + 1.5f,
                  diameter - 3.0f, diameter - 3.0f);

    // Engraved scale track and illuminated value arc.
    juce::Path track;
    track.addCentredArc(cx, cy, radius - 4.0f, radius - 4.0f, 0.0f,
                        startAngle, endAngle, true);
    g.setColour(juce::Colour(8, 15, 24));
    g.strokePath(track, juce::PathStrokeType(5.4f,
        juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(juce::Colours::white.withAlpha(0.05f));
    g.strokePath(track, juce::PathStrokeType(0.8f,
        juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    if (safePosition > 0.001f)
    {
        juce::Path active;
        active.addCentredArc(cx, cy, radius - 4.0f, radius - 4.0f, 0.0f,
                             startAngle, angle, true);
        g.setColour(cyan.withAlpha(0.16f));
        g.strokePath(active, juce::PathStrokeType(9.0f,
            juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setGradientFill(juce::ColourGradient(
            juce::Colour(46, 190, 255), cx - radius, cy - radius,
            juce::Colour(110, 240, 255), cx + radius, cy + radius, false));
        g.strokePath(active, juce::PathStrokeType(3.0f,
            juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    // Twenty-one etched marks, with stronger five-step markers.
    for (int i = 0; i <= 20; ++i)
    {
        const float t = (float)i / 20.0f;
        const float a = startAngle + (endAngle - startAngle) * t;
        const bool major = (i % 5) == 0;
        const float inner = radius - (major ? 11.5f : 9.0f);
        const float outer = radius - 4.5f;
        const bool passed = t <= safePosition + 0.0001f;
        g.setColour(passed ? cyan.withAlpha(major ? 1.0f : 0.76f)
                           : juce::Colour(126, 148, 170).withAlpha(major ? 0.85f : 0.42f));
        g.drawLine(cx + std::cos(a) * inner, cy + std::sin(a) * inner,
                   cx + std::cos(a) * outer, cy + std::sin(a) * outer,
                   major ? 1.6f : 0.85f);
    }

    // Brushed-metal knob face: layered rim, dark inset, and soft highlight.
    const float faceRadius = radius * 0.68f;
    g.setColour(juce::Colour(3, 8, 15));
    g.fillEllipse(cx - faceRadius - 1.8f, cy - faceRadius - 1.8f,
                  (faceRadius + 1.8f) * 2.0f, (faceRadius + 1.8f) * 2.0f);
    g.setColour(juce::Colour(255, 255, 255).withAlpha(0.10f));
    g.drawEllipse(cx - faceRadius - 1.2f, cy - faceRadius - 1.2f,
                  (faceRadius + 1.2f) * 2.0f, (faceRadius + 1.2f) * 2.0f, 0.7f);

    g.setGradientFill(juce::ColourGradient(
        juce::Colour(236, 242, 248), cx - faceRadius * 0.55f, cy - faceRadius,
        juce::Colour(48, 64, 82), cx + faceRadius * 0.55f, cy + faceRadius, false));
    g.fillEllipse(cx - faceRadius, cy - faceRadius,
                  faceRadius * 2.0f, faceRadius * 2.0f);

    // Concentric machined grooves.
    g.setColour(juce::Colour(20, 32, 46).withAlpha(0.20f));
    g.drawEllipse(cx - faceRadius * 0.88f, cy - faceRadius * 0.88f,
                  faceRadius * 1.76f, faceRadius * 1.76f, 0.7f);
    g.setColour(juce::Colour(255, 255, 255).withAlpha(0.18f));
    g.drawEllipse(cx - faceRadius + 2.0f, cy - faceRadius + 2.0f,
                  faceRadius * 2.0f - 4.0f, faceRadius * 2.0f - 4.0f, 0.8f);

    juce::Path faceHighlight;
    faceHighlight.addCentredArc(cx, cy - faceRadius * 0.03f,
                                faceRadius * 0.82f, faceRadius * 0.82f,
                                0.0f, 3.75f, 5.75f, true);
    g.setColour(juce::Colours::white.withAlpha(0.26f));
    g.strokePath(faceHighlight, juce::PathStrokeType(1.2f));

    // Pointer is a bright inset line with a small luminous tip.
    const float pointerInner = faceRadius * 0.20f;
    const float pointerOuter = faceRadius * 0.82f;
    g.setColour(juce::Colour(6, 14, 24).withAlpha(0.92f));
    g.drawLine(cx + std::cos(angle) * pointerInner,
               cy + std::sin(angle) * pointerInner,
               cx + std::cos(angle) * pointerOuter,
               cy + std::sin(angle) * pointerOuter, 4.2f);
    g.setColour(juce::Colour(86, 232, 255));
    g.drawLine(cx + std::cos(angle) * pointerInner,
               cy + std::sin(angle) * pointerInner,
               cx + std::cos(angle) * pointerOuter,
               cy + std::sin(angle) * pointerOuter, 1.7f);

    // Recessed centre cap with light dot.
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(22, 36, 52), cx - 5.5f, cy - 5.5f,
        juce::Colour(6, 12, 20), cx + 5.5f, cy + 5.5f, false));
    g.fillEllipse(cx - 5.5f, cy - 5.5f, 11.0f, 11.0f);
    g.setColour(juce::Colour(2, 6, 12).withAlpha(0.9f));
    g.drawEllipse(cx - 5.5f, cy - 5.5f, 11.0f, 11.0f, 0.9f);
    g.setColour(juce::Colour(150, 232, 250));
    g.fillEllipse(cx - 2.0f, cy - 2.0f, 4.0f, 4.0f);
}

void StudioButtonLookAndFeel::drawButtonBackground(
    juce::Graphics& g, juce::Button& button,
    const juce::Colour& backgroundColour,
    bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(0.8f);
    if (bounds.getWidth() < 8.0f || bounds.getHeight() < 8.0f)
        return;

    const float corner = juce::jmin(8.0f, bounds.getHeight() * 0.35f);
    auto base = backgroundColour;
    if (shouldDrawButtonAsDown)
        base = base.darker(0.25f);
    else if (shouldDrawButtonAsHighlighted)
        base = base.brighter(0.18f);

    g.setColour(juce::Colour(0, 0, 0).withAlpha(0.40f));
    g.fillRoundedRectangle(bounds.translated(0.0f, 2.0f), corner);

    if (shouldDrawButtonAsHighlighted)
    {
        g.setColour(cyan.withAlpha(0.14f));
        g.fillRoundedRectangle(bounds.expanded(1.5f), corner + 1.5f);
    }

    g.setGradientFill(juce::ColourGradient(
        base.brighter(0.20f), bounds.getX(), bounds.getY(),
        base.darker(0.34f), bounds.getX(), bounds.getBottom(), false));
    g.fillRoundedRectangle(bounds, corner);

    // Glossy top edge and subtle inner glow.
    g.setGradientFill(juce::ColourGradient(
        juce::Colours::white.withAlpha(shouldDrawButtonAsDown ? 0.03f : 0.14f),
        bounds.getX(), bounds.getY(),
        juce::Colours::white.withAlpha(0.0f),
        bounds.getX(), bounds.getY() + bounds.getHeight() * 0.55f, false));
    g.fillRoundedRectangle(bounds.reduced(1.0f), corner - 1.0f);

    g.setColour(juce::Colour(160, 188, 214).withAlpha(
        shouldDrawButtonAsHighlighted ? 0.88f : 0.50f));
    g.drawRoundedRectangle(bounds, corner, 1.0f);

    if (shouldDrawButtonAsHighlighted)
    {
        g.setColour(cyan.withAlpha(0.62f));
        g.drawRoundedRectangle(bounds.reduced(1.4f), corner - 1.0f, 1.0f);
    }
}

void StudioButtonLookAndFeel::drawButtonText(
    juce::Graphics& g, juce::TextButton& button,
    bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    juce::ignoreUnused(shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);
    const auto textColour = button.findColour(
        button.getToggleState() ? juce::TextButton::textColourOnId
                                : juce::TextButton::textColourOffId);
    g.setFont(juce::FontOptions(10.5f, juce::Font::bold));
    const auto area = button.getLocalBounds().reduced(5, 2);
    if (button.isEnabled())
    {
        g.setColour(juce::Colour(0, 0, 0).withAlpha(0.45f));
        g.drawFittedText(button.getButtonText(), area.translated(0, 1),
                         juce::Justification::centred, 1, 0.82f);
    }
    g.setColour(textColour);
    g.drawFittedText(button.getButtonText(), area,
                     juce::Justification::centred, 1, 0.82f);
}

void StudioComboBoxLookAndFeel::drawComboBox(
    juce::Graphics& g, int width, int height, bool isButtonDown,
    int buttonX, int buttonY, int buttonW, int buttonH, juce::ComboBox& box)
{
    juce::ignoreUnused(buttonX, buttonY, buttonW, buttonH);
    const auto r = juce::Rectangle<float>(0.0f, 0.0f, (float)width, (float)height).reduced(0.5f);
    if (r.getWidth() < 6.0f || r.getHeight() < 6.0f)
        return;

    const float corner = juce::jmin(8.0f, r.getHeight() * 0.32f);
    g.setColour(juce::Colour(0, 0, 0).withAlpha(0.38f));
    g.fillRoundedRectangle(r.translated(0.0f, 1.5f), corner);

    g.setGradientFill(juce::ColourGradient(
        isButtonDown ? juce::Colour(12, 21, 33) : juce::Colour(18, 28, 42),
        r.getX(), r.getY(),
        juce::Colour(6, 11, 18), r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle(r, corner);
    g.setColour(juce::Colour(255, 255, 255).withAlpha(0.07f));
    g.drawHorizontalLine((int)r.getY() + 1, r.getX() + 6.0f, r.getRight() - 6.0f);
    g.setColour(box.hasKeyboardFocus(false) ? cyan.withAlpha(0.85f)
                                            : juce::Colour(96, 122, 150).withAlpha(0.62f));
    g.drawRoundedRectangle(r, corner, 1.0f);

    // Animated-looking chevron on the right.
    const float cx = r.getRight() - 13.0f;
    const float cy = r.getCentreY();
    juce::Path chevron;
    chevron.startNewSubPath(cx - 4.2f, cy - 2.0f);
    chevron.lineTo(cx, cy + 2.6f);
    chevron.lineTo(cx + 4.2f, cy - 2.0f);
    g.setColour(cyan.withAlpha(0.92f));
    g.strokePath(chevron, juce::PathStrokeType(1.6f,
        juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

juce::Font StudioComboBoxLookAndFeel::getComboBoxFont(juce::ComboBox&)
{
    return juce::Font(juce::FontOptions(11.5f, juce::Font::bold));
}

MainComponent::MainComponent()
{

    titleLabel.setText("Voice Vocal Studio", juce::dontSendNotification);
    titleLabel.setFont(juce::FontOptions(27.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, bright);
    addAndMakeVisible(titleLabel);

    subtitleLabel.setText(juce::String::fromUTF8("Hát hay hơn - Truyền cảm hơn"), juce::dontSendNotification);
    subtitleLabel.setFont(juce::FontOptions(14.0f, juce::Font::italic));
    subtitleLabel.setColour(juce::Label::textColourId, muted);
    addAndMakeVisible(subtitleLabel);

    deviceLabel.setText(juce::String::fromUTF8("OUTPUT 1 - MAIN"), juce::dontSendNotification);
    deviceLabel.setFont(juce::FontOptions(10.0f, juce::Font::bold));
    deviceLabel.setColour(juce::Label::textColourId, muted);
    addAndMakeVisible(deviceLabel);

    deviceSelector.setSelectedId(0, juce::dontSendNotification);
    deviceSelector.setEnabled(true);
    deviceSelector.onChange = [this] { selectAudioOutputDevice(); };
    deviceSelector.setColour(juce::ComboBox::backgroundColourId, juce::Colour(12, 18, 27));
    deviceSelector.setColour(juce::ComboBox::textColourId, bright);
    deviceSelector.setColour(juce::ComboBox::outlineColourId, edge);
    deviceSelector.setLookAndFeel(&comboLookAndFeel);
    addAndMakeVisible(deviceSelector);

    connectionLabel.setText(juce::String::fromUTF8("*  ÂM THANH SẴN SÀNG  |  MẶC ĐỊNH"), juce::dontSendNotification);
    connectionLabel.setFont(juce::FontOptions(12.0f, juce::Font::bold));
    connectionLabel.setColour(juce::Label::textColourId, green);
    addAndMakeVisible(connectionLabel);

    styleToggle(monitorToggle);
    monitorToggle.setToggleState(false, juce::dontSendNotification);
    monitorToggle.setButtonText(juce::String::fromUTF8("MONITOR OUTPUT: TẮT"));
    monitorEnabled.store(false);
    addAndMakeVisible(monitorToggle);

    for (size_t i = 0; i < groupToggles.size(); ++i)
    {
        auto& toggle = groupToggles[i];
        styleToggle(toggle);
        toggle.setToggleState(true, juce::dontSendNotification);
        groupEnabled[i].store(true);
        toggle.onClick = [this, i]
        {
            const bool enabled = groupToggles[i].getToggleState();
            groupEnabled[i].store(enabled);
            groupToggles[i].setButtonText(enabled ? juce::String::fromUTF8("BẬT") : juce::String::fromUTF8("TẮT"));
        };
        addAndMakeVisible(toggle);
    }

    // Left: input and output gain.
    addParameter(juce::String::fromUTF8("Độ lợi đầu vào"), -12.0, 24.0, 0.0, " dB", 0);
    addParameter(juce::String::fromUTF8("Độ lợi đầu ra"), -24.0, 12.0, 0.0, " dB", 0);

    // Seven-band parametric EQ with two additional vocal-presence shaping points.
    addParameter(juce::String::fromUTF8("TRẦM  |  80 Hz"), -12.0, 12.0, 3.0, " dB", 1);
    addParameter(juce::String::fromUTF8("TRẦM VỪA  |  250 Hz"), -12.0, 12.0, 1.5, " dB", 1);
    addParameter(juce::String::fromUTF8("THÂN  |  500 Hz"), -12.0, 12.0, 0.0, " dB", 1);
    addParameter("TRUNG  |  1,0 kHz", -12.0, 12.0, 0.0, " dB", 1);
    addParameter(juce::String::fromUTF8("HIỆN DIỆN  |  2,0 kHz"), -12.0, 12.0, 0.0, " dB", 1);
    addParameter(juce::String::fromUTF8("CAO VỪA  |  4,0 kHz"), -12.0, 12.0, 2.0, " dB", 1);
    addParameter("CAO  |  12 kHz", -12.0, 12.0, 1.0, " dB", 1);

    addParameter(juce::String::fromUTF8("Ngưỡng"), -60.0, 0.0, -18.0, " dB", 2);
    addParameter(juce::String::fromUTF8("Tỷ lệ nén"), 1.0, 12.0, 3.0, " : 1", 2);
    addParameter(juce::String::fromUTF8("Thời gian tấn công"), 1.0, 100.0, 10.0, " ms", 2);
    addParameter(juce::String::fromUTF8("Thời gian nhả"), 10.0, 500.0, 150.0, " ms", 2);

    addParameter(juce::String::fromUTF8("Ngưỡng"), -60.0, 0.0, -30.0, " dB", 3);
    addParameter(juce::String::fromUTF8("Tần số"), 2000.0, 12000.0, 6000.0, " Hz", 3);

    addParameter(juce::String::fromUTF8("Độ hiện diện"), 0.0, 100.0, 60.0, " %", 4);
    addParameter(juce::String::fromUTF8("Độ ấm"), 0.0, 100.0, 58.0, " %", 4);
    addParameter(juce::String::fromUTF8("Độ thoáng"), 0.0, 100.0, 60.0, " %", 4);

    addParameter(juce::String::fromUTF8("Ngưỡng"), -80.0, 0.0, -50.0, " dB", 5);
    addParameter(juce::String::fromUTF8("Thời gian giữ"), 0.0, 500.0, 200.0, " ms", 5);
    addParameter(juce::String::fromUTF8("Thời gian nhả"), 0.0, 1000.0, 300.0, " ms", 5);

    addParameter(juce::String::fromUTF8("Âm trầm"), -12.0, 12.0, 2.0, " dB", 6);
    addParameter(juce::String::fromUTF8("Âm trung"), -12.0, 12.0, 0.0, " dB", 6);
    addParameter(juce::String::fromUTF8("Âm cao"), -12.0, 12.0, 2.0, " dB", 6);

    addParameter(juce::String::fromUTF8("Tỷ lệ hòa trộn"), 0.0, 100.0, 20.0, " %", 7);
    addParameter(juce::String::fromUTF8("Không gian phòng"), 0.0, 100.0, 50.0, " %", 7);
    addParameter(juce::String::fromUTF8("Thời gian"), 0.1, 5.0, 1.8, " s", 7);

    reverbTypeSelector.addItem("ROOM", 1);
    reverbTypeSelector.addItem("HALL", 2);
    reverbTypeSelector.addItem("PLATE", 3);
    reverbTypeSelector.addItem("CHAMBER", 4);
    reverbTypeSelector.addItem("SPRING", 5);
    reverbTypeSelector.addItem("STUDIO", 6);
    reverbTypeSelector.addItem("VOCAL STUDIO", 7);
    reverbTypeSelector.addItem("WARM HALL", 8);
    reverbTypeSelector.addItem("LARGE HALL", 9);
    reverbTypeSelector.addItem("BLEND", 10);
    reverbTypeSelector.setSelectedId(reverbStyle.load() + 1, juce::dontSendNotification);
    reverbTypeSelector.setColour(juce::ComboBox::backgroundColourId, juce::Colour(9, 15, 23));
    reverbTypeSelector.setColour(juce::ComboBox::textColourId, bright);
    reverbTypeSelector.setColour(juce::ComboBox::outlineColourId, edge);
    reverbTypeSelector.setLookAndFeel(&comboLookAndFeel);
    reverbTypeSelector.onChange = [this]
    {
        reverbStyle.store(reverbTypeSelector.getSelectedId() - 1);
        statusLabel.setText(juce::String::fromUTF8("Đã chọn kiểu vang: ")
                            + reverbTypeSelector.getText(), juce::dontSendNotification);
    };
    addAndMakeVisible(reverbTypeSelector);
    reverbAdvancedButton.setLookAndFeel(&buttonLookAndFeel);
    reverbAdvancedButton.setColour(juce::TextButton::buttonColourId, juce::Colour(39, 55, 73));
    reverbAdvancedButton.setColour(juce::TextButton::textColourOffId, bright);
    reverbAdvancedButton.onClick = [this] { showReverbAdvanced(); };
    addAndMakeVisible(reverbAdvancedButton);

    auto configureEchoSlider = [this](juce::Label& label, juce::Slider& slider,
                                      const juce::String& caption,
                                      double minimum, double maximum,
                                      double initial, const juce::String& suffix)
    {
        label.setText(caption, juce::dontSendNotification);
        // Match the exact label and rotary-control styling used by the other studio knobs.
        label.setFont(juce::FontOptions(11.0f, juce::Font::bold));
        label.setColour(juce::Label::textColourId, bright);
        label.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setLookAndFeel(&echoKnobLookAndFeel);
        slider.setRotaryParameters(juce::MathConstants<float>::pi * 1.2f,
                                   juce::MathConstants<float>::pi * 2.8f, true);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 76, 20);
        slider.setRange(minimum, maximum, 0.1);
        slider.setValue(initial, juce::dontSendNotification);
        slider.setDoubleClickReturnValue(true, initial);
        slider.setTextValueSuffix(suffix);
        slider.setColour(juce::Slider::textBoxTextColourId, bright);
        slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(6, 11, 19));
        slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(80, 104, 130));
        addAndMakeVisible(slider);
    };
    configureEchoSlider(echoMixLabel, echoMixSlider,
        juce::String::fromUTF8("ĐỘ HIỆN DIỆN"), 0.0, 100.0, echoMixPercent.load(), "%");
    configureEchoSlider(echoDelayLabel, echoDelaySlider,
        juce::String::fromUTF8("THỜI GIAN TRỄ"), 70.0, 650.0, echoDelayMs.load(), "ms");
    configureEchoSlider(echoFeedbackLabel, echoFeedbackSlider,
        juce::String::fromUTF8("ĐỘ LẶP"), 0.0, 75.0, echoFeedbackPercent.load(), "%");

    styleToggle(echoEnabledToggle);
    echoEnabledToggle.setClickingTogglesState(true);
    echoEnabledToggle.setToggleState(echoEnabled.load(), juce::dontSendNotification);
    echoEnabledToggle.setColour(juce::ToggleButton::textColourId, bright);
    echoEnabledToggle.setColour(juce::ToggleButton::tickColourId, green);
    echoEnabledToggle.onClick = [this]
    {
        const bool enabled = echoEnabledToggle.getToggleState();
        echoEnabled.store(enabled);
        echoEnabledToggle.setButtonText(enabled
            ? juce::String::fromUTF8("BẬT")
            : juce::String::fromUTF8("TẮT"));
    };
    echoEnabledToggle.setButtonText(juce::String::fromUTF8("TẮT"));
    addAndMakeVisible(echoEnabledToggle);

    echoMixSlider.onValueChange = [this]
    {
        echoMixPercent.store((float)echoMixSlider.getValue());
    };
    echoDelaySlider.onValueChange = [this]
    {
        echoDelayMs.store((float)echoDelaySlider.getValue());
    };
    echoFeedbackSlider.onValueChange = [this]
    {
        echoFeedbackPercent.store((float)echoFeedbackSlider.getValue());
    };

    masterVolumeLabel.setText("MAIN MIX", juce::dontSendNotification);
    masterVolumeLabel.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    masterVolumeLabel.setColour(juce::Label::textColourId, bright);
    addAndMakeVisible(masterVolumeLabel);

    masterValueLabel.setText("0.0 dB", juce::dontSendNotification);
    masterValueLabel.setFont(juce::FontOptions(13.0f, juce::Font::bold));
    masterValueLabel.setColour(juce::Label::textColourId, bright);
    masterValueLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(masterValueLabel);

    masterVolumeSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    masterVolumeSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    masterVolumeSlider.setRange(-24.0, 12.0, 0.1);
    masterVolumeSlider.setValue(0.0);
    masterVolumeSlider.setColour(juce::Slider::trackColourId, blue);
    masterVolumeSlider.setColour(juce::Slider::backgroundColourId, juce::Colour(8, 14, 22));
    masterVolumeSlider.setColour(juce::Slider::thumbColourId, cyan);
    masterVolumeSlider.onValueChange = [this]
    {
        const auto db = (float)masterVolumeSlider.getValue();
        masterVolumeLinear.store(juce::Decibels::decibelsToGain(db));
        masterValueLabel.setText(juce::String(db, 1) + " dB", juce::dontSendNotification);
    };
    addAndMakeVisible(masterVolumeSlider);

    presetSelector.addItem(juce::String::fromUTF8("Giọng nam ấm áp"), 1);
    presetSelector.addItem(juce::String::fromUTF8("Giọng nam dày"), 2);
    presetSelector.addItem(juce::String::fromUTF8("Karaoke nhạc nhẹ"), 3);
    presetSelector.addItem(juce::String::fromUTF8("Giọng mượt mà"), 4);
    presetSelector.addItem(juce::String::fromUTF8("Giọng sáng rõ"), 5);
    presetSelector.addItem(juce::String::fromUTF8("Giọng trầm ấm"), 6);
    presetSelector.addItem(juce::String::fromUTF8("Giọng sân khấu"), 7);
    presetSelector.addItem(juce::String::fromUTF8("Giọng truyền cảm"), 8);
    presetSelector.addItem(juce::String::fromUTF8("Karaoke tự nhiên"), 9);
    presetSelector.addItem(juce::String::fromUTF8("MC nam trầm"), 10);
    presetSelector.addItem(juce::String::fromUTF8("MC nữ trung âm"), 11);
    presetSelector.addItem(juce::String::fromUTF8("Nữ cao sáng"), 12);
    presetSelector.addItem(juce::String::fromUTF8("Nữ thanh thoát"), 13);
    presetSelector.addItem(juce::String::fromUTF8("Nữ trữ tình"), 14);
    presetSelector.addItem(juce::String::fromUTF8("Nữ trầm ấm"), 15);
    presetSelector.addItem(juce::String::fromUTF8("Nữ Pop hiện đại"), 16);
    presetSelector.addItem(juce::String::fromUTF8("Nữ Bolero trữ tình"), 17);
    presetSelector.addItem(juce::String::fromUTF8("Nữ sân khấu"), 18);
    presetSelector.addItem(juce::String::fromUTF8("Nữ Acoustic tự nhiên"), 19);
    presetSelector.setSelectedId(1);
    presetSelector.onChange = [this]
    {
        const int selectedId = presetSelector.getSelectedId();
        if (selectedId >= 1000)
        {
            const auto index = (size_t)(selectedId - 1000);
            if (index < userPresetFiles.size())
                loadPresetFromFile(userPresetFiles[index]);
        }
        else
        {
            applyBuiltInPreset(selectedId);
        }
    };
    refreshUserPresets();
    applyBuiltInPreset(1);
    presetSelector.setColour(juce::ComboBox::backgroundColourId, juce::Colour(11, 17, 25));
    presetSelector.setColour(juce::ComboBox::textColourId, bright);
    presetSelector.setColour(juce::ComboBox::outlineColourId, edge);
    presetSelector.setLookAndFeel(&comboLookAndFeel);
    addAndMakeVisible(presetSelector);

    auto styleTextButton = [this](juce::TextButton& button, juce::Colour colour)
    {
        button.setLookAndFeel(&buttonLookAndFeel);
        button.setColour(juce::TextButton::buttonColourId, colour);
        button.setColour(juce::TextButton::buttonOnColourId, colour.brighter(0.15f));
        button.setColour(juce::TextButton::textColourOffId, bright);
        button.setColour(juce::TextButton::textColourOnId, bright);
    };
    styleTextButton(savePresetButton, juce::Colour(39, 55, 73));
    styleTextButton(managePresetButton, juce::Colour(39, 55, 73));
    styleTextButton(processButton, juce::Colour(15, 108, 202));
    styleTextButton(bypassButton, juce::Colour(25, 71, 113));
    styleTextButton(resetButton, juce::Colour(49, 58, 71));
    styleTextButton(settingsButton, juce::Colour(49, 58, 71));
    styleTextButton(pitchCorrectionButton, juce::Colour(18, 91, 145));
    styleTextButton(vocalLevelingButton, juce::Colour(18, 105, 145));
    styleTextButton(vocalLimiterButton, juce::Colour(39, 75, 112));
    styleTextButton(vocalSmoothButton, juce::Colour(70, 83, 120));
    styleTextButton(warmthBodyButton, juce::Colour(105, 67, 39));
    styleTextButton(vocalClarityButton, juce::Colour(39, 92, 91));
    styleTextButton(breathControlButton, juce::Colour(64, 76, 112));
    styleTextButton(vocalExciterButton, juce::Colour(88, 63, 112));
    addAndMakeVisible(savePresetButton);
    addAndMakeVisible(managePresetButton);
    addAndMakeVisible(processButton);
    addAndMakeVisible(bypassButton);
    addAndMakeVisible(resetButton);
    addAndMakeVisible(settingsButton);
    addAndMakeVisible(pitchCorrectionButton);
    addAndMakeVisible(vocalLevelingButton);
    addAndMakeVisible(vocalLimiterButton);
    addAndMakeVisible(vocalSmoothButton);
    addAndMakeVisible(warmthBodyButton);
    addAndMakeVisible(vocalClarityButton);
    addAndMakeVisible(breathControlButton);
    addAndMakeVisible(vocalExciterButton);
    pitchCorrectionButton.onClick = [this] { showPitchCorrectionModule(); };
    vocalLevelingButton.onClick = [this] { showVocalLevelingModule(); };
    vocalLimiterButton.onClick = [this] { showVocalLimiterModule(); };
    vocalSmoothButton.onClick = [this] { showVocalSmoothModule(); };
    warmthBodyButton.onClick = [this] { showWarmthBodyModule(); };
    vocalClarityButton.onClick = [this] { showVocalClarityModule(); };
    breathControlButton.onClick = [this] { showBreathControlModule(); };
    vocalExciterButton.onClick = [this] { showVocalExciterModule(); };

    statusLabel.setText(juce::String::fromUTF8("Sẵn sàng - các bộ xử lý đang ở chế độ giao diện"), juce::dontSendNotification);
    statusLabel.setFont(juce::FontOptions(10.5f));
    statusLabel.setColour(juce::Label::textColourId, muted);
    addAndMakeVisible(statusLabel);

    monitorToggle.onClick = [this]
    {
        bool enabled = monitorToggle.getToggleState();
        if (enabled && monitorDeviceManager.getCurrentAudioDevice() == nullptr)
        {
            enabled = false;
            monitorToggle.setToggleState(false, juce::dontSendNotification);
            statusLabel.setText(juce::String::fromUTF8(
                "Chưa chọn thiết bị Monitor Output. Mở CÀI ĐẶT và chọn tai nghe/loa kiểm âm trước."),
                juce::dontSendNotification);
        }
        monitorEnabled.store(enabled, std::memory_order_release);
        monitorToggle.setButtonText(enabled
            ? juce::String::fromUTF8("MONITOR OUTPUT: BẬT")
            : juce::String::fromUTF8("MONITOR OUTPUT: TẮT"));
        if (enabled)
            statusLabel.setText(juce::String::fromUTF8(
                "Monitor đang nghe qua thiết bị đã chọn. Main Output vẫn phát độc lập."),
                juce::dontSendNotification);
        else if (monitorDeviceManager.getCurrentAudioDevice() != nullptr)
            statusLabel.setText(juce::String::fromUTF8(
                "Đã tắt nghe kiểm âm. Main Output vẫn tiếp tục phát."),
                juce::dontSendNotification);
    };

    processButton.onClick = [this]
    {
        processingEnabled.store(!processingEnabled.load());
        processButton.setButtonText(processingEnabled.load() ? juce::String::fromUTF8("DỪNG XỬ LÝ") : juce::String::fromUTF8("BẬT XỬ LÝ"));
        statusLabel.setText(processingEnabled.load()
            ? juce::String::fromUTF8("Đã bật chuỗi xử lý tín hiệu")
            : juce::String::fromUTF8("Đã tắt xử lý tín hiệu"), juce::dontSendNotification);
    };
    bypassButton.onClick = [this]
    {
        bypassEnabled.store(!bypassEnabled.load());
        statusLabel.setText(bypassEnabled.load() ? juce::String::fromUTF8("BỎ QUA - tín hiệu trực tiếp")
                                                 : juce::String::fromUTF8("Đã tắt chế độ bỏ qua"), juce::dontSendNotification);
    };
    resetButton.onClick = [this]
    {
        for (auto& group : groups)
            for (auto& control : group)
                control->slider.setValue(control->slider.getDoubleClickReturnValue(),
                                         juce::sendNotification);
        masterVolumeSlider.setValue(0.0, juce::sendNotification);
        statusLabel.setText(juce::String::fromUTF8("Đã đưa các giá trị về mặc định"), juce::dontSendNotification);
    };
    savePresetButton.onClick = [this]
    {
        const auto directory = getUserPresetDirectory();
        directory.createDirectory();
        presetFileChooser = std::make_unique<juce::FileChooser>(
            juce::String::fromUTF8("Lưu cấu hình người dùng"),
            directory.getChildFile("CauHinhMoi.vvpreset"), "*.vvpreset");
        juce::Component::SafePointer<MainComponent> safeThis(this);
        presetFileChooser->launchAsync(juce::FileBrowserComponent::saveMode
                                       | juce::FileBrowserComponent::canSelectFiles,
            [safeThis](const juce::FileChooser& chooser)
            {
                if (safeThis == nullptr)
                    return;
                auto file = chooser.getResult();
                if (file == juce::File())
                    return;
                if (!file.hasFileExtension("vvpreset"))
                    file = file.withFileExtension("vvpreset");
                safeThis->savePresetToFile(file);
            });
    };
    managePresetButton.onClick = [this] { showPresetManager(); };
    settingsButton.onClick = [this]
    {
        showAudioSettings();
    };
    aboutButton.setLookAndFeel(&buttonLookAndFeel);
    aboutButton.onClick = [this] { showAbout(); };
    addAndMakeVisible(aboutButton);

    setSize(1180, 900);
    resized();
    setAudioChannels(1, 2);

    // Prepare the Monitor device manager without opening Windows' default output.
    // The user must explicitly choose the Monitor Output device in Audio Settings.
    juce::XmlElement monitorDeviceState("DEVICESETUP");
    monitorDeviceState.setAttribute("audioInputDeviceName", "");
    monitorDeviceState.setAttribute("audioOutputDeviceName", "");
    const auto monitorInitError = monitorDeviceManager.initialise(
        0, 2, &monitorDeviceState, false);
    monitorOutputPlayer.setSource(&monitorOutputSource);
    monitorDeviceManager.addAudioCallback(&monitorOutputPlayer);
    
    // INPUT 2 uses its own capture device manager. No default device is opened
    // automatically, so it cannot silently duplicate INPUT 1.
    juce::XmlElement input2DeviceState("DEVICESETUP");
    input2DeviceState.setAttribute("audioInputDeviceName", "");
    input2DeviceState.setAttribute("audioOutputDeviceName", "");
    const auto input2InitError = input2DeviceManager.initialise(
        1, 0, &input2DeviceState, false);
    input2DeviceManager.addAudioCallback(&input2Capture);
    if (input2InitError.isNotEmpty())
        statusLabel.setText(juce::String::fromUTF8("INPUT 2 chưa sẵn sàng: ")
                            + input2InitError, juce::dontSendNotification);
    if (monitorInitError.isNotEmpty())
        statusLabel.setText(juce::String::fromUTF8("Monitor Output chưa sẵn sàng: ")
                            + monitorInitError, juce::dontSendNotification);

    startTimerHz(30);
}

MainComponent::~MainComponent()
{
    stopTimer();
    for (auto& toggle : groupToggles)
        toggle.setLookAndFeel(nullptr);
    monitorToggle.setLookAndFeel(nullptr);
    deviceSelector.setLookAndFeel(nullptr);
    reverbTypeSelector.setLookAndFeel(nullptr);
    presetSelector.setLookAndFeel(nullptr);
    juce::TextButton* styledButtons[] {
        &savePresetButton, &managePresetButton, &processButton, &bypassButton,
        &resetButton, &settingsButton, &aboutButton, &pitchCorrectionButton, &vocalLevelingButton,
        &vocalLimiterButton, &vocalSmoothButton, &warmthBodyButton,
        &vocalClarityButton, &breathControlButton, &vocalExciterButton,
        &reverbAdvancedButton
    };
    for (auto* button : styledButtons)
        button->setLookAndFeel(nullptr);

    input2DeviceManager.removeAudioCallback(&input2Capture);
    input2DeviceManager.closeAudioDevice();
    monitorDeviceManager.removeAudioCallback(&monitorOutputPlayer);
    monitorOutputPlayer.setSource(nullptr);
    monitorDeviceManager.closeAudioDevice();
    shutdownAudio();
}

void MainComponent::applyBuiltInPreset(int presetId)
{
    static const double presetValues[19][8][7] =
    {
        {
            { 0.0, 0.0 },
            { 3.0, 1.5, 0.0, 0.0, 0.0, 2.0, 1.0 },
            { -22.0, 2.5, 10.0, 160.0 },
            { -32.0, 6200.0 },
            { 62.0, 60.0, 58.0 },
            { -52.0, 180.0, 280.0 },
            { 2.0, 0.0, 2.0 },
            { 22.0, 48.0, 1.7 }
        },
        {
            { 0.0, 0.0 },
            { 4.0, 2.0, 0.0, 0.0, 0.0, 1.5, 0.5 },
            { -24.0, 3.0, 8.0, 140.0 },
            { -30.0, 6000.0 },
            { 64.0, 64.0, 55.0 },
            { -50.0, 220.0, 320.0 },
            { 3.0, 1.0, 1.5 },
            { 18.0, 42.0, 1.5 }
        },
        {
            { 0.0, 0.0 },
            { 2.0, 1.0, 0.0, 0.0, 0.0, 2.0, 2.0 },
            { -20.0, 2.0, 15.0, 180.0 },
            { -34.0, 6500.0 },
            { 58.0, 55.0, 65.0 },
            { -55.0, 200.0, 350.0 },
            { 1.5, 0.0, 2.5 },
            { 28.0, 60.0, 2.2 }
        },
        {
            { 0.0, 0.0 },
            { 2.0, 1.0, 0.0, 0.0, 0.0, -1.5, -1.0 },
            { -24.0, 2.2, 15.0, 180.0 },
            { -36.0, 5800.0 },
            { 54.0, 58.0, 48.0 },
            { -54.0, 220.0, 320.0 },
            { 1.5, 0.0, -1.0 },
            { 24.0, 52.0, 1.9 }
        },
        {
            { 0.0, 0.0 },
            { 1.0, 0.0, 0.0, 0.0, 0.0, 2.5, 2.0 },
            { -23.0, 2.5, 8.0, 130.0 },
            { -32.0, 6500.0 },
            { 68.0, 52.0, 68.0 },
            { -50.0, 180.0, 260.0 },
            { 0.0, 1.0, 2.0 },
            { 16.0, 40.0, 1.3 }
        },
        {
            { 0.0, 0.0 },
            { 4.0, 2.0, 0.0, 0.0, 0.0, -0.5, -1.0 },
            { -23.0, 2.8, 12.0, 170.0 },
            { -32.0, 6000.0 },
            { 55.0, 68.0, 48.0 },
            { -52.0, 200.0, 300.0 },
            { 3.0, 0.0, -1.0 },
            { 20.0, 48.0, 1.6 }
        },
        {
            { 0.0, 0.0 },
            { 3.0, 1.0, 0.0, 0.0, 0.0, 2.0, 1.5 },
            { -26.0, 3.0, 8.0, 150.0 },
            { -33.0, 6200.0 },
            { 68.0, 58.0, 62.0 },
            { -50.0, 180.0, 280.0 },
            { 2.0, 0.0, 2.0 },
            { 30.0, 65.0, 2.4 }
        },
        {
            { 0.0, 0.0 },
            { 2.0, 1.0, 0.0, 0.0, 0.0, 1.0, 0.5 },
            { -25.0, 2.4, 18.0, 220.0 },
            { -35.0, 6000.0 },
            { 60.0, 62.0, 54.0 },
            { -55.0, 250.0, 380.0 },
            { 2.0, 1.0, 0.0 },
            { 28.0, 58.0, 2.2 }
        },
        {
            { 0.0, 0.0 },
            { 2.0, 1.0, 0.0, 0.0, 0.0, 1.0, 1.0 },
            { -21.0, 2.0, 15.0, 180.0 },
            { -34.0, 6200.0 },
            { 58.0, 56.0, 58.0 },
            { -56.0, 220.0, 350.0 },
            { 1.0, 0.0, 1.0 },
            { 20.0, 50.0, 1.8 }
        },
        {
            { 0.0, 0.0 },
            { 2.5, 1.5, 0.0, -0.5, 0.0, 1.0, 0.5 },
            { -24.0, 2.8, 12.0, 180.0 },
            { -32.0, 6200.0 },
            { 56.0, 62.0, 50.0 },
            { -54.0, 180.0, 300.0 },
            { 2.0, 0.5, 1.0 },
            { 15.0, 38.0, 1.4 }
        },
        {
            { 0.0, 0.0 },
            { 0.5, 0.5, 0.0, 0.5, 0.0, 1.5, 1.0 },
            { -26.0, 2.5, 8.0, 160.0 },
            { -34.0, 6800.0 },
            { 58.0, 48.0, 58.0 },
            { -56.0, 160.0, 280.0 },
            { 0.0, 0.5, 1.5 },
            { 14.0, 36.0, 1.3 }
        },
        {
            { 0.0, 0.0 },
            { -1.0, 0.0, 0.0, 0.5, 0.0, 1.0, 1.5 },
            { -28.0, 2.2, 6.0, 140.0 },
            { -36.0, 7200.0 },
            { 54.0, 45.0, 62.0 },
            { -58.0, 140.0, 250.0 },
            { -0.5, 0.0, 1.0 },
            { 12.0, 34.0, 1.2 }
        },
        {
            { 0.0, 0.0 },
            { 0.0, 0.0, 0.0, 0.0, 0.0, 1.5, 2.0 },
            { -27.0, 2.5, 8.0, 160.0 },
            { -36.0, 7000.0 },
            { 60.0, 48.0, 70.0 },
            { -56.0, 150.0, 260.0 },
            { 0.0, 0.0, 1.5 },
            { 18.0, 42.0, 1.5 }
        },
        {
            { 0.0, 0.0 },
            { 0.5, 1.0, 0.0, 0.0, 0.0, 1.0, 1.0 },
            { -25.0, 2.6, 10.0, 190.0 },
            { -34.0, 6500.0 },
            { 58.0, 56.0, 62.0 },
            { -54.0, 180.0, 300.0 },
            { 0.5, 0.5, 1.0 },
            { 24.0, 52.0, 1.8 }
        },
        // 15: Nữ trầm ấm
        {
            { 0.0, 0.0 },
            { 1.5, 1.0, 0.5, 0.0, -0.5, 0.0, -0.5 },
            { -25.0, 2.4, 12.0, 175.0 },
            { -35.0, 5900.0 },
            { 58.0, 66.0, 52.0 },
            { -54.0, 190.0, 300.0 },
            { 1.0, 0.0, -0.5 },
            { 22.0, 50.0, 1.8 }
        },
        // 16: Nữ Pop hiện đại
        {
            { 0.0, 0.0 },
            { 0.0, -0.5, -0.5, 0.5, 1.5, 2.0, 2.0 },
            { -26.0, 2.8, 8.0, 135.0 },
            { -34.0, 7200.0 },
            { 70.0, 52.0, 72.0 },
            { -52.0, 150.0, 250.0 },
            { 0.0, 1.0, 2.0 },
            { 20.0, 44.0, 1.5 }
        },
        // 17: Nữ Bolero trữ tình
        {
            { 0.0, 0.0 },
            { 1.0, 1.0, 0.5, 0.0, 0.0, -0.5, -1.0 },
            { -23.0, 2.2, 15.0, 210.0 },
            { -37.0, 5600.0 },
            { 56.0, 64.0, 50.0 },
            { -56.0, 240.0, 360.0 },
            { 1.0, 0.0, -0.5 },
            { 28.0, 58.0, 2.1 }
        },
        // 18: Nữ sân khấu
        {
            { 0.0, 0.0 },
            { 0.5, 0.0, -0.5, 0.5, 1.5, 2.0, 2.5 },
            { -28.0, 3.2, 6.0, 125.0 },
            { -36.0, 7600.0 },
            { 72.0, 48.0, 76.0 },
            { -50.0, 130.0, 230.0 },
            { 0.0, 1.0, 2.5 },
            { 30.0, 62.0, 2.3 }
        },
        // 19: Nữ Acoustic tự nhiên
        {
            { 0.0, 0.0 },
            { 0.5, 0.5, 0.0, 0.0, 0.5, 1.0, 1.0 },
            { -22.0, 2.0, 18.0, 220.0 },
            { -38.0, 6200.0 },
            { 62.0, 58.0, 64.0 },
            { -58.0, 260.0, 400.0 },
            { 0.5, 0.0, 1.0 },
            { 18.0, 46.0, 1.6 }
        }
    };
    static const int parameterCounts[8] = { 2, 7, 4, 2, 3, 3, 3, 3 };
    static const juce::String presetNames[19] =
    {
        juce::String::fromUTF8("Giọng nam ấm áp"), juce::String::fromUTF8("Giọng nam dày"), juce::String::fromUTF8("Karaoke nhạc nhẹ"),
        juce::String::fromUTF8("Giọng mượt mà"), juce::String::fromUTF8("Giọng sáng rõ"), juce::String::fromUTF8("Giọng trầm ấm"),
        juce::String::fromUTF8("Giọng sân khấu"), juce::String::fromUTF8("Giọng truyền cảm"), juce::String::fromUTF8("Karaoke tự nhiên"),
        juce::String::fromUTF8("MC nam trầm"), juce::String::fromUTF8("MC nữ trung âm"), juce::String::fromUTF8("Nữ cao sáng"),
        juce::String::fromUTF8("Nữ thanh thoát"), juce::String::fromUTF8("Nữ trữ tình"),
        juce::String::fromUTF8("Nữ trầm ấm"), juce::String::fromUTF8("Nữ Pop hiện đại"),
        juce::String::fromUTF8("Nữ Bolero trữ tình"), juce::String::fromUTF8("Nữ sân khấu"),
        juce::String::fromUTF8("Nữ Acoustic tự nhiên")
    };

    if (presetId < 1 || presetId > 19)
        return;

    const int presetIndex = presetId - 1;
    // Built-in vocal presets also leave Input/Output untouched.
    for (int group = 1; group < 8; ++group)
    {
        for (int parameter = 0; parameter < parameterCounts[group]; ++parameter)
        {
            auto& slider = groups[(size_t)group][(size_t)parameter]->slider;
            slider.setValue(presetValues[presetIndex][group][parameter],
                            juce::sendNotification);
        }

        groupToggles[(size_t)group].setToggleState(true, juce::dontSendNotification);
        groupEnabled[(size_t)group].store(true);
        groupToggles[(size_t)group].setButtonText(juce::String::fromUTF8("BẬT"));
    }
    statusLabel.setText(juce::String::fromUTF8("Đã nạp cấu hình: ") + presetNames[presetIndex],
                        juce::dontSendNotification);
}

juce::File MainComponent::getUserPresetDirectory() const
{
    return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
        .getChildFile("VoiceVocalStudio").getChildFile("Presets");
}

void MainComponent::refreshUserPresets()
{
    const int previousId = presetSelector.getSelectedId();
    presetSelector.clear(juce::dontSendNotification);

    static const char* builtInNames[] {
        "Giọng nam ấm áp", "Giọng nam dày", "Karaoke nhạc nhẹ", "Giọng mượt mà",
        "Giọng sáng rõ", "Giọng trầm ấm", "Giọng sân khấu", "Giọng truyền cảm",
        "Karaoke tự nhiên", "MC nam trầm", "MC nữ trung âm", "Nữ cao sáng",
        "Nữ thanh thoát", "Nữ trữ tình", "Nữ trầm ấm", "Nữ Pop hiện đại",
        "Nữ Bolero trữ tình", "Nữ sân khấu", "Nữ Acoustic tự nhiên"
    };
    for (int i = 0; i < 19; ++i)
        presetSelector.addItem(juce::String::fromUTF8(builtInNames[i]), i + 1);

    userPresetFiles.clear();
    const auto directory = getUserPresetDirectory();
    directory.createDirectory();
    const auto files = directory.findChildFiles(juce::File::findFiles, false, "*.vvpreset");
    std::vector<juce::File> sortedFiles;
    for (const auto& file : files)
        sortedFiles.push_back(file);
    std::sort(sortedFiles.begin(), sortedFiles.end(),
        [](const juce::File& a, const juce::File& b)
        {
            return a.getFileName().compareIgnoreCase(b.getFileName()) < 0;
        });

    if (!sortedFiles.empty())
    {
        presetSelector.addSeparator();
        presetSelector.addSectionHeading(juce::String::fromUTF8("CẤU HÌNH NGƯỜI DÙNG"));
        for (const auto& file : sortedFiles)
        {
            userPresetFiles.push_back(file);
            presetSelector.addItem(file.getFileNameWithoutExtension(),
                                   999 + (int)userPresetFiles.size());
        }
    }

    if (previousId >= 1 && previousId <= 19)
        presetSelector.setSelectedId(previousId, juce::dontSendNotification);
    else
        presetSelector.setSelectedId(1, juce::dontSendNotification);
}

void MainComponent::showPresetManager()
{
    refreshUserPresets();
    if (userPresetFiles.empty())
    {
        juce::AlertWindow::showMessageBoxAsync(
            juce::MessageBoxIconType::InfoIcon,
            juce::String::fromUTF8("CẤU HÌNH NGƯỜI DÙNG"),
            juce::String::fromUTF8("Chưa có cấu hình người dùng nào được lưu."),
            juce::String::fromUTF8("ĐÓNG"), this);
        return;
    }

    juce::PopupMenu menu;
    for (size_t i = 0; i < userPresetFiles.size(); ++i)
    {
        const auto file = userPresetFiles[i];
        juce::PopupMenu actions;
        const int baseId = 2000 + (int)i * 3;
        actions.addItem(baseId, juce::String::fromUTF8("Nạp cấu hình"));
        actions.addItem(baseId + 1, juce::String::fromUTF8("Đổi tên"));
        actions.addItem(baseId + 2, juce::String::fromUTF8("Xóa cấu hình"));
        menu.addSubMenu(file.getFileNameWithoutExtension(), actions);
    }

    juce::Component::SafePointer<MainComponent> safeThis(this);
    const auto files = userPresetFiles;
    juce::PopupMenu::Options options;
    options = options.withTargetComponent(&managePresetButton);
    menu.showMenuAsync(options, [safeThis, files](int result)
    {
        if (safeThis == nullptr || result < 2000)
            return;
        const int index = (result - 2000) / 3;
        const int action = (result - 2000) % 3;
        if (index < 0 || index >= (int)files.size())
            return;

        const auto file = files[(size_t)index];
        if (action == 0)
        {
            safeThis->loadPresetFromFile(file);
        }
        else if (action == 1)
        {
            auto* alert = new juce::AlertWindow(
                juce::String::fromUTF8("ĐỔI TÊN CẤU HÌNH"),
                juce::String::fromUTF8("Nhập tên mới cho cấu hình:"),
                juce::MessageBoxIconType::NoIcon);
            alert->addTextEditor("presetName", file.getFileNameWithoutExtension());
            alert->addButton(juce::String::fromUTF8("LƯU"), 1);
            alert->addButton(juce::String::fromUTF8("HỦY"), 0);
            alert->enterModalState(true,
                juce::ModalCallbackFunction::create([safeThis, file, alert](int button)
                {
                    if (safeThis != nullptr && button == 1)
                    {
                        auto newName = alert->getTextEditorContents("presetName").trim();
                        newName = newName.replaceCharacters("\\/:*?\"<>|", "_________");
                        if (newName.isNotEmpty())
                        {
                            auto newFile = file.getParentDirectory()
                                .getChildFile(newName).withFileExtension("vvpreset");
                            if (newFile != file && !newFile.existsAsFile()
                                && file.moveFileTo(newFile))
                            {
                                safeThis->refreshUserPresets();
                                safeThis->statusLabel.setText(
                                    juce::String::fromUTF8("Đã đổi tên cấu hình: ") + newName,
                                    juce::dontSendNotification);
                            }
                            else if (newFile.existsAsFile() && newFile != file)
                            {
                                safeThis->statusLabel.setText(
                                    juce::String::fromUTF8("Tên này đã được sử dụng."),
                                    juce::dontSendNotification);
                            }
                        }
                    }
                }), true);
        }
        else
        {
            if (file.deleteFile())
            {
                safeThis->refreshUserPresets();
                safeThis->statusLabel.setText(
                    juce::String::fromUTF8("Đã xóa cấu hình người dùng."),
                    juce::dontSendNotification);
            }
        }
    });
}

void MainComponent::savePresetToFile(const juce::File& file)
{
    auto preset = std::make_unique<juce::XmlElement>("VOICE_VOCAL_PRESET");
    preset->setAttribute("version", 2);
    preset->setAttribute("masterVolumeDb", masterVolumeSlider.getValue());

    // Group 0 is Input/Output: device and gain setup is deliberately not part of presets.
    for (size_t group = 1; group < groups.size(); ++group)
    {
        preset->setAttribute("group" + juce::String((int)group) + "Enabled",
                             groupToggles[group].getToggleState());
        for (size_t parameter = 0; parameter < groups[group].size(); ++parameter)
        {
            const auto key = "g" + juce::String((int)group)
                + "p" + juce::String((int)parameter);
            preset->setAttribute(key, groups[group][parameter]->slider.getValue());
        }
    }

    // Main vocal processing and effect controls.
    preset->setAttribute("echoEnabled", echoEnabled.load());
    preset->setAttribute("echoMix", echoMixPercent.load());
    preset->setAttribute("echoDelay", echoDelayMs.load());
    preset->setAttribute("echoFeedback", echoFeedbackPercent.load());
    preset->setAttribute("reverbStyle", reverbStyle.load());
    preset->setAttribute("reverbMix", reverbMixPercent.load());
    preset->setAttribute("reverbRoom", reverbRoomPercent.load());
    preset->setAttribute("reverbTime", reverbTimeSeconds.load());
    preset->setAttribute("reverbDamping", reverbDampingPercent.load());
    preset->setAttribute("reverbWidth", reverbWidthPercent.load());
    preset->setAttribute("reverbModeId", reverbTypeSelector.getSelectedId());

    // AutoTune: musical key, scale, correction style, amount, speed and ON/OFF.
    preset->setAttribute("pitchSongKey", pitchSongKey.load());
    preset->setAttribute("pitchScale", pitchScale.load());
    preset->setAttribute("pitchStyle", pitchStyle.load());
    preset->setAttribute("pitchQuickPreset", pitchQuickPreset.load());
    preset->setAttribute("pitchAmount", pitchCorrectionAmount.load());
    preset->setAttribute("pitchSpeed", pitchCorrectionSpeed.load());
    preset->setAttribute("pitchEnabled", pitchCorrectionEnabled.load());

    preset->setAttribute("vocalLevelingEnabled", vocalLevelingEnabled.load());
    preset->setAttribute("vocalLevelTarget", vocalLevelTargetDb.load());
    preset->setAttribute("vocalLevelBoost", vocalLevelMaxBoostDb.load());
    preset->setAttribute("vocalLevelCut", vocalLevelMaxCutDb.load());

    preset->setAttribute("vocalLimiterEnabled", vocalLimiterEnabled.load());
    preset->setAttribute("vocalLimiterCeiling", vocalLimiterCeilingDb.load());
    preset->setAttribute("vocalLimiterRelease", vocalLimiterReleaseMs.load());

    preset->setAttribute("vocalSmoothEnabled", vocalSmoothEnabled.load());
    preset->setAttribute("vocalSmoothSensitivity", vocalSmoothSensitivity.load());
    preset->setAttribute("vocalSmoothIntensity", vocalSmoothIntensity.load());

    preset->setAttribute("warmthBodyEnabled", warmthBodyEnabled.load());
    preset->setAttribute("warmthAmount", warmthAmount.load());
    preset->setAttribute("bodyAmount", bodyAmount.load());

    preset->setAttribute("vocalClarityEnabled", vocalClarityEnabled.load());
    preset->setAttribute("clarityAmount", clarityAmount.load());
    preset->setAttribute("clarityAir", clarityAir.load());

    preset->setAttribute("breathControlEnabled", breathControlEnabled.load());
    preset->setAttribute("breathSensitivity", breathSensitivity.load());
    preset->setAttribute("breathReduction", breathReduction.load());

    preset->setAttribute("vocalExciterEnabled", vocalExciterEnabled.load());
    preset->setAttribute("vocalExciterAmount", vocalExciterAmount.load());
    preset->setAttribute("vocalExciterMix", vocalExciterMix.load());

    // Global processing state; audio devices, Input 2 and Monitor routing are excluded.
    preset->setAttribute("processingEnabled", processingEnabled.load());
    preset->setAttribute("bypassEnabled", bypassEnabled.load());

    if (preset->writeTo(file))
    {
        refreshUserPresets();
        for (size_t i = 0; i < userPresetFiles.size(); ++i)
        {
            if (userPresetFiles[i].getFullPathName() == file.getFullPathName())
            {
                presetSelector.setSelectedId(1000 + (int)i, juce::dontSendNotification);
                break;
            }
        }
        statusLabel.setText(juce::String::fromUTF8("Đã lưu cấu hình người dùng: ")
                            + file.getFileNameWithoutExtension(),
                            juce::dontSendNotification);
    }
    else
    {
        statusLabel.setText(juce::String::fromUTF8("Không thể lưu tệp cấu hình"),
                            juce::dontSendNotification);
    }
}

bool MainComponent::loadPresetFromFile(const juce::File& file)
{
    auto xml = juce::XmlDocument::parse(file);
    if (xml == nullptr || !xml->hasTagName("VOICE_VOCAL_PRESET"))
    {
        statusLabel.setText(juce::String::fromUTF8("Tệp cấu hình không hợp lệ"),
                            juce::dontSendNotification);
        return false;
    }

    // Restore values in the background; an already-open module reflects its live parameters.

    // Keep the live Input/Output gain controls and all audio-device selections untouched.
    for (size_t group = 1; group < groups.size(); ++group)
    {
        const auto enabledKey = "group" + juce::String((int)group) + "Enabled";
        if (xml->hasAttribute(enabledKey))
        {
            const bool enabled = xml->getBoolAttribute(enabledKey, true);
            groupToggles[group].setToggleState(enabled, juce::dontSendNotification);
            groupEnabled[group].store(enabled);
            groupToggles[group].setButtonText(enabled
                ? juce::String::fromUTF8("BẬT") : juce::String::fromUTF8("TẮT"));
        }

        for (size_t parameter = 0; parameter < groups[group].size(); ++parameter)
        {
            const auto key = "g" + juce::String((int)group)
                + "p" + juce::String((int)parameter);
            if (xml->hasAttribute(key))
                groups[group][parameter]->slider.setValue(
                    xml->getDoubleAttribute(key), juce::sendNotification);
        }
    }

    auto setFloat = [&xml](const juce::String& key, std::atomic<float>& parameter)
    {
        if (xml->hasAttribute(key))
            parameter.store((float)xml->getDoubleAttribute(key));
    };
    auto setBool = [&xml](const juce::String& key, std::atomic<bool>& parameter)
    {
        if (xml->hasAttribute(key))
            parameter.store(xml->getBoolAttribute(key));
    };
    auto setInt = [&xml](const juce::String& key, std::atomic<int>& parameter)
    {
        if (xml->hasAttribute(key))
            parameter.store(xml->getIntAttribute(key));
    };

    setBool("echoEnabled", echoEnabled);
    setFloat("echoMix", echoMixPercent);
    setFloat("echoDelay", echoDelayMs);
    setFloat("echoFeedback", echoFeedbackPercent);
    echoEnabledToggle.setToggleState(echoEnabled.load(), juce::dontSendNotification);
    echoEnabledToggle.setButtonText(echoEnabled.load()
        ? juce::String::fromUTF8("BẬT") : juce::String::fromUTF8("TẮT"));
    echoMixSlider.setValue(echoMixPercent.load(), juce::dontSendNotification);
    echoDelaySlider.setValue(echoDelayMs.load(), juce::dontSendNotification);
    echoFeedbackSlider.setValue(echoFeedbackPercent.load(), juce::dontSendNotification);

    setInt("reverbStyle", reverbStyle);
    setFloat("reverbMix", reverbMixPercent);
    setFloat("reverbRoom", reverbRoomPercent);
    setFloat("reverbTime", reverbTimeSeconds);
    setFloat("reverbDamping", reverbDampingPercent);
    setFloat("reverbWidth", reverbWidthPercent);
    if (xml->hasAttribute("reverbModeId"))
        reverbTypeSelector.setSelectedId(xml->getIntAttribute("reverbModeId"),
                                         juce::dontSendNotification);

    setInt("pitchSongKey", pitchSongKey);
    setInt("pitchScale", pitchScale);
    setInt("pitchStyle", pitchStyle);
    setInt("pitchQuickPreset", pitchQuickPreset);
    setFloat("pitchAmount", pitchCorrectionAmount);
    setFloat("pitchSpeed", pitchCorrectionSpeed);
    setBool("pitchEnabled", pitchCorrectionEnabled);

    setBool("vocalLevelingEnabled", vocalLevelingEnabled);
    setFloat("vocalLevelTarget", vocalLevelTargetDb);
    setFloat("vocalLevelBoost", vocalLevelMaxBoostDb);
    setFloat("vocalLevelCut", vocalLevelMaxCutDb);
    setBool("vocalLimiterEnabled", vocalLimiterEnabled);
    setFloat("vocalLimiterCeiling", vocalLimiterCeilingDb);
    setFloat("vocalLimiterRelease", vocalLimiterReleaseMs);
    setBool("vocalSmoothEnabled", vocalSmoothEnabled);
    setFloat("vocalSmoothSensitivity", vocalSmoothSensitivity);
    setFloat("vocalSmoothIntensity", vocalSmoothIntensity);
    setBool("warmthBodyEnabled", warmthBodyEnabled);
    setFloat("warmthAmount", warmthAmount);
    setFloat("bodyAmount", bodyAmount);
    setBool("vocalClarityEnabled", vocalClarityEnabled);
    setFloat("clarityAmount", clarityAmount);
    setFloat("clarityAir", clarityAir);
    setBool("breathControlEnabled", breathControlEnabled);
    setFloat("breathSensitivity", breathSensitivity);
    setFloat("breathReduction", breathReduction);
    setBool("vocalExciterEnabled", vocalExciterEnabled);
    setFloat("vocalExciterAmount", vocalExciterAmount);
    setFloat("vocalExciterMix", vocalExciterMix);

    if (xml->hasAttribute("masterVolumeDb"))
        masterVolumeSlider.setValue(xml->getDoubleAttribute("masterVolumeDb"),
                                    juce::sendNotification);
    if (xml->hasAttribute("processingEnabled"))
    {
        processingEnabled.store(xml->getBoolAttribute("processingEnabled"));
        processButton.setButtonText(processingEnabled.load()
            ? juce::String::fromUTF8("DỪNG XỬ LÝ")
            : juce::String::fromUTF8("BẬT XỬ LÝ"));
    }
    if (xml->hasAttribute("bypassEnabled"))
        bypassEnabled.store(xml->getBoolAttribute("bypassEnabled"));

    for (size_t i = 0; i < userPresetFiles.size(); ++i)
    {
        if (userPresetFiles[i].getFullPathName() == file.getFullPathName())
        {
            presetSelector.setSelectedId(1000 + (int)i, juce::dontSendNotification);
            break;
        }
    }
    statusLabel.setText(juce::String::fromUTF8("Đã nạp cấu hình: ")
                        + file.getFileNameWithoutExtension(),
                        juce::dontSendNotification);
    return true;
}

void MainComponent::styleToggle(juce::ToggleButton& toggle)
{
    toggle.setLookAndFeel(&toggleLookAndFeel);
    toggle.setColour(juce::ToggleButton::textColourId, bright);
    toggle.setColour(juce::ToggleButton::tickColourId, blue);
    toggle.setColour(juce::ToggleButton::tickDisabledColourId, muted);
}

MainComponent::ParameterControl* MainComponent::addParameter(
    const juce::String& name, double minimum, double maximum, double initial,
    const juce::String& suffix, int group)
{
    if (group < 0 || group >= (int)groups.size())
        return nullptr;

    auto control = std::make_unique<ParameterControl>();
    auto* result = control.get();
    const int parameterIndex = (int)groups[(size_t)group].size();

    result->label.setText(name, juce::dontSendNotification);
    result->label.setFont(juce::FontOptions(11.0f, juce::Font::bold));
    result->label.setColour(juce::Label::textColourId, bright);
    result->label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(result->label);

    result->slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    result->slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 76, 20);
    result->slider.setLookAndFeel(&result->lookAndFeel);
    result->slider.setRotaryParameters(juce::MathConstants<float>::pi * 1.2f,
                                       juce::MathConstants<float>::pi * 2.8f, true);
    result->slider.setRange(minimum, maximum, 0.1);
    result->slider.setValue(initial, juce::dontSendNotification);
    result->slider.setDoubleClickReturnValue(true, initial);
    result->slider.setTextValueSuffix(suffix);
    result->slider.setColour(juce::Slider::textBoxTextColourId, bright);
    result->slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(6, 11, 19));
    result->slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(80, 104, 130));
    addAndMakeVisible(result->slider);

    if (group == 1 && parameterIndex >= 0 && parameterIndex < (int)eqGainDb.size())
        eqGainDb[(size_t)parameterIndex].store((float)initial);

    result->slider.onValueChange = [this, name, group, parameterIndex,
                                    slider = &result->slider]
    {
        const float value = (float)slider->getValue();
        if (name == juce::String::fromUTF8("Độ lợi đầu vào"))
            inputGainLinear.store(juce::Decibels::decibelsToGain(value));
        else if (name == juce::String::fromUTF8("Độ lợi đầu ra"))
            outputGainLinear.store(juce::Decibels::decibelsToGain(value));
        else if (group == 1 && parameterIndex >= 0
                 && parameterIndex < (int)eqGainDb.size())
            eqGainDb[(size_t)parameterIndex].store(value);
        else if (group == 2)
        {
            if (parameterIndex == 0)
                compressorThresholdDb.store(value);
            else if (parameterIndex == 1)
                compressorRatio.store(value);
            else if (parameterIndex == 2)
                compressorAttackMs.store(value);
            else if (parameterIndex == 3)
                compressorReleaseMs.store(value);
        }
        else if (group == 3)
        {
            if (parameterIndex == 0)
                deEsserThresholdDb.store(value);
            else if (parameterIndex == 1)
                deEsserFrequencyHz.store(value);
        }
        else if (group == 4)
        {
            if (parameterIndex == 0)
                voicePresence.store(value);
            else if (parameterIndex == 1)
                voiceWarmth.store(value);
            else if (parameterIndex == 2)
                voiceAir.store(value);
        }
        else if (group == 5)
        {
            if (parameterIndex == 0)
                noiseGateThresholdDb.store(value);
            else if (parameterIndex == 1)
                noiseGateHoldMs.store(value);
            else if (parameterIndex == 2)
                noiseGateReleaseMs.store(value);
        }
        else if (group == 6)
        {
            if (parameterIndex == 0)
                toneBassDb.store(value);
            else if (parameterIndex == 1)
                toneMidDb.store(value);
            else if (parameterIndex == 2)
                toneTrebleDb.store(value);
        }
        else if (group == 7)
        {
            if (parameterIndex == 0)
                reverbMixPercent.store(value);
            else if (parameterIndex == 1)
                reverbRoomPercent.store(value);
            else if (parameterIndex == 2)
                reverbTimeSeconds.store(value);
        }
    };

    groups[(size_t)group].push_back(std::move(control));
    return result;
}

MainComponent::PanelBounds MainComponent::calculatePanelBounds() const
{
    PanelBounds p;
    const int w = getWidth();
    const int h = getHeight();
    const int margin = juce::jlimit(8, 12, w / 120);
    const int gap = 7;
    const int headerBottom = juce::jlimit(64, 72, h / 10);
    const int footerHeight = juce::jlimit(62, 70, h / 10);
    const int moduleRowHeight = 24;
    const int contentTop = headerBottom + gap;
    const int contentBottom = h - footerHeight - moduleRowHeight - margin;
    const int contentHeight = juce::jmax(300, contentBottom - contentTop);

    // Four dedicated lower panels need more vertical room. The slightly
    // taller main window preserves space for the Compressor / De-Esser stack.
    // The four lower panels are intentionally reduced to roughly half their previous height.
    const int bottomRowHeight = 150;
    const int mainRowHeight = contentHeight - bottomRowHeight - gap;
    const int leftWidth = (w - margin * 2 - gap * 2) * 19 / 100;
    // Give the right-hand dynamics column more room; trim the EQ slightly.
    const int rightWidth = (w - margin * 2 - gap * 2) * 28 / 100;
    const int centreWidth = w - margin * 2 - gap * 2 - leftWidth - rightWidth;
    const int leftX = margin;
    const int centreX = leftX + leftWidth + gap;
    const int rightX = centreX + centreWidth + gap;
    const int bottomY = contentTop + mainRowHeight + gap;
    const int bottomPanelWidth = (w - margin * 2 - gap * 3) / 4;

    p[0] = { leftX, contentTop, leftWidth, mainRowHeight };
    p[1] = { centreX, contentTop, centreWidth, mainRowHeight };

    const int compressorHeight = mainRowHeight * 58 / 100;
    p[2] = { rightX, contentTop, rightWidth, compressorHeight };
    p[3] = { rightX, contentTop + compressorHeight + gap,
             rightWidth, mainRowHeight - compressorHeight - gap };

    p[4] = { margin, bottomY, bottomPanelWidth, bottomRowHeight };
    p[5] = { margin + bottomPanelWidth + gap, bottomY, bottomPanelWidth, bottomRowHeight };
    p[6] = { margin + 2 * (bottomPanelWidth + gap), bottomY, bottomPanelWidth, bottomRowHeight };
    p[7] = { margin + 3 * (bottomPanelWidth + gap), bottomY, bottomPanelWidth, bottomRowHeight };

    return p;
}
void MainComponent::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    g.setGradientFill(juce::ColourGradient(bgTop, 0.0f, 0.0f,
                                            bgBottom, 0.0f, bounds.getBottom(), false));
    g.fillAll();

    // Ambient studio glow and soft vignette behind the chassis.
    g.setGradientFill(juce::ColourGradient(
        blue.withAlpha(0.11f), bounds.getCentreX(), bounds.getHeight() * 0.08f,
        juce::Colours::transparentBlack, bounds.getCentreX(), bounds.getHeight() * 0.72f, true));
    g.fillRect(bounds);
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(120, 80, 255).withAlpha(0.055f), bounds.getX(), bounds.getBottom(),
        juce::Colours::transparentBlack, bounds.getWidth() * 0.5f, bounds.getHeight() * 0.55f, true));
    g.fillRect(bounds);
    g.setGradientFill(juce::ColourGradient(
        juce::Colours::transparentBlack, 0.0f, bounds.getHeight() * 0.55f,
        juce::Colour(0, 0, 0).withAlpha(0.35f), 0.0f, bounds.getBottom(), false));
    g.fillRect(bounds);

    // Header fascia.
    const float headerHeight = (float)juce::jlimit(66, 70, getHeight() / 9);
    auto header = juce::Rectangle<float>(0.0f, 0.0f, (float)getWidth(), headerHeight);
    g.setGradientFill(juce::ColourGradient(juce::Colour(46, 62, 82), 0.0f, 0.0f,
                                            juce::Colour(7, 12, 20), 0.0f, headerHeight, false));
    g.fillRoundedRectangle(header, 14.0f);
    g.setGradientFill(juce::ColourGradient(
        juce::Colours::white.withAlpha(0.07f), 0.0f, 0.0f,
        juce::Colours::white.withAlpha(0.0f), 0.0f, headerHeight * 0.55f, false));
    g.fillRoundedRectangle(header.reduced(1.2f), 13.0f);
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(190, 212, 234).withAlpha(0.80f), 0.0f, 0.0f,
        juce::Colour(70, 92, 116).withAlpha(0.45f), (float)getWidth(), 0.0f, false));
    g.drawRoundedRectangle(header.reduced(0.8f), 14.0f, 1.0f);
    g.setColour(cyan.withAlpha(0.50f));
    g.drawHorizontalLine((int)header.getBottom() - 1, 18.0f, (float)getWidth() - 18.0f);
    g.setColour(cyan.withAlpha(0.10f));
    g.drawHorizontalLine((int)header.getBottom(), 18.0f, (float)getWidth() - 18.0f);

    // Brand badge with neon microphone emblem.
    const float badgeSize = 52.0f;
    const juce::Rectangle<float> badge(16.0f, (headerHeight - badgeSize) * 0.5f,
                                        badgeSize, badgeSize);
    g.setGradientFill(juce::ColourGradient(juce::Colour(28, 92, 140), badge.getX(), badge.getY(),
                                            juce::Colour(7, 20, 36), badge.getRight(), badge.getBottom(), false));
    g.fillRoundedRectangle(badge, 15.0f);
    g.setColour(cyan.withAlpha(0.78f));
    g.drawRoundedRectangle(badge.reduced(0.6f), 15.0f, 1.2f);
    g.setColour(juce::Colours::white.withAlpha(0.16f));
    g.drawHorizontalLine((int)badge.getY() + 2, badge.getX() + 12.0f, badge.getRight() - 12.0f);
    g.setColour(cyan.withAlpha(0.12f));
    g.fillEllipse(badge.getCentreX() - 21.0f, badge.getCentreY() - 21.0f, 42.0f, 42.0f);

    const float micX = badge.getCentreX();
    const float micY = badge.getCentreY() - 1.0f;
    g.setColour(cyan);
    g.drawRoundedRectangle(micX - 7.5f, micY - 15.0f, 15.0f, 24.0f, 7.5f, 2.2f);
    juce::Path microphoneArc;
    microphoneArc.addArc(micX - 12.5f, micY - 8.0f, 25.0f, 24.0f, 0.0f,
                         juce::MathConstants<float>::pi, true);
    g.strokePath(microphoneArc, juce::PathStrokeType(2.2f));
    g.drawLine(micX, micY + 16.0f, micX, micY + 20.0f, 2.0f);
    g.drawLine(micX - 7.0f, micY + 20.0f, micX + 7.0f, micY + 20.0f, 2.0f);

    // Decorative waveform between the title and device strip.
    juce::Path wave;
    wave.startNewSubPath((float)getWidth() * 0.43f, headerHeight * 0.50f);
    const float waveValues[] { 0, -5, 8, -14, 20, -30, 14, -9, 5, 0 };
    for (int i = 0; i < 10; ++i)
        wave.lineTo((float)getWidth() * 0.43f + i * 9.0f, headerHeight * 0.50f + waveValues[i] * 0.72f);
    g.setColour(cyan.withAlpha(0.22f));
    g.strokePath(wave, juce::PathStrokeType(6.0f));
    g.setColour(cyan);
    g.strokePath(wave, juce::PathStrokeType(2.0f));

    const auto panels = calculatePanelBounds();
    drawPanel(g, panels[0], juce::String::fromUTF8("ĐẦU VÀO / ĐẦU RA"));
    drawPanel(g, panels[1], juce::String::fromUTF8("BỘ LỌC EQ THAM SỐ"));
    drawPanel(g, panels[2], juce::String::fromUTF8("NÉN ÂM THANH"));
    drawPanel(g, panels[3], juce::String::fromUTF8("GIẢM ÂM XÌ"));
    drawPanel(g, panels[4], juce::String::fromUTF8("CẢI THIỆN GIỌNG HÁT"), juce::Colour(255, 190, 65));
    drawPanel(g, panels[5], juce::String::fromUTF8("CỔNG CHẶN TIẾNG ỒN"));
    drawPanel(g, panels[6], juce::String::fromUTF8("ECHO"), juce::Colour(90, 190, 255));
    drawPanel(g, panels[7], juce::String::fromUTF8("TẠO VANG  /  REVERB"), juce::Colour(90, 190, 255));

    // Input/output LED meters styled like the reference studio interface.
    auto drawLedMeter = [&g](juce::Rectangle<float> area, float level, bool gainReduction)
    {
        if (area.getWidth() < 10.0f || area.getHeight() < 20.0f)
            return;

        g.setColour(juce::Colour(0, 4, 9).withAlpha(0.98f));
        g.fillRoundedRectangle(area, 5.0f);
        g.setColour(juce::Colour(78, 101, 124).withAlpha(0.72f));
        g.drawRoundedRectangle(area, 5.0f, 1.0f);

        const int segments = 20;
        const float gap = 1.8f;
        const float segmentH = juce::jmax(1.0f,
            (area.getHeight() - gap * (segments + 1)) / (float)segments);
        const int lit = juce::jlimit(0, segments,
            (int)std::round(juce::jlimit(0.0f, 1.0f, level) * (float)segments));

        for (int i = 0; i < segments; ++i)
        {
            const float y = area.getBottom() - gap - (float)(i + 1) * (segmentH + gap);
            juce::Colour colour = i >= 17 ? juce::Colour(255, 76, 69)
                : i >= 13 ? juce::Colour(255, 185, 72)
                : juce::Colour(63, 226, 139);
            if (gainReduction)
                colour = i >= 15 ? juce::Colour(255, 184, 75)
                                 : juce::Colour(59, 211, 143);

            const auto segment = juce::Rectangle<float>(
                area.getX() + 4.0f, y, area.getWidth() - 8.0f, segmentH);
            if (i < lit)
            {
                g.setColour(colour.withAlpha(0.20f));
                g.fillRoundedRectangle(segment.expanded(2.0f, 1.0f), 2.0f);
                g.setColour(colour.withAlpha(0.98f));
            }
            else
            {
                g.setColour(colour.withAlpha(0.12f));
            }
            g.fillRoundedRectangle(segment, 1.5f);
        }

        // Fine highlight along the upper lip of the meter.
        g.setColour(juce::Colours::white.withAlpha(0.08f));
        g.drawHorizontalLine((int)area.getY() + 1, area.getX() + 4.0f, area.getRight() - 4.0f);
    };

    // Static visual meter guides; live signal levels will drive these in the meter stage.
    auto inputPanel = panels[0];
    const float livePeak = juce::jlimit(0.0f, 1.0f, inputPeak.load());
    drawLedMeter({ (float)inputPanel.getRight() - 48.0f,
                   (float)inputPanel.getY() + 72.0f, 28.0f,
                   (float)inputPanel.getHeight() * 0.34f }, livePeak, false);
    drawLedMeter({ (float)inputPanel.getRight() - 48.0f,
                   (float)inputPanel.getY() + inputPanel.getHeight() * 0.53f,
                   28.0f, (float)inputPanel.getHeight() * 0.34f }, livePeak * 0.82f, false);

    g.setFont(juce::FontOptions(9.5f, juce::Font::bold));
    g.setColour(muted);
    const juce::String meterScale[] { "0", "-6", "-12", "-24", "-48" };
    for (int meterIndex = 0; meterIndex < 5; ++meterIndex)
    {
        const float y1 = (float)inputPanel.getY() + 72.0f
            + (float)inputPanel.getHeight() * 0.34f * (float)meterIndex / 5.0f;
        const float y2 = (float)inputPanel.getY()
            + inputPanel.getHeight() * 0.53f
            + (float)inputPanel.getHeight() * 0.34f * (float)meterIndex / 5.0f;
        g.drawText(meterScale[meterIndex],
                   inputPanel.getRight() - 18, (int)y1 - 5, 18, 12,
                   juce::Justification::centredLeft);
        g.drawText(meterScale[meterIndex],
                   inputPanel.getRight() - 18, (int)y2 - 5, 18, 12,
                   juce::Justification::centredLeft);
    }

    // Live compressor gain-reduction meter (0 to 18 dB displayed).
    const float gainReductionLevel = juce::jlimit(0.0f, 1.0f,
        compressorGainReductionDb.load() / 18.0f);
    drawLedMeter({ (float)panels[2].getRight() - 34.0f,
                   (float)panels[2].getY() + 72.0f, 22.0f,
                   (float)panels[2].getHeight() - 96.0f },
                 gainReductionLevel, true);

    // EQ response graph, with five editable-band markers as a visual guide.
    auto eq = panels[1].reduced(14);
    auto graph = juce::Rectangle<float>((float)eq.getX() + 8.0f,
        (float)eq.getY() + 40.0f, (float)eq.getWidth() - 16.0f,
        (float)eq.getHeight() * 0.42f);
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(8, 19, 31), graph.getX(), graph.getY(),
        juce::Colour(3, 8, 15), graph.getRight(), graph.getBottom(), false));
    g.fillRoundedRectangle(graph, 7.0f);
    g.setColour(juce::Colour(76, 103, 129).withAlpha(0.78f));
    g.drawRoundedRectangle(graph, 7.0f, 1.0f);
    g.setColour(juce::Colour(255, 255, 255).withAlpha(0.035f));
    g.drawRoundedRectangle(graph.reduced(2.0f), 5.0f, 0.7f);

    // Fine grid with stronger octave divisions and a clear 0 dB reference.
    for (int i = 1; i < 10; ++i)
    {
        const float x = graph.getX() + graph.getWidth() * (float)i / 10.0f;
        g.setColour(juce::Colour(89, 119, 147).withAlpha((i == 5) ? 0.36f : 0.15f));
        g.drawVerticalLine((int)x, graph.getY() + 2.0f, graph.getBottom() - 2.0f);
    }
    for (int i = 1; i < 6; ++i)
    {
        const float y = graph.getY() + graph.getHeight() * (float)i / 6.0f;
        g.setColour(juce::Colour(89, 119, 147).withAlpha(0.17f));
        g.drawHorizontalLine((int)y, graph.getX() + 2.0f, graph.getRight() - 2.0f);
    }
    g.setColour(cyan.withAlpha(0.42f));
    g.drawHorizontalLine((int)graph.getCentreY(), graph.getX() + 2.0f, graph.getRight() - 2.0f);

    // Subtle decorative spectrum texture behind the EQ curve.
    // It is intentionally visual-only; the displayed response curve remains tied to EQ controls.
    juce::Path spectrum;
    spectrum.startNewSubPath(graph.getX(), graph.getBottom() - 2.0f);
    constexpr int spectrumBars = 120;
    for (int i = 0; i < spectrumBars; ++i)
    {
        const float t = (float)i / (float)(spectrumBars - 1);
        const float envelope = 0.20f
            + 0.34f * std::exp(-std::pow((t - 0.52f) / 0.23f, 2.0f))
            + 0.16f * std::exp(-std::pow((t - 0.82f) / 0.10f, 2.0f));
        const float ripple = 0.35f + 0.65f
            * std::abs(std::sin((float)i * 1.73f) * std::cos((float)i * 0.37f));
        const float barHeight = graph.getHeight() * envelope * ripple * 0.48f;
        const float x = graph.getX() + t * graph.getWidth();
        g.setColour(blue.withAlpha(0.10f + 0.12f * ripple));
        g.drawLine(x, graph.getBottom() - 2.0f,
                   x, graph.getBottom() - 2.0f - barHeight, 1.0f);
        spectrum.lineTo(x, graph.getBottom() - 2.0f - barHeight);
    }
    spectrum.lineTo(graph.getRight(), graph.getBottom() - 2.0f);
    g.setColour(blue.withAlpha(0.08f));
    g.strokePath(spectrum, juce::PathStrokeType(1.0f));

    // Draw the actual combined EQ response from the five current knob values.
    // The frequency axis is logarithmic, matching a conventional parametric EQ.
    const float bandGains[] {
        eqGainDb[0].load(), eqGainDb[1].load(), eqGainDb[2].load(),
        eqGainDb[3].load(), eqGainDb[4].load(), eqGainDb[5].load(),
        eqGainDb[6].load()
    };
    const float bandFrequencies[] {
        80.0f, 250.0f, 500.0f, 1000.0f, 2000.0f, 4000.0f, 12000.0f
    };
    const float logMin = std::log(20.0f);
    const float logMax = std::log(20000.0f);
    auto responseAt = [&bandGains, &bandFrequencies, logMin, logMax](float frequency)
    {
        const float safeFrequency = juce::jmax(20.0f, frequency);
        const float logFrequency = std::log(safeFrequency);
        const float lowShelf = bandGains[0]
            / (1.0f + std::pow(safeFrequency / bandFrequencies[0], 4.0f));
        const float highShelf = bandGains[6]
            / (1.0f + std::pow(bandFrequencies[6] / safeFrequency, 4.0f));
        float response = lowShelf + highShelf;
        for (int band = 1; band < 6; ++band)
        {
            const float distance = (logFrequency - std::log(bandFrequencies[band])) / 0.72f;
            response += bandGains[band] * std::exp(-0.5f * distance * distance);
        }
        juce::ignoreUnused(logMin, logMax);
        return juce::jlimit(-12.0f, 12.0f, response);
    };
    auto frequencyToX = [&graph, logMin, logMax](float frequency)
    {
        const float position = (std::log(juce::jlimit(20.0f, 20000.0f, frequency)) - logMin)
                             / (logMax - logMin);
        return graph.getX() + position * graph.getWidth();
    };
    auto responseToY = [&graph](float gainDb)
    {
        return graph.getCentreY() - (gainDb / 12.0f) * (graph.getHeight() * 0.44f);
    };

    juce::Path curve;
    constexpr int curvePoints = 180;
    for (int i = 0; i < curvePoints; ++i)
    {
        const float t = (float)i / (float)(curvePoints - 1);
        const float frequency = std::exp(logMin + t * (logMax - logMin));
        const float x = graph.getX() + t * graph.getWidth();
        const float y = responseToY(responseAt(frequency));
        if (i == 0)
            curve.startNewSubPath(x, y);
        else
            curve.lineTo(x, y);
    }

    juce::Path curveFill = curve;
    curveFill.lineTo(graph.getRight(), graph.getCentreY());
    curveFill.lineTo(graph.getX(), graph.getCentreY());
    curveFill.closeSubPath();
    g.setGradientFill(juce::ColourGradient(
        cyan.withAlpha(0.18f), graph.getX(), graph.getCentreY(),
        blue.withAlpha(0.015f), graph.getX(), graph.getBottom(), false));
    g.fillPath(curveFill);
    g.setColour(cyan.withAlpha(0.18f));
    g.strokePath(curve, juce::PathStrokeType(7.0f,
        juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(juce::Colour(111, 231, 255));
    g.strokePath(curve, juce::PathStrokeType(2.25f,
        juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const juce::Colour markerColours[] {
        cyan, juce::Colour(255, 166, 55), juce::Colour(255, 205, 90),
        green, juce::Colour(190, 110, 255), juce::Colour(255, 125, 105), cyan
    };
    for (int i = 0; i < 7; ++i)
    {
        const float mx = frequencyToX(bandFrequencies[i]);
        const float my = responseToY(responseAt(bandFrequencies[i]));
        g.setColour(markerColours[i].withAlpha(0.12f));
        g.fillEllipse(mx - 14.0f, my - 14.0f, 28.0f, 28.0f);
        g.setColour(markerColours[i].withAlpha(0.82f));
        g.drawEllipse(mx - 7.0f, my - 7.0f, 14.0f, 14.0f, 1.2f);
        g.setColour(juce::Colour(7, 17, 27));
        g.fillEllipse(mx - 4.0f, my - 4.0f, 8.0f, 8.0f);
        g.setColour(markerColours[i]);
        g.fillEllipse(mx - 2.2f, my - 2.2f, 4.4f, 4.4f);
    }

    // Tần số scale below the response graph.
    g.setFont(juce::FontOptions(10.0f));
    g.setColour(muted);
    const juce::String freqLabels[] { "20", "50", "100", "200", "500", "1k", "2k", "5k", "10k", "20k" };
    const float labelFrequencies[] { 20.0f, 50.0f, 100.0f, 200.0f, 500.0f,
                                      1000.0f, 2000.0f, 5000.0f, 10000.0f, 20000.0f };
    for (int i = 0; i < 10; ++i)
    {
        const float x = frequencyToX(labelFrequencies[i]);
        g.drawText(freqLabels[i], (int)x - 18, (int)graph.getBottom() + 3, 36, 15,
                   juce::Justification::centred);
    }

    // Footer plate: a recessed dark docking bay with a brushed top lip.
    const float footerHeight = (float)juce::jlimit(60, 64, getHeight() / 10);
    auto footer = juce::Rectangle<float>(0.0f, (float)getHeight() - footerHeight,
                                          (float)getWidth(), footerHeight);
    g.setGradientFill(juce::ColourGradient(juce::Colour(26, 36, 50), 0.0f, footer.getY(),
                                            juce::Colour(5, 9, 15), 0.0f, footer.getBottom(), false));
    g.fillRect(footer);
    g.setGradientFill(juce::ColourGradient(
        juce::Colour(186, 208, 230).withAlpha(0.42f), 0.0f, footer.getY(),
        juce::Colour(70, 92, 116).withAlpha(0.18f), (float)getWidth(), footer.getY(), false));
    g.drawHorizontalLine((int)footer.getY(), 10.0f, (float)getWidth() - 10.0f);
    g.setColour(cyan.withAlpha(0.14f));
    g.drawHorizontalLine((int)footer.getY() + 1, 10.0f, (float)getWidth() - 10.0f);

    // Recessed footer zones mirror the three control groups in the approved mockup.
    const float fy = footer.getY() + 6.0f;
    const float w = (float)getWidth();
    const juce::Rectangle<float> footerZones[] {
        { 10.0f, fy, w * 0.34f, footerHeight - 12.0f },
        { w * 0.36f, fy, w * 0.29f, footerHeight - 12.0f },
        { w * 0.67f, fy, w * 0.32f, footerHeight - 12.0f }
    };
    for (const auto& zone : footerZones)
    {
        g.setGradientFill(juce::ColourGradient(
            juce::Colour(10, 16, 25), zone.getX(), zone.getY(),
            juce::Colour(3, 6, 11), zone.getX(), zone.getBottom(), false));
        g.fillRoundedRectangle(zone, 12.0f);
        g.setColour(juce::Colour(2, 5, 10).withAlpha(0.85f));
        g.drawRoundedRectangle(zone.reduced(1.0f), 11.0f, 1.2f);
        g.setGradientFill(juce::ColourGradient(
            juce::Colour(150, 176, 202).withAlpha(0.42f), zone.getX(), zone.getY(),
            juce::Colour(70, 92, 116).withAlpha(0.16f), zone.getX(), zone.getBottom(), false));
        g.drawRoundedRectangle(zone, 12.0f, 1.0f);
        g.setColour(juce::Colours::white.withAlpha(0.06f));
        g.drawHorizontalLine((int)zone.getY() + 2, zone.getX() + 12.0f, zone.getRight() - 12.0f);
    }
}

void MainComponent::resized()
{
    const int w = getWidth();
    const int h = getHeight();

    // Header proportions follow the supplied studio mockup.
    titleLabel.setBounds(92, 2, juce::jmin(380, (int)(w * 0.34f)), 34);
    subtitleLabel.setBounds(96, 38, juce::jmin(350, (int)(w * 0.32f)), 14);

    const int deviceX = (int)(w * 0.53f);
    deviceLabel.setBounds(deviceX, 2, (int)(w * 0.20f), 12);
    deviceSelector.setBounds(deviceX, 16, (int)(w * 0.23f), 32);
    connectionLabel.setBounds((int)(w * 0.79f), 16, (int)(w * 0.19f), 26);

    const auto panels = calculatePanelBounds();
    for (int i = 0; i < 8; ++i)
    {
        if (i == 6)
        {
            groupToggles[(size_t)i].setVisible(false);
            continue;
        }
        auto area = panels[(size_t)i].reduced(8);
        groupToggles[(size_t)i].setVisible(true);
        groupToggles[(size_t)i].setBounds(area.getRight() - 42, panels[(size_t)i].getY() + 6, 38, 18);
    }

    // Input / Output: matched rotary sizes, labels, and a reserved meter lane.
    {
        auto a = panels[0].reduced(10);
        const int controlLaneWidth = juce::jmax(64, a.getWidth() - 58);
        const int count = juce::jmin(2, (int)groups[0].size());
        const int firstRowY = a.getY() + 36;
        const int monitorTop = a.getBottom() - 30;
        const int rowHeight = juce::jmax(1, (monitorTop - firstRowY - 4) / juce::jmax(1, count));
        const int knobSize = juce::jlimit(48, 66, juce::jmin(controlLaneWidth - 4, rowHeight - 24));
        for (int i = 0; i < count; ++i)
        {
            auto& c = *groups[0][(size_t)i];
            const int rowY = firstRowY + i * rowHeight;
            c.label.setBounds(a.getX(), rowY, controlLaneWidth, 19);
            c.slider.setBounds(a.getX() + (controlLaneWidth - knobSize) / 2,
                               rowY + 18, knobSize, knobSize + 20);
        }
        monitorToggle.setBounds(a.getX() + 3, a.getBottom() - 24, a.getWidth() - 6, 18);
    }

    // Parametric EQ: preserve the current knob size and move the whole
    // control row down so its lower edge aligns with the lower-panel controls.
    {
        auto a = panels[1].reduced(10);
        const int count = (int)groups[1].size();
        const int slot = a.getWidth() / juce::jmax(1, count);
        const int referenceTop = a.getY() + (int)(a.getHeight() * 0.57f);
        const int referenceHeight = juce::jmax(30, a.getBottom() - referenceTop - 3);
        const int knobSize = juce::jlimit(34, 58,
            juce::jmin(slot - 8, referenceHeight - 24));
        const int top = a.getBottom() - knobSize - 42;
        for (int i = 0; i < count; ++i)
        {
            auto& c = *groups[1][(size_t)i];
            const int x = a.getX() + i * slot;
            c.label.setFont(juce::FontOptions(9.5f, juce::Font::bold));
            c.label.setBounds(x, top, slot, 19);
            c.slider.setBounds(x + (slot - knobSize) / 2, top + 18,
                               knobSize, knobSize + 20);
        }
    }

    auto layoutGroup = [this](int group, juce::Rectangle<int> panel, int columns,
                              int reservedRight = 0)
    {
        auto area = panel.reduced(8);
        const int count = (int)groups[(size_t)group].size();
        if (count <= 0 || columns <= 0)
            return;

        area.setRight(juce::jmax(area.getX() + 1, area.getRight() - reservedRight));
        const int contentTop = area.getY() + 30;
        const int contentBottom = area.getBottom() - 4;
        const int contentHeight = juce::jmax(24, contentBottom - contentTop);
        const int rows = (count + columns - 1) / columns;
        const int slotW = area.getWidth() / columns;
        const int slotH = contentHeight / rows;
        const int labelHeight = 15;

        for (int i = 0; i < count; ++i)
        {
            auto& c = *groups[(size_t)group][(size_t)i];
            const int col = i % columns;
            const int row = i / columns;
            const int cellX = area.getX() + col * slotW;
            const int cellY = contentTop + row * slotH;
            const int maxKnobByHeight = slotH - labelHeight - 20;
            const int maxKnobByWidth = slotW - 8;
            // Dynamics and lower tone panels share the same 58 px target.
            // Extra vertical space is reserved above for the two-row compressor.
            const int knobSize = juce::jlimit(34, 58,
                juce::jmin(maxKnobByWidth, maxKnobByHeight));

            c.label.setBounds(cellX, cellY, slotW, labelHeight);
            c.slider.setBounds(cellX + (slotW - knobSize) / 2,
                               cellY + labelHeight, knobSize, knobSize + 20);
        }
    };

    // Right-hand upper stack: compressor is taller than the De-Esser.
    layoutGroup(2, panels[2], 2);
    layoutGroup(3, panels[3], 2);

    // Four independent lower panels: Vocal Enhancement, Noise Gate, Echo,
    // and Reverb. Tone Control remains removed from the main interface.
    layoutGroup(4, panels[4], 3);
    layoutGroup(5, panels[5], 3);

    for (auto& control : groups[6])
    {
        control->label.setVisible(false);
        control->slider.setVisible(false);
    }

    // Echo uses the same label, knob sizing and three-column layout as Vocal Enhancement.
    {
        auto a = panels[6].reduced(8);
        echoEnabledToggle.setBounds(a.getRight() - 42, panels[6].getY() + 6, 38, 18);

        juce::Label* echoLabels[] { &echoMixLabel, &echoDelayLabel, &echoFeedbackLabel };
        juce::Slider* echoSliders[] { &echoMixSlider, &echoDelaySlider, &echoFeedbackSlider };
        const int contentTop = a.getY() + 30;
        const int contentBottom = a.getBottom() - 4;
        const int contentHeight = juce::jmax(24, contentBottom - contentTop);
        const int slotW = a.getWidth() / 3;
        const int slotH = contentHeight;
        const int labelHeight = 15;
        const int maxKnobByHeight = slotH - labelHeight - 20;
        const int maxKnobByWidth = slotW - 8;
        const int knobSize = juce::jlimit(34, 58,
            juce::jmin(maxKnobByWidth, maxKnobByHeight));

        for (int i = 0; i < 3; ++i)
        {
            const int x = a.getX() + i * slotW;
            echoLabels[i]->setFont(juce::FontOptions(9.5f, juce::Font::bold));
            echoLabels[i]->setBounds(x, contentTop, slotW, labelHeight);
            echoSliders[i]->setBounds(x + (slotW - knobSize) / 2,
                                      contentTop + labelHeight, knobSize, knobSize + 20);
        }
    }

    // Reverb controls are now completely separate from Echo.
    {
        auto a = panels[7].reduced(9);
        const int toolbarY = a.getY() + 29;
        const int selectorW = juce::jmin(150, a.getWidth() * 56 / 100);
        const int advancedW = 78;
        const int toolbarGap = 5;
        reverbTypeSelector.setBounds(a.getX() + 2, toolbarY, selectorW, 19);
        reverbAdvancedButton.setBounds(a.getX() + 2 + selectorW + toolbarGap,
                                       toolbarY, advancedW, 19);

        const int slotW = a.getWidth() / 3;
        const int labelY = a.getY() + 58;
        const int controlTop = labelY + 13;
        const int available = juce::jmax(32, a.getBottom() - controlTop - 4);
        const int knobSize = juce::jlimit(30, 34,
            juce::jmin(slotW - 8, available - 20));
        for (int i = 0; i < 3; ++i)
        {
            auto& control = *groups[7][(size_t)i];
            const int x = a.getX() + i * slotW;
            control.label.setFont(juce::FontOptions(9.0f, juce::Font::bold));
            control.label.setBounds(x, labelY, slotW, 13);
            control.slider.setBounds(x + (slotW - knobSize) / 2,
                                     controlTop, knobSize, knobSize + 20);
        }
    }

    const int footerHeight = juce::jlimit(62, 70, h / 10);
    const int footerTop = h - footerHeight;
    // Centre the module shortcut row in the full gap between the panels and footer.
    const int panelBottom = panels[4].getBottom();
    const int moduleRowHeight = 24;
    const int moduleRowTop = panelBottom
        + ((footerTop - panelBottom) - moduleRowHeight) / 2;
    const int moduleMargin = 10;
    const int moduleGap = 5;
    const int moduleSlotWidth = (w - moduleMargin * 2 - moduleGap * 7) / 8;
    const int moduleButtonWidth = moduleSlotWidth * 2 / 3;
    juce::TextButton* moduleButtons[] {
        &pitchCorrectionButton, &vocalLevelingButton, &vocalLimiterButton,
        &warmthBodyButton, &vocalClarityButton, &breathControlButton,
        &vocalExciterButton, &vocalSmoothButton
    };
    for (int i = 0; i < 8; ++i)
    {
        const int slotX = moduleMargin + i * (moduleSlotWidth + moduleGap);
        moduleButtons[i]->setBounds(slotX + (moduleSlotWidth - moduleButtonWidth) / 2,
                                    moduleRowTop + 2, moduleButtonWidth, 20);
    }

    const int footerControlY = footerTop + (footerHeight - 26) / 2;
    const int leftX = 18;
    presetSelector.setBounds(leftX + 2, footerControlY, 138, 26);
    savePresetButton.setBounds(leftX + 144, footerControlY, 84, 26);
    managePresetButton.setBounds(leftX + 236, footerControlY, 92, 26);
    aboutButton.setBounds(leftX + 332, footerControlY, 82, 26);

    const int centreX = (int)(w * 0.46f);
    processButton.setBounds(centreX - 110, footerControlY, 82, 26);
    bypassButton.setBounds(centreX - 20, footerControlY, 74, 26);
    resetButton.setBounds(centreX + 62, footerControlY, 68, 26);
    settingsButton.setBounds(centreX + 138, footerControlY, 78, 26);

    const int masterX = (int)(w * 0.72f);
    masterVolumeLabel.setBounds(masterX, footerTop + 4, 150, 18);
    masterVolumeSlider.setBounds(masterX, footerControlY,
                                 juce::jmax(90, w - masterX - 92), 25);
    masterValueLabel.setBounds(w - 86, footerControlY - 2, 76, 30);
    statusLabel.setBounds(18, footerTop + 48, w - 36, 16);
}
void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    juce::ignoreUnused(samplesPerBlockExpected);
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    pitchAnalysisBuffer.fill(0.0f);
    pitchAnalysisWritePosition = 0;
    pitchAnalysisSamplesSinceUpdate = 0;
    pitchAnalysisSamplesWritten = 0;
    pitchInvalidSamples = 0;
    pitchDetector.reset();
    pitchDetectedMidi.store(-1);
    pitchTargetMidi.store(-1);
    pitchDeviationCents.store(0.0f);
    pitchShifter.reset();
    vocalLevelEnvelope = 0.0f;
    vocalLevelGain = 1.0f;
    vocalLimiterGain = 1.0f;
    monitorLimiterGain = 1.0f;
    for (auto& filter : eqFilters)
        filter.reset();
    lastAppliedEqGainDb.fill(999.0f);
    compressorEnvelope = 0.0f;
    compressorGainReductionDb.store(0.0f);
    deEsserEnvelope = 0.0f;
    lastDeEsserFrequencyHz = 0.0f;
    deEsserDetectorFilter.reset();
    deEsserBandFilter.reset();
    for (auto& filter : voiceEnhanceFilters)
        filter.reset();
    lastVoiceEnhanceGainDb.fill(999.0f);
    warmthFilter.reset();
    bodyFilter.reset();
    lastWarmthGainDb = 999.0f;
    lastBodyGainDb = 999.0f;
    clarityFilter.reset();
    clarityAirFilter.reset();
    const auto smoothCoefficients = makeBandPassCoefficients((float)currentSampleRate, 3400.0f, 1.05f);
    vocalSmoothDetectorFilter.setCoefficients(smoothCoefficients[0], smoothCoefficients[1],
        smoothCoefficients[2], smoothCoefficients[3], smoothCoefficients[4]);
    vocalSmoothBandFilter.setCoefficients(smoothCoefficients[0], smoothCoefficients[1],
        smoothCoefficients[2], smoothCoefficients[3], smoothCoefficients[4]);
    vocalSmoothDetectorFilter.reset();
    vocalSmoothBandFilter.reset();
    vocalSmoothEnvelope = 0.0f;
    vocalSmoothGain = 1.0f;
    const auto exciterCoefficients = makeBandPassCoefficients((float)currentSampleRate, 4800.0f, 0.55f);
    vocalExciterFilter.setCoefficients(exciterCoefficients[0], exciterCoefficients[1],
        exciterCoefficients[2], exciterCoefficients[3], exciterCoefficients[4]);
    vocalExciterFilter.reset();
    vocalExciterMixGain = 0.0f;
    const auto breathCoefficients = makeBandPassCoefficients((float)currentSampleRate, 5500.0f, 0.70f);
    breathDetectorFilter.setCoefficients(breathCoefficients[0], breathCoefficients[1],
        breathCoefficients[2], breathCoefficients[3], breathCoefficients[4]);
    breathBandFilter.setCoefficients(breathCoefficients[0], breathCoefficients[1],
        breathCoefficients[2], breathCoefficients[3], breathCoefficients[4]);
    breathDetectorEnvelope = 0.0f;
    breathVoiceEnvelope = 0.0f;
    breathReductionGain = 1.0f;
    lastClarityGainDb = 999.0f;
    lastClarityAirGainDb = 999.0f;
    noiseGateEnvelope = 0.0f;
    noiseGateGain = 1.0f;
    noiseGateHoldCounter = 0;
    for (auto& filter : toneFilters)
        filter.reset();
    lastToneGainDb.fill(999.0f);
    echoProcessor.reset();
    reverb.reset();
    lastReverbMixPercent = -1.0f;
    lastReverbRoomPercent = -1.0f;
    lastReverbTimeSeconds = -1.0f;
    lastReverbDampingPercent = -1.0f;
    lastReverbWidthPercent = -1.0f;
    lastReverbStyle = -1;
    reverbWasActive = false;
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& info)
{
    if (info.buffer == nullptr || info.numSamples <= 0)
        return;

    auto& buffer = *info.buffer;
    const int channels = buffer.getNumChannels();
    if (channels <= 0)
        return;

    // Main Output processing is never gated by the Monitor Output switch.
    const float* input = buffer.getReadPointer(0, info.startSample);
    float peak = 0.0f;
    for (int i = 0; i < info.numSamples; ++i)
        peak = juce::jmax(peak, std::abs(input[i]));
    inputPeak.store(peak);

    // YIN monophonic F0 tracking. Analysis uses a rolling 2048-sample window
    // and updates every 1024 samples, with no allocation or locks in the callback.
    for (int i = 0; i < info.numSamples; ++i)
    {
        pitchAnalysisBuffer[(size_t)pitchAnalysisWritePosition] = input[i];
        pitchAnalysisWritePosition = (pitchAnalysisWritePosition + 1) % 2048;
        ++pitchAnalysisSamplesSinceUpdate;
        pitchAnalysisSamplesWritten = juce::jmin(2048, pitchAnalysisSamplesWritten + 1);

        if (pitchAnalysisSamplesSinceUpdate >= 1024)
        {
            pitchAnalysisSamplesSinceUpdate -= 1024;
            if (pitchAnalysisSamplesWritten < 2048)
                continue;

            float confidence = 0.0f;
            const float frequency = pitchDetector.estimate(
                pitchAnalysisBuffer, pitchAnalysisWritePosition,
                (float)currentSampleRate, confidence);

            if (frequency > 0.0f && confidence >= 0.68f)
            {
                const int midi = juce::roundToInt(
                    69.0f + 12.0f * std::log2(frequency / 440.0f));
                const int root = pitchSongKey.load();
                const int scale = pitchScale.load();
                const int major[] { 0, 2, 4, 5, 7, 9, 11 };
                const int minor[] { 0, 2, 3, 5, 7, 8, 10 };
                int nearest = midi;
                int bestDistance = 127;

                for (int candidate = midi - 6; candidate <= midi + 6; ++candidate)
                {
                    const int pitchClass = (candidate % 12 + 12) % 12;
                    const int relative = (pitchClass - root + 12) % 12;
                    bool allowed = scale == 3;
                    if (scale == 1)
                        for (int note : major) allowed = allowed || relative == note;
                    else if (scale == 2)
                        for (int note : minor) allowed = allowed || relative == note;

                    if (allowed && std::abs(candidate - midi) < bestDistance)
                    {
                        bestDistance = std::abs(candidate - midi);
                        nearest = candidate;
                    }
                }

                const float targetFrequency = 440.0f
                    * std::pow(2.0f, (nearest - 69) / 12.0f);
                const float cents = 1200.0f * std::log2(frequency / targetFrequency);
                pitchDetectedMidi.store(midi);
                pitchTargetMidi.store(nearest);
                pitchDeviationCents.store(cents);
                pitchInvalidSamples = 0;
            }
            else
            {
                // Briefly retain the last voiced target across tiny gaps between
                // syllables; release it after sustained unvoiced/noisy input.
                pitchInvalidSamples += 1024;
                if (pitchInvalidSamples >= (int)(currentSampleRate * 0.035))
                {
                    pitchDetectedMidi.store(-1);
                    pitchTargetMidi.store(-1);
                    pitchDeviationCents.store(0.0f);
                }
            }
        }
    }

    // Processing and bypass control the complete DSP chain. Master Volume
    // remains available even while the processing chain is bypassed.
    const bool useGainStage = processingEnabled.load() && !bypassEnabled.load();
    const float sampleRate = (float)currentSampleRate;
    const bool eqActive = useGainStage && groupEnabled[1].load();
    const bool compressorActive = useGainStage && groupEnabled[2].load();
    const bool deEsserActive = useGainStage && groupEnabled[3].load();
    const bool voiceEnhanceActive = useGainStage && groupEnabled[4].load();
    const bool warmthBodyActive = useGainStage && warmthBodyEnabled.load();
    const bool vocalClarityActive = useGainStage && vocalClarityEnabled.load();
    const bool vocalSmoothActive = useGainStage && vocalSmoothEnabled.load();
    const bool breathControlActive = useGainStage && breathControlEnabled.load();
    const bool vocalExciterActive = useGainStage && vocalExciterEnabled.load();
    const float exciterAmountValue = juce::jlimit(0.0f, 100.0f, vocalExciterAmount.load());
    const float exciterMixValue = juce::jlimit(0.0f, 100.0f, vocalExciterMix.load());
    const float exciterDrive = 1.0f + exciterAmountValue * 0.055f;
    const float exciterNormaliser = std::tanh(exciterDrive);
    const float exciterTargetMix = vocalExciterActive ? exciterMixValue * 0.0035f : 0.0f;
    const float exciterMixSmoothing = std::exp(-1.0f / (sampleRate * 0.025f));
    const float smoothDetectorAttack = std::exp(-1.0f / (sampleRate * 0.006f));
    const float smoothDetectorRelease = std::exp(-1.0f / (sampleRate * 0.110f));
    const float smoothGainAttack = std::exp(-1.0f / (sampleRate * 0.008f));
    const float smoothGainRelease = std::exp(-1.0f / (sampleRate * 0.100f));
    const float smoothSensitivityValue = juce::jlimit(0.0f, 100.0f,
                                                       vocalSmoothSensitivity.load());
    const float smoothIntensityValue = juce::jlimit(0.0f, 100.0f,
                                                     vocalSmoothIntensity.load());
    const float smoothThresholdDb = -18.0f - smoothSensitivityValue * 0.14f;
    const float smoothMaximumReductionDb = smoothIntensityValue * 0.055f;
    const bool noiseGateActive = useGainStage && groupEnabled[5].load();
    const bool reverbActive = useGainStage && groupEnabled[7].load();
    const bool echoActive = useGainStage && echoEnabled.load();
    // The Input / Output panel toggle enables or bypasses its gain controls.
    // When disabled, keep the signal path intact at unity gain.
    const float channelGain = useGainStage && groupEnabled[0].load()
        ? inputGainLinear.load() * outputGainLinear.load()
        : 1.0f;
    const bool pitchCorrectionActive = useGainStage && pitchCorrectionEnabled.load();
    const int currentPitchTarget = pitchTargetMidi.load();
    const float correctionAmount = juce::jlimit(0.0f, 100.0f,
                                                 pitchCorrectionAmount.load());
    const float detectedOffsetCents = pitchDeviationCents.load();
    const float appliedCorrectionCents = pitchCorrectionActive && currentPitchTarget >= 0
        ? juce::jlimit(-100.0f, 100.0f, detectedOffsetCents) * correctionAmount / 100.0f
        : 0.0f;
    const float pitchTargetRatio = std::pow(2.0f, -appliedCorrectionCents / 1200.0f);
    const int tuningStyle = pitchStyle.load();
    const float userSpeed = juce::jlimit(5.0f, 100.0f, pitchCorrectionSpeed.load());
    const float pitchSmoothingMs = tuningStyle == 0
        ? 150.0f - userSpeed * 0.90f
        : 38.0f - userSpeed * 0.33f;
    const bool vocalLevelingActive = useGainStage && vocalLevelingEnabled.load();
    const float vocalTargetLinear = juce::Decibels::decibelsToGain(
        juce::jlimit(-30.0f, -12.0f, vocalLevelTargetDb.load()));
    const float vocalMaximumBoost = juce::Decibels::decibelsToGain(
        juce::jlimit(0.0f, 12.0f, vocalLevelMaxBoostDb.load()));
    const float vocalMinimumGain = juce::Decibels::decibelsToGain(
        -juce::jlimit(0.0f, 12.0f, vocalLevelMaxCutDb.load()));
    const float vocalEnvelopeAttack = std::exp(-1.0f / (sampleRate * 0.030f));
    const float vocalEnvelopeRelease = std::exp(-1.0f / (sampleRate * 0.250f));
    const float vocalGainUp = std::exp(-1.0f / (sampleRate * 0.120f));
    const float vocalGainDown = std::exp(-1.0f / (sampleRate * 0.350f));
    const float vocalGainReturn = std::exp(-1.0f / (sampleRate * 0.080f));

    if (eqActive)
    {
        for (size_t band = 0; band < eqFilters.size(); ++band)
        {
            const float gainDb = eqGainDb[band].load();
            if (std::abs(gainDb - lastAppliedEqGainDb[band]) > 0.001f)
            {
                BiquadCoefficients coefficients;
                if (band == 0)
                    coefficients = makeLowShelfCoefficients(sampleRate, 80.0f, gainDb);
                else if (band == 6)
                    coefficients = makeHighShelfCoefficients(sampleRate, 12000.0f, gainDb);
                else
                {
                    const float frequencies[] {
                        0.0f, 250.0f, 500.0f, 1000.0f, 2000.0f, 4000.0f, 0.0f
                    };
                    coefficients = makePeakingCoefficients(sampleRate, frequencies[band],
                                                           gainDb, 0.8f);
                }

                eqFilters[band].setCoefficients(coefficients[0], coefficients[1],
                    coefficients[2], coefficients[3], coefficients[4]);
                lastAppliedEqGainDb[band] = gainDb;
            }
        }
    }
    else
    {
        for (auto& filter : eqFilters)
            filter.reset();
    }

    const float thresholdDb = compressorThresholdDb.load();
    const float ratio = juce::jmax(1.0f, compressorRatio.load());
    const float attackMs = juce::jmax(0.1f, compressorAttackMs.load());
    const float releaseMs = juce::jmax(1.0f, compressorReleaseMs.load());
    const float attackCoefficient = std::exp(-1.0f / (sampleRate * attackMs * 0.001f));
    const float releaseCoefficient = std::exp(-1.0f / (sampleRate * releaseMs * 0.001f));
    float blockGainReductionDb = 0.0f;

    if (!compressorActive)
        compressorEnvelope = 0.0f;

    const float deEsserThreshold = deEsserThresholdDb.load();
    const float deEsserFrequency = deEsserFrequencyHz.load();
    const float deEsserAttackCoefficient = std::exp(-1.0f / (sampleRate * 0.001f));
    const float deEsserReleaseCoefficient = std::exp(-1.0f / (sampleRate * 0.060f));
    if (deEsserActive && std::abs(deEsserFrequency - lastDeEsserFrequencyHz) > 1.0f)
    {
        const auto coefficients = makeBandPassCoefficients(sampleRate, deEsserFrequency, 2.5f);
        deEsserDetectorFilter.setCoefficients(coefficients[0], coefficients[1],
            coefficients[2], coefficients[3], coefficients[4]);
        deEsserBandFilter.setCoefficients(coefficients[0], coefficients[1],
            coefficients[2], coefficients[3], coefficients[4]);
        deEsserDetectorFilter.reset();
        deEsserBandFilter.reset();
        lastDeEsserFrequencyHz = deEsserFrequency;
    }
    if (!deEsserActive)
    {
        deEsserEnvelope = 0.0f;
        deEsserDetectorFilter.reset();
        deEsserBandFilter.reset();
    }

    if (voiceEnhanceActive)
    {
        const float presenceDb = (voicePresence.load() - 50.0f) * 0.16f;
        const float warmthDb = (voiceWarmth.load() - 50.0f) * 0.16f;
        const float airDb = (voiceAir.load() - 50.0f) * 0.16f;
        const float gains[] { warmthDb, presenceDb, airDb };
        for (int i = 0; i < 3; ++i)
        {
            if (std::abs(gains[i] - lastVoiceEnhanceGainDb[(size_t)i]) > 0.001f)
            {
                BiquadCoefficients coefficients;
                if (i == 0)
                    coefficients = makeLowShelfCoefficients(sampleRate, 150.0f, gains[i]);
                else if (i == 1)
                    coefficients = makePeakingCoefficients(sampleRate, 2800.0f, gains[i], 0.9f);
                else
                    coefficients = makeHighShelfCoefficients(sampleRate, 9500.0f, gains[i]);
                voiceEnhanceFilters[(size_t)i].setCoefficients(coefficients[0], coefficients[1],
                    coefficients[2], coefficients[3], coefficients[4]);
                lastVoiceEnhanceGainDb[(size_t)i] = gains[i];
            }
        }
    }
    else
    {
        for (auto& filter : voiceEnhanceFilters)
            filter.reset();
    }

    if (warmthBodyActive)
    {
        const float warmthDb = (juce::jlimit(0.0f, 100.0f, warmthAmount.load()) - 50.0f) * 0.08f;
        const float bodyDb = (juce::jlimit(0.0f, 100.0f, bodyAmount.load()) - 50.0f) * 0.06f;
        if (std::abs(warmthDb - lastWarmthGainDb) > 0.001f)
        {
            const auto coefficients = makeLowShelfCoefficients(sampleRate, 145.0f, warmthDb);
            warmthFilter.setCoefficients(coefficients[0], coefficients[1],
                coefficients[2], coefficients[3], coefficients[4]);
            lastWarmthGainDb = warmthDb;
        }
        if (std::abs(bodyDb - lastBodyGainDb) > 0.001f)
        {
            const auto coefficients = makePeakingCoefficients(sampleRate, 230.0f, bodyDb, 0.85f);
            bodyFilter.setCoefficients(coefficients[0], coefficients[1],
                coefficients[2], coefficients[3], coefficients[4]);
            lastBodyGainDb = bodyDb;
        }
    }
    else
    {
        warmthFilter.reset();
        bodyFilter.reset();
    }

    if (vocalClarityActive)
    {
        const float clarityDb = (juce::jlimit(0.0f, 100.0f, clarityAmount.load()) - 50.0f) * 0.06f;
        const float airDb = (juce::jlimit(0.0f, 100.0f, clarityAir.load()) - 50.0f) * 0.05f;
        if (std::abs(clarityDb - lastClarityGainDb) > 0.001f)
        {
            const auto coefficients = makePeakingCoefficients(sampleRate, 3200.0f, clarityDb, 0.9f);
            clarityFilter.setCoefficients(coefficients[0], coefficients[1],
                coefficients[2], coefficients[3], coefficients[4]);
            lastClarityGainDb = clarityDb;
        }
        if (std::abs(airDb - lastClarityAirGainDb) > 0.001f)
        {
            const auto coefficients = makeHighShelfCoefficients(sampleRate, 8500.0f, airDb);
            clarityAirFilter.setCoefficients(coefficients[0], coefficients[1],
                coefficients[2], coefficients[3], coefficients[4]);
            lastClarityAirGainDb = airDb;
        }
    }
    else
    {
        clarityFilter.reset();
        clarityAirFilter.reset();
    }

    const float breathSensitivityValue = juce::jlimit(0.0f, 100.0f, breathSensitivity.load());
    const float breathReductionValue = juce::jlimit(0.0f, 100.0f, breathReduction.load());
    const float breathThresholdDb = -38.0f - breathSensitivityValue * 0.14f;
    const float breathMaximumReductionDb = breathReductionValue * 0.084f;
    const float breathDetectorAttack = std::exp(-1.0f / (sampleRate * 0.004f));
    const float breathDetectorRelease = std::exp(-1.0f / (sampleRate * 0.090f));
    const float breathVoiceAttack = std::exp(-1.0f / (sampleRate * 0.012f));
    const float breathVoiceRelease = std::exp(-1.0f / (sampleRate * 0.100f));
    const float breathGainAttack = std::exp(-1.0f / (sampleRate * 0.008f));
    const float breathGainRelease = std::exp(-1.0f / (sampleRate * 0.140f));
    if (!breathControlActive)
    {
        breathDetectorEnvelope = 0.0f;
        breathVoiceEnvelope = 0.0f;
        breathReductionGain = 1.0f;
        breathDetectorFilter.reset();
        breathBandFilter.reset();
    }

    const float gateThresholdDb = noiseGateThresholdDb.load();
    const float gateHoldMs = noiseGateHoldMs.load();
    const float gateReleaseMs = juce::jmax(10.0f, noiseGateReleaseMs.load());
    const float gateDetectorAttack = std::exp(-1.0f / (sampleRate * 0.002f));
    const float gateDetectorRelease = std::exp(-1.0f / (sampleRate * 0.030f));
    const float gateOpenCoefficient = std::exp(-1.0f / (sampleRate * 0.005f));
    const float gateCloseCoefficient = std::exp(-1.0f / (sampleRate * gateReleaseMs * 0.001f));
    const int gateHoldSamples = juce::roundToInt(gateHoldMs * sampleRate * 0.001f);

    if (!noiseGateActive)
    {
        noiseGateEnvelope = 0.0f;
        noiseGateGain = 1.0f;
        noiseGateHoldCounter = 0;
    }

    // Tone Control was removed from the user interface; the seven-band EQ
    // remains the single visible tonal-shaping section.

    if (reverbActive)
    {
        const float mix = juce::jlimit(0.0f, 100.0f, reverbMixPercent.load());
        const float room = juce::jlimit(0.0f, 100.0f, reverbRoomPercent.load());
        const float time = juce::jlimit(0.1f, 5.0f, reverbTimeSeconds.load());
        if (!reverbWasActive || std::abs(mix - lastReverbMixPercent) > 0.05f
            || std::abs(room - lastReverbRoomPercent) > 0.05f
            || std::abs(time - lastReverbTimeSeconds) > 0.005f
            || reverbStyle.load() != lastReverbStyle
            || std::abs(reverbDampingPercent.load() - lastReverbDampingPercent) > 0.05f
            || std::abs(reverbWidthPercent.load() - lastReverbWidthPercent) > 0.05f)
        {
            juce::Reverb::Parameters parameters;
            const float timeRatio = (time - 0.1f) / 4.9f;
            const float roomRatio = room / 100.0f;
            const int style = reverbStyle.load();
            // Ten voicings share JUCE's low-latency algorithm but use
            // deliberately different room/time/damping profiles.
            // Spring is a spring-coloured approximation, not a physical model.
            static constexpr float roomProfiles[10] {
                0.18f, 0.58f, 0.34f, 0.42f, 0.28f,
                0.16f, 0.22f, 0.62f, 0.78f, 0.45f
            };
            static constexpr float timeProfiles[10] {
                0.28f, 0.72f, 0.66f, 0.52f, 0.44f,
                0.24f, 0.36f, 0.78f, 0.92f, 0.60f
            };
            static constexpr float dampingProfiles[10] {
                0.78f, 0.48f, 0.20f, 0.58f, 0.34f,
                0.82f, 0.72f, 0.68f, 0.42f, 0.48f
            };
            static constexpr float widthProfiles[10] {
                0.62f, 0.94f, 1.00f, 0.82f, 0.72f,
                0.58f, 0.76f, 0.90f, 1.00f, 0.88f
            };
            const int safeStyle = juce::jlimit(0, 9, style);
            const float styleRoom = roomProfiles[safeStyle];
            const float styleTime = timeProfiles[safeStyle];
            const float styleDamping = dampingProfiles[safeStyle];
            parameters.roomSize = juce::jlimit(0.10f, 0.98f,
                styleRoom + timeRatio * styleTime + roomRatio * 0.12f);
            const float userDamping = juce::jlimit(0.0f, 100.0f,
                                                    reverbDampingPercent.load()) / 100.0f;
            const float userWidth = juce::jlimit(0.0f, 100.0f,
                                                  reverbWidthPercent.load()) / 100.0f;
            parameters.damping = juce::jlimit(0.05f, 0.95f,
                userDamping * 0.72f + styleDamping * 0.28f);
            const float styleWidth = widthProfiles[safeStyle];
            parameters.width = juce::jlimit(0.0f, 1.0f,
                userWidth * 0.72f + styleWidth * 0.28f);
            parameters.wetLevel = (mix / 100.0f) * 0.5f;
            parameters.dryLevel = 1.0f - parameters.wetLevel;
            parameters.freezeMode = 0.0f;
            reverb.setParameters(parameters);
            lastReverbMixPercent = mix;
            lastReverbRoomPercent = room;
            lastReverbTimeSeconds = time;
            lastReverbDampingPercent = reverbDampingPercent.load();
            lastReverbWidthPercent = reverbWidthPercent.load();
            lastReverbStyle = style;
        }
        reverbWasActive = true;
    }
    else if (reverbWasActive)
    {
        reverb.reset();
        reverbWasActive = false;
    }

    auto* left = buffer.getWritePointer(0, info.startSample);
    for (int i = 0; i < info.numSamples; ++i)
    {
        float sample = input[i] * channelGain;
        sample = pitchShifter.process(sample, pitchTargetRatio, sampleRate,
                                      pitchSmoothingMs, pitchCorrectionActive);

        if (noiseGateActive)
        {
            const float detectorLevel = std::abs(sample);
            const float detectorCoefficient = detectorLevel > noiseGateEnvelope
                ? gateDetectorAttack : gateDetectorRelease;
            noiseGateEnvelope = detectorCoefficient * noiseGateEnvelope
                              + (1.0f - detectorCoefficient) * detectorLevel;

            const float envelopeDb = juce::Decibels::gainToDecibels(
                noiseGateEnvelope, -100.0f);
            if (envelopeDb >= gateThresholdDb)
                noiseGateHoldCounter = gateHoldSamples;
            else if (noiseGateHoldCounter > 0)
                --noiseGateHoldCounter;

            const float targetGain = (envelopeDb >= gateThresholdDb
                                      || noiseGateHoldCounter > 0)
                ? 1.0f : 0.001f;
            const float gainCoefficient = targetGain > noiseGateGain
                ? gateOpenCoefficient : gateCloseCoefficient;
            noiseGateGain = gainCoefficient * noiseGateGain
                          + (1.0f - gainCoefficient) * targetGain;
            sample *= noiseGateGain;
        }

        if (eqActive)
            for (auto& filter : eqFilters)
                sample = filter.process(sample);

        if (compressorActive)
        {
            const float detectorLevel = std::abs(sample);
            const float coefficient = detectorLevel > compressorEnvelope
                ? attackCoefficient : releaseCoefficient;
            compressorEnvelope = coefficient * compressorEnvelope
                               + (1.0f - coefficient) * detectorLevel;

            const float envelopeDb = juce::Decibels::gainToDecibels(
                compressorEnvelope, -100.0f);
            float gainReductionDb = 0.0f;
            if (envelopeDb > thresholdDb)
            {
                const float compressedDb = thresholdDb
                    + (envelopeDb - thresholdDb) / ratio;
                gainReductionDb = juce::jlimit(0.0f, 24.0f,
                                                envelopeDb - compressedDb);
            }

            blockGainReductionDb = juce::jmax(blockGainReductionDb, gainReductionDb);
            sample *= juce::Decibels::decibelsToGain(-gainReductionDb);
        }

        if (deEsserActive)
        {
            const float sibilanceBand = deEsserBandFilter.process(sample);
            const float detectorSample = deEsserDetectorFilter.process(sample);
            const float detectorLevel = std::abs(detectorSample);
            const float coefficient = detectorLevel > deEsserEnvelope
                ? deEsserAttackCoefficient : deEsserReleaseCoefficient;
            deEsserEnvelope = coefficient * deEsserEnvelope
                            + (1.0f - coefficient) * detectorLevel;

            const float sibilanceDb = juce::Decibels::gainToDecibels(
                deEsserEnvelope, -100.0f);
            if (sibilanceDb > deEsserThreshold)
            {
                const float excessDb = sibilanceDb - deEsserThreshold;
                const float reductionDb = juce::jlimit(0.0f, 12.0f, excessDb * 0.75f);
                const float attenuation = 1.0f
                    - juce::Decibels::decibelsToGain(-reductionDb);
                sample -= sibilanceBand * attenuation;
            }
        }

        if (breathControlActive)
        {
            const float detectorSample = breathDetectorFilter.process(sample);
            const float breathBand = breathBandFilter.process(sample);
            const float detectorLevel = std::abs(detectorSample);
            const float detectorCoefficient = detectorLevel > breathDetectorEnvelope
                ? breathDetectorAttack : breathDetectorRelease;
            breathDetectorEnvelope = detectorCoefficient * breathDetectorEnvelope
                                   + (1.0f - detectorCoefficient) * detectorLevel;

            const float voiceLevel = std::abs(sample);
            const float voiceCoefficient = voiceLevel > breathVoiceEnvelope
                ? breathVoiceAttack : breathVoiceRelease;
            breathVoiceEnvelope = voiceCoefficient * breathVoiceEnvelope
                                + (1.0f - voiceCoefficient) * voiceLevel;

            const float breathLevelDb = juce::Decibels::gainToDecibels(
                breathDetectorEnvelope, -100.0f);
            const float voiceLevelDb = juce::Decibels::gainToDecibels(
                breathVoiceEnvelope, -100.0f);
            const bool likelyBreath = breathLevelDb > breathThresholdDb
                                   && voiceLevelDb < -25.0f;
            const float excess = likelyBreath
                ? juce::jlimit(0.0f, 1.0f, (breathLevelDb - breathThresholdDb) / 18.0f)
                : 0.0f;
            const float targetReductionDb = breathMaximumReductionDb * excess;
            const float targetGain = juce::Decibels::decibelsToGain(-targetReductionDb);
            const float gainCoefficient = targetGain < breathReductionGain
                ? breathGainAttack : breathGainRelease;
            breathReductionGain = gainCoefficient * breathReductionGain
                                + (1.0f - gainCoefficient) * targetGain;
            sample -= breathBand * (1.0f - breathReductionGain);
        }

        if (voiceEnhanceActive)
            for (auto& filter : voiceEnhanceFilters)
                sample = filter.process(sample);

        if (warmthBodyActive)
        {
            sample = warmthFilter.process(sample);
            sample = bodyFilter.process(sample);
        }

        if (vocalClarityActive)
        {
            sample = clarityFilter.process(sample);
            sample = clarityAirFilter.process(sample);
        }

        const float exciterBand = vocalExciterFilter.process(sample);
        vocalExciterMixGain = exciterMixSmoothing * vocalExciterMixGain
                            + (1.0f - exciterMixSmoothing) * exciterTargetMix;
        if (vocalExciterMixGain > 0.00001f)
        {
            const float saturatedBand = std::tanh(exciterBand * exciterDrive)
                                      / juce::jmax(0.001f, exciterNormaliser);
            sample += (saturatedBand - exciterBand) * vocalExciterMixGain;
        }

        if (vocalSmoothActive)
        {
            const float detectorSample = vocalSmoothDetectorFilter.process(sample);
            const float resonanceBand = vocalSmoothBandFilter.process(sample);
            const float detectorLevel = std::abs(detectorSample);
            const float detectorCoefficient = detectorLevel > vocalSmoothEnvelope
                ? smoothDetectorAttack : smoothDetectorRelease;
            vocalSmoothEnvelope = detectorCoefficient * vocalSmoothEnvelope
                                + (1.0f - detectorCoefficient) * detectorLevel;

            const float resonanceDb = juce::Decibels::gainToDecibels(
                vocalSmoothEnvelope, -100.0f);
            const float excess = juce::jlimit(0.0f, 1.0f,
                (resonanceDb - smoothThresholdDb) / 12.0f);
            const float reductionDb = smoothMaximumReductionDb * excess;
            const float targetGain = juce::Decibels::decibelsToGain(-reductionDb);
            const float gainCoefficient = targetGain < vocalSmoothGain
                ? smoothGainAttack : smoothGainRelease;
            vocalSmoothGain = gainCoefficient * vocalSmoothGain
                            + (1.0f - gainCoefficient) * targetGain;
            sample -= resonanceBand * (1.0f - vocalSmoothGain);
        }
        else
        {
            vocalSmoothEnvelope = 0.0f;
            vocalSmoothGain = 1.0f;
            vocalSmoothDetectorFilter.reset();
            vocalSmoothBandFilter.reset();
        }

        if (vocalLevelingActive)
        {
            const float level = std::abs(sample);
            const float envelopeCoefficient = level > vocalLevelEnvelope
                ? vocalEnvelopeAttack : vocalEnvelopeRelease;
            vocalLevelEnvelope = envelopeCoefficient * vocalLevelEnvelope
                               + (1.0f - envelopeCoefficient) * level;

            const float envelopeDb = juce::Decibels::gainToDecibels(
                vocalLevelEnvelope, -100.0f);
            float targetGain = 1.0f;
            if (envelopeDb > -48.0f)
                targetGain = vocalTargetLinear / juce::jmax(1.0e-5f, vocalLevelEnvelope);

            targetGain = juce::jlimit(vocalMinimumGain, vocalMaximumBoost, targetGain);
            const float gainCoefficient = targetGain > vocalLevelGain
                ? vocalGainUp : vocalGainDown;
            vocalLevelGain = gainCoefficient * vocalLevelGain
                           + (1.0f - gainCoefficient) * targetGain;
        }
        else
        {
            vocalLevelGain = vocalGainReturn * vocalLevelGain
                           + (1.0f - vocalGainReturn);
        }

        sample *= vocalLevelGain;
        left[i] = sample;
    }

    for (int i = 0; i < info.numSamples; ++i)
        left[i] = echoProcessor.process(left[i],
            echoMixPercent.load(), echoDelayMs.load(),
            echoFeedbackPercent.load(), sampleRate, echoActive);

    if (reverbActive)
        reverb.processMono(left, info.numSamples);

    // Independent Main Mix and Monitor Mix output limiting after shared DSP/Reverb.
    const bool limiterActive = useGainStage && vocalLimiterEnabled.load();
    const float limiterCeilingDb = juce::jlimit(-6.0f, -0.1f,
                                                vocalLimiterCeilingDb.load());
    const float limiterCeiling = juce::Decibels::decibelsToGain(limiterCeilingDb);
    const float limiterReleaseSeconds = juce::jlimit(20.0f, 300.0f,
        vocalLimiterReleaseMs.load()) * 0.001f;
    const float limiterReleaseCoefficient = std::exp(
        -1.0f / ((float)currentSampleRate * limiterReleaseSeconds));

    const float mainMixGain = masterVolumeLinear.load(std::memory_order_relaxed);
    const float monitorMixGain = monitorOutputSource.outputGain.load(std::memory_order_relaxed);

    // Split the shared processed vocal into two independent mixes. Each output
    // has its own peak-control state so changing one fader cannot change the other.
    for (int offset = 0; offset < info.numSamples; offset += (int)monitorScratch.size())
    {
        const int chunk = juce::jmin((int)monitorScratch.size(), info.numSamples - offset);
        input2Capture.popResampled(input2Scratch.data(), chunk, currentSampleRate);
        const float input2Gain = input2Muted.load(std::memory_order_relaxed)
            ? 0.0f : input2GainLinear.load(std::memory_order_relaxed);
        for (int i = 0; i < chunk; ++i)
        {
            // INPUT 2 bypasses the vocal DSP chain and joins both mixes here.
            const float processedSample = left[offset + i]
                + input2Scratch[(size_t)i] * input2Gain;

            const float mainSample = processedSample * mainMixGain;
            const float mainMagnitude = std::abs(mainSample);
            const float mainTargetGain = limiterActive && mainMagnitude > limiterCeiling
                ? limiterCeiling / juce::jmax(mainMagnitude, 1.0e-9f)
                : 1.0f;
            if (mainTargetGain < vocalLimiterGain)
                vocalLimiterGain = mainTargetGain;
            else
                vocalLimiterGain = limiterReleaseCoefficient * vocalLimiterGain
                                 + (1.0f - limiterReleaseCoefficient);
            left[offset + i] = mainSample * vocalLimiterGain;

            const float monitorSample = processedSample * monitorMixGain;
            const float monitorMagnitude = std::abs(monitorSample);
            const float monitorTargetGain = limiterActive && monitorMagnitude > limiterCeiling
                ? limiterCeiling / juce::jmax(monitorMagnitude, 1.0e-9f)
                : 1.0f;
            if (monitorTargetGain < monitorLimiterGain)
                monitorLimiterGain = monitorTargetGain;
            else
                monitorLimiterGain = limiterReleaseCoefficient * monitorLimiterGain
                                   + (1.0f - limiterReleaseCoefficient);
            monitorScratch[(size_t)i] = monitorSample * monitorLimiterGain;
        }

        if (monitorEnabled.load(std::memory_order_acquire))
            monitorOutputSource.push(monitorScratch.data(), chunk);
    }

    compressorGainReductionDb.store(compressorActive ? blockGainReductionDb : 0.0f);

    // Duplicate the mono Main Mix signal to every enabled output channel.
    for (int ch = 1; ch < channels; ++ch)
        buffer.copyFrom(ch, info.startSample, buffer, 0, info.startSample, info.numSamples);
}

void MainComponent::releaseResources()
{
}

namespace
{
    class AudioSettingsContent final : public juce::Component, private juce::Timer
    {
    public:
        AudioSettingsContent(juce::AudioDeviceManager& mainManager,
                             juce::AudioDeviceManager& monitorManager,
                             juce::AudioDeviceManager& input2Manager,
                             std::atomic<float>& monitorGain,
                             std::atomic<float>& input2Gain,
                             std::atomic<bool>& input2Mute,
                             std::atomic<float>& input2Peak)
            : mainSelector(mainManager, 1, 2, 0, 0, false, false, true, true),
              input2Selector(input2Manager, 1, 2, 0, 0, false, false, true, true),
              monitorSelector(monitorManager, 0, 0, 1, 2, false, false, true, true),
              monitorGainParameter(monitorGain), input2GainParameter(input2Gain),
              input2MuteParameter(input2Mute), input2PeakParameter(input2Peak),
              input2Meter(input2MeterLevel)
        {
            viewport.setViewedComponent(&content, false);
            viewport.setScrollBarsShown(true, true);
            viewport.setScrollBarThickness(10);
            addAndMakeVisible(viewport);

            info.setText(juce::String::fromUTF8(
                "INPUT 1 và INPUT 2 thu độc lập. INPUT 2 có thể chọn Mic 2, Stereo Mix, "
                "Virtual Audio hoặc thiết bị thu khác. OUTPUT 1 là Main; OUTPUT 2 là Monitor."),
                juce::dontSendNotification);
            info.setFont(juce::FontOptions(11.0f));
            info.setColour(juce::Label::textColourId, juce::Colour(190, 205, 220));
            info.setJustificationType(juce::Justification::centredLeft);
            content.addAndMakeVisible(info);

            inputHeading.setText(juce::String::fromUTF8("INPUT 1 - MICRO (THIẾT BỊ THU)"), juce::dontSendNotification);
            input2Heading.setText(juce::String::fromUTF8("INPUT 2 - NGÕ VÀO ĐỘC LẬP"), juce::dontSendNotification);
            input2Info.setText(juce::String::fromUTF8(
                "Chọn một thiết bị thu riêng: Mic 2, Stereo Mix, Virtual Audio hoặc thiết bị Windows khác."),
                juce::dontSendNotification);
            mainOutputHeading.setText(juce::String::fromUTF8("OUTPUT 1 - MAIN OUTPUT"), juce::dontSendNotification);
            const auto* mainDevice = mainManager.getCurrentAudioDevice();
            mainOutputInfo.setText(juce::String::fromUTF8("Thiết bị đang chọn: ")
                + (mainDevice != nullptr ? mainDevice->getName()
                                         : juce::String::fromUTF8("Chưa có thiết bị phát")),
                juce::dontSendNotification);
            monitorHeading.setText(juce::String::fromUTF8("OUTPUT 2 - MONITOR OUTPUT (THIẾT BỊ NGHE KIỂM ÂM)"), juce::dontSendNotification);
            mixHeading.setText(juce::String::fromUTF8("MONITOR MIX - ÂM LƯỢNG NGHE KIỂM ÂM"), juce::dontSendNotification);

            for (auto* label : { &inputHeading, &input2Heading, &mainOutputHeading,
                                 &monitorHeading, &mixHeading })
            {
                label->setFont(juce::FontOptions(10.5f, juce::Font::bold));
                label->setColour(juce::Label::textColourId, juce::Colour(94, 196, 235));
                content.addAndMakeVisible(*label);
            }

            input2Info.setFont(juce::FontOptions(10.5f));
            input2Info.setColour(juce::Label::textColourId, juce::Colour(174, 184, 197));
            input2Info.setJustificationType(juce::Justification::centredLeft);
            input2Info.setMinimumHorizontalScale(0.85f);
            content.addAndMakeVisible(input2Info);

            mainOutputInfo.setFont(juce::FontOptions(10.5f));
            mainOutputInfo.setColour(juce::Label::textColourId, juce::Colour(220, 230, 240));
            mainOutputInfo.setJustificationType(juce::Justification::centredLeft);
            content.addAndMakeVisible(mainOutputInfo);

            content.addAndMakeVisible(mainSelector);
            content.addAndMakeVisible(input2Selector);
            content.addAndMakeVisible(monitorSelector);

            input2GainSlider.setSliderStyle(juce::Slider::LinearHorizontal);
            input2GainSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 54, 18);
            input2GainSlider.setRange(-60.0, 12.0, 0.5);
            input2GainSlider.setValue(juce::Decibels::gainToDecibels(
                input2GainParameter.load(), -60.0f), juce::dontSendNotification);
            input2GainSlider.setTextValueSuffix(" dB");
            input2GainSlider.setColour(juce::Slider::trackColourId, juce::Colour(35, 183, 218));
            input2GainSlider.setColour(juce::Slider::thumbColourId, juce::Colour(229, 245, 255));
            input2GainSlider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(226, 239, 250));
            input2GainSlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(15, 24, 35));
            input2GainSlider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(58, 82, 105));
            input2GainSlider.onValueChange = [this]
            {
                input2GainParameter.store(juce::Decibels::decibelsToGain(
                    (float)input2GainSlider.getValue()));
            };
            content.addAndMakeVisible(input2GainSlider);

            input2MuteButton.setButtonText(juce::String::fromUTF8("INPUT 2: MUTE"));
            input2MuteButton.setClickingTogglesState(true);
            input2MuteButton.setToggleState(input2MuteParameter.load(), juce::dontSendNotification);
            input2MuteButton.onClick = [this]
            {
                input2MuteParameter.store(input2MuteButton.getToggleState());
            };
            input2MuteButton.setColour(juce::ToggleButton::textColourId, juce::Colour(226, 239, 250));
            input2MuteButton.setColour(juce::ToggleButton::tickColourId, juce::Colour(46, 220, 113));
            content.addAndMakeVisible(input2MuteButton);

            input2Meter.setColour(juce::ProgressBar::backgroundColourId, juce::Colour(10, 17, 25));
            input2Meter.setColour(juce::ProgressBar::foregroundColourId, juce::Colour(46, 220, 113));
            content.addAndMakeVisible(input2Meter);
            startTimerHz(20);

            monitorMixSlider.setSliderStyle(juce::Slider::LinearHorizontal);
            monitorMixSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 54, 18);
            monitorMixSlider.setRange(-60.0, 6.0, 0.5);
            monitorMixSlider.setValue(juce::Decibels::gainToDecibels(
                monitorGainParameter.load(), -60.0f), juce::dontSendNotification);
            monitorMixSlider.setTextValueSuffix(" dB");
            monitorMixSlider.setColour(juce::Slider::trackColourId, juce::Colour(35, 183, 218));
            monitorMixSlider.setColour(juce::Slider::thumbColourId, juce::Colour(229, 245, 255));
            monitorMixSlider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(226, 239, 250));
            monitorMixSlider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(15, 24, 35));
            monitorMixSlider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(58, 82, 105));
            monitorMixSlider.onValueChange = [this]
            {
                monitorGainParameter.store(juce::Decibels::decibelsToGain(
                    (float)monitorMixSlider.getValue()));
            };
            content.addAndMakeVisible(monitorMixSlider);
            content.setSize(500, 625);
            setSize(540, 500);
        }

        void resized() override
        {
            viewport.setBounds(getLocalBounds().reduced(6));
            auto area = content.getLocalBounds().reduced(8);
            info.setBounds(area.removeFromTop(34));
            area.removeFromTop(2);

            inputHeading.setBounds(area.removeFromTop(17));
            mainSelector.setBounds(area.removeFromTop(105));
            area.removeFromTop(2);

            input2Heading.setBounds(area.removeFromTop(17));
            input2Info.setBounds(area.removeFromTop(22));
            input2Selector.setBounds(area.removeFromTop(100));
            auto input2Controls = area.removeFromTop(28);
            input2MuteButton.setBounds(input2Controls.removeFromLeft(118));
            input2GainSlider.setBounds(input2Controls);
            input2Meter.setBounds(area.removeFromTop(16));
            area.removeFromTop(2);

            mainOutputHeading.setBounds(area.removeFromTop(17));
            mainOutputInfo.setBounds(area.removeFromTop(22));
            area.removeFromTop(2);

            monitorHeading.setBounds(area.removeFromTop(17));
            monitorSelector.setBounds(area.removeFromTop(105));
            area.removeFromTop(2);

            mixHeading.setBounds(area.removeFromTop(17));
            monitorMixSlider.setBounds(area.removeFromTop(28));
        }

    private:
        void timerCallback() override
        {
            const float peak = input2PeakParameter.load(std::memory_order_relaxed);
            input2MeterLevel = juce::jlimit(0.0, 1.0, (double)peak);
            input2Meter.repaint();
        }

        juce::Component content;
        juce::Viewport viewport;
        juce::Label info, inputHeading, input2Heading, input2Info;
        juce::Label mainOutputHeading, mainOutputInfo, monitorHeading, mixHeading;
        juce::AudioDeviceSelectorComponent mainSelector, input2Selector, monitorSelector;
        juce::Slider input2GainSlider, monitorMixSlider;
        juce::ToggleButton input2MuteButton;
        double input2MeterLevel = 0.0;
        juce::ProgressBar input2Meter;
        std::atomic<float>& monitorGainParameter;
        std::atomic<float>& input2GainParameter;
        std::atomic<bool>& input2MuteParameter;
        std::atomic<float>& input2PeakParameter;
    };
    juce::Component::SafePointer<juce::DialogWindow> activeModuleDialog;

    void closeActiveModuleDialog()
    {
        if (activeModuleDialog != nullptr)
        {
            auto* window = activeModuleDialog.getComponent();
            activeModuleDialog = nullptr;
            if (window != nullptr)
                window->closeButtonPressed();
        }
    }

}

void MainComponent::refreshAudioOutputDevices()
{
    auto* deviceType = deviceManager.getCurrentDeviceTypeObject();
    if (deviceType == nullptr)
        return;

    const auto outputNames = deviceType->getDeviceNames(false);
    if (outputNames.joinIntoString("\n") != lastAudioOutputNames.joinIntoString("\n"))
    {
        lastAudioOutputNames = outputNames;
        const auto setup = deviceManager.getAudioDeviceSetup();
        const auto selectedName = setup.outputDeviceName;

        deviceSelector.clear(juce::dontSendNotification);
        for (int i = 0; i < outputNames.size(); ++i)
            deviceSelector.addItem(outputNames[i], i + 1);

        if (outputNames.isEmpty())
        {
            deviceSelector.addItem("No playback devices found", 1);
            deviceSelector.setEnabled(false);
        }
        else
        {
            deviceSelector.setEnabled(true);
            int selectedId = 0;
            for (int i = 0; i < outputNames.size(); ++i)
                if (outputNames[i] == selectedName)
                    selectedId = i + 1;

            if (selectedId == 0)
                selectedId = 1;
            deviceSelector.setSelectedId(selectedId, juce::dontSendNotification);
        }
    }

    const auto setup = deviceManager.getAudioDeviceSetup();
    if (!setup.outputDeviceName.isEmpty())
    {
        for (int i = 0; i < lastAudioOutputNames.size(); ++i)
            if (lastAudioOutputNames[i] == setup.outputDeviceName
                && deviceSelector.getSelectedId() != i + 1)
                deviceSelector.setSelectedId(i + 1, juce::dontSendNotification);
    }
}

void MainComponent::selectAudioOutputDevice()
{
    const int selectedIndex = deviceSelector.getSelectedId() - 1;
    if (selectedIndex < 0 || selectedIndex >= lastAudioOutputNames.size())
        return;

    auto setup = deviceManager.getAudioDeviceSetup();
    setup.outputDeviceName = lastAudioOutputNames[selectedIndex];
    const auto error = deviceManager.setAudioDeviceSetup(setup, true);

    if (error.isEmpty())
    {
        statusLabel.setText("Playback output: " + lastAudioOutputNames[selectedIndex],
                            juce::dontSendNotification);
        connectionLabel.setText(juce::String::fromUTF8("ĐẦU RA SẴN SÀNG  |  ĐÃ CHỌN THIẾT BỊ"),
                                juce::dontSendNotification);
        connectionLabel.setColour(juce::Label::textColourId, green);
    }
    else
    {
        statusLabel.setText(juce::String::fromUTF8("Không thể mở thiết bị đầu ra: ") + error,
                            juce::dontSendNotification);
        refreshAudioOutputDevices();
    }
}

void MainComponent::showAbout()
{
    const auto message =
        juce::String::fromUTF8("Voice Vocal Studio là phần mềm xử lý giọng hát theo thời gian thực, "
                               "được phát triển nhằm nâng cao chất lượng giọng hát với âm sắc ấm áp, "
                               "đầy đặn, rõ nét và mượt mà. Các công cụ xử lý được thiết kế để hỗ trợ "
                               "người dùng cải thiện giọng hát tự nhiên, giàu cảm xúc khi karaoke, "
                               "livestream và thu âm.\n\n"
                               "Hát hay hơn - Truyền cảm hơn\n\n"
                               "Phát triển bởi: Tuấn Lương\n"
                               "Điện thoại: 0912500396\n"
                               "Email: tuanluongpham@gmail.com\n\n"
                               "© 2026 Voice Vocal Studio");
    juce::AlertWindow::showMessageBoxAsync(
        juce::MessageBoxIconType::InfoIcon,
        juce::String::fromUTF8("GIỚI THIỆU VOICE VOCAL STUDIO"),
        message,
        juce::String::fromUTF8("ĐÓNG"),
        this);
}

void MainComponent::showAudioSettings()
{
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new AudioSettingsContent(
        deviceManager, monitorDeviceManager, input2DeviceManager,
        monitorOutputSource.outputGain, input2GainLinear, input2Muted, input2Capture.peak));
    options.dialogTitle = juce::String::fromUTF8("Cài đặt thiết bị âm thanh");
    options.dialogBackgroundColour = juce::Colour(18, 25, 35);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    options.launchAsync();
}

void MainComponent::showReverbAdvanced()
{
    closeActiveModuleDialog();
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new ReverbAdvancedContent(
        reverbDampingPercent, reverbWidthPercent, reverbStyle));
    options.dialogTitle = "Reverb - Advanced";
    options.dialogBackgroundColour = juce::Colour(13, 19, 28);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    activeModuleDialog = options.launchAsync();
}

void MainComponent::showPitchCorrectionModule()
{
    closeActiveModuleDialog();
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new PitchCorrectionModuleContent(
        pitchSongKey, pitchScale, pitchCorrectionAmount, pitchCorrectionSpeed,
        pitchDetectedMidi, pitchTargetMidi, pitchDeviationCents,
        pitchCorrectionEnabled, pitchStyle, pitchQuickPreset));
    options.dialogTitle = "AutoTune - Hieu chinh cao do";
    options.dialogBackgroundColour = juce::Colour(13, 19, 28);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    activeModuleDialog = options.launchAsync();
}

void MainComponent::showVocalLevelingModule()
{
    closeActiveModuleDialog();
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new VocalLevelingModuleContent(
        vocalLevelingEnabled, vocalLevelTargetDb,
        vocalLevelMaxBoostDb, vocalLevelMaxCutDb));
    options.dialogTitle = "Vocal Leveling Module";
    options.dialogBackgroundColour = juce::Colour(13, 19, 28);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    activeModuleDialog = options.launchAsync();
}

void MainComponent::showWarmthBodyModule()
{
    closeActiveModuleDialog();
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new WarmthBodyModuleContent(
        warmthBodyEnabled, warmthAmount, bodyAmount));
    options.dialogTitle = "Warmth & Body Module";
    options.dialogBackgroundColour = juce::Colour(13, 19, 28);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    activeModuleDialog = options.launchAsync();
}

void MainComponent::showVocalClarityModule()
{
    closeActiveModuleDialog();
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new VocalClarityModuleContent(
        vocalClarityEnabled, clarityAmount, clarityAir));
    options.dialogTitle = "Vocal Clarity Module";
    options.dialogBackgroundColour = juce::Colour(13, 19, 28);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    activeModuleDialog = options.launchAsync();
}

void MainComponent::showBreathControlModule()
{
    closeActiveModuleDialog();
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new BreathControlModuleContent(
        breathControlEnabled, breathSensitivity, breathReduction));
    options.dialogTitle = "Breath Control Module";
    options.dialogBackgroundColour = juce::Colour(13, 19, 28);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    activeModuleDialog = options.launchAsync();
}


void MainComponent::showVocalExciterModule()
{
    closeActiveModuleDialog();
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new VocalExciterModuleContent(
        vocalExciterEnabled, vocalExciterAmount, vocalExciterMix));
    options.dialogTitle = "Vocal Exciter Module";
    options.dialogBackgroundColour = juce::Colour(13, 19, 28);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    activeModuleDialog = options.launchAsync();
}



void MainComponent::showVocalSmoothModule()
{
    closeActiveModuleDialog();
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new VocalSmoothModuleContent(
        vocalSmoothEnabled, vocalSmoothSensitivity, vocalSmoothIntensity));
    options.dialogTitle = "Vocal Smooth Module";
    options.dialogBackgroundColour = juce::Colour(13, 19, 28);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    activeModuleDialog = options.launchAsync();
}

void MainComponent::showVocalLimiterModule()
{
    closeActiveModuleDialog();
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new VocalLimiterModuleContent(
        vocalLimiterEnabled, vocalLimiterCeilingDb, vocalLimiterReleaseMs));
    options.dialogTitle = "Vocal Limiter Module";
    options.dialogBackgroundColour = juce::Colour(13, 19, 28);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    activeModuleDialog = options.launchAsync();
}

void MainComponent::showPlannedVocalModule(const juce::String& moduleName)
{
    closeActiveModuleDialog();
    juce::DialogWindow::LaunchOptions options;
    options.content.setOwned(new PlannedVocalModuleContent(moduleName));
    options.dialogTitle = moduleName;
    options.dialogBackgroundColour = juce::Colour(13, 19, 28);
    options.escapeKeyTriggersCloseButton = true;
    options.useNativeTitleBar = true;
    options.resizable = true;
    activeModuleDialog = options.launchAsync();
}

void MainComponent::timerCallback()
{
    refreshAudioOutputDevices();

    auto* device = deviceManager.getCurrentAudioDevice();
    const juce::String deviceName = device != nullptr ? device->getName()
                                                       : juce::String::fromUTF8("Chưa mở thiết bị âm thanh");

    if (deviceName != lastAudioDeviceName)
    {
        lastAudioDeviceName = deviceName;
        const bool ready = device != nullptr;
        connectionLabel.setText(ready ? juce::String::fromUTF8("ÂM THANH SẴN SÀNG  |  ĐẦU RA ĐANG HOẠT ĐỘNG")
                                      : "NO DEVICE  |  CHECK AUDIO SETTINGS",
                                juce::dontSendNotification);
        connectionLabel.setColour(juce::Label::textColourId, ready ? green
                                                                    : juce::Colour(255, 110, 90));
    }

    repaint();
}
