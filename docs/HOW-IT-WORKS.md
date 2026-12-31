# How it works

## End to end

```
 Marauders PvE launcher
   |  downloads  OptiScaler 0.9.5 (libraries, OptiScaler.ini)        from optiscaler/OptiScaler releases
   |             our OptiScaler.dll                                 from this repository's latest release
   |  copies them into the player's own game copy, RaidGame/Binaries/Win64, our DLL named dxgi.dll
   v
 Game starts  -->  Windows (or Wine) loads dxgi.dll from the game's folder
                     |  that is OptiScaler with our menu; it loads the system's real dxgi.dll itself
                     |  and hooks DirectX
                     v
                   Home key  -->  our menu, drawn over the game
                     |                                  |
          OptiScaler settings                    PvE settings
                     |                                  |
                     v                                  v
             OptiScaler.ini                  <project folder>/config and /bridge
             (beside the game)                          |
                     |                                  |  read and written by
                     v                                  v
        upscaling, frame generation,          the game mod  <-->  the mod's server
        low latency, FPS overlay              (raid rules, bots, map, crew, debug tools)
```

The menu has no network connection of its own to the server. It only reads and writes files. The mod and the server
are separate programs that are not part of this repository.

## Which files are ours

Compared with OptiScaler commit 6795f9b (`git diff --stat 6795f9b HEAD`). Everything not listed here is OptiScaler's,
unchanged.

| File | What we did |
|---|---|
| `OptiScaler/menu/marauders/MaraudersMenu.cpp`, `.h` | New. The window: tabs, pages, rows, search, status strip, controller buttons, and the `Host` struct |
| `OptiScaler/menu/marauders/MenuUi.cpp`, `.h`, `MenuFonts.h` | New. Drawing of the controls, the three themes, the built-in font |
| `OptiScaler/menu/marauders/MenuData.h` | New. What an item, card and page are |
| `OptiScaler/menu/marauders/PveStore.cpp`, `.h` | New. Finds the project folder; reads and writes the mod's files |
| `OptiScaler/menu/marauders/Settings.inl` | New. The Advanced pages as tables, and the difficulty presets |
| `OptiScaler/menu/marauders/OptiItems.inl` | New. Items that need OptiScaler's live state |
| `OptiScaler/menu/marauders/CrewSets.inl` | New. The crew list and the saved sets |
| `OptiScaler/menu/marauders/OpenSans-OFL.txt` | The font's licence |
| `OptiScaler/menu/menu_common.cpp`, `.h` | Draws our menu instead of OptiScaler's window; fills `Host`; F9; FPS overlay below the game's top bar |
| `OptiScaler/Config.cpp` | HUDFix follows the frame generation input; borderless from the start for XeFG |
| `OptiScaler/Config.h` | The FPS overlay starts at the top centre |
| `OptiScaler/hooks/FG_Hooks.cpp` | V-Sync settings also work when DirectX runs on Vulkan (Proton) |
| `OptiScaler/OptiScaler.vcxproj` | Adds the new files to the build |
| `.github/workflows/marauders.yml` | New. Builds this fork |
| `tools/marauders-settings.py`, `MARAUDERS-SETTINGS.md` | New. The list of every Advanced setting |
| `README.md`, `MARAUDERS.md`, `docs/` | New documentation. `README-OptiScaler.md` is upstream's README, renamed |

## How the DLL gets into the game

The build produces `OptiScaler.dll`. It is copied into the game's `RaidGame/Binaries/Win64` folder as `dxgi.dll`. The
game asks for `dxgi.dll` (part of DirectX) by name and gets the one in its own folder first. OptiScaler loads the
system's real `dxgi.dll`, passes calls on to it and puts its hooks on DirectX. The game's program file is not changed.

