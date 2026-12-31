/* SPDX-License-Identifier: MPL-2.0
 * Le lezioni in italiano (idea di TATER, codice nuovo): una scheda all'accensione, poi le due righe in basso dicono
 * cosa fare, le luci lampeggiano sui tasti e il passo avanza da solo. Incluso da ui.c. Solo ASCII. */

enum { L_GO,      /* sul Steps della traccia t */
       L_KEY,     /* tasto nero m (da 0) sul Steps della traccia t */
       L_KIT,     /* i passi m del suono t (da 1) della batteria */
       L_STEPS,   /* i passi m della traccia t pieni */
       L_HOLD,    /* SEQ tenuto + tanti tasti quanti i bit di m (si illuminano) */
       L_CHORD,   /* un accordo (3 note) sul passo 1 della traccia t */
       L_TRICK,   /* un trucco sul passo 7 della traccia t */
       L_PLAY,    /* la musica suona */
       L_PAGE,    /* la pagina t, aperta col pulsante m */
       L_THROW,   /* sulla pagina Throws, tasto bianco t (da 0) tenuto */
       L_SCENE,   /* la scena t (da 0), tasto bianco t */
       L_MUTE,    /* la traccia 1 muta nella scena */
       L_SAVE,    /* SAVE premuto */
       L_END };

typedef struct { const char *a, *b; uint8_t k, t; uint16_t m; } lstep_t;

#define ST(...) static const lstep_t __VA_ARGS__
#define FINE(msg) {msg, "OCT+ avanti  OCT- chiudi", L_END, 0, 0}
ST(L1[]) = {
    {"Premi SEQ e gira", "ALGORITHM fino a T1", L_GO, 0, 0},
    {"Premi il tasto nero 1", "e' la cassa", L_KEY, 0, 0},
    {"Cassa: tasti bianchi", "1, 5, 9, 13", L_KIT, 1, 0x1111},
    {"Premi il tasto nero 2", "e' il rullante", L_KEY, 0, 1},
    {"Rullante: tasti bianchi", "5 e 13", L_KIT, 2, 0x1010},
    {"Premi il tasto nero 3", "e' il charleston", L_KEY, 0, 2},
    {"Charleston: bianchi", "uno si' e uno no", L_KIT, 3, 0x5555},
    {"Ora premi PLAY", "e ascolta", L_PLAY, 0, 0},
    FINE("Il tuo primo ritmo!")};
ST(L2[]) = {
    {"Premi SEQ e gira", "ALGORITHM fino a T2", L_GO, 1, 0},
    {"Tieni SEQ e suona", "una nota bassa", L_HOLD, 1, 0x0001},
    {"Lascia. Tasti bianchi", "1, 4, 7, 11", L_STEPS, 1, 0x0449},
    {"Ora premi PLAY", "basso e batteria", L_PLAY, 1, 0},
    FINE("Ecco la linea di basso!")};
ST(L3[]) = {
    {"Premi SEQ e gira", "ALGORITHM fino a T2", L_GO, 1, 0},
    {"Tieni il bianco 7, ARP", "e gira KNOB 1", L_TRICK, 1, 0x0040},
    {"Lascia il tasto 7", "e premi PLAY", L_PLAY, 1, 0},
    FINE("Il passo ha un trucco!")};
ST(L4[]) = {
    {"Premi SEQ e gira", "ALGORITHM fino a T3", L_GO, 2, 0},
    {"Tieni SEQ e suona", "bianchi 5, 7, 9 insieme", L_HOLD, 2, 0x0150},
    {"Lascia. Premi", "il bianco 1", L_CHORD, 2, 0x0001},
    {"Ora premi PLAY", "e ascolta l'accordo", L_PLAY, 2, 0},
    FINE("Il tuo primo accordo!")};
ST(L5[]) = {
    {"SEQ, poi ALGORITHM", "oltre T8: COND", L_GO, AUX_BRAIN, 0},
    {"SEQ + bianchi 5,7,9", "lascia, premi il 1", L_STEPS, AUX_BRAIN, 0x0001},
    {"SEQ + bianchi 3,5,7", "lascia, premi il 5", L_STEPS, AUX_BRAIN, 0x0010},
    {"SEQ + bianchi 1,3,5", "lascia, premi il 9", L_STEPS, AUX_BRAIN, 0x0100},
    {"SEQ + bianchi 2,4,6", "lascia, premi il 13", L_STEPS, AUX_BRAIN, 0x1000},
    {"Ora premi PLAY", "le tracce seguono", L_PLAY, AUX_BRAIN, 0},
    FINE("Hai un giro di accordi!")};
