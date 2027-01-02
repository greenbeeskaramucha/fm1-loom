/* SPDX-License-Identifier: MPL-2.0
 * Il corso in italiano (idea di TATER, codice nuovo): menu dei capitoli, schede di spiegazione, passi guidati (le due
 * righe in basso e le luci), riassunto alla fine di ogni capitolo. I testi: corso/corso.txt. Incluso da ui.c. */

enum { K_CARD, K_SUM, K_TRK, K_PLAY, K_STOP, K_ENC, K_PAGE, K_GROUP, K_BTN, K_TEMPO, K_KIT, K_BLACK, K_SCENE,
       K_MUTED, K_UNMUTED, K_CHORD, K_TRICK, K_THROW, K_TRACK, K_KEYS, K_NEWPAT, K_SONG, K_STEPS, K_NOSTEPS,
       K_HOLD, K_STEPKNOB, K_BOTH, K_HEAR, K_SAY, K_QUIZ };
typedef struct { uint16_t txt; uint8_t k, on; uint16_t m; uint8_t n; } lstep_t;   /* on: prima sul Steps di quella traccia (9 COND) */
#include "corso.h"

enum { T_OFF, T_MENU, T_CARD, T_DO, T_PAUSE, T_SAY };
enum { P_D = 1, P_B = 2, P_B2 = 4, P_S = 8, P_S2 = 16, P_M = 32, P_M2 = 64, P_E = 128, P_C = 256 };
static uint8_t tl_wrong;
static uint8_t tl_mode = T_MENU, tl_les, tl_armed, tl_drawn, tl_ok, tl_turn[NE], tl_nkeys;
static uint16_t tl_i;                          /* il passo (indice in C_STEP) */
static uint32_t tl_t, tl_keys, tl_btns;        /* quando il passo e' iniziato (o riuscito); premuti da allora */
static char tl_buf[160];

static void tl_text(uint32_t off)              /* un testo, scompattato in tl_buf */
{
    uint32_t n = 0;
    for (; C_TXT[off]; off++) {
        uint8_t st[24];
        int sp = 0;
        st[sp++] = C_TXT[off];
        while (sp) {
            const uint8_t c = st[--sp];
            if (c >= 128u && sp < 22) {
                st[sp++] = C_PAIR[c - 128][1];
                st[sp++] = C_PAIR[c - 128][0];
            } else if (n + 1 < sizeof tl_buf)
                tl_buf[n++] = (char)c;
        }
    }
    tl_buf[n] = 0;
}
static const char *tl_line(int k)              /* la riga k di tl_buf (le righe separate da '|', tagliate sul posto) */
{
    static char l[32];
    const char *p = tl_buf;
    while (k && *p)
        k -= *p++ == '|';
    int n = 0;
    while (*p && *p != '|' && n < 31)
        l[n++] = *p++;
    l[n] = 0;
    return l;
}

static void tl_step_reset(void)
{
    tl_t = plat_ms();
    tl_keys = tl_btns = 0;
    tl_ok = tl_nkeys = tl_wrong = 0;
    for (int i = 0; i < NE; i++)
        tl_turn[i] = 0;
}

