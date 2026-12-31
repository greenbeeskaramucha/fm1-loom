# SPDX-License-Identifier: MPL-2.0
"""Italiano: le scritte dello schermo. gen_cards.py sostituisce ogni voce uguale a una chiave (inglese -> italiano).
I nomi dei pulsanti (SEL, HOME, ALGO, KNOB, OCT...) e i termini musicali restano in inglese."""

T = """
 takes no effects= senza effetti
ALGO change engine=ALGO cambia engine
ALGO change|HOME back=ALGO cambia|HOME esci
ALGO change|SEL targets=ALGO cambia|SEL bersagli
ALGO change|SEL browse=ALGO cambia|SEL sfoglia
ALGO choose another track=ALGO altra traccia
|ALGO lane, track=|ALGO lane, traccia
ALGO next lane or track=ALGO lane o traccia
ALGO set|SEL confirm|HOME back=ALGO scegli|SEL ok|HOME esci
|ALGO track=|ALGO traccia
ALGO track=ALGO traccia
BLACK 1-10 choose tracks|WHITE set end=NERI 1-10 tracce|BIANCHI fine
BLACK choose sound|KEYS play=NERI suono|TASTI suona
BLACK choose sound|WHITE set its steps=NERI suono|BIANCHI passi
BLACK choose source=NERI sorgente
BLACK choose tracks|WHITE kit sound, 12 for all=NERI tracce|BIANCHI suono, 12 tutti
BLACK choose track to weave in|WHITE choose its pattern=NERI traccia da intrecciare|BIANCHI pattern
BLACK mute|SEL+BLACK wet only|HOME+BLACK solo=NERI muto|SEL+NERI solo wet|HOME+NERI solo
BLACK route track=NERI collega
HOLD A STEP=TIENI UN PASSO
hold a step + SEQ for the pool|WHITE steps on or off=passo + SEQ: note|BIANCHI passi si/no
HOME back=HOME esci
HOME+REC undo=HOME+REC annulla
KEYS choose chord|SEQ exit=TASTI accordo|SEQ esci
KEYS play|SEQ edit steps=TASTI suona|SEQ passi
FREE PLAY=SUONA LIBERO
KEYS choose notes|OCT shift octave=TASTI note|OCT ottava
KEYS choose notes|SEQ exit=TASTI note|SEQ esci
KEYS choose sound=TASTI suono
KEYS chord=TASTI accordo
KEYS hold notes to arpeggiate=tieni note: arpeggio
KEYS hold to throw|REC hold to record=TASTI tieni: throw|REC tieni: registra
KEYS play=TASTI suona
|KEYS play=|TASTI suona
keys play normally=i tasti suonano normali
KEYS play|REC hold to record=TASTI suona|REC tieni: registra
KEYS record|REC stop=TASTI registra|REC stop
KEYS write|OCT move|REC+OCT clear|REC done=TASTI scrivi|OCT muovi|REC+OCT pulisci|REC fine
KEY strum the chord|KEYS together set chord=TASTO strimpella|TASTI insieme: accordo
KNOBS lock|SELECT page|SEL hold and turn to clear=KNOB blocca|SELECT pagina|SEL+gira pulisce
KNOBS record motion|KEYS notes|PLAY keep recording=KNOB movimento|TASTI note|PLAY continua
KNOBS set locks|SEL hold and turn to clear=KNOB blocca|SEL+gira pulisce
KNOBS set up recording|KEYS record|PLAY keep recording=KNOB opzioni rec|TASTI registra|PLAY continua
KNOBS set up recording|PLAY record=KNOB opzioni rec|PLAY registra
KNOB 1 3 trick|KNOB 2 4 value|SELECT chance, player=KNOB 1 3 trucco|KNOB 2 4 valore|SELECT prob., player
KNOB 1 3 trick|KNOB 2 4 value|SELECT chance=KNOB 1 3 trucco|KNOB 2 4 valore|SELECT prob.
KNOB 2 4 each trick's chance|SELECT page=KNOB 2 4 prob. del trucco|SELECT pagina
KNOB 4 set step value|SEL clear it=KNOB 4 valore|SEL pulisci
KNOB 1 choose a MOD pattern=KNOB 1 scegli pattern MOD
let go to close the help=lascia per chiudere
let go to set length|KNOBS both steps=lascia: lunghezza|KNOB i due passi
press black keys 1 to 8 to route tracks=neri 1-8: collega le tracce
press REC to stop=REC per fermare
Press SELECT for Weave.=SELECT per Weave.
Press SEL to add one=SEL per aggiungere
press SEL to add one=SEL per aggiungere
press SEL to choose a target=SEL per il bersaglio
Press SEL to disconnect=SEL per scollegare
press a white key=tasto bianco
Press a white key to add scene 17-32=Tasto bianco: aggiungi scena 17-32
Press a white key to add scene 1-16=Tasto bianco: aggiungi scena 1-16
REC undo|PLAY redo|KNOBS reset=REC annulla|PLAY rifai|KNOB reset
REC undo|PLAY redo|KNOB 2 fine length=REC annulla|PLAY rifai|KNOB 2 fine
REC undo|PLAY redo|KNOB 1 fine tempo=REC annulla|PLAY rifai|KNOB 1 fine
SELECT filter=SELECT filtro
SELECT insert 2=SELECT insert 2
SELECT more knobs=SELECT altri knob
SELECT page=SELECT pagina
SELECT page|ALGO change engine=SELECT pagina|ALGO engine
SELECT sends=SELECT mandate
SELECT tempo|PRESET scene|KNOBS reset=SELECT tempo|PRESET scena|KNOB reset
SELECT tempo|PRESET scene|KNOB 2 fine length=SELECT tempo|PRESET scena|KNOB 2 fine
SELECT tempo|PRESET scene|KNOB 1 fine tempo=SELECT tempo|PRESET scena|KNOB 1 fine
SELECT throws=SELECT throws
SEL add a lane|SEL then turn a knob to learn=SEL aggiungi lane|poi gira un knob
SEL choose lane|HOME back=SEL scegli lane|HOME esci
SEL confirm|HOME back=SEL conferma|HOME esci
SEL connect|HOME back=SEL collega|HOME esci
|SEL filter=|SEL filtro
SEL load|REC delete|HOME back=SEL carica|REC elimina|HOME esci
SEL open|HOME back=SEL apri|HOME esci
SEL pump, level|KEYS play=SEL pump, livello|TASTI suona
SEL switch|HOME back=SEL cambia|HOME esci
SEL yes|HOME no=SEL si|HOME no
SEQ to exit=SEQ per uscire
|SEL =|SEL 
OCT move|BLACK add sound|ARP tricks|EDIT ENV FX LFO lock=OCT muovi|NERI suono|ARP trucchi|EDIT ENV FX LFO blocca
OCT move|WHITE length|ARP tricks|EDIT ENV FX LFO lock|SEQ notes=OCT muovi|BIANCHI durata|ARP trucchi|EDIT ENV FX LFO blocca|SEQ note
PRESET effect=PRESET effetto
PRESET filter type|KEYS play=PRESET filtro|TASTI suona
PRESET next sound|EDIT+ALGO engine=PRESET suono|EDIT+ALGO engine
PRESET turn on or off|KEYS play=PRESET si/no|TASTI suona
PRESET type|BLACK choose sound=PRESET tipo|NERI suono
WHITE 1-10 weave a track|REC record=BIANCHI 1-10 intreccia|REC registra
WHITE add a value|hold to set it|PRESET shape|OCT bar=BIANCHI aggiungi|tieni: imposta|PRESET forma|OCT battuta
WHITE add scene|PLAY song|OCT 1-16, 17-32=BIANCHI scena|PLAY song|OCT 1-16, 17-32
WHITE add steps|ARP tricks|EDIT ENV FX LFO lock|SEQ notes=BIANCHI passi|ARP trucchi|EDIT ENV FX LFO blocca|SEQ note
WHITE cue scene at T1 end|BLACK mute|ALGO track|OCT =BIANCHI scena a fine T1|NERI muto|ALGO traccia|OCT 
WHITE cue scene, tap twice to jump|BLACK mute|ALGO track|OCT =BIANCHI scena (2 tocchi: subito)|NERI muto|ALGO traccia|OCT 
WHITE mute a sound|let go to mute the kit=BIANCHI muta suono|lascia: muta il kit
WHITE mute a sound|let go when done=BIANCHI muta suono|lascia quando hai finito
WHITE steps|BLACK sound|OCT bars|SEQ hold to choose sound=BIANCHI passi|NERI suono|OCT battute|SEQ tieni: suono
WHITE steps|BLACK sound|SEQ hold to choose sound=BIANCHI passi|NERI suono|SEQ tieni: suono
WHITE steps|OCT bars|SEQ hold to choose notes=BIANCHI passi|OCT battute|SEQ tieni: note
WHITE steps|PLAY play|hold a button for help=BIANCHI passi|PLAY suona|tieni un tasto: aiuto
WHITE steps|SEQ hold to choose notes=BIANCHI passi|SEQ tieni: note
WHITE tap to add, again to clear=BIANCHI aggiungi o togli
turn a knob=gira un knob
turn a knob on any page=gira un knob
turn KNOB 1=gira KNOB 1
turn KNOB 1 for a pattern=KNOB 1: scegli pattern
turn KNOB 1 to choose a shape=KNOB 1: scegli la forma
Turn KNOB 1 to choose one=KNOB 1 per scegliere
Turn the knob you want to move=Gira il knob da muovere
turn it on first=prima accendilo
turn any knob to learn it|SEL lanes=gira un knob da imparare|SEL lane
Play a note=Suona una nota
play a note to start=suona una nota
play a key on EDIT first=prima suona su EDIT
play to add notes=suona le note
CAN'T MERGE=NON SI UNISCE
CAN'T MOVE=NON SI SPOSTA
CAN'T PASTE=NON SI INCOLLA
CAN'T RESET=NON SI RESETTA
CAPPED AT =LIMITE 
CARD NEEDED=SERVE LA CARD
CLEARED=CANCELLATO
clear locks first=prima togli i lock
clear one first=liberane uno
CLEAR SCENE =CANCELLA SCENA 
CLEAR THE SONG?=CANCELLARE SONG?
CONNECTED=COLLEGATO
CONNECTING=COLLEGAMENTO
connecting...=collegamento...
connection lost=collegamento perso
COPIED=COPIATO
COPIED, LOCKS FULL=COPIATO, LOCK PIENI
COPIED TO=COPIATO IN
DELETED=ELIMINATO
DELETE PROJECT =ELIMINARE PROG. 
DISCONNECTED=SCOLLEGATO
DOUBLED=RADDOPPIATO
DUPLICATED=DUPLICATO
EIGHT LANES=OTTO LANE
EMPTY SLOT=POSTO VUOTO
ALL NOTES OFF=NOTE SPENTE
ALREADY A LANE=LANE GIA' USATA
FORGET =DIMENTICARE 
FORGOTTEN=DIMENTICATO
INSERTED=INSERITO
KEPT AS=SALVATO IN
KIT SAVED=KIT SALVATO
LANES FULL=LANE PIENE
LANE ADDED=LANE AGGIUNTA
LOADED=CARICATO
LOCKS CLEARED=LOCK TOLTI
LOCKS FULL=LOCK PIENI
LOOKING=CERCO
looking for devices...=cerco dispositivi...
looking for MIDI devices...=cerco dispositivi MIDI...
LOOPING=IN LOOP
looping into slot =loop nel posto 
LOSE UNSAVED CHANGES?=PERDERE LE MODIFICHE?
MUTED=MUTO
NEW PROJECT=NUOVO PROGETTO
NEW PROJECT?=NUOVO PROGETTO?
NEW PROJECT IN PROJ =NUOVO IN PROG. 
NEW SCENE=NUOVA SCENA
NEW SOUNDS ON T2 TO T8?=SUONI NUOVI SU T2-T8?
none found. Turn on pairing=nessuno. Attiva il pairing
none found yet. Is it on?=niente ancora. E' acceso?
nothing copied=niente di copiato
nothing here=qui niente
NOTHING TO CLEAR=NIENTE DA PULIRE
NOTHING TO MOVE=NIENTE DA SPOSTARE
NOTHING TO REDO=NIENTE DA RIFARE
NOTHING TO RESET=NIENTE DA RESETTARE
NOTHING TO UNDO=NIENTE DA ANNULLARE
NOT ON THIS STEP=NON SU QUESTO PASSO
not saved=non salvato
NOT SAVED=NON SALVATO
no answer=nessuna risposta
NO AUTOMATION=NESSUNA AUTOMAZIONE
NO BAR HERE=QUI NIENTE BATTUTA
NO DEVICE=NIENTE DISP.
computer connected=c'e' il PC
NO EFFECT YET=ANCORA NIENTE FX
NO EMPTY PATTERN=NIENTE PATTERN VUOTI
NO ENVELOPE=SENZA INVILUPPO
no free slot=posti pieni
NO KIT=NESSUN KIT
NO KNOB=NESSUN KNOB
NO LANE=NESSUNA LANE
no lanes=nessuna lane
NO LANES YET=ANCORA NIENTE LANE
NO LANE LEFT=LANE FINITE
NO MEMORY=MEMORIA PIENA
NO MOD PATTERN YET=ANCORA NIENTE MOD
NO ROOM=PIENO
32 slices is the limit=max 32 slice
set EVEN SLICES to 4=metti 4 slice
NO SAMPLE=NESSUN SAMPLE
NO SAMPLES=NESSUN SAMPLE
No scenes in the song yet=Ancora nessuna scena nel brano
NO SLOT HERE=QUI NIENTE POSTO
NO SONG=NESSUNA SONG
OCTAVE=OTTAVA
OCTAVE DOWN=OTTAVA GIU'
OCTAVE UP=OTTAVA SU
OLD FORMAT=FORMATO VECCHIO
only 3 kits play=suonano solo 3 kit
OUT OF RANGE=FUORI LIMITE
PASTED=INCOLLATO
PASTED, LOCKS FULL=INCOLLATO, LOCK PIENI
PRESET SAVED=PRESET SALVATO
RANDOMIZED=A CASO
RECORDED=REGISTRATO
RECORDING=REGISTRA
RECORD OFF=REC SPENTO
RAISE TEMPO=ALZA IL TEMPO
record settings=opzioni rec
refused=rifiutato
REMOVE =TOGLIERE 
REMOVED=TOLTO
REMOVE AN FX=TOGLI UN FX
REPLACE KIT K=SOSTITUIRE KIT K
REPLACE PROJECT =SOSTITUIRE PROG. 
REPLACE USER PRESET =SOSTITUIRE PRESET 
SAMPLE TOO SHORT=SAMPLE TROPPO CORTO
SAVED=SALVATO
SCENES=SCENE
search again=cerca ancora
SHIFTED=SPOSTATO
slices in the way=slice in mezzo
SLICE 1 CAN'T MOVE=SLICE 1 E' FISSA
SLICE TOO SHORT=SLICE TROPPO CORTA
SOLO OFF=SOLO SPENTO
SONG FULL=SONG PIENA
STEPS CLEARED=PASSI CANCELLATI
STEP CLEARED=PASSO CANCELLATO
STEP FULL=PASSO PIENO
STEP RECORD=REC PASSI
STOP FIRST=PRIMA FERMA
STOP RECORDING=PRIMA STOP REC
the most per pattern=il massimo per pattern
the patterns are full=i pattern sono pieni
THREE PROJECTS=TRE PROGETTI
TOO SHORT=CORTO
NOT DELETED=NON ELIMINATO
UNMUTED=RIACCESO
WEAVE OFF=WEAVE SPENTO
WET ONLY=SOLO WET
WOVEN=INTRECCIATO
CAN'T READ=NON LEGGIBILE
FLASH FULL=FLASH PIENA
NO CARD=NESSUNA CARD
NO INSTRUMENTS=NESSUNO STRUMENTO
no card in the FM-1=nessuna card nel FM-1
no WAVs here=qui nessun WAV
put the m-card in=inserisci la m-card
Reading the card=Leggo la card
reading=leggo
loading =carico 
preparing =preparo 
WAIT=ASPETTA
a sample is loading=carico un sample
EMPTY=VUOTO
NOT SUPPORTED=NON SUPPORTATO
no copy=niente copia
no memory=memoria piena
plug in a device=collega
not detected=non rilevato
ready=pronto
paired=abbinato
looking=cerco
connected=collegato
lost=perso
CLEAR NOTES=CANCELLA NOTE
CLEAR LOCKS=CANCELLA LOCK
CLEAR NOTES AND LOCKS=CANCELLA NOTE E LOCK
COPY PATTERN=COPIA PATTERN
PASTE PATTERN=INCOLLA PATTERN
DUPLICATE BAR=DUPLICA BATTUTA
RANDOMIZE SOUND=SUONO A CASO
SAVE AS PRESET=SALVA PRESET
RESET SOUND=RESET SUONO
FOLLOWS CONDUCTOR=SEGUE IL COND
INSERT SLOT=INSERISCI POSTO
DELETE SLOT=ELIMINA POSTO
CLEAR SONG=CANCELLA SONG
PLAY SONG=SUONA SONG
USB AUDIO=AUDIO USB
CLEAR SCENE=CANCELLA SCENA
EFFECT=EFFETTO
REMOVE=TOGLI
FILTER TYPE=TIPO FILTRO
SEND TO FX II=MANDA A FX II
KEEP AS PATTERN=TIENI COME PATTERN
THEME=TEMA
RELEASE=RILASCIO
ACCENT=ACCENTO
MASTER LEVEL=VOLUME MASTER
SWITCH SCENES AT=CAMBIO SCENA
SAVE TO=SALVA IN
AUTOSAVE=SALVA DA SOLO
RANDOMIZE T2 TO T8=T2-T8 A CASO
COPY BAR=COPIA BATTUTA
COPY STEP=COPIA PASSO
PASTE BAR=INCOLLA BATTUTA
PASTE STEP=INCOLLA PASSO
PASTE LOCKS ONLY=INCOLLA SOLO LOCK
DOUBLE PATTERN=RADDOPPIA PATTERN
SAVE KIT=SALVA KIT
LOOK AGAIN=CERCA ANCORA
FORGET=DIMENTICA
DISCONNECT=SCOLLEGA
CLEAR=CANCELLA
ROTATE=RUOTA
PASTE=INCOLLA
COPY TO EMPTY=COPIA NEL VUOTO
CLEAR BAR=CANCELLA BATTUTA
COPY SOUND=COPIA SUONO
PASTE SOUND=INCOLLA SUONO
COPY KIT=COPIA KIT
PASTE KIT=INCOLLA KIT
COPY SCENE=COPIA SCENA
PASTE SCENE=INCOLLA SCENA
DUPLICATE SLOT=DUPLICA POSTO
KIT FILTER=FILTRO KIT
SHIFT NOTES=SPOSTA NOTE
LARGE TYPE=CARATTERI GRANDI
OTHER CHANNELS=ALTRI CANALI
SHOW MODULATION=MOSTRA MODULAZIONE
REMOVE LANE=TOGLI LANE
CLEAR LANE=PULISCI LANE
TRACK=TRACCIA
PAGE=PAGINA
ADD LANE=AGGIUNGI LANE
LEARN=IMPARA
SHAPE=FORMA
TARGET TRACK=TRACCIA MIRATA
TARGET PAGE=PAGINA MIRATA
TARGET KNOB=KNOB MIRATO
LEARN TARGET=IMPARA BERSAGLIO
TARGET=BERSAGLIO
SPLIT SLICE=DIVIDI SLICE
MERGE SLICE=UNISCI SLICE
EVEN SLICES=SLICE UGUALI
MIDI CHANNEL=CANALE MIDI
DELETE BAR=ELIMINA BATTUTA
CLEAR STEP=CANCELLA PASSO
AUDITION=ASCOLTA
TIME SIGNATURE=TEMPO IN BATTUTA
CLEAR SOUND=CANCELLA SUONO
FIRST NOTE=PRIMA NOTA
LENGTH=LUNGHEZZA
no effect=nessun effetto
a soft saturation=saturazione morbida
a distortion pedal=pedale distorsore
a sine wavefolder=wavefolder sinusoidale
fewer bits, lower sample rate=meno bit, campioni radi
a ring modulator=modulatore ad anello
a tilt EQ=EQ a bilancia
a worn tape's warmth and wow=calore di nastro consumato
an old sampler's grain=grana da vecchio sampler
a lofi sampler's grit=ruvido sampler lofi
volume rises and falls=volume che sale e scende
sweeping notches=buchi che scorrono
a throbbing vintage phase=fase pulsante vintage
two voices swaying apart=due voci che ondeggiano
the Juno's chorus=il chorus del Juno
a filter opened as you play=filtro che si apre suonando
rhythmic echoes=echi a tempo
a dark, ducking tail=coda scura che si scansa
rhythmic chopping=taglio a tempo
"""
IT = dict(line.split("=", 1) for line in T.split("\n") if line)

