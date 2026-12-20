#!/usr/bin/env python3
"""Generate docs/BUGS_AND_QUIRKS.md from the bug and quirk tags in the source comments.

Run from anywhere:  python3 tools/gen_bugs.py
The list is built from the comments, so the comments are the single source of truth: to change an entry, change the
comment and run this again. The hand-written introduction (highlights, explanations) is kept from
docs/bugs_intro.md, which this script places at the top.

Tags recognised (see docs/PROVENANCE.md "Comment conventions"):
  QUIRK-n / KQUIRK-n           original bugs confirmed on real Windows XP during validation (kept)
  ORIGINAL BUG / ORIGINAL QUIRK original defects / oddities noted while reconstructing (kept); also the plural and
                                "ORIGINAL BUG (Function):" forms of the reconstruction notes
  REVIEW-BUG / REVIEW-QUIRK     found in the release code review (kept)
Standard library only.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
PROGRAMS = [  # (folder, executable, what it is)
    ("game", "Creatures.exe", "The game: world, norns, brains, biochemistry, CAOS scripts"),
    ("kits/breederskit", "Breeder's Kit", "Breeding, fertility, pregnancy"),
    ("kits/funeralkit", "Funeral Kit", "Graves and epitaphs for dead norns"),
    ("kits/hatchery", "Hatchery", "Choose an egg and send it into the world"),
    ("kits/healthkit", "Health Kit", "Health scanner, drives, medicines"),
    ("kits/injector", "Injector", "Inject new objects into the world"),
    ("kits/observation", "Observation Kit", "Watch norns, set alarms"),
    ("kits/ownerskit", "Owner's Kit", "Ownership certificate, family tree, photos"),
    ("kits/sciencekit", "Science Kit", "Genetics, biochemistry graphs, brain decisions"),
    ("kits/scorekit", "Score Kit", "The player's score"),
]
SECTIONS = [  # (key, heading, explanation)
    ("validated", "Confirmed on Windows XP (QUIRK / KQUIRK)",
     "original bugs seen or proven during the Windows XP validation"),
    ("review-bug", "Bugs found in the code review (REVIEW-BUG)", "defects found while commenting the code for release"),
    ("original-bug", "Bugs noted during reconstruction (ORIGINAL BUG)", "defects noted while the code was rebuilt"),
    ("review-quirk", "Quirks found in the code review (REVIEW-QUIRK)", "odd but harmless behaviour found while commenting"),
    ("original-quirk", "Quirks noted during reconstruction (ORIGINAL QUIRK)", "odd but harmless behaviour noted while the code was rebuilt"),
]
# One regex for every tag. A validated QUIRK-n / KQUIRK-n tag counts only at the start of a comment (elsewhere it is
# a cross-reference such as "see QUIRK-1 below"); REVIEW tags count anywhere; ORIGINAL BUG / QUIRK at the start of
# a comment or of a sentence. Several tags on one line give several entries.
TAG = re.compile(
    r"(?P<validated>^(?P<vid>K?QUIRK-\d+)\b[^:]*?(?:\)\s*:?|:)\s*)"
    r"|(?P<rbug>\bREVIEW-BUG\s+(?P<rbid>R-[A-Z]+-\d+)\s*:\s*)"
    r"|(?P<rquirk>\bREVIEW-QUIRK\s+(?P<rqid>R-[A-Z]+-\d+)\s*:\s*)"
    r"|(?P<obug>(?:^|(?<=[.;] ))ORIGINAL BUGs?\b(?:\s*\([^)]*\))?\s*:\s*)"
    r"|(?P<oquirk>(?:^|(?<=[.;] ))ORIGINAL QUIRKs?\b(?:\s*\([^)]*\))?\s*:\s*)")
KIND = {"validated": ("validated", "vid"), "rbug": ("review-bug", "rbid"), "rquirk": ("review-quirk", "rqid"),
        "obug": ("original-bug", None), "oquirk": ("original-quirk", None)}
STOP = re.compile(r"^(0x[0-9a-fA-F]+\b|RE_HOOK|RE_CLASS|K?QUIRK-\d+|REVIEW-(BUG|QUIRK)|ORIGINAL (BUG|QUIRK)|No ORIGINAL|----)")
FUNC = re.compile(r"^(?!\s)(?!return\b|if\b|else\b|for\b|while\b|switch\b|case\b|static_assert\b|#|//)[^;=]*?\b([A-Za-z_~][\w:~]*)\s*\(([^;]*)$")


def function_at(lines, i):
    """The function a tag at line i belongs to: the next definition when the tag sits in the comment block above
    one, otherwise the definition the tag is inside (None at file level)."""
    j = i + 1
    while j < len(lines) and (lines[j].lstrip().startswith(("//", "#if", "#ifdef", "#else", "#endif"))
                              or lines[j].startswith("__attribute__")):
        j += 1
    if j < len(lines) and lines[i].lstrip().startswith("//"):
        m = FUNC.match(lines[j])
        if m:
            return m.group(1)
    for k in range(i, -1, -1):
        s = lines[k]
        if s.startswith("}"):
            return None               # the tag is after the end of a function: file level
        m = FUNC.match(s)
        if m:
            return m.group(1)
    return None


def entries(path):
    lines = path.read_text(encoding="latin-1").split("\n")
    out = []
    for i, line in enumerate(lines):
        pos = line.find("//")
        if pos < 0:
            continue
        comment = line[pos + 2:].strip()
        found = list(TAG.finditer(comment))
        for n, m in enumerate(found):
            group = m.lastgroup if m.lastgroup in KIND else next(g for g in KIND if m.group(g))
            key, gid = KIND[group]
            end = found[n + 1].start() if n + 1 < len(found) else len(comment)
            text = [comment[m.end():end].strip()]
            if n + 1 == len(found) and line[:pos].strip() == "":   # a comment line: take its continuation lines
                j = i + 1
                while j < len(lines):
                    s = lines[j].strip()
                    if not s.startswith("//"):
                        break
                    s = s[2:].strip()
                    if not s or STOP.match(s) or TAG.search(s):
                        break
                    text.append(s)
                    j += 1
            body = " ".join(t for t in text if t).replace("|", "\\|")
            out.append((key, m.group(gid) if gid else "", i + 1, function_at(lines, i), body))
    return out


def main():
    intro_path = ROOT / "docs" / "bugs_intro.md"
    intro = intro_path.read_text() if intro_path.exists() else "# Bugs and quirks of the original programs\n"
    per_prog = {}
    for folder, exe, _ in PROGRAMS:
        rows = []
        for p in sorted((ROOT / folder / "src").glob("*")):
            if p.suffix in (".cpp", ".h"):
                for e in entries(p):
                    rows.append((p,) + e)
        per_prog[folder] = rows

    out = [intro.rstrip(), "",
           "## Counts", "",
           "Generated by `tools/gen_bugs.py` from the tags in the source. Do not edit the lists below by hand: change "
           "the comment and run the script again.", "",
           "| Program | " + " | ".join(h.split(" (")[1].rstrip(")") for _, h, _ in SECTIONS) + " | Total |",
           "|---|" + "---:|" * (len(SECTIONS) + 1)]
    tot = [0] * len(SECTIONS)
    for folder, exe, _ in PROGRAMS:
        c = [sum(1 for r in per_prog[folder] if r[1] == k) for k, _, _ in SECTIONS]
        tot = [a + b for a, b in zip(tot, c)]
        anchor = re.sub(r"[^a-z0-9 -]", "", exe.lower()).replace(" ", "-")
        out.append(f"| [{exe}](#{anchor}) | " + " | ".join(map(str, c)) + f" | {sum(c)} |")
    out.append("| **Total** | " + " | ".join(f"**{t}**" for t in tot) + f" | **{sum(tot)}** |")
    out.append("")
    out.append("The tags overlap a little: a review note sometimes explains an older tag in plain words, and one "
               "header summary can name several defects. Treat the counts as a guide.")
    out.append("")
    for folder, exe, what in PROGRAMS:
        out += [f"## {exe}", "", f"*{what}* (`{folder}/src/`)", ""]
        for key, heading, expl in SECTIONS:
            rows = [r for r in per_prog[folder] if r[1] == key]
            if not rows:
                continue
            out += [f"### {heading}: {len(rows)}", "", f"{expl[0].upper() + expl[1:]}.", "",
                    "| ID | Where | Function | What happens |", "|---|---|---|---|"]
            for p, _, ident, ln, fn, body in rows:
                rel = p.relative_to(ROOT).as_posix()
                out.append(f"| {ident} | [{p.name}:{ln}](../{rel}#L{ln}) | {('`' + fn + '`') if fn else '(file)'} | {body} |")
            out.append("")
    (ROOT / "docs" / "BUGS_AND_QUIRKS.md").write_text("\n".join(out) + "\n")
    print("docs/BUGS_AND_QUIRKS.md:", ", ".join(f"{k} {t}" for (k, _, _), t in zip(SECTIONS, tot)))


if __name__ == "__main__":
    main()
