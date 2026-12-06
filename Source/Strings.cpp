// FH Gain: Wörterbuch Englisch/Deutsch (Schlüssel, Englisch, Deutsch). Anleitung: FH Kit\I18N.md.
#include "PbI18n.h"

const pb::i18n::Table& pb::i18n::pluginStrings()
{
    static const Table table {
        { "param.gain",    "Gain",    "Gain" },
        { "param.pan",     "Pan",     "Pan" },
        { "param.invertL", "Phase L", "Phase L" },
        { "param.invertR", "Phase R", "Phase R" },
        { "param.mono",    "Mono",    "Mono" },
    };
    return table;
}
