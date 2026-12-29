# The Marauders PvE menu

A changed version of [OptiScaler](https://github.com/optiscaler/OptiScaler), for Marauders PvE. Changed from 2026-12-29
on, starting from OptiScaler commit 6795f9b. Licence: GPL-3.0, the same as OptiScaler (`LICENSE`). No warranty.

One menu on the menu key, with tabs for the picture, Marauders PvE's own settings, all of OptiScaler's settings, Debug
and Credits, and a search over all of them. Upscaling and frame generation themselves are unchanged.

## What was changed

| Where | What |
|---|---|
| `OptiScaler/menu/marauders/` | New: the menu, the settings files of Marauders PvE, the list of its settings |
| `OptiScaler/menu/menu_common.cpp`, `.h` | The main window draws our menu; OptiScaler's boxes became its pages |
| `OptiScaler/OptiScaler.vcxproj` | The new files |
| `.github/workflows/marauders.yml` | New: builds this branch |

## Where the settings go

OptiScaler's stay in `OptiScaler.ini`, written by Save Settings. Ours go straight into the files of the Marauders PvE
folder, which is found through `Mods/PvEMod/dlls/pveproject.txt` beside the game. Without that folder our pages are dimmed.

## Not available yet

These are shown, dimmed, with the reason: frame generation inputs of our own (FSR first, then DLSSG), the Debug tools
that are still Lua, and crew orders.

No NVIDIA program files are in this repository's Marauders changes or in its builds.
