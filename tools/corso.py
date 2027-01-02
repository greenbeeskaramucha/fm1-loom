#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Il corso (corso/corso.txt) nel firmware: testi compressi a coppie di byte (128..255) e la tabella dei passi.
  tools/corso.py OUT.h     (lo lancia la compilazione: app/fm1.toml gen)"""
import collections
import sys
from pathlib import Path

PAGES = {"ARRANGE": "P_ARRANGE", "SONG": "P_SONG", "FILTER": "P_FILTER", "MIX": "P_MIX", "THROWS": "P_THROWS"}
GROUPS = {"SEQ": "B_SEQ", "EDIT": "B_EDIT", "HOME": "B_HOME", "GLO": "B_GLO", "ENV": "B_ENV"}


def mask(s):
    return f"0x{sum(1 << (int(n) - 1) for n in s.split(',')):04x}"


def check(text):
    w = text.split()
    on = 0
    if w[-1].startswith("@"):
        on = int(w.pop()[1:])
    op, a = w[0], w[1:]
    if op == "trk":
        return "K_TRK", int(a[0]), "0"
    if op in ("play", "stop"):
        return "K_" + op.upper(), on, "0"
    if op in ("algo", "preset"):
        return "K_ENC", on, "EN_ALGO" if op == "algo" else "EN_PRESET"
    if op == "knob":
        return "K_ENC", on, f"EN_K1 + {int(a[0]) - 1}"
    if op == "page":
        return "K_PAGE", on, PAGES[a[0]]
    if op == "group":
        return "K_GROUP", on, GROUPS[a[0]]
    if op == "btn":
        return "K_BTN", on, "B_" + a[0]
    if op == "tempo":
        return "K_TEMPO", on, f"{a[0]} | {a[1]} << 8"
    if op == "kit":
        return "K_KIT", on, f"{int(a[0])} << 11 | {kit_mask(a[1])}"
    if op in ("black", "scene", "muted", "unmuted", "chord", "trick", "throw", "track", "keys", "newpat", "song"):
        return "K_" + op.upper(), on, str(int(a[0]))
    if op == "steps" and len(a) > 1:                 # con la nota: "am" = accordo di LA minore
        return "K_STEPS", on, mask(a[0]) + f", {255 if a[1] == 'am' else int(a[1])}"
    if op in ("steps", "nosteps", "hold"):
        return "K_" + op.upper(), on, mask(a[0])
    if op in ("stepknob", "both"):
        return "K_" + op.upper(), on, f"{int(a[0])} | {int(a[1])} << 8"
    raise SystemExit(f"controllo sconosciuto: {text}")


KIT_POS = []


def kit_mask(s):
    """i passi della batteria in 11 bit: l'indice in KIT_M (la maschera intera non sta accanto al suono)"""
    m = mask(s)
    if m not in KIT_POS:
        KIT_POS.append(m)
    return str(KIT_POS.index(m))


PARTS = "dbBsSmMec"


def parts(s):
    return sum(1 << PARTS.index(c) for c in s)


def parse(path):
    chapters = []
    for n, line in enumerate(path.read_text().split("\n"), 1):
        line = line.rstrip()
        if not line or line.startswith("#"):
            continue
        tag, body = line[0], line[2:]

        def fit(lines, width, count):
            if len(lines) > count or any(len(x) > width for x in lines) or not line.isascii():
                raise SystemExit(f"corso.txt riga {n}: troppo lunga o non ASCII: {body}")

        if tag == "=":
            title, p = body.rsplit(" ^", 1) if " ^" in body else (body.rstrip(" ^"), "")
            fit([title], 20, 1)
            chapters.append([title, [], parts(p)])
            continue
        add = chapters[-1][1].append
        if tag == "A":
            text, ck = body.rsplit(" > ", 1)
            fit(text.split("|"), 28, 2)
            add((text, check(ck)))
        elif tag in "CH":
            p = ""
            if tag == "H":
                p, body = body[1:].split(" ", 1)
            fit(body.split("|")[:1], 20, 1)
            fit(body.split("|")[1:], 23, 6)
            add((body, ("K_CARD" if tag == "C" else "K_HEAR", 0, str(parts(p)))))
        elif tag == "V":
            p = ""
            if body.startswith("+"):
                p, body = body[1:].split(" ", 1)
            fit(body.split("|"), 30, 2)
            add((body, ("K_SAY", 0, str(parts(p)))))
        elif tag == "Q":
            text, right = body.rsplit(" > ", 1)
            fit(text.split("|"), 23, 7)
            add((text, ("K_QUIZ", 0, str(int(right)))))
        elif tag == "R":
            fit(body.split("|"), 23, 5)
            add(("Riassunto|" + body, ("K_SUM", 0, "0")))
        else:
            raise SystemExit(f"corso.txt riga {n}: {line}")
    for title, steps, _ in chapters:
        if not steps or steps[-1][1][0] != "K_SUM":
            raise SystemExit(f"capitolo senza riassunto: {title}")
    return chapters


def bpe(strings):
    seqs = [list(s.encode("ascii")) for s in strings]
    pairs = []
    for code in range(128, 256):
        count = collections.Counter()
        for s in seqs:
            count.update(zip(s, s[1:]))
        if not count:
            break
        best, hits = max(count.items(), key=lambda kv: (kv[1], kv[0]))
        if hits < 3:
            break
        pairs.append(best)
        for s in seqs:
            i, out = 0, []
            while i < len(s):
                if i + 1 < len(s) and (s[i], s[i + 1]) == best:
                    out.append(code)
                    i += 2
                else:
                    out.append(s[i])
                    i += 1
            s[:] = out
    return seqs, pairs


def main():
    chapters = parse(Path(__file__).resolve().parent.parent / "corso" / "corso.txt")
    strings = [t for t, _, _ in chapters] + [t for _, steps, _ in chapters for t, _ in steps]
    seqs, pairs = bpe(strings)
    blob, off = [], []
    for s in seqs:
        off.append(len(blob))
        blob += s + [0]
    n = len(chapters)
    steps = [c for _, ss, _ in chapters for _, c in ss]
    first = [0]
    for _, ss, _ in chapters:
        first.append(first[-1] + len(ss))
    out = ["/* generato da tools/corso.py: non modificare */", f"#define NLESSON {n}",
           "static const uint8_t C_TXT[] = {" + ",".join(map(str, blob)) + "};",
           "static const uint8_t C_PAIR[][2] = {" + ",".join("{%d,%d}" % p for p in pairs) + "};",
           "static const uint16_t C_NAME[] = {" + ",".join(map(str, off[:n])) + "};",
           "static const uint16_t C_FIRST[] = {" + ",".join(map(str, first)) + "};",
           "static const uint16_t C_BASE[] = {" + ",".join(str(b) for _, _, b in chapters) + "};",
           "static const uint16_t KIT_M[] = {" + ",".join(KIT_POS) + "};",
           "static const lstep_t C_STEP[] = {"]
    out += ["    {%d, %s, %d, %s}," % (o, k, on, m) for o, (k, on, m) in zip(off[n:], steps)]
    out.append("};")
    Path(sys.argv[1]).write_text("\n".join(out) + "\n")
    print(f"corso: {n} capitoli, {len(steps)} passi, testi {sum(map(len, strings))} -> {len(blob) + 2 * len(pairs)} B")


if __name__ == "__main__":
    main()
