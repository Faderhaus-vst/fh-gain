#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

/** DSP von FH Gain: Lautstärke, Panorama, Phase drehen, Mono. Ohne Latenz, alle Änderungen geglättet. */
class GainDsp
{
public:
    struct Settings
    {
        float gainDb = 0.0f;      // -48 .. +24 dB
        float pan = 0.0f;         // -1 (links) .. +1 (rechts), Balance: Mitte bleibt 0 dB
        bool invertLeft = false, invertRight = false;
        bool mono = false;
    };

    void prepare (double sampleRate, int maxBlockSize, int numChannels);
    void reset();

    /** Verarbeitet den Block an Ort und Stelle. Einstellungen werden pro Block übernommen und geglättet. */
    void process (juce::AudioBuffer<float>&, const Settings&);

private:
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Multiplicative> gain { 1.0f };
    juce::SmoothedValue<float> leftGain { 1.0f }, rightGain { 1.0f }, monoAmount { 0.0f };
};