ST(L6[]) = {
    {"Premi PLAY", "serve la musica", L_PLAY, 0, 0},
    {"Premi FX e gira", "SELECT fino a Throws", L_PAGE, P_THROWS, B_FX},
    {"Tieni il bianco 2", "stutter sulla batteria", L_THROW, 1, 0},
    {"Tieni il bianco 5", "build: una rullata", L_THROW, 4, 0},
    FINE("Effetti al volo!")};
ST(L7[]) = {
    {"Premi HOME", "le scene", L_PAGE, P_ARRANGE, B_HOME},
    {"Premi il bianco 2", "copia in una scena nuova", L_SCENE, 1, 0},
    {"Premi il nero 1", "togli la batteria", L_MUTE, 1, 0},
    {"Premi il bianco 1", "torna alla scena 1", L_SCENE, 0, 0},
    FINE("Hai due scene!")};
ST(L8[]) = {
    {"Premi SAVE", "salva il tuo brano", L_SAVE, 0, 0},
    {"Salvato! Spegni e riaccendi", "OCT- per chiudere", L_END, 0, 0}};

#define LS(n) {n, (uint8_t)(sizeof n / sizeof n[0])}
static const struct { const lstep_t *s; uint8_t n; } LESSON[] = {LS(L1), LS(L2), LS(L3), LS(L4), LS(L5), LS(L6), LS(L7), LS(L8)};
#define NLESSON ((int)(sizeof LESSON / sizeof LESSON[0]))
static const char *const LESSON_NAME[] = {"La batteria", "Il basso", "Il trucco", "L'accordo",
                                          "Il conductor", "I throw", "Le scene", "Salvare"};

static uint8_t tl_les, tl_step, tl_card;       /* lezione 0.., passo da 1 (0 spenta); scheda: 0 da disegnare, 1, 2 chiusa */

static const lstep_t *tl_cur(void) { return &LESSON[tl_les].s[tl_step - 1]; }
static int tl_on_trk(int t) { return steps_page(ui.page) && sel_trk() == t; }
static int tl_needs_trk(int k) { return k <= L_TRICK; }

static uint32_t tl_missing(const lstep_t *s)   /* i passi (bit 0..15) ancora da mettere */
{
    uint32_t m = 0;
    for (int i = 0; i < 16; i++)
        if ((s->m >> i & 1u) && (s->k == L_KIT ? !kit_has(pst(tpat(0), i), s->t) : step_empty(pst(tpat(s->t), i))))
            m |= 1u << i;
    return m;
}

static int tl_done(const lstep_t *s)
{
    const uint32_t btn = plat_buttons(), keys = plat_keys();
    if (tl_needs_trk(s->k) && !tl_on_trk(s->k == L_KIT ? 0 : s->t))
        return 0;
    switch (s->k) {
    case L_GO:    return 1;
    case L_KEY:   return keys >> BLACK_K[s->m] & 1u;
    case L_KIT:
    case L_STEPS: return !tl_missing(s);
    case L_HOLD:  return (btn >> B_SEQ & 1u) && __builtin_popcount(keys) >= __builtin_popcount(s->m);
    case L_CHORD: {
        const step_t *st = pst(tpat(s->t), 0);
        int n = 0;
        for (int i = 0; i < SN; i++)
            n += st->note[i] != 0;
        return n >= 3;
    }
    case L_TRICK: return pst(tpat(s->t), 6)->comp != SC_NONE;
    case L_PLAY:  return playing();
    case L_PAGE:  return ui.page == s->t;
    case L_THROW: return ui.page == P_THROWS && (keys >> WHITE_K[s->t] & 1u);
    case L_SCENE: return cur_scene() == s->t;
    case L_MUTE:  return pats.scene[cur_scene()].mute & 1u;
    case L_SAVE:  return btn >> B_SAVE & 1u;
    default:      return 0;
    }
}

static int tl_footer(void)                     /* 1: le due righe della lezione al posto dei suggerimenti */
{
    static const char *const TRK[] = {"ALGORITHM fino a T1", "ALGORITHM fino a T2", "ALGORITHM fino a T3"};
    if (!tl_step)
        return 0;
    const lstep_t *s = tl_cur();
    const int t = s->k == L_KIT ? 0 : s->t;
    const int away = tl_needs_trk(s->k) && s->k != L_GO && !tl_on_trk(t);
    const uint32_t h = 0x7A7E0000u + (uint32_t)(tl_les << 8 | tl_step << 1 | away);
    if (h == ui.sig[4])
        return 1;
    ui.sig[4] = h;
    cv_begin(240, 240 - ENC_Y, K_BG);
    text_c(120, 0, &FONT_S, away ? "Premi SEQ e gira" : s->a, 0xFFFF);
    text_c(120, 16, &FONT_S, !away ? s->b : t < 3 ? TRK[t] : "ALGORITHM fino a COND", 0xFFFF);
    cv_blit(0, ENC_Y);
    return 1;
}

