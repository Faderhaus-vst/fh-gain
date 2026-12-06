#include "PbPlugin.h"
#include "GainDsp.h"

using namespace juce;

/** FH Gain: Lautstärke, Panorama, Phase drehen, Mono. */
class GainProcessor : public pb::Processor
{
public:
    GainProcessor() : pb::Processor (createLayout()) {}

    static pb::Layout createLayout()
    {
        pb::Layout layout;
        layout.add (pb::floatParam ("gain", "param.gain", -48.0f, 24.0f, 0.0f, "dB", 0.0f, 1));
        layout.add (pb::panParam ("pan", "param.pan"));
        layout.add (pb::boolParam ("invertL", "param.invertL", false));
        layout.add (pb::boolParam ("invertR", "param.invertR", false));
        layout.add (pb::boolParam ("mono", "param.mono", false));
        return layout;
    }

    StringArray getEditorParameters() const override { return { "gain", "pan", "invertL", "invertR", "mono" }; }
    Point<int> getEditorSize() const override { return { 560, 230 }; }

    /** Schema 6.8: Gain ist hier ein Pegel (Fader). */
    pb::ControlStyle getControlStyle (const String& id) const override
    {
        pb::ControlStyle s;
        if (id == "gain")
            s.widget = pb::Widget::fader;
        return s;
    }

    void prepareDsp (double newSampleRate, int maxBlockSize, int numChannels) override
    {
        dsp.prepare (newSampleRate, maxBlockSize, numChannels);
    }

    void resetDsp() override { dsp.reset(); }

    void processDsp (AudioBuffer<float>& buffer) override
    {
        GainDsp::Settings s;
        s.gainDb = param ("gain");
        s.pan = param ("pan") / 100.0f;
        s.invertLeft = param ("invertL") > 0.5f;
        s.invertRight = param ("invertR") > 0.5f;
        s.mono = param ("mono") > 0.5f;
        dsp.process (buffer, s);
    }

private:
    GainDsp dsp;
};

AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new GainProcessor(); }
