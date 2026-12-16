#include "PluginProcessor.h"
#include "PluginEditor.h"

using APF = juce::AudioParameterFloat;
using APC = juce::AudioParameterChoice;
using APB = juce::AudioParameterBool;

juce::AudioProcessorValueTreeState::ParameterLayout TheKingProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    const juce::StringArray clipModes { "Off", "Soft (1 diode)", "Hard (2 diodes)", "Both" };

    for (int ch = 1; ch <= 2; ++ch)
    {
        const auto n = juce::String (ch);
        const auto label = "Ch" + n + " ";
        layout.add (std::make_unique<APB> (juce::ParameterID { "active" + n, 1 }, label + "On", true));
        layout.add (std::make_unique<APF> (juce::ParameterID { "gain" + n, 1 }, label + "Gain",
                                           juce::NormalisableRange<float> (0.f, 1.f), 0.5f));
        layout.add (std::make_unique<APF> (juce::ParameterID { "tone" + n, 1 }, label + "Tone",
                                           juce::NormalisableRange<float> (0.f, 1.f), 0.7f));
        layout.add (std::make_unique<APF> (juce::ParameterID { "pres" + n, 1 }, label + "Presence",
                                           juce::NormalisableRange<float> (0.f, 1.f), 0.5f));
        layout.add (std::make_unique<APF> (juce::ParameterID { "vol" + n, 1 }, label + "Volume",
                                           juce::NormalisableRange<float> (0.f, 1.f), 0.5f));
        layout.add (std::make_unique<APC> (juce::ParameterID { "clip" + n, 1 }, label + "Clipping",
                                           clipModes, 1));
    }
    return layout;
}

TheKingProcessor::TheKingProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
}

bool TheKingProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    const auto in = l.getMainInputChannelSet(), out = l.getMainOutputChannelSet();
    return in == out && (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo());
}

king::ChannelParams TheKingProcessor::readParams (int ch) const
{
    const auto n = juce::String (ch + 1);
    king::ChannelParams p;
    p.active   = apvts.getRawParameterValue ("active" + n)->load() > 0.5f;
    p.gain     = apvts.getRawParameterValue ("gain" + n)->load();
    p.tone     = apvts.getRawParameterValue ("tone" + n)->load();
    p.presence = apvts.getRawParameterValue ("pres" + n)->load();
    p.volume   = apvts.getRawParameterValue ("vol" + n)->load();
    p.clipMode = (int) apvts.getRawParameterValue ("clip" + n)->load();
    return p;
}

void TheKingProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    oversampling = std::make_unique<juce::dsp::Oversampling<float>> (
        2, oversampleFactorLog2,
        juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, false);
    oversampling->initProcessing ((size_t) samplesPerBlock);
    setLatencySamples ((int) std::ceil (oversampling->getLatencyInSamples()));

    for (int ch = 0; ch < 2; ++ch)
    {
        channels[ch].setTarget (readParams (ch));
        channels[ch].prepare (sampleRate * (1 << oversampleFactorLog2));
    }
}

void TheKingProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numCh = juce::jmin (buffer.getNumChannels(), 2);

    for (int ch = 0; ch < 2; ++ch)
        channels[ch].setTarget (readParams (ch));

    // The circuit works in volts: map +/-1 FS to roughly +/-0.5 V (guitar level).
    constexpr float inScale = 0.5f, outScale = 1.0f / 3.6f;

    juce::dsp::AudioBlock<float> block (buffer);
    auto in = block.getSubsetChannelBlock (0, (size_t) numCh);
    auto up = oversampling->processSamplesUp (in);

    for (int ch = 0; ch < numCh; ++ch)
    {
        auto* d = up.getChannelPointer ((size_t) ch);
        const size_t n = up.getNumSamples();
        for (size_t i = 0; i < n; ++i)
        {
            if ((i % subBlock) == 0) channels[ch].updateCoefficients();
            d[i] = (float) (channels[ch].process ((double) d[i] * inScale) * outScale);
        }
    }

    oversampling->processSamplesDown (in);
}

juce::AudioProcessorEditor* TheKingProcessor::createEditor() { return new TheKingEditor (*this); }

void TheKingProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, dest);
}

void TheKingProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new TheKingProcessor(); }
