#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <BinaryData.h>

CultLookAndFeel::CultLookAndFeel()
{
    knobImage = juce::ImageCache::getFromMemory (BinaryData::knob_png, BinaryData::knob_pngSize);
}

void CultLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                       float sliderPos, float rotaryStartAngle,
                                       float rotaryEndAngle, juce::Slider& slider)
{
    if (knobImage.isValid())
    {
        const float rotation = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
        const float centreX = (float) x + (float) width * 0.5f;
        const float centreY = (float) y + (float) height * 0.5f;
        
        juce::AffineTransform transform = juce::AffineTransform::rotation (rotation,
                                                                           (float) knobImage.getWidth() * 0.5f,
                                                                           (float) knobImage.getHeight() * 0.5f);
        float scale = juce::jmin ((float) width / knobImage.getWidth(),
                                  (float) height / knobImage.getHeight());
                                  
        transform = transform.scaled (scale)
                             .translated (centreX - (float) knobImage.getWidth() * scale * 0.5f,
                                          centreY - (float) knobImage.getHeight() * scale * 0.5f);
                                          
        g.drawImageTransformed (knobImage, transform);
    }
    else
    {
        juce::LookAndFeel_V4::drawRotarySlider (g, x, y, width, height, sliderPos, rotaryStartAngle, rotaryEndAngle, slider);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Helper: configure a rotary knob
// ─────────────────────────────────────────────────────────────────────────────
static void configureKnob (juce::Slider& slider, juce::LookAndFeel* lnf, juce::Colour accentColour)
{
    if (lnf != nullptr) slider.setLookAndFeel(lnf);
    slider.setSliderStyle (juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 18);
    slider.setColour (juce::Slider::rotarySliderFillColourId,    accentColour);
    slider.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff1e293b));
    slider.setColour (juce::Slider::thumbColourId,               juce::Colour (0xfff8fafc));
    slider.setColour (juce::Slider::textBoxTextColourId,         juce::Colours::white);
    slider.setColour (juce::Slider::textBoxOutlineColourId,      juce::Colours::transparentBlack);
    slider.setColour (juce::Slider::textBoxBackgroundColourId,   juce::Colours::black);
}

// Helper: configure a label (takes pre-built Font so embedded typeface can be used)
static void configureLabel (juce::Label& label, const juce::String& text, juce::Colour colour, juce::Font font)
{
    label.setText (text, juce::dontSendNotification);
    label.setFont (font);
    label.setColour (juce::Label::textColourId, colour);
    label.setJustificationType (juce::Justification::centred);
}

// ─────────────────────────────────────────────────────────────────────────────
// Returns a Font built from the embedded DIN typeface
// ─────────────────────────────────────────────────────────────────────────────
juce::Font CultSpringEditor::dinFont (float size, bool bold) const
{
    auto tf = bold ? dinBold : dinRegular;
    if (tf != nullptr)
        return juce::Font (tf).withHeight (size);
    // Fallback: system font
    return juce::Font (juce::FontOptions ("DIN 1451", size, bold ? juce::Font::bold : juce::Font::plain));
}