/* ---- le basi: suoni e note scritti dal corso ---- */
static void tl_sound(int t, const char *name, int send)
{
    trk_t *tr = &proj.trk[t];
    for (int k = 0; k < NPRESETS; k++) {
        const char *a = PRESETS[k].name, *b = name;
        while (*a && *a == *b)
            a++, b++;
        if (!*a && !*b) {
            apply_preset(tr, k);
            tr->par[TP_ENGINE] = PRESETS[k].engine;
            break;
        }
    }
    tr->par[TP_BRAIN] = 0;                       /* (le note restano quelle scritte) */
    tr->par[TP_CHAN] = 1;
    tr->par[TP_SEND1] = (uint8_t)send;
}
/* una traccia melodica: passi (da 0) con la nota; chord: la triade di 3 tasti bianchi sopra */
static void tl_notes(int t, const uint8_t *ev, int n, int chord, int len)
{
    for (int i = 0; i < n; i++) {
        step_t *st = pat_stw(&pats, &pats.pat[t][0], ev[2 * i]);
        const int root = ev[2 * i + 1];
        st->note[0] = (uint8_t)root;
        if (chord) {
            st->note[1] = (uint8_t)(root + (chord == 1 ? 3 : 4));
            st->note[2] = (uint8_t)(root + 7);
        }
        st->vel = 100;
        st->len = (uint8_t)len;
    }
}
static void tl_parts(unsigned p)                 /* aggiunge le parti al progetto aperto */
{
    static const uint8_t B1[] = {0, 57, 3, 57, 6, 57, 10, 60, 14, 64}, B2[] = {16, 55, 19, 55, 22, 55, 26, 59, 30, 62},
        S1[] = {4, 57, 12, 57}, S2[] = {20, 55, 28, 55}, M1[] = {0, 69, 10, 67}, M2[] = {18, 64, 24, 62};
    if (p & P_D) {
        tpat_t *tp = &pats.pat[0][0];
        kit_add(pat_stw(&pats, tp, 8), 1);
        kit_add(pat_stw(&pats, tp, 8), 2);
        for (int i = 2; i < 16; i += 4)
            kit_add(pat_stw(&pats, tp, i), 3);
        for (int i = 0; i < 16; i++)
            if (!step_empty(pst(tp, i)))
                pat_stw(&pats, tp, i)->vel = 100;
    }
    if (p & P_B) tl_notes(1, B1, 5, 0, 8);
    if (p & P_B2) { tp_len_set(&pats.pat[1][0], 32); tl_notes(1, B2, 5, 0, 8); }
    if (p & P_S) tl_notes(2, S1, 2, 1, 3);
    if (p & P_S2) { tp_len_set(&pats.pat[2][0], 32); tl_notes(2, S2, 2, 2, 3); }
    if (p & P_M) tl_notes(3, M1, 2, 0, 12);
    if (p & P_M2) { tp_len_set(&pats.pat[3][0], 32); tl_notes(3, M2, 2, 0, 12); }
    if (p & P_E) {
        proj.trk[2].par[TP_SEND1] = 60;
        proj.trk[3].par[TP_SEND1] = 70;
    }
    if (p & P_C) {                               /* strofa, ritornello, bridge */
        pats.scene[1] = pats.scene[2] = pats.scene[0];
        pats.scene[0].mute |= 1u << 3;
        pats.scene[2].mute |= 1u << 0 | 1u << 3;
    }
}
static void tl_setup(unsigned p)                 /* un progetto nuovo con le parti p; non si salva da solo */
{
    engine_transport(0);
    engine_panic();
    if (ui.dirty && proj_slot < NPROJ && !(proj.rsv[2] & AUTOSAVE_OFF) && project_save(proj_slot) == 0)
        ui.dirty = 0;                            /* (il lavoro aperto, prima di sostituirlo) */
    project_defaults();
    proj.tempo_x10 = 750;
    tl_sound(1, "round sub", 0);
    tl_sound(2, "house organ", 0);
    tl_sound(3, "soft lead", 0);
    tl_parts(p);
    after_load();
    seq.cue = 0xFF;                              /* (un cambio di scena in coda: annullato) */
    engine_scene(0, SCENE_NOW);
    ui.page = P_ENGINE;                          /* (si parte sempre dallo stesso posto: pagina, traccia, suono) */
    for (int i = 0; i < 8; i++)
        ui.pg_last[i] = 0;
    ui.freeplay = ui.dsound = ui.touched = 0;
    ui.last_inst = 0;
    proj.trk_sel = 0;
    proj_slot = PROJ_NOSLOT;
    ui.dirty = 0;
    ui.sig[4] = 0;
}

static void tl_modal(int mode)                 /* menu, scheda, pausa: tutto lo schermo, i tasti non suonano */
{
    tl_mode = (uint8_t)mode;
    tl_armed = tl_drawn = 0;
    engine_transport(0);                         /* (schede e menu: silenzio) */
    for (int k = 0; k < NKEYS; k++)
        tk_route[k] = 0;
}

static void tl_leave(int mode)                 /* si torna a LOOM: quello che e' premuto non conta */
{
    ui.btn = plat_buttons();
    ui.btn_used |= ui.btn;
    ui.keys = tk_keys;
    for (int i = 0; i < NE; i++)
        (void)plat_enc(i);
    tl_mode = (uint8_t)mode;
    lcd_fill(0, 0, 240, 240, K_BG);
    ui_redraw();
}

