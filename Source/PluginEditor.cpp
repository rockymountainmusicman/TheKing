#include "PluginEditor.h"

namespace
{
    const juce::Colour bg   { 0xff14161a };
    const juce::Colour gold { 0xffd4a73a };
}

TheKingEditor::TheKingEditor (TheKingProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setupStrip (strips[0], 1);
    setupStrip (strips[1], 2);

    auto trim = [this] (juce::Slider& sl, juce::Label& lb, const juce::String& name)
    {
        sl.setSliderStyle (juce::Slider::LinearHorizontal);
        sl.setTextBoxStyle (juce::Slider::TextBoxRight, false, 70, 18);
        sl.setTextValueSuffix (" dB");
        sl.setColour (juce::Slider::trackColourId, gold);
        addAndMakeVisible (sl);
        lb.setText (name, juce::dontSendNotification);
        lb.setColour (juce::Label::textColourId, juce::Colours::lightgrey);
        addAndMakeVisible (lb);
    };
    trim (inTrim,  inTrimL,  "INPUT TRIM");
    trim (outTrim, outTrimL, "OUTPUT TRIM");
    aInTrim  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, "intrim",  inTrim);
    aOutTrim = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, "outtrim", outTrim);

    setSize (560, 500);
}

void TheKingEditor::setupStrip (Strip& s, int ch)
{
    const auto n = juce::String (ch);
    auto& apvts = processor.apvts;

    s.title.setText ("CHANNEL " + n, juce::dontSendNotification);
    s.title.setColour (juce::Label::textColourId, gold);
    s.title.setFont (juce::FontOptions (16.0f, juce::Font::bold));
    addAndMakeVisible (s.title);

    addAndMakeVisible (s.active);
    s.aActive = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (apvts, "active" + n, s.active);

    s.clip.addItemList ({ "Off", "Soft (1 diode)", "Hard (2 diodes)", "Asymmetric (1 + 2)" }, 1);
    addAndMakeVisible (s.clip);
    s.aClip = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (apvts, "clip" + n, s.clip);

    auto knob = [this] (juce::Slider& sl, juce::Label& lb, const juce::String& name)
    {
        sl.setSliderStyle (juce::Slider::RotaryVerticalDrag);
        sl.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 18);
        sl.setColour (juce::Slider::rotarySliderFillColourId, gold);
        sl.setNumDecimalPlacesToDisplay (1);
        sl.textFromValueFunction = [] (double v) { return juce::String (v * 10.0, 1); };
        sl.valueFromTextFunction = [] (const juce::String& t) { return t.getDoubleValue() / 10.0; };
        addAndMakeVisible (sl);
        lb.setText (name, juce::dontSendNotification);
        lb.setJustificationType (juce::Justification::centred);
        lb.setColour (juce::Label::textColourId, juce::Colours::lightgrey);
        addAndMakeVisible (lb);
    };
    knob (s.gain, s.gainL, "GAIN");
    knob (s.tone, s.toneL, "TONE");
    knob (s.pres, s.presL, "PRESENCE");
    knob (s.vol,  s.volL,  "VOLUME");

    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    s.aGain = std::make_unique<SA> (apvts, "gain" + n, s.gain);
    s.aTone = std::make_unique<SA> (apvts, "tone" + n, s.tone);
    s.aPres = std::make_unique<SA> (apvts, "pres" + n, s.pres);
    s.aVol  = std::make_unique<SA> (apvts, "vol"  + n, s.vol);
}

void TheKingEditor::paint (juce::Graphics& g)
{
    g.fillAll (bg);
    g.setColour (gold);
    g.setFont (juce::FontOptions (30.0f, juce::Font::bold));
    g.drawText ("THE KING", getLocalBounds().removeFromTop (50), juce::Justification::centred);
    g.setColour (gold.withAlpha (0.25f));
    g.drawLine (20.0f, 210.0f, (float) getWidth() - 20.0f, 210.0f);
}

void TheKingEditor::resized()
{
    auto area = getLocalBounds().reduced (20);
    area.removeFromTop (40);

    for (int i = 0; i < 2; ++i)
    {
        auto& s = strips[i];
        auto row = area.removeFromTop (160);
        auto head = row.removeFromTop (28);
        s.title.setBounds (head.removeFromLeft (110));
        s.active.setBounds (head.removeFromLeft (60));
        s.clip.setBounds (head.removeFromRight (150));

        const int w = row.getWidth() / 4;
        juce::Slider* sl[] { &s.gain, &s.tone, &s.pres, &s.vol };
        juce::Label*  lb[] { &s.gainL, &s.toneL, &s.presL, &s.volL };
        for (int k = 0; k < 4; ++k)
        {
            auto cell = row.removeFromLeft (w);
            lb[k]->setBounds (cell.removeFromTop (18));
            sl[k]->setBounds (cell);
        }
        area.removeFromTop (10);
    }

    auto r1 = area.removeFromTop (28);
    inTrimL.setBounds (r1.removeFromLeft (100));
    inTrim.setBounds (r1);
    auto r2 = area.removeFromTop (28);
    outTrimL.setBounds (r2.removeFromLeft (100));
    outTrim.setBounds (r2);
}