// ─────────────────────────────────────────────────────────────────────────────
CultSpringEditor::CultSpringEditor (CultSpringProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (580, 340);

    // Load embedded DIN typefaces from binary data
    dinRegular = juce::Typeface::createSystemTypefaceFor (BinaryData::DINRegular_ttf, BinaryData::DINRegular_ttfSize);
    dinBold    = juce::Typeface::createSystemTypefaceFor (BinaryData::DINBold_ttf,    BinaryData::DINBold_ttfSize);

    backgroundImage = juce::ImageCache::getFromMemory(BinaryData::background_png, BinaryData::background_pngSize);

    // ── KNOBS ──────────────────────────────────────────────────────────────
    configureKnob (driveSlider,     &cultLookAndFeel, juce::Colour (0xffff9f1c));
    configureKnob (mixSlider,       &cultLookAndFeel, juce::Colour (0xff00ffd8));
    configureKnob (cutoffSlider,    &cultLookAndFeel, juce::Colour (0xffa78bfa));
    cutoffSlider.setNumDecimalPlacesToDisplay(0);
    configureKnob (resonanceSlider, &cultLookAndFeel, juce::Colour (0xffff79c6));
    configureKnob (volumeSlider,    &cultLookAndFeel, juce::Colour (0xff94a3b8));

    addAndMakeVisible (driveSlider);
    addAndMakeVisible (mixSlider);
    addAndMakeVisible (cutoffSlider);
    addAndMakeVisible (resonanceSlider);
    addAndMakeVisible (volumeSlider);

    auto labelFont = dinFont (11.0f, true).withExtraKerningFactor (0.12f);
    configureLabel (driveLabel,     "DRIVE",  juce::Colours::black, labelFont);
    configureLabel (mixLabel,       "MIX",    juce::Colours::black, labelFont);
    configureLabel (cutoffLabel,    "CUTOFF", juce::Colours::black, labelFont);
    configureLabel (resonanceLabel, "RES",  juce::Colours::black, labelFont);
    configureLabel (volumeLabel,    "GAIN", juce::Colours::black, labelFont);

    addAndMakeVisible (driveLabel);
    addAndMakeVisible (mixLabel);
    addAndMakeVisible (cutoffLabel);
    addAndMakeVisible (resonanceLabel);
    addAndMakeVisible (volumeLabel);

    driveAttachment     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "drive",     driveSlider);
    mixAttachment       = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "mix",       mixSlider);
    cutoffAttachment    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "cutoff",    cutoffSlider);
    resonanceAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "resonance", resonanceSlider);
    volumeAttachment    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "volume",    volumeSlider);

    // ── FILTER TYPE SELECTOR ───────────────────────────────────────────────
    filterTypeLabel.setText ("FILTER", juce::dontSendNotification);
    filterTypeLabel.setFont (dinFont (11.0f, true).withExtraKerningFactor (0.12f));
    filterTypeLabel.setColour (juce::Label::textColourId, juce::Colours::black);
    filterTypeLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (filterTypeLabel);

    filterTypeSelector.addItem ("Lowpass",  1);
    filterTypeSelector.addItem ("Highpass", 2);
    filterTypeSelector.addItem ("Bandpass", 3);
    filterTypeSelector.setSelectedId (1);
    filterTypeSelector.setColour (juce::ComboBox::backgroundColourId, juce::Colours::white);
    filterTypeSelector.setColour (juce::ComboBox::outlineColourId,    juce::Colours::black);
    filterTypeSelector.setColour (juce::ComboBox::textColourId,       juce::Colours::black);
    filterTypeSelector.setColour (juce::ComboBox::arrowColourId,      juce::Colours::black);
    addAndMakeVisible (filterTypeSelector);
    filterTypeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (audioProcessor.apvts, "filterType", filterTypeSelector);

    // ── IR SELECTOR ────────────────────────────────────────────────────────
    irSectionLabel.setText ("SPRING", juce::dontSendNotification);
    irSectionLabel.setFont (dinFont (11.0f, true).withExtraKerningFactor (0.15f));
    irSectionLabel.setColour (juce::Label::textColourId, juce::Colours::black);
    irSectionLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (irSectionLabel);

    // Build the 5 letter buttons
    for (int i = 0; i < CultSpringProcessor::numIRPresets; ++i)
    {
        auto& btn = irButtons[i];
        btn.setTooltip    (CultSpringProcessor::irPresets[i].fullName);

        const int capturedIndex = i;
        btn.onClick = [this, capturedIndex]()
        {
            audioProcessor.selectIR (capturedIndex);
            updateIRButtonStates();
        };

        addAndMakeVisible (btn);
    }

    // Full-name readout under the buttons
    irNameLabel.setText (CultSpringProcessor::irPresets[audioProcessor.getCurrentIRIndex()].fullName,
                         juce::dontSendNotification);
    irNameLabel.setFont (dinFont (10.0f, false));
    irNameLabel.setColour (juce::Label::textColourId, juce::Colours::black);
    irNameLabel.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (irNameLabel);

    // Custom IR file loader (still available at the bottom)
    auto loadOffImg = juce::ImageCache::getFromMemory (BinaryData::Loadoff_png, BinaryData::Loadoff_pngSize);
    auto loadOnImg  = juce::ImageCache::getFromMemory (BinaryData::Loadon_png,  BinaryData::Loadon_pngSize);
    loadIRButton.setImages (false, true, true,
                            loadOffImg, 1.0f, juce::Colours::transparentBlack,
                            loadOnImg,  1.0f, juce::Colours::transparentBlack,
                            loadOnImg,  1.0f, juce::Colours::transparentBlack);
    loadIRButton.onClick = [this]()
    {
        fileChooser = std::make_unique<juce::FileChooser> (
            "Select a Spring Reverb IR file...",
            juce::File::getSpecialLocation (juce::File::userHomeDirectory),
            "*.wav;*.aif;*.aiff"
        );
        fileChooser->launchAsync (
            juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this] (const juce::FileChooser& chooser)
            {
                auto result = chooser.getResult();
                if (result.existsAsFile())
                {
                    audioProcessor.loadCustomIR (result);
                    // Deselect preset buttons, show filename
                    irNameLabel.setText (result.getFileNameWithoutExtension(),
                                        juce::dontSendNotification);
                    audioProcessor.selectIR(-1);
                    updateIRButtonStates();
                }
            }
        );
    };
    addAndMakeVisible (loadIRButton);

    updateIRButtonStates();
}

