// Draws The King's face to a PNG and checks that every control is on it.   FaceShot <file.png> [scale]
#include "PluginProcessor.h"
#include <cstdio>

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    TheKingProcessor p;
    p.setPlayConfigDetails (2, 2, 48000.0, 512);
    std::unique_ptr<juce::AudioProcessorEditor> ed (p.createEditor());

    int fails = 0;
    auto* content = ed->getChildComponent (0);
    for (auto* c : content->getChildren())
        if (! content->getLocalBounds().contains (c->getBounds()) || c->getBounds().isEmpty()) { std::printf ("FAIL: a control is off the panel\n"); ++fails; }

    const auto file = juce::File::getCurrentWorkingDirectory().getChildFile (argc > 1 ? argv[1] : "face.png");
    file.deleteFile();
    juce::FileOutputStream out (file);
    juce::PNGImageFormat().writeImageToStream (ed->createComponentSnapshot (ed->getLocalBounds(), true, argc > 2 ? (float) std::atof (argv[2]) : 1.5f), out);
    return fails == 0 ? 0 : 1;
}