static void tl_enter(uint16_t i)               /* il passo i: scheda, spiegazione o azione */
{
    const lstep_t *s = &C_STEP[i];
    tl_i = i;
    tl_step_reset();
#ifdef PLAT_HOST
    printf("CORSO cap %d passo %d\n", tl_les + 1, i);
#endif
    if (i == C_FIRST[tl_les])
        tl_setup(C_BASE[tl_les]);
    if (s->k == K_HEAR) {
        tl_setup(s->m);
        tl_modal(T_CARD);
        engine_transport(3);                     /* (dall'inizio) */
    } else if (s->k == K_CARD || s->k == K_SUM || s->k == K_QUIZ) {
        if (i && C_STEP[i - 1].k == K_HEAR && i - 1u >= C_FIRST[tl_les])
            tl_setup(C_BASE[tl_les]);            /* (dopo l'ascolto si torna alla base) */
        tl_modal(T_CARD);
    } else {
        if (i && C_STEP[i - 1].k == K_HEAR)
            tl_setup(C_BASE[tl_les]);
        if (s->k == K_SAY && s->m) {
            tl_parts(s->m);
            after_load();
        }
        if (tl_mode != T_DO && tl_mode != T_SAY)
            tl_leave(T_DO);
        tl_mode = s->k == K_SAY ? T_SAY : T_DO;
    }
    ui.sig[4] = 0;
}

static void tl_next(void)
{
    if (tl_i + 1u < C_FIRST[tl_les + 1]) {
        tl_enter((uint16_t)(tl_i + 1u));
    } else if (tl_les + 1 < NLESSON) {
        tl_les++;
        tl_enter(C_FIRST[tl_les]);
    } else
        tl_modal(T_MENU);
}

static int tl_trk_ok(int on)                   /* sul Steps della traccia on, e non a suonare libero */
{
    return !on || (steps_page(ui.page) && sel_trk() == (on == 9 ? AUX_BRAIN : on - 1) && !ui.freeplay);
}

static int tl_home_no(int k)                   /* scene e canzone: serve la pagina giusta (HOME) */
{
    return ((k == K_SCENE || k == K_MUTED || k == K_UNMUTED) && ui.page != P_ARRANGE) || (k == K_SONG && ui.page != P_SONG);
}

static int tl_filled(int t, uint32_t m)        /* quanti dei passi m (0..15) della traccia t hanno note */
{
    int n = 0;
    for (int i = 0; i < 16; i++)
        n += (m >> i & 1u) && !step_empty(pst(tpat(t), i));
    return n;
}

