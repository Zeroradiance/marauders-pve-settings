# Testing on Windows

**Nothing here has been run on Windows**: not the menu, not the launcher, not the mod. The steps come from reading the
code and from how it behaves on Linux. Lines marked *(unverified)* are expectations, not observations. Please report
where this guide is wrong.

## What you need

- Windows 10 or 11, and your own copy of Marauders.
- A build of the menu (see [Build and release](BUILD-AND-RELEASE.md)).
- OptiScaler 0.9.5, the `.7z` from <https://github.com/optiscaler/OptiScaler/releases/tag/v0.9.5>.
- For upscaling and the PvE pages to **do** anything: the Marauders PvE mod, which is not in this repository. Without
  it you can test that the menu loads, opens, draws and saves.

Do not use this with the online game. OptiScaler warns that it can trigger anti-cheat and get an account banned.

## Choose a way

**A. With the Marauders PvE launcher**, if you have it: make your game copy, turn **Upscaling** on under Graphics, then
start the game. To test a build other than the release, put its zip in `downloads\optiscaler\ours\` and press
**Update**. *(unverified on Windows, including how the launcher starts the game there)*

**B. By hand**, below.

## Install by hand

1. **Work on a copy** of the game folder, not Steam's. The folder used here is `RaidGame\Binaries\Win64` inside it.
2. **Back up**: copy that `Win64` folder somewhere else.
3. If it already has a `dxgi.dll`, stop: another tool is using that name.
4. From the OptiScaler 0.9.5 archive copy into `Win64`: every `.dll`, the `.ini` files, the `Licenses` folder and the
   `D3D12_Optiscaler` folder.
5. Delete the `OptiScaler.dll` you just copied. Copy **our** `OptiScaler.dll` there and rename it to **`dxgi.dll`**.
6. In `OptiScaler.ini` set:

   | Section | Line |
   |---|---|
   | `[Spoofing]` | `Dxgi=false` |
   | `[Log]` | `LogToFile=true` and `LogLevel=2` |
   | `[Menu]` | `ShortcutKey=0x24` (Home; otherwise the menu key is Insert) |

7. Start the game. *(unverified: whether it can be started from a copy without the launcher)* Windows may warn about the
   DLL because it is not signed, and antivirus software may object to a `dxgi.dll` that hooks a game.

### PvE pages without the mod

To see the Raid, Crew, Map and Debug pages enabled, make an empty folder with `config` and `bridge` folders in it, and
write its full path as the only line of `Win64\Mods\PvEMod\dlls\pveproject.txt`. The menu then writes its files there,
where you can check them. Nothing in the game changes. *(unverified)*

## What to check

Try DirectX 11 first, then DirectX 12 (add `-dx12` to the game's start options).

| Check | Expected *(unverified on Windows)* |
|---|---|
| The game starts and reaches its main menu | No black screen or crash |
| Menu key | Our menu (MARAUDERS logo), not OptiScaler's window. The same key or Close closes it |
| Mouse and keyboard | Work in the menu; the game does not react underneath |
| Controller, once the menu is open | LB/RB tabs, A choose, B back, Y find. **Not confirmed on any system** |
| Window size | Fits the screen; text readable. Try your resolution and the Menu Scale bar |
| **Graphics** | Rows respond. With the mod: each upscaler and quality step changes the picture and the bottom strip |
| **Frame rate** | FPS limit, V-Sync and the FPS overlay do what they say; the overlay clears the game's top bar. Frame generation is DirectX 12 only |
| **Raid, Crew, Map** | With the mod: a change counts when the menu says. Without it: files appear in your test folder |
| **Debug** | F9 opens it (builds from `debug-menu-rust` or later, not release `marauders-1`). With the mod, on foot in a raid: a tool answers on the page |
| **System** | A new key works; a key the game uses is refused (needs the mod); Credits is readable |
| Saving | Change something, close the game, start again: it is still set. `OptiScaler.ini` shows it |
| Find a setting, Reset this page | Both work |
| Cards | If you can, try AMD, NVIDIA and Intel. DLSS has never been run with this menu |

## Logs

| File | Where |
|---|---|
| `OptiScaler.log` | `Win64` (rewritten at each start) |
| `upscaler.log` | the mod's `bridge` folder, if you have the mod |

In `OptiScaler.log`, look for lines with `Marauders menu:`. They say whether the mod's folder was found.

## Undo

Close the game. Delete the game copy's `Win64` folder and put your backup back. With the launcher: turn **Upscaling**
off, which removes what it added.

## What to report

Issues are switched off on this repository at the moment, so send your report to whoever gave you this guide. Include:

- Windows version, graphics card, driver version, resolution, full screen or borderless, DirectX 11 or 12;
- which build (release number or commit) and which way you installed;
- what you did, what you expected, what happened, and a screenshot;
- `OptiScaler.log`. Read it first: it contains folder paths, which may include your Windows user name.

Do not attach game files.
