# LOOM-8 in italiano (ramo `italiano`)

Base: LOOM-8 di Charles Vestal. Il ramo `main` non è stato toccato.

## Fatto
- Scritte dello schermo in italiano: `tools/italiano.py` (dizionario e schede di aiuto), agganciato in `tools/gen_cards.py`.
  I nomi dei pulsanti (SEL, HOME, ALGO, KNOB, OCT) e i termini musicali restano in inglese. Solo ASCII (niente accenti).
- Poche righe in `app/pages.c` per le scritte riconosciute dal codice ("TASTI suona", "tieni un tasto: aiuto", NERI/BIANCHI/TASTI).
- Titoli delle pagine e nomi sotto i knob: `app/italiano_ui.c` (cambiati solo al disegno, la logica non cambia).
- Corso di 10 lezioni (dub in La minore), nello stile di TATER ma con codice proprio: non usa il player ne' i
  pacchetti lezione di TATER. Testi in `corso/corso.txt`, convertiti da `tools/corso.py`, motore in `app/lezioni.c`.
  Schede, ascolto, passi guidati con controllo delle note, domande, riassunto. Su schede e domande la musica si ferma.
  Ogni lezione carica un suo progetto (75 BPM), che non si salva da solo. I progressi non si salvano.
  Si apre all'accensione (OCT- per uscire); dopo, HOME tenuto + SEL.
- Il vecchio corso di 30 capitoli e' nella storia (commit a3a0f6f).
- Compilazione: `.github/workflows/italiano.yml` (a ogni push su `italiano`; artefatto `packages` con `loom.fwsc`).

## Provare al computer
    git submodule update --init base
    python3 base/tools/build.py app --host

Nella build da computer il corso e' escluso: per provarlo aggiungere `#define TATER_SIM 1` in cima a `app/app.c`
(solo per la prova).
Alcuni test in `tests/scenarios` cercano le scritte inglesi e falliscono con la traduzione: è atteso.

## Da fare
- Prova sull'FM-1 (chip nuovo 0xB36014, m-bootloader 3.1): corso, salvataggio dopo spegnimento, traduzione.
- Progressi del corso salvati (oggi no).
- Restano in inglese: diversi messaggi composti nel codice, alcune righe descrittive delle pagine, screen reader.