CultSpringEditor::~CultSpringEditor() {}

// ─────────────────────────────────────────────────────────────────────────────
void CultSpringEditor::updateIRButtonStates()
{
    int current = audioProcessor.getCurrentIRIndex();
    for (int i = 0; i < CultSpringProcessor::numIRPresets; ++i)
    {
        bool selected = (i == current);
        auto& btn = irButtons[i];
        
        juce::Image offImg, onImg;
        if (i == 0) {
            offImg = juce::ImageCache::getFromMemory (BinaryData::Boff_png, BinaryData::Boff_pngSize);
            onImg  = juce::ImageCache::getFromMemory (BinaryData::Bon_png, BinaryData::Bon_pngSize);
        } else if (i == 1) {
            offImg = juce::ImageCache::getFromMemory (BinaryData::Foff_png, BinaryData::Foff_pngSize);
            onImg  = juce::ImageCache::getFromMemory (BinaryData::Fon_png, BinaryData::Fon_pngSize);
        } else if (i == 2) {
            offImg = juce::ImageCache::getFromMemory (BinaryData::Goff_png, BinaryData::Goff_pngSize);
            onImg  = juce::ImageCache::getFromMemory (BinaryData::Gon_png, BinaryData::Gon_pngSize);
        } else if (i == 3) {
            offImg = juce::ImageCache::getFromMemory (BinaryData::Ooff_png, BinaryData::Ooff_pngSize);
            onImg  = juce::ImageCache::getFromMemory (BinaryData::Oon_png, BinaryData::Oon_pngSize);
        } else if (i == 4) {
            offImg = juce::ImageCache::getFromMemory (BinaryData::Roff_png, BinaryData::Roff_pngSize);
            onImg  = juce::ImageCache::getFromMemory (BinaryData::Ron_png, BinaryData::Ron_pngSize);
        }
        
        juce::Image normalImg = selected ? onImg : offImg;
        juce::Image hoverImg  = onImg;
        juce::Image downImg   = onImg;
        
        btn.setImages(false, true, true, 
                      normalImg, 1.0f, juce::Colours::transparentBlack,
                      hoverImg, 1.0f, juce::Colours::transparentBlack,
                      downImg, 1.0f, juce::Colours::transparentBlack);
    }

    if (current >= 0 && current < CultSpringProcessor::numIRPresets)
        irNameLabel.setText (CultSpringProcessor::irPresets[current].fullName,
                             juce::dontSendNotification);
}

