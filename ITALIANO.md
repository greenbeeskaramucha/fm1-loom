# LOOM-8 in italiano (ramo `italiano`)

Base: LOOM-8 di Charles Vestal. Il ramo `main` non è stato toccato.

## Fatto
- Scritte dello schermo in italiano: `tools/italiano.py` (dizionario e schede di aiuto), agganciato in `tools/gen_cards.py`.
  I nomi dei pulsanti (SEL, HOME, ALGO, KNOB, OCT) e i termini musicali restano in inglese. Solo ASCII (niente accenti).
- Poche righe in `app/pages.c` per le scritte riconosciute dal codice ("TASTI suona", "tieni un tasto: aiuto", NERI/BIANCHI/TASTI).
- Titoli delle pagine e nomi sotto i knob: `app/italiano_ui.c` (cambiati solo al disegno, la logica non cambia).
- Lezioni 1-8 in `app/lezioni.c`: batteria, basso, trucco, accordo, conductor, throw, scene, salvare.
  All'accensione: tasti bianchi 1-8 scelgono la lezione, OCT+ inizia, OCT- salta. In fondo: OCT+ avanti, OCT- chiude.
  I due OCT insieme escono. Le lezioni scrivono note nel progetto aperto: fare il backup, o usare un progetto vuoto.
  Il codice e' nuovo (di TATER si riprende l'idea, nessun file copiato).
- Compilazione: `.github/workflows/italiano.yml` (a ogni push su `italiano`; artefatto `packages` con `loom.fwsc`).

## Provare al computer
    git submodule update --init base
    python3 base/tools/build.py app --host
Per le lezioni nel simulatore: `#define TATER_SIM 1` in cima ad `app/app.c` (poi toglierlo).
Alcuni test in `tests/scenarios` cercano le scritte inglesi e falliscono con la traduzione: è atteso.

## Da fare
- Prova sull'FM-1 (chip nuovo 0xB36014, m-bootloader 3.1): salvataggio dopo spegnimento, traduzione, lezioni 1-8.
- Restano in inglese: diversi messaggi composti nel codice, alcune righe descrittive delle pagine, screen reader.
