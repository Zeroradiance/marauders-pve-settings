#!/usr/bin/env python3
"""Writes MARAUDERS-SETTINGS.md, the list of every Advanced setting, from menu/marauders/Settings.inl.

Run from anywhere: python3 tools/marauders-settings.py. Run it again after changing Settings.inl.
"""

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SOURCE = (ROOT / "OptiScaler/menu/marauders/Settings.inl").read_text(encoding="utf-8")

TABS = {"picture": "Graphics", "rate": "Frame rate", "raid": "Raid", "crew": "Crew", "map": "Map and HUD",
        "debug": "Debug", "menu": "System"}
TEXT = r'"((?:[^"\\]|\\.)*)"'
NUMBER = r"([^,{}]+)"
ITEM = re.compile(r"\{ " + TEXT + r", '(.)', " + TEXT + ", " + TEXT + ", " + TEXT + ", " + ", ".join([NUMBER] * 4)
                  + ", " + TEXT + ", " + TEXT + ", " + TEXT + ", " + NUMBER + ", " + TEXT)
NEEDS = {"fsr": "FSR", "fg": "frame generation", "optifg": "the Upscaler FG Input", "fsrfg": "FSR FG",
         "xefg": "XeFG", "dlssg": "DLSSG", "dlss": "DLSS"}


def arrays(kind):
    """Every `static const <kind> name[] = { ... };` of the file, by name."""
    return dict(re.findall(r"static const " + kind + r" (\w+)\[\] = \{\n(.*?)\n\};", SOURCE, re.S))


def clean(text):
    return text.replace('\\"', '"').replace("\\n", " ").replace("|", "\\|").strip()


def line(match):
    ident, kind, name, help_, cond, low, high, _step, _default, _fmt, unit, _zero, _f, options = match
    out = f"- **{clean(name) or ident}**"
    if help_:
        out += f": {clean(help_)}"
    notes = []
    if kind == "o" and options:
        notes.append("choices: " + ", ".join(options.split("|")))
    if kind in "sg" and float(low.rstrip("f")) < float(high.rstrip("f")):
        # as the menu words them (Words in MaraudersMenu.cpp)
        a, b = float(low.rstrip("f")), float(high.rstrip("f"))
        if ident in ("mapsolid", "crewsolid"):  # shown as transparency
            a, b = 100 - b, 100 - a
        scale = {"m": 0.01, "pct": 100}.get(unit, 1)
        unit = {"pct": "%", "x": "x", "%": "%", "deg": " deg"}.get(unit, " " + unit if unit else "")
        notes.append(f"{a * scale:g} to {b * scale:g}{unit}")
    if kind == "k":
        notes.append("a key")
    if kind == "b":
        notes.append("a button")
    if cond.startswith("x:"):
        notes.append(cond[2:])
    elif cond.startswith("n:") and cond[2:] in NEEDS:
        notes.append(f"with {NEEDS[cond[2:]]}")
    return out + (f" _({'; '.join(notes)})_" if notes else "")


def main():
    items, cards = arrays("Item"), arrays("Card")
    pages = re.findall(r"\{ " + ", ".join([TEXT] * 5) + r", (cards_\w+),", SOURCE)
    out = ["# Every Advanced setting of the Marauders PvE menu", "",
           "Written by `tools/marauders-settings.py` from `menu/marauders/Settings.inl`; do not edit by hand.",
           "The Basic pages are described in [README.md](README.md)."]
    tab_now, count = None, 0
    for tab, _ident, title, group, intro, card_list in pages:
        if tab != tab_now:
            out += ["", f"## {TABS.get(tab, tab)}"]
            tab_now = tab
        out += ["", f"### {clean(title)} ({clean(group)})", "", clean(intro)]
        for head, item_list in re.findall(r"\{ " + TEXT + r",[^{}]*?(items_\w+),", cards.get(card_list, "")):
            found = ITEM.findall(items.get(item_list, ""))
            if not found:
                continue
            out += ([""] if not head else ["", f"**{clean(head)}**", ""])
            out += [line(m) for m in found]
            count += len(found)
    (ROOT / "MARAUDERS-SETTINGS.md").write_text("\n".join(out) + "\n", encoding="utf-8")
    listed = sum(len(ITEM.findall(body)) for body in items.values())
    print(f"{len(pages)} pages, {count} settings written, {listed} in the file")


if __name__ == "__main__":
    main()
