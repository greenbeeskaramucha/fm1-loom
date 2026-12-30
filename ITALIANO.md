# LOOM-8 in italiano (ramo `italiano`)

Base: LOOM-8 di Charles Vestal. Il ramo `main` non è stato toccato.

## Fatto
- Scritte dello schermo in italiano: `tools/italiano.py` (dizionario e schede di aiuto), agganciato in `tools/gen_cards.py`.
  I nomi dei pulsanti (SEL, HOME, ALGO, KNOB, OCT) e i termini musicali restano in inglese. Solo ASCII (niente accenti).
- Poche righe in `app/pages.c` per le scritte riconosciute dal codice ("TASTI suona", "tieni un tasto: aiuto", NERI/BIANCHI/TASTI).
- Lezione 1 (batteria): testo in `app/pages.c` (TL_TEXT), logica e luci in `app/ui.c` (tl_tick, tl_lights).
  All'accensione: OCT+ inizia, OCT- salta. I due OCT insieme escono.
- Compilazione: `.github/workflows/italiano.yml` (a ogni push su `italiano`; artefatto `packages` con `loom.fwsc`).

## Provare al computer
    git submodule update --init base
    python3 base/tools/build.py app --host
La lezione nel simulatore si compila con TATER_SIM definito.
Alcuni test in `tests/scenarios` cercano le scritte inglesi e falliscono con la traduzione: è atteso.

## Da fare
- Prova sull'FM-1 (chip nuovo 0xB36014, m-bootloader 3.1): salvataggio dopo spegnimento, traduzione, lezione 1.
- Restano in inglese: nomi dei parametri sotto i knob, titoli delle pagine, diversi valori e messaggi composti nel codice, screen reader.
- Lezioni 2-8 (basso, trucco, accordo, conductor, throw, scena, salvataggio), come nel manuale PDF.
