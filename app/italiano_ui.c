/* SPDX-License-Identifier: MPL-2.0
 * Italiano: titoli delle pagine e nomi sotto i knob, cambiati solo al momento del disegno (la logica di LOOM-8, che
 * confronta le scritte inglesi, resta com'e'). Voci intere e uguali; i termini musicali restano in inglese. */
static const char *it_ui(const char *s)
{
    static const char *const T[][2] = {
        {"Arrange", "Scene"}, {"Song", "Brano"}, {"Steps", "Passi"}, {"Bar", "Battuta"}, {"Notes", "Note"},
        {"Output", "Uscita"}, {"Sends", "Mandate"}, {"Setup", "Opzioni"}, {"Effects", "Effetti"},
        {"Tricks", "Trucchi"}, {"Lanes", "Lane"},
        {"Pat Len", "Lungh."}, {"Play Dir", "Verso"}, {"Scale", "Scala"}, {"forward", "avanti"},
        {"reverse", "indietro"}, {"random", "casuale"}, {"Amount", "Quanto"}, {"Trick 1", "Trucco 1"},
        {"Trick 2", "Trucco 2"}, {"Value", "Valore"}, {"Length", "Durata"}, {"Level", "Livello"},
        {"Chance", "Prob."}, {"scene", "scena"}, {"drums", "batteria"}, {"melodic", "melodia"},
        {"Set effects on T1 to T8", "Effetti: vai su T1 - T8"},
        {"At End", "Alla fine"}, {"Bars", "Battute"}, {"Drums", "Batteria"}, {"Melodic", "Melodia"},
        {"From", "Da"}, {"Keep", "Tieni"}, {"all tracks", "tutte le tracce"}, {"amp envelope", "inviluppo ampiezza"},
        {"filter envelope", "inviluppo filtro"}, {"LFO off", "LFO spento"}, {"osc 2 is off", "osc 2 spento"},
        {"osc 2 in unison", "osc 2 all'unisono"}, {"key tracking on", "key tracking si'"},
        {"64 keeps a band flat", "64: banda piatta"},
        {"on the whole mix", "su tutto il mix"}, {"Turn PULSES to add hits.", "Gira PULSES: aggiungi colpi."},
    };
    for (uint32_t i = 0; i < sizeof T / sizeof T[0]; i++) {
        const char *a = s, *b = T[i][0];
        while (*a && *a == *b)
            a++, b++;
        if (!*a && !*b)
            return T[i][1];
    }
    return s;
}
#undef cv_text                                       /* (gfx_loom.c li manda a loom_text e loom_text_w) */
#undef text_w
#define cv_text(x, y, f, s, c) loom_text(x, y, f, it_ui(s), c)
#define text_w(f, s) loom_text_w(f, it_ui(s))
