# Marauders PvE menu

The in-game settings menu for Marauders PvE, an offline PvE version of the game Marauders. It is a changed copy of
[OptiScaler](https://github.com/optiscaler/OptiScaler): OptiScaler does the upscaling and frame generation, and this
fork replaces its window with one menu for the graphics, the frame rate, the raid, the crew, the map and the debug
tools.

This is not OptiScaler and not supported by the OptiScaler team, so please do not send them problems with this menu. OptiScaler's own README is kept as [README-OptiScaler.md](README-OptiScaler.md); what it says about
downloads, installing and support is about OptiScaler, not about this menu.

## Status

| | |
|---|---|
| Linux (Proton) | Used in the game on an AMD Radeon RX 7900 XT, mostly DirectX 12. Not every control has been tried |
| Windows | **Not tried at all.** See [the Windows testing guide](docs/TESTING-WINDOWS.md) |
| NVIDIA cards | DLSS has never been run with this menu |
| Intel cards | Not tried |
| Published release | `marauders-2` |

## Getting it

You do not need to download anything from here. The Marauders PvE launcher installs it:

1. In the launcher, open **Graphics** and turn **Upscaling** on. The launcher downloads this menu from this
   repository's latest release, and the libraries it needs from OptiScaler 0.9.5, and puts them into your own copy of
   the game. It does not touch Steam's copy.
2. Start the game from the launcher.

The menu comes with upscaling. Turning **Upscaling** off removes it again (your settings are kept for next time).

A newer menu is not fetched by itself: with the game closed, press **Update** on the launcher's OptiScaler card.

The launcher and the game mod are not part of this repository, and their source is not public. No game files are in
this repository or in its releases.

## Opening it

Press **Home** (the launcher sets this; a hand-installed OptiScaler uses **Insert**). The launcher can set another
key. On the released version there is no controller button that opens it.

| Controller, once open | |
|---|---|
| LB, RB | Change tab |
| A | Choose |
| B | Back or close |
| Y | Find a setting |
| Left, right | Change a value |

The controller controls are written in the code but have not been confirmed in the game.

## The pages

Each tab has a **Basic** page and named **Advanced** pages. **Find a setting** searches all of them. **Reset this
page** puts a Basic page back to default. Changes save themselves. The strip at the bottom shows what is running:
upscaler, render size, DirectX, frame generation, low latency and frame time.

| Tab | Basic | Advanced |
|---|---|---|
| Graphics | Upscale with (OptiScaler or Built-in), quality, upscaler, input, sharpness, texture filtering, field of view, motion blur, mask | Upscaler, DLSS, sharpness, size, textures, view, magnifier, init flags, inputs and spoofing, barriers |
| Frame rate | FPS limit, V-Sync, low latency, frame generation, HUDFix, DirectX 11 or 12, FPS overlay and its position | Frame rate, latency, frame generation and each generator, the overlay and its look |
| Raid | Difficulty, raid length, when the Space Gate arrives, raid conditions, rival crews, Red Baron, loot | Rules, numbers, loot and gear, enemies, ships, recoil, tools, saved sets |
| Crew | Your crew: hire, let go, who comes, who has the guns | How they fight, your gunner, your ship |
| Map and HUD | Mini map and full map, theme, size, transparency, tasks, crew health, hints, death screen | Map, marks and layers, crew health, hints and lore, lobby |
| Debug | Test tools | Fault finding |
| System | Keys, menu size, theme | Keys and colours, favourites, status and log. Credits has its own page |

**F9** opens the Debug tab. The keys for the menu, the FPS overlay, frame generation and the
map are set under **System**. A key the game or another action already uses is refused.

Raid, Crew, Map and Debug settings belong to the Marauders PvE mod. If the menu cannot find the mod, they are dimmed.
Some things show as **Not built yet**: some of OptiScaler's less used settings and the crew's orders in a raid (hold,
follow, go). OptiScaler's
plugin tabs and its own on-screen notices are not shown.

Every Advanced setting with its help text is in [MARAUDERS-SETTINGS.md](MARAUDERS-SETTINGS.md).

The other documents in the top folder and in `plugin_sdk/` are OptiScaler's own, left as they are:
[Config.md](Config.md) (the settings file; where it speaks of the in-game menu or the Insert key, it means
OptiScaler's), [Features.md](Features.md), [Issues.md](Issues.md), [Spoofing.md](Spoofing.md),
[Changelog.md](Changelog.md) (stops at OptiScaler 0.7.8 and does not list our changes),
[CONTRIBUTING.md](CONTRIBUTING.md) and the [plugin SDK](plugin_sdk/README.md) (a plugin's tab does not appear in
this menu).

## Developers

- [How it works](docs/HOW-IT-WORKS.md): the whole chain, which files are ours, and why things are as they are.
- [Components](docs/COMPONENTS.md): every library and tool, its licence, and who supplies it.
- [Build and release](docs/BUILD-AND-RELEASE.md)
- [Windows testing guide](docs/TESTING-WINDOWS.md)

## Licence and credit

GPL-3.0, the same as OptiScaler ([LICENSE](LICENSE)). No warranty. Changed from 2026-12-29 on, starting from
OptiScaler commit 6795f9b.

The upscaling, frame generation, latency work and most of the code here are **OptiScaler's**, by cdozdil, FakeMichau
and everyone who has worked on it; their thanks list is in [README-OptiScaler.md](README-OptiScaler.md). The menu's
font is Open Sans Condensed, under the SIL Open Font License. Other libraries are listed in
[Components](docs/COMPONENTS.md).