// ─────────────────────────────────────────────────────────────────────────────
void CultSpringEditor::paint (juce::Graphics& g)
{
    if (backgroundImage.isValid())
    {
        g.drawImage (backgroundImage, getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);
    }
    else
    {
        // Fallback gradient
        juce::ColourGradient bg (juce::Colour (0xff0a0f1e), 0.0f, 0.0f,
                                 juce::Colour (0xff160d2b), 0.0f, (float) getHeight(), false);
        g.setGradientFill (bg);
        g.fillAll();
    }

    // Outer border glow
    g.setColour (juce::Colour (0x2800ffd8));
    g.drawRect (getLocalBounds().toFloat(), 1.5f);

    // Plugin name
    g.setFont (dinFont (18.0f, true).withExtraKerningFactor (0.25f));
    g.setColour (juce::Colours::black);
    g.drawText ("CULTSPRING", 0, 10, getWidth(), 28, juce::Justification::centred, false);

    // Subtitle
    g.setFont (dinFont (9.0f, false).withExtraKerningFactor (0.35f));
    g.setColour (juce::Colours::black);
    g.drawText ("CONVOLUTION SPRING REVERB", 0, 33, getWidth(), 14, juce::Justification::centred, false);

    // Footer
    g.setFont (dinFont (9.0f, false).withExtraKerningFactor (0.2f));
    g.setColour (juce::Colours::black);
    g.drawText ("BEAT CULT INDUSTRIES", 0, getHeight() - 18, getWidth(), 14, juce::Justification::centred, false);
}

// ─────────────────────────────────────────────────────────────────────────────
void CultSpringEditor::resized()
{
    const int topOffset = 55;
    const int knobW     = 90;
    const int knobH     = 90;
    const int labelH    = 20;
    const int spacing   = 4;
    const int startX    = (getWidth() - (5 * knobW + 4 * spacing)) / 2;
    const int y         = topOffset;

    // 5 main knobs in a row
    auto placeKnob = [&] (juce::Slider& s, juce::Label& l, int idx)
    {
        int x = startX + idx * (knobW + spacing);
        s.setBounds (x, y, knobW, knobH);
        l.setBounds (x, y + knobH, knobW, labelH);
    };

    placeKnob (driveSlider,     driveLabel,     0);
    placeKnob (mixSlider,       mixLabel,       1);
    placeKnob (cutoffSlider,    cutoffLabel,    2);
    placeKnob (resonanceSlider, resonanceLabel, 3);
    placeKnob (volumeSlider,    volumeLabel,    4);

    // ── Row 2: Controls underneath ──────────────────────────────────────────
    const int row2Y = topOffset + knobH + labelH + 20;

    // Filter section (under Cutoff and Resonance)
    const int filterX = startX + 2 * (knobW + spacing);
    const int filterW = knobW * 2 + spacing;
    filterTypeLabel.setBounds    (filterX, row2Y,       filterW, 18);
    filterTypeSelector.setBounds (filterX, row2Y + 20,  filterW, 26);

    // IR section (under Drive and Mix)
    const int irX = startX;
    const int irW = knobW * 2 + spacing;
    irSectionLabel.setBounds (irX, row2Y, irW, 16);

    const int btnW     = (irW - 4 * 3) / 5;   // 3px gap between each
    const int btnH     = 28;
    const int btnY     = row2Y + 18;

    for (int i = 0; i < CultSpringProcessor::numIRPresets; ++i)
        irButtons[i].setBounds (irX + i * (btnW + 3), btnY, btnW, btnH);

    irNameLabel.setBounds (irX, btnY + btnH + 4, irW, 16);

    // Custom load button (under Volume)
    const int loadX = startX + 4 * (knobW + spacing);
    loadIRButton.setBounds (loadX, row2Y + 20, knobW, 24);
}
