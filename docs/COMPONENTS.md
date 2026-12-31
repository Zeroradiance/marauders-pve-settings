# Components

Everything the menu uses or is built with. "Why" says only what is known from the code or was written down.

**Supplied by** says how it reaches the player:

- **Ours**: built into our `OptiScaler.dll` (in this repository's releases).
- **0.9.5**: the launcher takes it from OptiScaler's 0.9.5 release.
- **NVIDIA download**: the launcher fetches it from NVIDIA only when asked, after their licence is accepted.
- **Player / system**: part of Windows, Linux, the graphics driver or the game.

Our releases contain only `OptiScaler.dll`, `OptiScaler.ini`, `LICENSE`, `MARAUDERS.md` and four licence texts
(DirectX, FidelityFX, XeSS, Open Sans). The launcher uses only the DLL from it, and takes `OptiScaler.ini`, the other
libraries and the `Licenses` folder from 0.9.5.

## The base and the menu

| Component | What it does | Why | Owner, licence | Supplied by |
|---|---|---|---|---|
| [OptiScaler](https://github.com/optiscaler/OptiScaler), from commit 6795f9b | Hooks DirectX and Vulkan, runs upscalers, frame generation, low latency; has the window we replaced | It already has these, for every card maker. 6795f9b was the build tried in the game | OptiScaler team, GPL-3.0 | Ours |
| Our menu (`menu/marauders/`) | The menu | See [How it works](HOW-IT-WORKS.md) | This fork, GPL-3.0 | Ours |
| [Dear ImGui](https://github.com/ocornut/imgui) 1.92.0 (in development) | Draws windows and controls | OptiScaler's menu is built on it | Omar Cornut, MIT | Ours |
| [FreeType](https://freetype.org) 2.13 | Draws the font | Comes with OptiScaler's Dear ImGui setup | FreeType Project, FreeType License | Ours |
| ImGuiNotify | OptiScaler's pop-up notices (not shown by our menu) | Upstream | TyomaVader, after patrickcjk; see its header | Ours |
| Open Sans Condensed | The menu's font | Not recorded | Open Sans Project Authors, SIL OFL 1.1 | Ours |

## Hooking and graphics

| Component | What it does | Why | Owner, licence | Supplied by |
|---|---|---|---|---|
| [Microsoft Detours](https://github.com/microsoft/Detours) 4.0.1 | Hooks functions | Upstream | Microsoft, MIT | Ours |
| `dxgi.dll` | DirectX's display part; we load under its name | The game loads it by name | Microsoft (Wine or DXVK on Linux) | Player / system |
| DirectX 11 and 12, `D3DCOMPILER_47.dll` | Graphics | The game runs on them | Microsoft | Player / system |
| [DirectX Agility SDK](https://devblogs.microsoft.com/directx/directx12agility/) (`D3D12Core.dll`) | A newer DirectX 12 runtime | Upstream | Microsoft, its own licence | 0.9.5 |
| `d3dx12.h` | DirectX 12 helpers | Upstream | MIT, see the file's header | Ours |
| [Vulkan headers](https://github.com/KhronosGroup/Vulkan-Headers) | Vulkan support | Upstream | Khronos, Apache-2.0 or MIT | Ours |
| [NVAPI](https://github.com/NVIDIA/nvapi) | NVIDIA driver calls | Upstream | NVIDIA, MIT | Ours |

## Upscalers

Which are offered depends on the card and on DirectX 11 or 12.

| Component | What it does | Why | Owner, licence | Supplied by |
|---|---|---|---|---|
| FSR 2.1 and 2.2 | Upscaling | Upstream | AMD, MIT | Ours |
| [FidelityFX SDK](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) (FSR 3.1, FSR 4; `amd_fidelityfx_*.dll`) | Upscaling and AMD frame generation | Upstream. FSR 3.1 also runs on other makers' cards | AMD, MIT source; binaries under the terms in `Licenses` | 0.9.5 (headers are in ours) |
| [XeSS](https://github.com/intel/xess) (`libxess.dll`, `libxess_dx11.dll`) | Intel's upscaler | Upstream | Intel Simplified Software License | 0.9.5 |
| DLSS (`nvngx_dlss.dll`) | NVIDIA's upscaler, RTX cards only | OptiScaler does not carry it | NVIDIA, proprietary | NVIDIA download |
| NVIDIA NGX headers | So OptiScaler can take and make DLSS calls | Upstream | NVIDIA, proprietary | Ours (headers) |

## Frame generation

| Component | What it does | Why | Owner, licence | Supplied by |
|---|---|---|---|---|
| FSR frame generation | Makes extra frames | The usual choice; its input works with both upscaling routes | AMD, as above | 0.9.5 |
| XeFG (`libxess_fg.dll`) | Intel's frame generation | Upstream | Intel | 0.9.5 |
| DLSS frame generation and [Streamline](https://github.com/NVIDIA-RTX/Streamline) 2.14.16 (`sl.*.dll`, `nvngx_dlssg.dll`) | NVIDIA's frame generation; also a way of handing frames over | The DLSSG input and output need them | NVIDIA; Streamline source MIT, frame generation file proprietary | NVIDIA download |
| [dlssg-to-fsr3](https://github.com/Nukem9/dlssg-to-fsr3) (`dlssg_to_fsr3_amd_is_better.dll`) | Answers DLSS frame generation calls with FSR | So the DLSSG output works on cards without it | Nukem9, GPL-3.0 | 0.9.5 |
| Flip Meter, Reprojection | Other generators in OptiScaler's settings | Upstream; not tried | part of OptiScaler | Ours |

## Low latency

| Component | What it does | Why | Owner, licence | Supplied by |
|---|---|---|---|---|
| Anti-Lag 2 headers | AMD's low latency | Upstream | AMD, MIT | Ours; the driver does the work |
| [fakenvapi](https://github.com/optiscaler/fakenvapi) (`fakenvapi.dll`) | Lets Reflex calls drive Anti-Lag 2, XeLL or LatencyFleX | Upstream | MIT | 0.9.5, and code in ours |
| XeLL (`libxell.dll`) | Intel's low latency | Upstream; XeFG needs it | Intel | 0.9.5 |
| [LatencyFleX](https://github.com/ishitatsuyuki/LatencyFleX) | Low latency not tied to a card maker | Upstream | Tatsuyuki Ishi, Apache-2.0 | Ours |

## Small libraries (all upstream's, all in our DLL)

| Library | Use | Licence |
|---|---|---|
| [spdlog](https://github.com/gabime/spdlog) | The log file | MIT |
| [SimpleIni](https://github.com/brofield/simpleini) | Reading and writing `OptiScaler.ini` | MIT |
| [nlohmann/json](https://github.com/nlohmann/json) | JSON | MIT |
| [magic_enum](https://github.com/Neargye/magic_enum) | Names of enum values | MIT |
| [unordered_dense](https://github.com/martinus/unordered_dense) | Fast hash maps | MIT |
| [device_info](https://github.com/GPUOpen-Tools/device_info) | Identifying AMD cards | MIT |
| flag-set-cpp | Sets of flags | MIT |
| sha1 | Checksums | Public domain |

## Building and publishing

| Tool | Use | Why | Supplied by |
|---|---|---|---|
| Visual Studio 2022 tools (MSVC v143, latest C++ standard, Windows 10 SDK) | Compiles the DLL | OptiScaler is a Visual Studio project | GitHub's Windows runner |
| GitHub Actions: `checkout`, `setup-msbuild`, `upload-artifact`, `download-artifact`, GitHub CLI | Builds and drafts releases | No Windows PC needed to build | GitHub |
| clang-format 22 (upstream's check) | Code style | Upstream | GitHub |
| Python 3 | `tools/marauders-settings.py` | Writes the settings list | developer |

## Around the menu

These are not part of this repository.

| Component | What it does for the menu | Owner, licence |
|---|---|---|
| Marauders PvE launcher (Rust) | Downloads, checks, installs and removes the menu; sets the ini defaults and Wine override | the Marauders PvE project; source not public |
| Marauders PvE mod and its server | Hands frames to OptiScaler, reads the PvE files, runs the debug tools and crew orders | the same |
| [UE4SS](https://github.com/UE4SS-RE/RE-UE4SS) | Loads the mod into the game | UE4SS team, see its repository |
| `tar` / `bsdtar` (libarchive) | The launcher unpacks the downloads with it | Windows 10 and later, or the Linux distribution |
| The game, Marauders | | Its publisher. Not included |

### Linux only (the player's own installation)

| Component | What it does |
|---|---|
| [Proton](https://github.com/ValveSoftware/Proton) (Wine) | Runs the Windows game |
| [umu-launcher](https://github.com/Open-Wine-Components/umu-launcher), GPL-3.0 | Starts it under Proton without Steam's own launcher |
| [DXVK](https://github.com/doitsujin/dxvk), zlib | DirectX 11 on Vulkan |
| [vkd3d-proton](https://github.com/HansKristian-Work/vkd3d-proton), LGPL-2.1 | DirectX 12 on Vulkan |
| Mesa `VK_AMD_anti_lag` | Anti-Lag 2 on AMD. Mesa 25.3 to 26.2 needs `ENABLE_LAYER_MESA_ANTI_LAG=1` |
