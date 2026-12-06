#include "GainDsp.h"

void GainDsp::prepare (double sr, int, int)
{
    gain.reset (sr, 0.02);
    for (auto* s : { &leftGain, &rightGain, &monoAmount })
        s->reset (sr, 0.02);
}

void GainDsp::reset()
{
    gain.setCurrentAndTargetValue (gain.getTargetValue());
    leftGain.setCurrentAndTargetValue (leftGain.getTargetValue());
    rightGain.setCurrentAndTargetValue (rightGain.getTargetValue());
    monoAmount.setCurrentAndTargetValue (monoAmount.getTargetValue());
}

void GainDsp::process (juce::AudioBuffer<float>& buffer, const Settings& s)
{
    // Balance-Panorama: die Gegenseite wird leiser, in der Mitte bleibt alles bei 0 dB
    const float pan = juce::jlimit (-1.0f, 1.0f, s.pan);
    gain.setTargetValue (juce::Decibels::decibelsToGain (s.gainDb, -100.0f));
    leftGain.setTargetValue ((pan > 0.0f ? 1.0f - pan : 1.0f) * (s.invertLeft ? -1.0f : 1.0f));
    rightGain.setTargetValue ((pan < 0.0f ? 1.0f + pan : 1.0f) * (s.invertRight ? -1.0f : 1.0f));
    monoAmount.setTargetValue (s.mono ? 1.0f : 0.0f);

    const int n = buffer.getNumSamples();

    if (buffer.getNumChannels() == 1)
    {
        auto* x = buffer.getWritePointer (0);
        for (int i = 0; i < n; ++i)
        {
            x[i] *= gain.getNextValue() * leftGain.getNextValue();
            rightGain.skip (1);
            monoAmount.skip (1);
        }
        return;
    }

    auto* l = buffer.getWritePointer (0);
    auto* r = buffer.getWritePointer (1);

    for (int i = 0; i < n; ++i)
    {
        const float m = monoAmount.getNextValue();
        const float mid = 0.5f * (l[i] + r[i]);
        const float inL = l[i] + m * (mid - l[i]);
        const float inR = r[i] + m * (mid - r[i]);
        const float g = gain.getNextValue();

        l[i] = inL * g * leftGain.getNextValue();
        r[i] = inR * g * rightGain.getNextValue();
    }
}
