#pragma once

#include "PluginProcessor.h"

class CultLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CultLookAndFeel();
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider& slider) override;
private:
    juce::Image knobImage;
};

class CultSpringEditor : public juce::AudioProcessorEditor
{
public:
    CultSpringEditor (CultSpringProcessor&);
    ~CultSpringEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    CultSpringProcessor& audioProcessor;

    // Sliders
    juce::Slider driveSlider;
    juce::Slider mixSlider;
    juce::Slider cutoffSlider;
    juce::Slider resonanceSlider;
    juce::Slider volumeSlider;

    // Labels for Sliders
    juce::Label driveLabel;
    juce::Label mixLabel;
    juce::Label cutoffLabel;
    juce::Label resonanceLabel;
    juce::Label volumeLabel;

    // Filter type selector
    juce::ComboBox filterTypeSelector;
    juce::Label    filterTypeLabel;

    // IR selector: 5 single-letter buttons (B / F / G / O / R)
    juce::ImageButton irButtons[CultSpringProcessor::numIRPresets];
    juce::Label      irSectionLabel;
    juce::Label      irNameLabel;       // shows the full name of selected IR

    // File chooser for loading custom WAVs
    std::unique_ptr<juce::FileChooser> fileChooser;
    juce::ImageButton loadIRButton;

    // Helper to update which button appears "selected"
    void updateIRButtonStates();

    // Attachments connecting UI to APVTS parameters
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   driveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   mixAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   cutoffAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   resonanceAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>   volumeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> filterTypeAttachment;

    CultLookAndFeel cultLookAndFeel;

    juce::Image backgroundImage;

    // Embedded DIN typefaces (loaded from binary data)
    juce::Typeface::Ptr dinRegular;
    juce::Typeface::Ptr dinBold;

    // Helper to build a Font from the embedded typeface
    juce::Font dinFont (float size, bool bold = false) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CultSpringEditor)
};