static int tl_done(const lstep_t *s)
{
    const uint32_t keys = plat_keys(), btn = plat_buttons(), m = s->m;
    const int t = s->on == 9 ? AUX_BRAIN : s->on ? s->on - 1 : 0;
    if ((s->k != K_TRK && !tl_trk_ok(s->on)) || tl_home_no(s->k))
        return 0;
    switch (s->k) {
    case K_TRK:     return tl_trk_ok(s->on);
    case K_PLAY:    return playing() && plat_ms() - tl_t >= 4000u;   /* (gia' accesa: il tempo di ascoltare) */
    case K_STOP:    return !playing();
    case K_ENC:     return tl_turn[m] >= (m == EN_ALGO || m == EN_PRESET ? 1 : 3);
    case K_PAGE:    return ui.page == (int)m;
    case K_GROUP:   return PAGE_BTN[page_group(ui.page)].btn == m && (tl_btns >> m & 1u);
    case K_BTN:     return tl_btns >> m & 1u;
    case K_TEMPO:   return proj.tempo_x10 >= (m & 255u) * 10u && proj.tempo_x10 <= (m >> 8) * 10u;
    case K_KIT: {
        const uint32_t want = KIT_M[m & 0x7FFu];
        for (int i = 0; i < 16; i++)
            if ((want >> i & 1u) && !kit_has(pst(tpat(0), i), (int)(m >> 11)))
                return 0;
        return 1;
    }
    case K_BLACK:   return tl_keys >> BLACK_K[m - 1] & 1u;
    case K_SCENE:   return cur_scene() == (int)m - 1;
    case K_MUTED:   return pats.scene[cur_scene()].mute >> (m - 1) & 1u;
    case K_UNMUTED: return !(pats.scene[cur_scene()].mute >> (m - 1) & 1u);
    case K_CHORD: {
        const step_t *st = pst(tpat(t), (int)m - 1);
        int n = 0;
        for (int i = 0; i < SN; i++)
            n += st->note[i] != 0;
        return n >= 3;
    }
    case K_TRICK:   return pst(tpat(t), (int)m - 1)->comp != SC_NONE;
    case K_THROW:   return ui.page == P_THROWS && (keys >> WHITE_K[m - 1] & 1u);
    case K_TRACK:   return sel_trk() == (int)m - 1;
    case K_KEYS:    return tl_nkeys >= m;
    case K_NEWPAT:  return pats.scene[cur_scene()].pat[m - 1] != 0;
    case K_SONG:    return pats.song.len >= m;
    case K_STEPS: {
        int voglio = 0;
        for (uint32_t x = m; x; x &= x - 1u)
            voglio++;
        if (s->n && tl_filled(t, m) == voglio)
            for (int i = 0; i < 16; i++)
                if (m >> i & 1u) {
                    const step_t *st = pst(tpat(t), i);
                    int ok = 0;
                    for (int j = 0; j < SN; j++)
                        ok += s->n == 255 ? st->note[j] == 57 || st->note[j] == 60 || st->note[j] == 64
                                          : st->note[j] == s->n;
                    if (ok < (s->n == 255 ? 3 : 1)) {
                        tl_wrong = 1;
                        ui.sig[4] = 0;
                        return 0;
                    }
                }
        return tl_filled(t, m) == voglio;
    }
    case K_NOSTEPS: return !tl_filled(t, m);
    case K_HOLD: {
        if (!(btn >> B_SEQ & 1u))
            return 0;
        for (int i = 0; i < 16; i++)
            if ((m >> i & 1u) && !(keys >> WHITE_K[i] & 1u))
                return 0;
        return 1;
    }
    case K_STEPKNOB: return (keys >> WHITE_K[(m & 255u) - 1] & 1u) && tl_turn[EN_K1 + (m >> 8) - 1];
    case K_BOTH:    return (keys >> WHITE_K[(m & 255u) - 1] & 1u) && (keys >> WHITE_K[(m >> 8) - 1] & 1u);
    default:        return 0;
    }
}

static void tl_encoder(int e, int32_t v)       /* (input(): le manopole girate, per i passi) */
{
    if (tl_mode == T_DO && v && tl_turn[e] < 200)
        tl_turn[e] = (uint8_t)(tl_turn[e] + (v > 0 ? v : -v));
}

#ifdef PLAT_HOST
static void tl_fit(const char *s, const felucca_font_t *f)   /* (simulatore: le righe piu' larghe dello schermo) */
{
    if (text_w(f, s) > 238)
        printf("CORSO LARGO %d: %s\n", (int)text_w(f, s), s);
}
#else
#define tl_fit(s, f) ((void)0)
#endif
static void tl_row(int y, const char *s, const felucca_font_t *f, uint16_t c)
{
    tl_fit(s, f);
    cv_begin(240, 24, 0x0000);
    text_c(120, 0, f, s, c);
    cv_blit(0, y);
}