Under Proton, Wine would use its own built-in `dxgi.dll`, so the launcher sets `WINEDLLOVERRIDES=...;dxgi=n,b` (the
game folder's file first) while the menu is installed. The launcher will not install over another tool's `dxgi.dll`.
It records each file it adds in `optiscaler_added.txt`, so that removing takes away exactly those.

On first install the launcher changes a few lines of `OptiScaler.ini`: `Dxgi=false`, the menu key Home, logging on, and
the menu colours. Later updates keep the player's file. The launcher's own Graphics page writes to the same file
(upscaler, frame generation, sharpness, textures).

For DirectX 12 the launcher also places the mod's `plugins/pve_early.asi` and turns on `LoadAsiPlugins`, so that
OptiScaler loads it at start: the mod's upscaling hooks have to be in place before the game creates its device.

## The menu

`menu_common.cpp` is OptiScaler's menu code. Where it drew OptiScaler's window it now calls `RenderMarauders`, which
fills a `Marauders::Host` (what OptiScaler knows, and functions back into it) and calls `Marauders::Draw(host)`.
`MaraudersMenu.cpp` is compiled on its own: it cannot use `menu_common.cpp`'s templates, and most of what it asks of
OptiScaler goes through `Host`. It also reads and writes `Config` settings directly.

- **Basic pages** are drawn by hand in `MaraudersMenu.cpp` (`DrawPicture`, `DrawRate`, `DrawRaid`, `DrawMap`,
  `DrawMenuTab`) and `CrewSets.inl`.
- **Advanced pages** are data. `Settings.inl` holds items, grouped into cards, grouped into pages, and one routine
  draws them all. An item's value is one of our files (`row`), one of OptiScaler's settings (`cfg`), or something live,
  answered through `Host::read` and `write` in `OptiItems.inl`.

| To | Do |
|---|---|
| Add a PvE setting | A `Row` and an `Item` in `Settings.inl`. Make the mod read it |
| Add one of OptiScaler's settings | An `Item` with `&Of<&Config::Name>::cfg` |
| Add something that needs OptiScaler's state | An `Item`, and its case in `OptiItems.inl` |
| Change a Basic page | Its `Draw...` function |

After changing `Settings.inl`, run `python3 tools/marauders-settings.py` and commit the list it writes.

## Reading and writing settings

**OptiScaler's settings** are saved to `OptiScaler.ini` beside the game, one second after the last change and when the
menu closes. There is no Save button. Many count only from the next start; the menu says which.

**PvE settings** are written straight into the mod's project folder. The menu finds it from the first line of
`Mods/PvEMod/dlls/pveproject.txt` beside the game, which the launcher writes. The folder must have a `config` folder in
it. Without it, those settings are dimmed. A file is written to a `.part` file and then moved over the old one, so a
reader never sees half a file. A file that exists but cannot be read is left alone. The menu reads the files again once
a second while open. The `PVE_BRIDGE` environment variable moves the `bridge` folder (for a second game on one PC).

| File | Holds |
|---|---|
| `config/upscaler.txt` | For the mod's upscaler: `mode`, `route`, `preset` or `scale`, `input` |
| `config/ai_tuning.txt` | Raid, enemy, crew and feature settings as `id=number`, only what differs from default |
| `config/map_keys.txt`, `map_layers.txt`, `map_look.txt`, `map_size.txt`, `map_solid.txt`, `map_minimal.txt`, `map_light.txt`, `map_source.txt` | The maps; `map_look.txt` is also the menu's theme |
| `config/raid_length.txt`, `gate_time.txt`, `raid_condition.txt` | The next raid |
| `config/crew_size.txt`, `crew_solid.txt`, `crew_minimal.txt` | The crew health display |
| `config/female_player.txt`, `female_share.txt`, `directx.txt` | Body, share of women, DirectX 11 or 12 |
| `config/sets/` | Your saved sets |
| `bridge/taken_keys.txt` | Written by the mod: keys the game already uses |
| `bridge/debug_cmd`, `debug_said` | A debug tool asked for, and the mod's answer |
| `bridge/god.txt`, `profile_on`, `upscaler_dump`, `upscaler_failed` | Switches the mod looks for, or removes |
| `bridge/crew_ask`, `crew_said`, `crew.json` | A crew order, the answer, and the crew list |

**Debug tools.** A button writes one line to `bridge/debug_cmd`, for example `god`, `givegun STG44`, `soldier 2`. The
mod does it and answers in `bridge/debug_said`, which the Debug tab shows.

**Crew.** An order such as `hire 5` goes into `bridge/crew_ask`. A local part of the mod passes it to the server and
writes back `crew_said` and `crew.json`.

## Keyboard and controller

The input code is OptiScaler's (`menu/input/`): it hooks the window's messages, raw input, DirectInput, XInput,
GameInput and HID, and holds input back from the game while the menu is open. The menu, FPS overlay and frame
generation keys are Windows virtual key codes in `OptiScaler.ini`. We added F9 for the Debug tab, and our own handling
of the controller buttons (`PadInput` in `MaraudersMenu.cpp`); Dear ImGui's keyboard and controller navigation moves
between controls. The controller has not been confirmed in the game.

## Upscaling and frame generation

We did not change OptiScaler's upscalers or frame generators. What differs is how they are fed and set up.

Marauders has no DLSS, FSR or XeSS of its own, so OptiScaler alone has nothing to replace. The **mod** provides it: it
makes the game draw smaller, takes the game's anti-aliasing pass, and hands colour, depth and motion vectors on.

```
 game frame --> the mod takes the anti-aliasing pass
                  |
                  +-- "OptiScaler" route:  calls it as a game would (DLSS, FSR or XeSS) --> OptiScaler runs the
                  |                        upscaler chosen in the menu
                  +-- "Built-in" route:    the mod runs its own copies of FSR or XeSS; OptiScaler sees nothing
```

On the Built-in route OptiScaler's sharpening, custom size and upscaler-fed frame generation do not apply, because the
picture never passes through it.

Frame generation is DirectX 12 only. **FG Input** is how the frame data reaches OptiScaler, **FG Output** is what makes
the extra frames. The usual input is FSR FG: the mod hands over a picture without the HUD, and it works with both routes.

Our changes to OptiScaler's behaviour:

- **HUDFix** follows the input: on for the Upscaler input (that picture has the HUD in it), off for the others.
- **XeFG** holds the game borderless, because it made no frames in exclusive full screen.
- **V-Sync** settings act on the Vulkan present mode when DirectX runs on Vulkan.
- The bottom strip says why frame generation makes no frames.

The launcher sets `Dxgi=false` (no pretending the card is NVIDIA's): with that spoofing on, Marauders hung at start
(seen twice, on an AMD card).

## Why it is built this way

Only reasons that were written down at the time are given here.

| Choice | Why |
|---|---|
| A fork, not an OptiScaler plugin | A plugin can add a page inside OptiScaler's window, but cannot change OptiScaler's own settings. The design needs both |
| Changes to OptiScaler kept to few places | So a newer OptiScaler is easy to merge |
| One menu in place of OptiScaler's | Two places for upscaling settings confused the user. The first combined menu put everything in but ranked nothing, so it was redesigned as tabs with Basic and Advanced pages |
| OptiScaler's names for its settings | So its wiki still helps |
| No Save button | One rule for every setting |
| Credits only on their own page | The project keeps credit text off game screens |
| Menu key Home, not Insert | Many keyboards have no Insert key |
| FPS overlay below the top bar, top centre | At the top it covered the lobby's tabs or the Space Gate countdown; the Mini Map is at the top left |
| A built-in route beside OptiScaler | Not recorded. (An early design did all upscaling in the mod; OptiScaler was later chosen to do it, and both ways remain) |
| Files, not a direct connection, between menu and mod | Not recorded |
| `dxgi.dll` rather than another of the names OptiScaler accepts | Not recorded beyond: the game loads it by name |
| Open Sans Condensed | Not recorded |

## Known limits

- With the released menu and a current mod, F9 does nothing: the mod's old F9 menu is gone, and the key was added to
  this menu after that release.
- The crew orders H and G are keys only.
- Settings are written on the PC the menu runs on. Whether they affect a raid run by a server on another PC has not been
  checked.
