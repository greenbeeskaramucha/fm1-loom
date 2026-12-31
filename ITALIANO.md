# LOOM-8 in italiano (ramo `italiano`)

Base: LOOM-8 di Charles Vestal. Il ramo `main` non è stato toccato.

## Fatto
- Scritte dello schermo in italiano: `tools/italiano.py` (dizionario e schede di aiuto), agganciato in `tools/gen_cards.py`.
  I nomi dei pulsanti (SEL, HOME, ALGO, KNOB, OCT) e i termini musicali restano in inglese. Solo ASCII (niente accenti).
- Poche righe in `app/pages.c` per le scritte riconosciute dal codice ("TASTI suona", "tieni un tasto: aiuto", NERI/BIANCHI/TASTI).
- Titoli delle pagine e nomi sotto i knob: `app/italiano_ui.c` (cambiati solo al disegno, la logica non cambia).
- Corso di 30 capitoli (un brano dub passo passo: batteria, basso, skank, eco, melodia, accordi, mix, scene,
  canzone, throw). Testi in `corso/corso.txt` (modificabili), compressi nel firmware da `tools/corso.py`;
  motore in `app/lezioni.c`. Idea di TATER, codice nuovo.
  - All'accensione: menu dei capitoli (SELECT o bianchi 1-6), OCT+ inizia, OCT- esce.
  - Ogni capitolo: spiegazione, passi guidati con luci, riassunto (OCT+ capitolo dopo, OCT- menu).
  - Durante un passo, OCT- e OCT+ insieme: pausa (salta il passo, menu, riprendi). HOME tenuto + SEL: riapre il corso.
  - Il progresso non resta dopo lo spegnimento: si sceglie il capitolo dal menu. Usare un progetto vuoto.
- Compilazione: `.github/workflows/italiano.yml` (a ogni push su `italiano`; artefatto `packages` con `loom.fwsc`).

## Provare al computer
    git submodule update --init base
    python3 base/tools/build.py app --host
Per il corso nel simulatore: `#define TATER_SIM 1` in cima ad `app/app.c` (poi toglierlo).
Alcuni test in `tests/scenarios` cercano le scritte inglesi e falliscono con la traduzione: è atteso.

## Da fare
- Prova sull'FM-1 (chip nuovo 0xB36014, m-bootloader 3.1): salvataggio dopo spegnimento, traduzione, corso (30 capitoli).
- Restano in inglese: diversi messaggi composti nel codice, alcune righe descrittive delle pagine, screen reader.

## Perche' non TATER intero
TATER e' un programma separato (player, lezioni in uno slot campioni, invio da computer). Portarlo su LOOM-8
vuol dire agganciarlo e creare lo spazio per le lezioni: un lavoro lungo, e in LOOM-8 restavano circa 9 KB liberi
(prima del corso). Per questo il corso e' dentro il firmware.