static void tl_draw(void)
{
    char t[40] = "Lezione ";
    const int n = tl_les + 1;
    char *p = t + 8;
    if (n >= 10)
        *p++ = (char)('0' + n / 10);
    *p++ = (char)('0' + n % 10);
    *p = 0;
    lcd_fill(0, 0, 240, 240, 0x0000);
    if (tl_mode == T_MENU) {
        const int top = tl_les / 6 * 6;
        tl_row(4, "Corso: scegli", &FONT_M, 0xFFE0);
        for (int i = 0; i < 6 && top + i < NLESSON; i++) {
            char r[32];
            int v = top + i + 1, j = 0;
            if (v >= 10)
                r[j++] = (char)('0' + v / 10);
            r[j++] = (char)('0' + v % 10);
            r[j++] = ' ';
            tl_text(C_NAME[top + i]);
            for (const char *q = tl_buf; *q && j < 31; q++)
                r[j++] = *q;
            r[j] = 0;
            tl_row(34 + i * 26, r, &FONT_M, top + i == tl_les ? 0x07E0 : 0x8410);
        }
        tl_row(194, "SELECT o bianchi 1-6", &FONT_S, 0xFFFF);
        tl_row(216, "OCT+ inizia  OCT- esci", &FONT_S, 0xFFFF);
    } else if (tl_mode == T_PAUSE) {
        tl_row(40, "Pausa", &FONT_L, 0xFFE0);
        tl_row(90, "OCT+ salta il passo", &FONT_M, 0xFFFF);
        tl_row(118, "OCT- menu lezioni", &FONT_M, 0xFFFF);
        tl_row(146, "Bianco 1: riprendi", &FONT_M, 0xFFFF);
    } else if (C_STEP[tl_i].k == K_QUIZ) {
        tl_text(C_STEP[tl_i].txt);
        tl_row(4, t, &FONT_S, 0x8410);
        tl_row(22, tl_line(0), &FONT_M, 0x07FF);
        for (int i = 1; i <= 6; i++)
            tl_row(24 + i * 24, tl_line(i), &FONT_M, 0xFFFF);
        tl_row(196, tl_wrong ? "No, riprova!" : "Premi il bianco 1, 2 o 3", &FONT_S, tl_wrong ? 0xFBE0 : 0x07E0);
        tl_row(216, "OCT- indietro", &FONT_S, 0x8410);
    } else {
        const int sum = C_STEP[tl_i].k == K_SUM;
        tl_row(4, t, &FONT_S, 0x8410);
        tl_text(C_STEP[tl_i].txt);
        tl_row(22, tl_line(0), &FONT_M, sum ? 0x07E0 : 0xFFE0);
        for (int i = 1; i <= 6; i++)
            tl_row(24 + i * 24, tl_line(i), &FONT_M, 0xFFFF);
        tl_row(196, sum ? tl_les + 1 < NLESSON ? "OCT+ lezione dopo" : "OCT+ fine" : C_STEP[tl_i].k == K_HEAR ? "OCT+ ho ascoltato" : "OCT+ avanti", &FONT_S, 0x07E0);
        tl_row(216, sum ? "OCT- menu lezioni" : "OCT- indietro", &FONT_S, 0x8410);
    }
}

static int tl_card_frame(void)                 /* menu, scheda, pausa: 1 finche' occupa lo schermo */
{
    const uint32_t up = 1u << B_OCTUP, dn = 1u << B_OCTDN, btn = plat_buttons(), keys = plat_keys();
    static uint32_t wb, wk;
    if (tl_mode != T_MENU && tl_mode != T_CARD && tl_mode != T_PAUSE)
        return 0;
    const uint32_t pb = btn & ~wb, pk = keys & ~wk;
    wb = btn;
    wk = keys;
    if (!tl_drawn) {
        tl_draw();
        tl_drawn = 1;
    }
    loom_lights(tl_armed && (plat_ms() / 400u & 1u) ? up : 0, 0, 0, 0, 0);
    if (!tl_armed) {                           /* prima si lascia tutto */
        tl_armed = !btn && !keys;
        for (int i = 0; i < NE; i++)
            (void)plat_enc(i);
        return 1;
    }
    if (tl_mode == T_MENU) {
        int sel = tl_les + plat_enc(EN_SELECT);
        for (int i = 0; i < 6; i++)
            if (pk >> WHITE_K[i] & 1u)
                sel = tl_les / 6 * 6 + i;
        sel = sel < 0 ? 0 : sel >= NLESSON ? NLESSON - 1 : sel;
        if (sel != tl_les) {
            tl_les = (uint8_t)sel;
            tl_drawn = 0;
        }
        if (pb & up)
            tl_enter(C_FIRST[tl_les]);
        else if (pb & dn)
            tl_leave(T_OFF);
    } else if (tl_mode == T_CARD && C_STEP[tl_i].k == K_QUIZ) {
        for (int i = 0; i < 3; i++)
            if (pk >> WHITE_K[i] & 1u) {
                if (i + 1 == C_STEP[tl_i].m)
                    tl_next();
                else
                    tl_wrong = 1, tl_drawn = 0;
            }
        if (pb & dn)
            tl_modal(T_MENU);
    } else if (tl_mode == T_CARD) {
        if (pb & up) {
            tl_next();
        } else if (pb & dn) {
            if (C_STEP[tl_i].k == K_SUM || tl_i == C_FIRST[tl_les])
                tl_modal(T_MENU);
            else {                             /* la scheda precedente del capitolo, se c'e' */
                uint16_t i = (uint16_t)(tl_i - 1u);
                while (i > C_FIRST[tl_les] && C_STEP[i].k != K_CARD && C_STEP[i].k != K_HEAR)
                    i--;
                tl_enter(i);
            }
        }
    } else {                                   /* pausa */
        if (pb & up)
            tl_next();
        else if (pb & dn)
            tl_modal(T_MENU);
        else if (pk >> WHITE_K[0] & 1u)
            tl_enter(tl_i);
    }
    if (tl_mode == T_DO || tl_mode == T_SAY)   /* (appena usciti: il passo aspetta che OCT sia lasciato) */
        ui.sig[4] = 0;
    return 1;
}