# le schede di aiuto (tieni premuto un pulsante): titolo inglese e pagine -> titolo, riga 1, riga 2
CARD = {
    "MOD lanes": ("Lane MOD", "Ogni lane muove un knob lungo i passi. Tocca un passo per",
                  "un valore, o tienilo e gira KNOB 4. SEL aggiunge, ALGO cambia."),
    "Euclid": ("Euclid", "Sparge i colpi in modo regolare nel pattern.",
               "PULSES aggiunge colpi. OFFSET li sposta."),
    "Steps": ("Passi", "I tasti bianchi sono i 16 passi. Tieni SEQ e suona le note,",
              "poi premi i passi. Tienine diversi per cambiarli insieme."),
    "Lock": ("Lock", "Tieni un passo e premi EDIT, ENV, FX o LFO per quel passo.",
             "Gira un knob per fissarlo. Tieni SEL e gira per togliere."),
    "Slices": ("Slice", "Premi un tasto o gira PRESETS per scegliere una slice.",
               "Tieni il suo tasto: OCT+ la divide, OCT- la riunisce."),
    "Engine": ("Engine", "Premi PRESET per il suono dopo.",
               "Tieni EDIT per suonare. Gira ALGORITHM per cambiare engine."),
    "Mod Env": ("Mod Env", "Muove un parametro del suono dall'inizio di ogni nota.",
                "Premi SEL per bersaglio, sustain e loop."),
    "Envelopes": ("Inviluppi", "Danno forma alle note: amp, filtro e due mod env.",
                  "PRESET cambia il tipo di filtro."),
    "Effects FX": ("Effetti", "Due insert, le mandate e i throws. I tasti lanciano i throws.",
                   "PRESET per l'effetto dopo, SEL per la lista."),
    "LFO": ("LFO", "KNOB 1 sceglie il tipo, gli altri lo regolano.",
            "Gira SELECT per altri due knob."),
    "Players": ("Player", "Suona le note tenute: arpeggio, strum, tenute o a caso.",
                "Random: tocca i passi. Tienine uno e premi SEQ per le note."),
    "Tricks": ("Trucchi", "Tieni un passo e premi ARP. KNOB 1 e 3 scelgono i trucchi,",
               "KNOB 2 e 4 li regolano. SELECT blocca il player del passo."),
    "Master Filter": ("Filtro master", "KNOB 1 batteria, KNOB 2 strumenti, KNOB 3 tutto.",
                      "A sinistra toglie gli acuti, a destra i bassi. KNOB 4 risonanza."),
    "Mutes": ("Muti", "Tieni GLO: tasti neri per zittire. Con HOME, solo una.",
              "Tieni il nero di un kit e i bianchi zittiscono i suoi suoni."),
    "Mix": ("Mix", "I neri zittiscono. Con SEL solo effetti, con HOME solo.",
            "Tieni il nero di un kit e i bianchi zittiscono i suoi suoni."),
    "Arrange": ("Scene", "Tasti bianchi: le scene. Tasti neri: zittiscono le tracce.",
                "Tieni HOME: REC annulla, PLAY rifa'."),
    "Effects SEL": ("Effetti", "Prima gli effetti, poi altre opzioni. SEL per usarne uno.",
                    "Quelli spenti non stanno in memoria."),
    "Lists": ("Liste", "Prima le azioni, poi i knob. SEL esegue l'azione.",
              "SELECT per muoverti, ALGORITHM per cambiare un valore."),
    "Save PG_STEPS": ("Salva", "Tocca per salvare. Passo tenuto + SEL toglie i suoi lock.",
                      "Tieni SAVE e un tasto bianco 1-3 per salvare in quel progetto."),
    "Save PG_SOUND": ("Salva", "Tocca per salvare il progetto.",
                      "Tieni SAVE e un tasto bianco per salvare il suono come preset."),
    "Save": ("Salva", "Tocca per salvare subito.",
             "Tieni SAVE e un tasto bianco 1-3 per salvare in quel progetto."),
    "Recording": ("Registrare", "Mentre suona, tocca REC per registrare. Ancora per smettere.",
                  "Da fermo: tocca REC per i passi, tienilo per le opzioni."),
    "Play PG(P_SONG)": ("Play", "Suona il brano dal posto scelto. Premi ancora per fermare.",
                        "Tieni SEQ e premi PLAY per ripetere il passaggio."),
    "Play": ("Play", "Avvia o ferma. Due volte veloce per ripartire da capo.",
             "Tieni HOME e premi PLAY per rifare."),
    "Bar OCTDN": ("Battuta", "Va alla battuta prima. Passo tenuto: tocca per spostarlo.",
                  "Nel rec a passi, torna indietro."),
    "Bar OCTUP": ("Battuta", "Va alla battuta dopo. Passo tenuto: tocca per spostarlo.",
                  "Nel rec a passi, va avanti."),
    "Octave OCTDN PG_SLICES": ("Ottava", "Sposta i tasti un'ottava in giu'.",
                               "Tieni il tasto di una slice e premi per riunirla."),
    "Octave OCTUP PG_SLICES": ("Ottava", "Sposta i tasti un'ottava in su.",
                               "Tieni il tasto di una slice e premi per dividerla."),
    "Octave OCTDN": ("Ottava", "Sposta i tasti un'ottava in giu'.", None),
    "Octave OCTUP": ("Ottava", "Sposta i tasti un'ottava in su.", None),
}


def cards(src):
    out = []
    for btn, pages, title, a, b in src:
        oct_ = btn[2:]
        for k in (f"{title} {oct_} {pages}", f"{title} {pages}", f"{title} {oct_}", title):
            if k in CARD:
                break
        t, x, y = CARD[k]
        out.append((btn, pages, t, x, y))
    return out


def tr(s):
    return IT.get(s, s)
