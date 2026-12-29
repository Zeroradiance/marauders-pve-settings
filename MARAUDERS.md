# The Marauders PvE menu

A changed version of [OptiScaler](https://github.com/optiscaler/OptiScaler), for Marauders PvE. Changed from 2026-12-29
on, starting from OptiScaler commit 6795f9b. Licence: GPL-3.0, the same as OptiScaler (`LICENSE`). No warranty.

One menu on the menu key, with tabs for the picture, the frame rate, the raid, the crew, the map, Debug and the menu
itself. Each tab has an everyday page and named advanced pages, and a search finds any setting. Upscaling and frame
generation themselves are unchanged.

## What was changed

| Where | What |
|---|---|
| `OptiScaler/menu/marauders/` | New: the menu, how it is drawn, its font, its settings and the files of Marauders PvE |
| `OptiScaler/menu/menu_common.cpp`, `.h` | The main window draws our menu instead of OptiScaler's |
| `OptiScaler/Config.cpp` | With XeFG set, the game starts borderless |
| `OptiScaler/OptiScaler.vcxproj` | The new files |
| `.github/workflows/marauders.yml` | New: builds this branch |

## Where the settings go

Everything saves by itself. OptiScaler's settings go into `OptiScaler.ini` a second after the last change and when the
menu closes. Ours go straight into the files of the Marauders PvE folder, which is found through
`Mods/PvEMod/dlls/pveproject.txt` beside the game. Without that folder our settings are dimmed.

## Not available yet

These are shown, dimmed, as "Not built yet": part of OptiScaler's less used settings, the Debug test tools, the crew
list, hiring and crew orders. Tabs added by OptiScaler plugins and OptiScaler's own notices are not shown.

## Keeping it up

**A change:** edit, `clang-format -i` the changed files, push `marauders-menu`. The **Marauders menu** run holds the
build (`OptiScaler-marauders`). Try it: zip it into `downloads/optiscaler/ours/` of the Marauders PvE folder, press
**Update** in the launcher with the game closed, and take the zip out again afterwards.

**A release:** `git tag marauders-<next number> && git push origin marauders-<next number>`. The run makes a **draft**
release with the zip. Try that zip the same way, then publish the draft on the Releases page. The launcher takes the
latest published release. To withdraw one, delete it and the one before is the latest again.

**A newer OptiScaler:** once, `git remote add upstream https://github.com/optiscaler/OptiScaler.git`; then
`git fetch upstream && git merge upstream/master`. Conflicts should only be in the files in the
table above. Give settings upstream added a place in `menu/marauders/Settings.inl`, and put the new commit in the first
paragraph here (the launcher reads it).

**Newer library files:** the launcher takes them from one fixed OptiScaler release: `BASE` in
`crates/pve-app/src/optiscaler.rs` of Marauders PvE. Move it only after trying that release with our build.

Every Advanced setting with its help text is in [MARAUDERS-SETTINGS.md](MARAUDERS-SETTINGS.md); after changing
`menu/marauders/Settings.inl`, run `python3 tools/marauders-settings.py`. How the menu, the launcher and the upscaler fit
together is written up in the `docs/` folder of [Marauders PvE](https://github.com/Zeroradiance/Marauders-PvE/tree/rust-rewrite/docs).

## Font

The menu's font is Open Sans Condensed, under the SIL Open Font License
(`OptiScaler/menu/marauders/OpenSans-OFL.txt`, also in the `Licenses` folder of each build).

No NVIDIA program files are in this repository's Marauders changes or in its builds.