static void tl_tick(void)                      /* un passo da fare */
{
    static uint32_t wb, wk;
    const uint32_t btn = plat_buttons(), keys = plat_keys(), pk = keys & ~wk;
    const uint32_t both = 1u << B_OCTUP | 1u << B_OCTDN, pb = btn & ~wb;
    wb = btn;
    wk = keys;
    if (tl_mode == T_SAY) {
        if ((btn & both) == both)
            tl_modal(T_PAUSE);
        else if ((pb >> B_OCTUP & 1u) && plat_ms() - tl_t >= 700u) {
            ui.btn |= 1u << B_OCTUP;             /* (questa pressione e' del corso: non cambia battuta) */
            ui.btn_used |= 1u << B_OCTUP;
            tl_next();
        }
        return;
    }
    if (tl_mode != T_DO)
        return;
    tl_btns |= pb;
    tl_keys |= pk;
    for (uint32_t x = pk; x; x &= x - 1u)
        tl_nkeys = (uint8_t)(tl_nkeys < 200 ? tl_nkeys + 1 : 200);
    if ((btn & both) == both) {
        tl_modal(T_PAUSE);
    } else if (tl_ok) {
        if (plat_ms() - tl_t >= 900u && !keys && !btn)
            tl_next();
    } else if (plat_ms() - tl_t >= 1200u && tl_done(&C_STEP[tl_i])) {
        tl_ok = 1;
        tl_t = plat_ms();
    }
}

