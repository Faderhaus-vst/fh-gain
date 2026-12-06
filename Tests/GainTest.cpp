// Messprogramm für FH Gain - läuft im Release-CI, Release nur wenn alles grün ist.
#include "GainDsp.h"
#include "PbTest.h"

using namespace pbtest;

int main()
{
    Report r ("FH Gain");
    constexpr double sr = 48000.0;

    // Gain -6 dB auf einen Sinus mit 0,5 Amplitude -> Spitze -12 dB, ohne Sprung beim Einregeln
    {
        GainDsp dsp;
        dsp.prepare (sr, 512, 2);
        GainDsp::Settings s;
        s.gainDb = -6.0f;
        auto x = sine (1000.0, 1.0, sr, 0.5f);
        dsp.process (x, s);
        const auto level = peakDb (x, 24000, 12000);
        r.check (near (level, -12.02f, 0.05f), "Gain -6 dB: Spitze " + fmt (level) + " dB (soll -12,0)");
        r.check (maxStep (x) < 0.08f, "Gain-Änderung ohne Sprung (größter Schritt " + fmt (maxStep (x), 4) + ")");
    }

    // 0 dB, Mitte: Signal unverändert, keine Latenz
    {
        GainDsp dsp;
        dsp.prepare (sr, 512, 2);
        auto x = impulse (1024, 100);
        dsp.process (x, {});
        r.check (indexOfPeak (x) == 100 && near (x.getSample (0, 100), 1.0f, 1.0e-6f), "0 dB: unverändert, Latenz 0 Samples");
    }

    // Pan ganz links: rechts stumm, links voll
    {
        GainDsp dsp;
        dsp.prepare (sr, 512, 2);
        GainDsp::Settings s;
        s.pan = -1.0f;
        auto x = sine (1000.0, 1.0, sr, 0.5f);
        dsp.process (x, s);
        r.check (peak (x, 24000, 12000, 1) < 1.0e-4f && near (peak (x, 24000, 12000, 0), 0.5f, 0.005f),
                 "Pan links: rechts stumm, links voll");
    }

    // Phase L drehen
    {
        GainDsp dsp;
        dsp.prepare (sr, 512, 2);
        GainDsp::Settings s;
        s.invertLeft = true;
        auto x = sine (1000.0, 1.0, sr, 0.5f);
        const auto original = x;
        dsp.process (x, s);
        r.check (near (x.getSample (0, 30000), -original.getSample (0, 30000), 1.0e-3f)
                     && near (x.getSample (1, 30000), original.getSample (1, 30000), 1.0e-3f),
                 "Phase L gedreht, R unverändert");
    }

    // Mono: unterschiedliche Kanäle werden gleich
    {
        GainDsp dsp;
        dsp.prepare (sr, 512, 2);
        GainDsp::Settings s;
        s.mono = true;
        auto x = noise (1.0, sr, 0.5f, 2, 3);
        dsp.process (x, s);
        float diff = 0.0f;
        for (int i = 24000; i < 48000; ++i)
            diff = juce::jmax (diff, std::abs (x.getSample (0, i) - x.getSample (1, i)));
        r.check (diff < 1.0e-5f, "Mono: beide Kanäle gleich (Abweichung " + fmt (diff, 6) + ")");
    }

    // +24 dB auf lautes Rauschen: keine ungültigen Werte; Stille bleibt still
    {
        GainDsp dsp;
        dsp.prepare (sr, 512, 2);
        GainDsp::Settings s;
        s.gainDb = 24.0f;
        auto x = noise (0.5, sr, 1.0f);
        dsp.process (x, s);
        r.check (allFinite (x), "+24 dB auf lautes Rauschen: keine ungültigen Werte");

        auto quiet = silence (0.5, sr);
        dsp.process (quiet, s);
        r.check (peak (quiet) < 1.0e-6f, "Stille bleibt still");
    }

    return r.finish();
}
