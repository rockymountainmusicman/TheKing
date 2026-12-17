#pragma once

#include "PluginProcessor.h"

class TheKingEditor : public juce::AudioProcessorEditor
{
public:
    explicit TheKingEditor (TheKingProcessor&);
    ~TheKingEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Strip
    {
        juce::Label title;
        juce::ToggleButton active { "On" };
        juce::ComboBox clip;
        juce::Slider gain, tone, pres, vol;
        juce::Label gainL, toneL, presL, volL;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> aGain, aTone, aPres, aVol;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> aActive;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> aClip;
    };

    void setupStrip (Strip&, int channel);

    juce::Slider inTrim, outTrim;
    juce::Label inTrimL, outTrimL;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> aInTrim, aOutTrim;

    TheKingProcessor& processor;
    Strip strips[2];

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TheKingEditor)
};