static void tl_draw_card(void)
{
    char n[12] = "Lezione 1";
    n[8] = (char)('1' + tl_les);
    const struct { const char *t; uint8_t y, big; } R[] = {
        {n, 30, 1}, {LESSON_NAME[tl_les], 75, 0}, {"OCT+ inizia", 135, 0}, {"OCT- salta", 165, 0},
        {"Bianchi 1-8: scegli", 200, 0}};
    lcd_fill(0, 0, 240, 240, 0x0000);
    for (uint32_t i = 0; i < sizeof R / sizeof R[0]; i++) {
        cv_begin(240, 30, 0x0000);
        text_c(120, 2, R[i].big ? &FONT_L : &FONT_M, R[i].t, 0xFFFF);
        cv_blit(0, R[i].y);
    }
}

static int tl_card_frame(void)                 /* la scheda d'inizio: 1 finche' e' sullo schermo */
{
    const uint32_t up = 1u << B_OCTUP, dn = 1u << B_OCTDN, btn = plat_buttons(), keys = plat_keys();
    if (tl_card == 2)
        return 0;
    if (tl_card && (btn & (up | dn))) {
        tl_card = 2;
        tl_step = btn & up ? 1 : 0;            /* OCT+ inizia, OCT- salta */
        ui.btn = btn;                          /* (la pressione non arriva a LOOM) */
        ui.btn_used |= btn & (up | dn);
        lcd_fill(0, 0, 240, 240, K_BG);
        ui_redraw();
        return 0;
    }
    for (int i = 0; i < NLESSON; i++)
        if ((keys >> WHITE_K[i] & 1u) && tl_les != i) {
            tl_les = (uint8_t)i;
            tl_card = 0;
        }
    if (!tl_card) {
        tl_draw_card();
        tl_card = 1;
    }
    return 1;
}

static void tl_tick(void)
{
    static uint32_t was;
    const uint32_t btn = plat_buttons(), pressed = btn & ~was;
    const uint32_t up = 1u << B_OCTUP, dn = 1u << B_OCTDN;
    was = btn;
    if (!tl_step)
        return;
    const lstep_t *s = tl_cur();
    if ((btn & (up | dn)) == (up | dn) || (s->k == L_END && (pressed & dn))) {   /* i due OCT insieme: esci */
        ui.btn |= pressed & (up | dn);
        ui.btn_used |= btn & (up | dn);
        tl_step = 0;
        ui.sig[4] = 0;
    } else if (s->k == L_END) {
        if (pressed & (up | dn)) {             /* (la pressione non arriva a LOOM: niente battuta o ottava) */
            ui.btn |= pressed & (up | dn);
            ui.btn_used |= pressed & (up | dn);
        }
        if ((pressed & up) && tl_les + 1 < NLESSON) {
            tl_les++;
            tl_step = 1;
        }
    } else if (tl_done(s)) {
        tl_step++;
    }
}

static void tl_lights(uint32_t *b, uint32_t *k)  /* il tasto da premere lampeggia */
{
    const int on = plat_ms() / 250u & 1u;
    uint32_t mb = 0, mk = 0, w = 0;
    if (!tl_step)
        return;
    const lstep_t *s = tl_cur();
    if (tl_needs_trk(s->k) && !tl_on_trk(s->k == L_KIT ? 0 : s->t)) {
        mb = 1u << B_SEQ;
    } else {
        switch (s->k) {
        case L_KEY:   mk = 1u << BLACK_K[s->m]; break;
        case L_KIT:
        case L_STEPS: w = tl_missing(s); break;
        case L_HOLD:  mb = 1u << B_SEQ; w = s->m; break;
        case L_CHORD:
        case L_TRICK: w = s->m; mb = s->k == L_TRICK ? 1u << B_ARP : 0; break;
        case L_PLAY:  mb = 1u << B_PLAY; break;
        case L_PAGE:  mb = 1u << s->m; break;
        case L_THROW:
        case L_SCENE: w = 1u << s->t; break;
        case L_MUTE:  mk = 1u << BLACK_K[0]; break;
        case L_SAVE:  mb = 1u << B_SAVE; break;
        default:      break;
        }
    }
    for (int i = 0; i < 16; i++)
        if (w >> i & 1u)
            mk |= 1u << WHITE_K[i];
    *b = on ? *b | mb : *b & ~mb;
    *k = on ? *k | mk : *k & ~mk;
}
