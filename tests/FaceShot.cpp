// Draws The King's face to a PNG and checks that every control is on it.   FaceShot <file.png> [scale]
#include "PluginProcessor.h"
#include "dsp/VolumeTaper.h"
#include <cstdio>

static int fails = 0;
static void check (bool ok, const juce::String& what) { if (! ok) { std::printf ("FAIL: %s\n", what.toRawUTF8()); ++fails; } }
static void set (TheKingProcessor& p, const char* id, float v) { auto* q = p.apvts.getParameter (id); q->setValueNotifyingHost (q->convertTo0to1 (v)); }
static float get (TheKingProcessor& p, const char* id) { return p.apvts.getRawParameterValue (id)->load(); }

// a noisy 110 Hz tone through the plugin
static juce::AudioBuffer<float> render (TheKingProcessor& p)
{
    p.setPlayConfigDetails (2, 2, 48000.0, 512);
    p.prepareToPlay (48000.0, 512);
    juce::AudioBuffer<float> all (2, 512 * 40);
    juce::Random r (1);
    for (int i = 0; i < all.getNumSamples(); ++i)
        for (int ch = 0; ch < 2; ++ch)
            all.setSample (ch, i, 0.1f * std::sin (0.0144f * (float) i) + 0.02f * r.nextFloat());
    juce::MidiBuffer midi;
    for (int at = 0; at < all.getNumSamples(); at += 512)
    {
        juce::AudioBuffer<float> block (all.getArrayOfWritePointers(), 2, at, 512);
        p.processBlock (block, midi);
    }
    return all;
}

// what the version before the new volume taper saved: the same tree, volumes on the circuit's own scale
static juce::MemoryBlock oldState (float vol1, int clip1, float vol2, int clip2)
{
    TheKingProcessor p;
    set (p, "vol1", vol1); set (p, "clip1", (float) clip1); set (p, "vol2", vol2); set (p, "clip2", (float) clip2);
    juce::MemoryBlock m;
    juce::AudioProcessor::copyXmlToBinary (*p.apvts.copyState().createXml(), m);
    return m;
}

static void stateChecks()
{
    const float vols[][2] { { 0.2f, 0.3f }, { 0.5f, 0.7f }, { 1.0f, 0.0f } };
    for (auto& v : vols)
        for (int clip = 0; clip < 4; ++clip)
        {
            const auto old = oldState (v[0], clip, v[1], 3 - clip);
            TheKingProcessor p, again;
            p.setStateInformation (old.getData(), (int) old.getSize());
            juce::MemoryBlock m;
            p.getStateInformation (m);
            again.setStateInformation (m.getData(), (int) m.getSize());

            // the circuit itself at the old volume, as the old version ran it
            const auto a = render (p), b = render (again);
            king::KingChannel ch[2];
            const float in = 0.5f * juce::Decibels::decibelsToGain (6.0f);
            juce::Random r (1);
            double worst = 0, peak = 0;
            for (int c = 0; c < 2; ++c)
            {
                king::ChannelParams q;
                q.volume = v[c]; q.clipMode = c == 0 ? clip : 3 - clip; q.tone = get (p, "tone1");
                ch[c].setTarget (q);
                ch[c].prepare (48000.0);
            }
            for (int i = 0; i < a.getNumSamples(); ++i)
                for (int c = 0; c < 2; ++c)
                {
                    const float x = 0.1f * std::sin (0.0144f * (float) i) + 0.02f * r.nextFloat();
                    if (i % 16 == 0) ch[c].updateCoefficients();
                    const double y = ch[c].process ((double) x * in) * 1.8;
                    worst = std::max ({ worst, std::abs (y - a.getSample (c, i)), std::abs (y - b.getSample (c, i)) });
                    peak = std::max (peak, std::abs (y));
                }
            check (worst < 1.0e-5 * std::max (1.0, peak), "an old song sounds the same (volumes " + juce::String (v[0]) + ", " + juce::String (v[1]) + ", off by " + juce::String (worst) + ")");
        }

    const auto loud = oldState (0.7f, 1, 0.7f, 1);
    TheKingProcessor p;
    check (get (p, "vol1") == 0.5f && p.getKeptDb (0) == 0.0f, "a new pedal starts at 12 o'clock");
    for (int i = 0; i < p.getNumPresets(); ++i)
    {
        p.setStateInformation (loud.getData(), (int) loud.getSize());
        check (p.getKeptDb (0) > 1.0f, "a loud old song is kept loud");
        p.applyPreset (i);
        check (get (p, "vol1") <= 0.5f && get (p, "vol2") <= 0.5f && p.getKeptDb (0) == 0.0f && p.getKeptDb (1) == 0.0f,
               p.getPresetName (i) + " starts above 12 o'clock");
    }
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    TheKingProcessor p;
    if (argc > 3)      // draw it with a loud old song open
    {
        const auto old = oldState (0.7f, 1, 0.55f, 1);
        p.setStateInformation (old.getData(), (int) old.getSize());
    }
    p.setPlayConfigDetails (2, 2, 48000.0, 512);
    std::unique_ptr<juce::AudioProcessorEditor> ed (p.createEditor());

    stateChecks();
    auto* content = ed->getChildComponent (0);
    for (auto* c : content->getChildren())
        if (! content->getLocalBounds().contains (c->getBounds()) || c->getBounds().isEmpty()) { std::printf ("FAIL: a control is off the panel\n"); ++fails; }

    const auto file = juce::File::getCurrentWorkingDirectory().getChildFile (argc > 1 ? argv[1] : "face.png");
    file.deleteFile();
    juce::FileOutputStream out (file);
    juce::PNGImageFormat().writeImageToStream (ed->createComponentSnapshot (ed->getLocalBounds(), true, argc > 2 ? (float) std::atof (argv[2]) : 1.5f), out);
    return fails == 0 ? 0 : 1;
}