static int tl_footer(void)                     /* 1: le due righe del corso al posto dei suggerimenti */
{
    const lstep_t *s = &C_STEP[tl_i];
    if (tl_mode == T_SAY) {
        const uint32_t hh = 0x7B000000u | tl_i;
        if (hh != ui.sig[4]) {
            ui.sig[4] = hh;
            tl_text(s->txt);
            cv_begin(240, 240 - ENC_Y, K_BG);
            tl_fit(tl_line(0), &FONT_S);
            tl_fit(tl_line(1), &FONT_S);
            text_c(120, 0, &FONT_S, tl_line(0), 0x07FF);
            text_c(120, 16, &FONT_S, tl_line(1), 0x07FF);
            cv_blit(0, ENC_Y);
        }
        return 1;
    }
    if (tl_mode != T_DO)
        return 0;
    const int away = ((s->k != K_TRK && !tl_trk_ok(s->on)) || tl_home_no(s->k)) && !tl_ok;
    const int here = steps_page(ui.page), libero = here && ui.freeplay;
    const uint32_t h = 0x7A000000u | (uint32_t)tl_i << 5 | (uint32_t)((ui.page == P_ARRANGE) << 4 | libero << 3 | here << 2 | tl_ok << 1 | away) ^ (uint32_t)tl_wrong << 20 ^ (uint32_t)(seq.cue < NSCENE) << 19;
    if (h == ui.sig[4])
        return 1;
    ui.sig[4] = h;
    cv_begin(240, 240 - ENC_Y, K_BG);
    if (away && tl_home_no(s->k)) {
        text_c(120, 0, &FONT_S, "Premi HOME", 0xFFFF);
        text_c(120, 16, &FONT_S, s->k != K_SONG ? "torna alle scene" : ui.page == P_ARRANGE ? "ancora: pagina Song" : "due volte: Song", 0xFFFF);
    } else if (away) {
        char t[] = "ALGORITHM fino a T1";
        t[18] = (char)('0' + s->on);
        const char *trk = s->on == 9 ? "ALGORITHM fino a COND" : t;
        text_c(120, 0, &FONT_S, libero ? "Premi SEQ: ora i tasti" : here ? "Gira" : "Premi SEQ e gira", 0xFFFF);
        text_c(120, 16, &FONT_S, libero ? "scrivono i passi" : trk, 0xFFFF);
    } else if (s->k == K_SCENE && !tl_ok && seq.playing && seq.cue == s->m - 1u) {
        text_c(120, 0, &FONT_S, "Aspetta: la scena cambia", 0x07FF);
        text_c(120, 16, &FONT_S, "alla battuta dopo", 0x07FF);
    } else if (tl_wrong) {
        text_c(120, 0, &FONT_S, "Nota diversa: ripremi", 0xFBE0);
        text_c(120, 16, &FONT_S, "il passo e scegli di nuovo", 0xFBE0);
    } else {
        tl_text(s->txt);
        tl_fit(tl_line(0), &FONT_S);
        tl_fit(tl_line(1), &FONT_S);
        text_c(120, 0, &FONT_S, tl_ok ? "Bene!" : tl_line(0), tl_ok ? 0x07E0 : 0xFFFF);
        text_c(120, 16, &FONT_S, tl_ok ? "lascia tutto" : tl_line(1), 0xFFFF);
    }
    cv_blit(0, ENC_Y);
    return 1;
}

static void tl_lights(uint32_t *b, uint32_t *k)  /* il tasto da premere lampeggia */
{
    const int on = plat_ms() / 250u & 1u;
    uint32_t mb = 0, mk = 0, w = 0;
    if (tl_mode == T_SAY && on)
        *b |= 1u << B_OCTUP;
    if (tl_mode != T_DO || tl_ok)
        return;
    const lstep_t *s = &C_STEP[tl_i];
    const uint32_t m = s->m;
    if (tl_home_no(s->k)) {
        mb = 1u << B_HOME;
    } else if (!tl_trk_ok(s->on)) {
        mb = steps_page(ui.page) && !ui.freeplay ? 0 : 1u << B_SEQ;   /* (gia' sul Steps: basta ALGORITHM) */
    } else {
        switch (s->k) {
        case K_PLAY:
        case K_STOP:    mb = 1u << B_PLAY; break;
        case K_GROUP:
        case K_BTN:     mb = 1u << m; break;
        case K_BLACK:   mk = 1u << BLACK_K[m - 1]; break;
        case K_MUTED:
        case K_UNMUTED: mk = 1u << BLACK_K[m - 1]; break;
        case K_SCENE:
        case K_THROW:   w = 1u << (m - 1); break;
        case K_CHORD:
        case K_TRICK:   w = 1u << (m - 1); break;
        case K_STEPS:
        case K_NOSTEPS:
            for (int i = 0; i < 16; i++)
                if ((m >> i & 1u) && step_empty(pst(tpat(s->on == 9 ? AUX_BRAIN : s->on - 1), i)) == (s->k == K_STEPS))
                    w |= 1u << i;
            break;
        case K_KIT:
            for (int i = 0; i < 16; i++)
                if ((KIT_M[m & 0x7FFu] >> i & 1u) && !kit_has(pst(tpat(0), i), (int)(m >> 11)))
                    w |= 1u << i;
            break;
        case K_HOLD:    mb = 1u << B_SEQ; w = m; break;
        case K_STEPKNOB: w = 1u << ((m & 255u) - 1); break;
        case K_BOTH:    w = 1u << ((m & 255u) - 1) | 1u << ((m >> 8) - 1); break;
        default:        break;
        }
    }
    for (int i = 0; i < 16; i++)
        if (w >> i & 1u)
            mk |= 1u << WHITE_K[i];
    *b = on ? *b | mb : *b & ~mb;
    *k = on ? *k | mk : *k & ~mk;
}
