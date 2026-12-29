# Every Advanced setting of the Marauders PvE menu

Written by `tools/marauders-settings.py` from `menu/marauders/Settings.inl`; do not edit by hand.
The Basic pages are described in the Marauders PvE documentation.

## Graphics

### Upscaler (Graphics)

What enlarges the picture, and how it is tuned.

**Backend**

- **Upscaler backend**: OptiScaler is the default. Without it, our mod draws with AMD's or Intel's own files: no OptiScaler sharpening, custom size or upscaler-fed frame generation _(choices: OptiScaler, Without OptiScaler)_
- **Upscaler**: Which of our mod's own upscalers draws _(choices: FSR 2.3, FSR 3.1, FSR 4, FSR 4 small model, XeSS)_
- **In use now**: What is enlarging the picture now

**Upscaler**

- **Upscaler**: What enlarges the picture. The same choice as Upscaler under Basic _(choices: FSR 4.1.2, FSR 3.1.6, XeSS, FSR 2.2, DLSS)_
- **FFX Upscaler**: Which version of AMD's FSR does the work _(choices: FSR 4.1.2, FSR 3.1.6, FSR 2.3.4; with FSR)_
- **Render -> Output**: The size the game draws, and the size you see
- **Upscaler Debug View**: Lays FSR's working pictures over the game: movement top left, blending top right _(with FSR)_

**Dx11 with Dx12**

- **Don't Use NTShared**: How DirectX 11 pictures are handed to a DirectX 12 upscaler. On is the safe way

**FSR 4**

- **FSR4 Preset**: FSR 4 tuned for one quality step: 0 native, 1 Quality, 2 Balanced, 3 Performance. Default follows your Quality _(choices: Default, Preset 0, Preset 1, Preset 2, Preset 3, Preset 4, Preset 5)_
- **FSR4 Model**: Which FSR 4 network runs. INT8 is the lighter one, for older cards. Auto picks for your card _(choices: Auto, FP8, INT8, INT8 RDNA2, INT8 Lite)_
- **Input Color Space**: How colours are handed to FSR 4. Change it only if colours look wrong _(choices: Linear (Default), Non-Linear, Non-Linear sRGB, Non-Linear PQ)_
- **Watermark**: Shows a small FSR 4 mark, to prove it is running

**FSR 3 tuning**

- **Stability**: Sets the sliders for a calm picture that may smear a little _(a button)_
- **Motion**: Sets the sliders for a clean picture in movement that may shimmer a little _(a button)_
- **Default**: Puts the FSR 3 sliders back _(a button)_
- **Velocity Factor**: Lower: calmer bright spots, more smearing. Higher: less smearing, more shimmer _(0 to 1)_
- **Reactive Scale**: Higher values cut smearing behind moving things _(0 to 1)_
- **Shading Scale**: How quickly changes in light are picked up _(0 to 1)_
- **Acc. Added Per Frame**: How fast newly uncovered parts of the picture fill in. Lower cuts smearing _(0 to 1)_
- **Min. Disocclusion Acc.**: Higher calms white flicker around thin swaying things. Too high smears _(-1 to 1)_

**XeSS**

- **Network Models**: Which XeSS network runs. Hardly makes a difference _(choices: KPSS, SPLAT, MODEL_3, MODEL_4, MODEL_5, MODEL_6)_
- **Dump (Shift+Del)**: Saves what XeSS works with to files, for fault reports
- **frames**: How many frames that save covers

**Vulkan with Dx12**

- **Use CopyResource for Inputs**: Another way to copy pictures in, for Vulkan games
- **Use CopyResource for Output**: Another way to copy pictures out, for Vulkan games

**Ray reconstruction**

- **Ray Reconstruction**: Cleans up ray tracing. Marauders has no ray tracing _(choices: Auto, Off, XeSS, FSR 4)_

### DLSS (Graphics)

NVIDIA's models. All of this needs an RTX card.

**DLSS presets**

- **Render Presets Override**: Use the DLSS model chosen here, not NVIDIA's own pick
- **Override Preset**: One DLSS model for every quality step _(choices: DEFAULT, PRESET A, PRESET B, PRESET C, PRESET D, PRESET E, PRESET F, PRESET G, PRESET H, PRESET I, PRESET J, PRESET K, PRESET L, PRESET M, PRESET N, PRESET O, Latest)_
- **Apply Changes**: Starts DLSS again with these choices _(a button)_

**Preset for each quality**

- **DLAA Preset**: DLSS model at Native AA _(choices: DEFAULT, PRESET J, PRESET K, PRESET L, PRESET M, Latest)_
- **UltraQ Preset**: DLSS model at Ultra Quality _(choices: DEFAULT, PRESET J, PRESET K, PRESET L, PRESET M, Latest)_
- **Quality Preset**: DLSS model at Quality _(choices: DEFAULT, PRESET J, PRESET K, PRESET L, PRESET M, Latest)_
- **Balanced Preset**: DLSS model at Balanced _(choices: DEFAULT, PRESET J, PRESET K, PRESET L, PRESET M, Latest)_
- **Perf Preset**: DLSS model at Performance _(choices: DEFAULT, PRESET J, PRESET K, PRESET L, PRESET M, Latest)_
- **UltraP Preset**: DLSS model at Ultra Performance _(choices: DEFAULT, PRESET J, PRESET K, PRESET L, PRESET M, Latest)_
- **Use Generic App Id with DLSS**: Try this if NVIDIA's app keeps putting its own model back

**DLSS ray reconstruction presets**

- **Render Presets Override**: The same, for ray tracing clean-up
- **Override Preset**: One ray reconstruction model for every step _(choices: DEFAULT, PRESET A, PRESET B, PRESET C, PRESET D, PRESET E, PRESET F, Latest)_
- **DLAA Preset**: Ray reconstruction model at Native AA _(choices: DEFAULT, PRESET D, PRESET E, PRESET F, Latest)_
- **UltraQ Preset**: Ray reconstruction model at Ultra Quality _(choices: DEFAULT, PRESET D, PRESET E, PRESET F, Latest)_
- **Quality Preset**: Ray reconstruction model at Quality _(choices: DEFAULT, PRESET D, PRESET E, PRESET F, Latest)_
- **Balanced Preset**: Ray reconstruction model at Balanced _(choices: DEFAULT, PRESET D, PRESET E, PRESET F, Latest)_
- **Perf Preset**: Ray reconstruction model at Performance _(choices: DEFAULT, PRESET D, PRESET E, PRESET F, Latest)_
- **UltraP Preset**: Ray reconstruction model at Ultra Performance _(choices: DEFAULT, PRESET D, PRESET E, PRESET F, Latest)_

**Through our mod**

- **Our pick of NVIDIA's model**: Letters are NVIDIA's own names for its models _(choices: NVIDIA's choice, J, K, L, M)_

### Sharpness (Graphics)

One sharpener is enough. If two are on, they add up.

**Sharpness**

- **Override**: Use the strength set here, not the one the game sends
- **Strength**: How much the picture is sharpened. The same as Sharpness under Basic _(0 to 1)_
- **Method**: Which sharpener runs. The upscaler's own is fine for most people _(choices: Upscaler's default, RCAS, Depth Aware (RCAS), Depth Aware (DAS), Neural (BaBa), OptiSharpen)_
- **Clamp Output**: Stops bright halos around edges
- **In use now**: The strength at work now

**Change with movement**

- **Enable Motion Adaptive Sharpness**: Sharpen more or less where the picture moves
- **MotionSharpness**: Below 0 = softer in movement, above 0 = sharper _(-1 to 1)_
- **MotionThreshold**: How much must move before it counts. Higher ignores small movement _(0 to 100)_
- **MotionRange**: How gently the change comes in. Higher is smoother _(0.01 to 100)_
- **MAS Debug**: Paints it: red is sharpened more, green less

**Contrast**

- **Contrast Enabled**: Holds sharpening back where light meets dark
- **Contrast**: How much it holds back _(0 to 2)_

**Depth Aware**

- **Depth Bias**: Higher: less flicker, softer edges. Lower: finer detail, more noise _(0.0001 to 0.003)_
- **Depth Scale**: Higher: fewer halos around objects. Lower: sharper edges _(25 to 400)_
- **Reset Depth Values**: Puts both depth sliders back _(a button)_

**Neural (BaBa)**

- **Neural Model**: A sharpens evenly, B favours edges _(choices: Model A (standard), Model B (edge-enhanced))_
- **Edge Response**: How strongly edges are treated _(-1 to 1)_
- **Debug View**: Shows what the sharpener changes in place of the picture _(choices: Normal, Sharpening map, Residual map)_
- **Reset Neural Values**: Puts the neural sliders back _(a button)_

**OptiSharpen**

- **Model**: Natural is balanced. B50-E1 has fewer dark outlines. Crisp is the sharpest _(choices: Natural D10, B50-E1, Crisp D10 p50)_
- **Texture Strength**: Brings out fine texture, even with Strength at 0 _(0 to 3)_
- **Light**: Fine texture, light _(a button)_
- **Strong**: Fine texture, strong _(a button)_
- **Limiter Preset**: For OptiScaler's testers _(choices: PRODUCTION, LOW-P OFF, ALL OFF; only in OptiScaler test builds)_
- **Strength PRODUCTION**: For OptiScaler's testers _(0 to 1; only in OptiScaler test builds)_
- **Strength LOW-P OFF**: For OptiScaler's testers _(0 to 1; only in OptiScaler test builds)_
- **Strength ALL OFF**: For OptiScaler's testers _(0 to 1; only in OptiScaler test builds)_
- **Show Preset Name**: For OptiScaler's testers _(only in OptiScaler test builds)_
- **Debug View**: Shows what the sharpener changes in place of the picture _(choices: Normal, Sharpening map, Change magnitude)_
- **Reset OptiSharpen Values**: Puts the OptiSharpen settings back _(a button)_

**Other sharpening**

- **Game sharpening**: 0 = none (default). Counters the soft look of the game's anti-aliasing; 0.5-1 is a good range, higher can look grainy _(0 to 2)_
- **Built-in sharpening**: Runs after any upscaler _(0 to 1)_
- **Built-in method**: RCAS is the one FSR uses. CAS is AMD's older one
- **Ours, where it moves**: Below 0 = softer in motion _(-1 to 1)_

### Size and scaling (Graphics)

The exact size the game draws. Quality under Basic is enough for most people.

**Upscale ratio override**

- **Override all**: One size for every quality step. Wins over Quality under Basic
- **Override per quality preset**: A size of its own for each quality step
- **All Ratios**: Shrink by this much. 1.5 on 2560x1440 draws 1707x960 _(1 to 3)_
- **DLAA**: Shrink at Native AA _(1 to 3)_
- **Quality**: Shrink at Quality _(1 to 3)_
- **Balanced**: Shrink at Balanced _(1 to 3)_
- **Performance**: Shrink at Performance _(1 to 3)_
- **Ultra Quality**: Shrink at Ultra Quality _(1 to 3; our mod never asks for it)_
- **Ultra Performance**: Shrink at Ultra Performance _(1 to 3; our mod never asks for it)_
- **Enable Extended Limits**: Lets the sliders here go further than is sensible

**Output scaling**

- **Enable**: Enlarges past your screen, then shrinks back: sharper, but slower
- **Downscaler**: What shrinks it back _(choices: FSR1, Bicubic, Lanczos3, MAGIC)_
- **Ratio**: How far past your screen. Below 1 is cheaper, above 1 sharper _(0.5 to 3)_
- **Apply Change**: Starts it with these values _(a button)_
- **Output scaling is**: What it is doing now

**Dynamic resolution limits**

- **DRS Override Minimum**: The smallest size a game may drop to
- **DRS Override Maximum**: The largest size a game may use

**The mod's and the game's own size**

- **Quality**: The same as Quality under Basic _(choices: Native AA, Ultra quality, Quality, Balanced, Performance)_
- **Custom size**: In place of Quality. DLSS takes only 50, 58, 67 and 100 _(49 to 100)_
- **Game render scale**: 0 = default resolution scale (its Settings slider). 50-100 renders at that % and upscales (with TAAU on); it then overrides the game's slider until you restart the game _(0 to 100)_
- **Game upscaling (TAAU)**: Off = default. Below 100 % resolution scale the image is upsampled inside the anti-aliasing (temporal upsampling): sharper and without speckles. No change at 100 %

### Textures (Graphics)

How sharp or calm surfaces are. Counts from the next start or a new size.

**Mipmap bias**

- **Mipmap Bias**: Below 0 = sharper, busier textures. Above 0 = softer, calmer _(-15 to 15)_
- **Reset**: Back to default _(a button)_
- **Calculate Mipmap Bias**: Starts the calculator below over from your screen's width _(a button)_
- **MB Fixed Override**: The same value for every texture
- **MB Scale Override**: Multiplies the game's value instead of adding to it
- **MB Override All Textures**: Changes every texture, not only the ones the game sharpened
- **Current**: The value at work now

**Mipmap calculator**

- **Display Width**: Your screen's width
- **Render Width**: The width the game draws
- **Upscaler Quality**: Works the width out from a quality step _(choices: Ultra Performance, Performance, Balanced, Quality, Ultra Quality, DLAA)_
- **Upscaler Ratio**: Works the width out from a ratio _(1 to 3)_
- **Mipmap Bias**: The value that fits _(-15 to 0)_
- **Use Value**: Puts the result in Mipmap Bias _(a button)_

**Anisotropic filtering**

- **Force Anisotropic Filtering**: Keeps floors sharp when seen at a slant. 16 is best and costs little _(choices: Auto, 1, 2, 4, 8, 16)_
- **Modify Compare**: Also for textures used in shadow tests
- **Modify Min/Max**: Also for the lowest and highest filters
- **Skip Point Filters**: Leaves pixel-exact textures alone

**Built-in**

- **Our texture softness**: Above 0 = softer and calmer, below 0 = sharper and busier _(-3 to 3)_
- **Our sharp floors at a slant**: Up to 16x _(0 to 16)_

### View (Graphics)

What you see and how it moves.

**Your eyes**

- **Field of view**: 0 = default. 70-120 widens or narrows the view (values under 70 count as 70). Untested _(0 to 120 deg)_
- **Aim zoom**: 1 = default zoom when aiming, 0 = no FOV change when aiming, between = less zoom. Untested _(0 to 1)_
- **Motion blur**: Smears the picture as you turn
- **First-person mask**: On = the game's. Off = hidden. The mask and goggles frame you see in raids; hide it for VR (UEVR), where it sits in front of your eyes

### Magnifier (Graphics)

A magnifying glass, to compare settings closely.

**Magnifier**

- **Enable Magnifier**: A magnifying glass over the game, to compare settings
- **Size**: How large the glass is _(5 to 50)_
- **Zoom Factor**: How much it enlarges _(2 to 20)_
- **Border Size**: How thick its edge is _(0 to 2)_

**Position**

- **Static Pos X**: Where it sits, across _(0 to 100)_
- **Static Pos Y**: Where it sits, down _(0 to 100)_
- **Cursor Offset X**: How far beside the pointer _(-300 to 300)_
- **Cursor Offset Y**: How far below the pointer _(-300 to 300)_
- **Set Static Position**: Keeps the glass in one place _(a button)_
- **Reset Static Position (Follow Cursor)**: Lets it follow the pointer again _(a button)_

### Init Flags and Masks (Compatibility)

Only if the picture looks wrong. Marauders needs none of these today.

**Init Flags**

- **Auto Exposure**: Try this if colours flicker or things smear
- **Depth Inverted**: How the game counts depth. Leave it alone
- **HDR**: Try this if the picture has a purple tint
- **Jitter Cancellation**: Mends movement that shakes slightly
- **Display Res. MV**: Movement at full screen size. Wrong here blurs the top left of the screen
- **Dynamic Res. (DRS)**: For games that change size while you play

**Reactive mask**

- **Disable Reactive Mask**: Ignores the game's mask of see-through things
- **Use Reactive Mask as Transparency Mask**: Uses that mask for glass and smoke too
- **React. Mask Bias**: How strongly the mask counts _(0 to 0.9)_
- **Use Binary Reactive Mask**: The mask is all or nothing

**FSR Common Settings**

- **Use FSR Input Values**: Use the camera values the game sends to FSR

**FoV & Camera Values**

- **Use Vert. Fov**: Give the view as a height
- **Use Horz. Fov**: Give the view as a width
- **Vert. FOV**: How tall the view is _(0 to 180)_
- **Horz. FOV**: How wide the view is _(0 to 180)_
- **Camera Near**: The nearest thing drawn _(0.1 to 500000)_
- **Camera Far**: The furthest thing drawn _(0.1 to 500000)_
- **Reset Camera Values**: Back to the game's values _(a button)_
- **Now**: What is used now

### Upscaler Inputs and Spoofing (Compatibility)

How OptiScaler gets into the game. Counts from the next start.

**Upscaler Inputs**

- **FSR2**: Listen for FSR 2 from the game
- **FSR3**: Listen for FSR 3 from the game
- **FFX**: Listen for newer FSR from the game

**Spoofing**

- **DXGI Spoofing**: Tells the game you have an NVIDIA card. Froze Marauders at start when tried
- **Ntdll Hooks**: On: watches the game load files through ntdll. Off: through kernel32, which a few games need
- **VLK Spoofing**: Pretends to be an NVIDIA card in Vulkan games _(Vulkan games only)_
- **VLK Extension Spoofing**: The same, for Vulkan extensions _(Vulkan games only)_
- **Disable Overlays**: Keeps Steam's and others' overlays out

**Startup**

- **Load ASI plugins**: Loads extra .asi files. Our DirectX 12 start needs this on
- **Disable Splash message**: Hides OptiScaler's message at start
- **Check for Update**: Looks for a newer OptiScaler at start
- **Open release page**: Opens OptiScaler's downloads in your browser _(a button)_

**Shaders**

- **Use Precompiled Shaders**: Uses ready-made shaders, for a faster start

**Active Quirks**

- **Changed by OptiScaler for this game**: Settings OptiScaler changed because it knows the game

**Loaded ASI Plugins**

- **Plugins**: Extra files loaded now

### Resource Barriers and Root Signatures (Compatibility)

For fault finding with an OptiScaler developer. Leave on AUTO.

**Resource Barriers**

- **Color**: State of the colour picture. Leave on AUTO _(choices: AUTO, COMMON, VERTEX_AND_CONSTANT_BUFFER, INDEX_BUFFER, RENDER_TARGET, UNORDERED_ACCESS, DEPTH_WRITE, DEPTH_READ, NON_PIXEL_SHADER_RESOURCE, PIXEL_SHADER_RESOURCE, STREAM_OUT, INDIRECT_ARGUMENT, COPY_DEST, COPY_SOURCE, RESOLVE_DEST, RESOLVE_SOURCE, RAYTRACING_ACCELERATION_STRUCTURE, SHADING_RATE_SOURCE, GENERIC_READ, ALL_SHADER_RESOURCE, PRESENT, PREDICATION, VIDEO_DECODE_READ, VIDEO_DECODE_WRITE, VIDEO_PROCESS_READ, VIDEO_PROCESS_WRITE, VIDEO_ENCODE_READ, VIDEO_ENCODE_WRITE)_
- **Depth**: State of the depth picture. Leave on AUTO _(choices: AUTO, COMMON, VERTEX_AND_CONSTANT_BUFFER, INDEX_BUFFER, RENDER_TARGET, UNORDERED_ACCESS, DEPTH_WRITE, DEPTH_READ, NON_PIXEL_SHADER_RESOURCE, PIXEL_SHADER_RESOURCE, STREAM_OUT, INDIRECT_ARGUMENT, COPY_DEST, COPY_SOURCE, RESOLVE_DEST, RESOLVE_SOURCE, RAYTRACING_ACCELERATION_STRUCTURE, SHADING_RATE_SOURCE, GENERIC_READ, ALL_SHADER_RESOURCE, PRESENT, PREDICATION, VIDEO_DECODE_READ, VIDEO_DECODE_WRITE, VIDEO_PROCESS_READ, VIDEO_PROCESS_WRITE, VIDEO_ENCODE_READ, VIDEO_ENCODE_WRITE)_
- **Motion**: State of the movement picture. Leave on AUTO _(choices: AUTO, COMMON, VERTEX_AND_CONSTANT_BUFFER, INDEX_BUFFER, RENDER_TARGET, UNORDERED_ACCESS, DEPTH_WRITE, DEPTH_READ, NON_PIXEL_SHADER_RESOURCE, PIXEL_SHADER_RESOURCE, STREAM_OUT, INDIRECT_ARGUMENT, COPY_DEST, COPY_SOURCE, RESOLVE_DEST, RESOLVE_SOURCE, RAYTRACING_ACCELERATION_STRUCTURE, SHADING_RATE_SOURCE, GENERIC_READ, ALL_SHADER_RESOURCE, PRESENT, PREDICATION, VIDEO_DECODE_READ, VIDEO_DECODE_WRITE, VIDEO_PROCESS_READ, VIDEO_PROCESS_WRITE, VIDEO_ENCODE_READ, VIDEO_ENCODE_WRITE)_
- **Exposure**: State of the brightness picture. Leave on AUTO _(choices: AUTO, COMMON, VERTEX_AND_CONSTANT_BUFFER, INDEX_BUFFER, RENDER_TARGET, UNORDERED_ACCESS, DEPTH_WRITE, DEPTH_READ, NON_PIXEL_SHADER_RESOURCE, PIXEL_SHADER_RESOURCE, STREAM_OUT, INDIRECT_ARGUMENT, COPY_DEST, COPY_SOURCE, RESOLVE_DEST, RESOLVE_SOURCE, RAYTRACING_ACCELERATION_STRUCTURE, SHADING_RATE_SOURCE, GENERIC_READ, ALL_SHADER_RESOURCE, PRESENT, PREDICATION, VIDEO_DECODE_READ, VIDEO_DECODE_WRITE, VIDEO_PROCESS_READ, VIDEO_PROCESS_WRITE, VIDEO_ENCODE_READ, VIDEO_ENCODE_WRITE)_
- **Mask**: State of the mask. Leave on AUTO _(choices: AUTO, COMMON, VERTEX_AND_CONSTANT_BUFFER, INDEX_BUFFER, RENDER_TARGET, UNORDERED_ACCESS, DEPTH_WRITE, DEPTH_READ, NON_PIXEL_SHADER_RESOURCE, PIXEL_SHADER_RESOURCE, STREAM_OUT, INDIRECT_ARGUMENT, COPY_DEST, COPY_SOURCE, RESOLVE_DEST, RESOLVE_SOURCE, RAYTRACING_ACCELERATION_STRUCTURE, SHADING_RATE_SOURCE, GENERIC_READ, ALL_SHADER_RESOURCE, PRESENT, PREDICATION, VIDEO_DECODE_READ, VIDEO_DECODE_WRITE, VIDEO_PROCESS_READ, VIDEO_PROCESS_WRITE, VIDEO_ENCODE_READ, VIDEO_ENCODE_WRITE)_
- **Output**: State of the finished picture. Leave on AUTO _(choices: AUTO, COMMON, VERTEX_AND_CONSTANT_BUFFER, INDEX_BUFFER, RENDER_TARGET, UNORDERED_ACCESS, DEPTH_WRITE, DEPTH_READ, NON_PIXEL_SHADER_RESOURCE, PIXEL_SHADER_RESOURCE, STREAM_OUT, INDIRECT_ARGUMENT, COPY_DEST, COPY_SOURCE, RESOLVE_DEST, RESOLVE_SOURCE, RAYTRACING_ACCELERATION_STRUCTURE, SHADING_RATE_SOURCE, GENERIC_READ, ALL_SHADER_RESOURCE, PRESENT, PREDICATION, VIDEO_DECODE_READ, VIDEO_DECODE_WRITE, VIDEO_PROCESS_READ, VIDEO_PROCESS_WRITE, VIDEO_ENCODE_READ, VIDEO_ENCODE_WRITE)_

**Root Signatures**

- **Restore Compute Root Signature**: Puts the game's compute setup back after upscaling. Try it if effects vanish
- **Restore Graphic Root Signature**: Puts the game's drawing setup back after upscaling. Try it if things vanish

## Frame rate

### Frame rate, V-Sync (Frames)

How many frames, and when they are shown.

**Game settings**

- **No frame limit**: Takes off the game's cap (144 at most) and its smoothing, which holds you near 120
- **Frame rate smoothing**: Default, holds you near 120
- **DirectX**: 12 is experimental

**Frame rate**

- **FPS Limit**: Holds the game to this many frames a second. 0 = no limit. The same as FPS Limit under Basic _(0 to 200)_
- **Reset Limit**: Takes the limit off _(a button)_
- **Current method**: What is holding the frame rate now

**VRR frame cap calculator**

- **Refresh Rate**: How many times a second your screen refreshes
- **Calculated cap**: A limit just under the refresh rate, so a G-Sync or FreeSync screen stays smooth
- **Set as FPS Limit**: Uses that number as the limit _(a button)_

**V-Sync**

- **V-Sync Through**: Which part handles V-Sync on Linux. Vulkan is the default _(choices: DXGI, Vulkan)_
- **Override Vsync**: Use the V-Sync chosen here, not the game's
- **V-Sync On**: No tearing, a little more delay
- **V-Sync Off**: Least delay, may tear
- **Sync Int.**: 2 and 3 hold the frame rate to a half or a third of the screen's. 0 is V-Sync Off _(choices: 0, 1, 2, 3)_
- **Reset**: Back to the game's V-Sync _(a button)_
- **Present Mode**: How frames are handed to the screen. Immediate: least delay. FIFO: no tearing. Mailbox: between them _(choices: Default, Immediate, Mailbox, FIFO, FIFO Relaxed, FIFO Latest Ready)_
- **Present mode asked for**: What the game asked for

### Low latency (Frames)

The delay between your mouse and the screen.

**Low latency**

- **Active input**: Where the timing comes from
- **Active output**: What is cutting the delay now
- **Input**: Which timing to listen to _(choices: Auto, FSR Anti-Lag 2.0, Reflex, XeLL, UeLowLatency)_
- **Output**: Which method cuts the delay _(choices: Auto, LatencyFleX 1, LatencyFleX 2, FSR Anti-Lag 2.0, XeLL, Reflex, FPS Limiter)_
- **Force State**: Off, on, or as the game says _(choices: Follow in-game, Force Disable, Force Enable)_
- **LatencyFleX 1 mode**: How hard LatencyFleX 1 pushes. Aggressive may stutter _(choices: Conservative, Aggressive, Reflex ID)_

### Frame generation (Frames)

Puts made frames between the drawn ones. DirectX 12 only.

**Which FG Input is in use**

- **Upscaler input**: From OptiScaler's upscaler. The HUD is in its picture, so HUDFix is on
- **FSR FG input**: Our mod hands frames over as an FSR frame generation game would, without the HUD
- **XeFG input**: The same, as an XeSS frame generation game would. Not with XeFG as FG Output
- **DLSSG input**: The same, as a DLSS frame generation game would, through Streamline

**Frame generation**

- **FG Input**: How our mod hands each frame to OptiScaler. It does not change what makes the frames _(choices: None, Upscaler, DLSSG via Streamline, DLSSG via Nvngx, FSR 3.1 FG, FSR 3.0 FG, XeFG)_
- **FG Output**: What OptiScaler makes the added frames with _(choices: None, FSR FG, DLSSG, XeFG, Reprojection (WIP), Flip Meter (WIP))_
- **FG Nvngx Replacement**: What stands in for NVIDIA's on another card _(choices: None (Real DLSSG), Nukem's, Enabler, FSR 3/4 FG)_
- **FSR FG Provider**: Which copy of AMD's frame generation is used _(choices: Default; with FSR FG)_
- **Status**: Whether frames are being made now
- **Show Detected UI**: Paints what it takes for the HUD pink. Only the HUD should be pink _(with frame generation)_
- **Draw UI over**: Try this if the HUD goes missing _(with frame generation)_
- **UI Premult. alpha**: Turn off if the HUD is too bright _(with frame generation)_

**Overlap (experimental)**

- **Overlap**: Starts on the next frame before this one is shown _(choices: Off, Safe (3X and up), Aggressive (2X too))_
- **Overlap**: The same, for Vulkan games _(Vulkan games only)_
- **Max overlapped frames**: How many frames may overlap _(0 to 8)_

**Advanced**

- **Skip Reset**: Ignores the game's signal that the view jumped _(with frame generation)_
- **Frame Ahead**: How many frames it may run ahead. May stop it switching on and off; may cause faults _(with frame generation)_
- **FT Input**: Where frame times come from. Try another if frames come unevenly _(choices: Input, Opti, Zero; with frame generation)_
- **Hud Cutoff**: How different a spot must be to count as HUD _(0 to 1; with FSR FG)_

**For games with their own frame generation**

- **Disable UI texture**: Ignores the game's HUD picture
- **Disable HUDless**: Ignores the game's picture without HUD
- **Depth as ValidNow**: Keeps a copy of the depth picture. Uses more video memory
- **Velocity as ValidNow**: Keeps a copy of the movement picture. Uses more video memory
- **HUDless as ValidNow**: Keeps a copy of the picture without HUD. Uses more video memory
- **Accept First HUDless**: Uses only the first picture without HUD
- **Skip Config for HUDless**: Skips it at setup
- **Skip Dispatch for HUDless**: Skips it on each frame
- **Fix broken visuals**: Copies the depth picture. Mends broken pictures on some AMD cards, may stutter
- **Override XeFG Ratio**: How many frames XeFG makes in games that bring it
- **Override DLSSG Ratio**: How many frames DLSSG makes in games that bring it
- **Force Dynamic MFG**: Lets the number of made frames change by itself
- **DMFG FPS Target**: The frame rate it aims for _(0 to 200)_
- **Apply Target**: Uses that target _(a button)_
- **Reset Target**: Takes the target off _(a button)_

### OptiFG (Frames)

How the HUD is kept out of the made frames.

**OptiFG settings**

- **HUDFix**: Keeps the HUD from ghosting. The same as HUDFix under Basic
- **Limit**: How many tries before it takes the picture without HUD. High values may crash
- **Res**: Starts the count again _(a button)_
- **Extended**: Looks at more kinds of picture. May crash or slow down
- **Immediate Capture**: Takes the picture earlier. Finds more, also wrong ones
- **Scale Depth to fix DLSS RR**: Mends depth for DLSS ray reconstruction
- **Flip (Unity)**: Turns movement and depth the right way up, for Unity games
- **Flip HUDless**: Turns the picture without HUD the right way up
- **Flip Use Offset**: Moves it by the difference in height
- **UI Texture**: For Vulkan games _(Vulkan games only)_
- **Unblend UI**: For Vulkan games _(Vulkan games only)_

**Advanced**

- **Disable HUDFix Resource Tracking**: Lighter on the processor, but the HUD may ghost
- **Resource Blocking**: Leaves out rarely used pictures. Try it if the HUD flickers
- **Relaxed Resource Check**: Also takes pictures up to 32 pixels off in size
- **FG Create List**: Writes down which pictures it finds
- **FG Use List**: Uses only the pictures on that list
- **Reset List**: Empties the list _(a button)_
- **FG Scale Depth Max**: Depth is divided by this
- **FG Use Mutex for Present**: Keeps frame generation and the game in step. Off may crash

**Tracking**

- **Always Track Heaps**: Watches more of the game's memory. Slower
- **Disable RTV Tracking**: Leaves out render targets
- **Disable SRV Tracking**: Leaves out textures being read
- **Disable UAV Tracking**: Leaves out textures being written
- **Disable OM Tracking**: Leaves out targets as they are set
- **Disable SCR Tracking**: Leaves out compute tables
- **Disable SGR Tracking**: Leaves out drawing tables
- **Disable DI Tracking**: Leaves out plain draws
- **Disable DII Tracking**: Leaves out indexed draws
- **Disable Dispatch Tracking**: Leaves out compute work

**HUDless resources (list made by FG Create List)**

- **1a2b3c4d, 2560x1440**: A picture without HUD that was found, and how often
- **Clear**: Empties the list _(a button)_

### FSR (FG Output)

Settings of FSR FG as FG Output.

**FSR FG settings**

- **FFX FG Version**: Which version of AMD's frame generation _(choices: FSR 4.0.0, FSR 3.1.6)_
- **Frame Gen**: 2X = one made frame after each drawn one
- **Allow Async**: Faster on some cards, but may crash together with a steady HUD
- **Disable HW Flip Metering**: Uses software timing in place of the card's

**Debug**

- **Debug View**: Shows the working pictures of frame generation
- **Enable Watermark**: Shows AMD's mark on made frames
- **FG Only Generated**: Shows only the made frames, to look for faults
- **Debug Reset Lines**: Marks frames where it started afresh
- **Debug Tear Lines**: Marks tearing
- **Debug Pacing Lines**: Marks uneven timing

**FG rectangle**

- **Rect Left**: Left edge of the part that gets made frames
- **Rect Top**: Top edge of that part
- **Rect Width**: Width of that part
- **Rect Height**: Height of that part
- **Reset FG Rect**: Back to the whole screen _(a button)_

**Frame pacing tuning**

- **Enable Tuning**: Use the timing values below
- **Safety Margins in ms**: Spare time kept before each frame. OptiScaler uses 0.01, AMD 0.1
- **Variance Factor**: How much uneven frame times count _(0 to 1)_
- **Enable Hybrid Spin**: Rests the processor while waiting. The frame rate may climb slowly
- **Hybrid Spin Time**: How long it stays awake first. Not below 2 _(0 to 100)_
- **Enable WaitForSingleObjectOnFence**: Another way of waiting that rests the processor
- **Apply Timing Changes**: Uses the timing values above _(a button)_

### XeFG (FG Output)

Settings of XeFG as FG Output.

**XeFG settings**

- **Ignore Init Checks**: Starts XeFG even if its own checks say no. May crash
- **Frame Gen**: 2X = one made frame after each drawn one, 3X two, 4X three
- **Dynamic MFG**: Changes the number of made frames by itself to hold a target
- **Target FPS**: The frame rate it aims for _(0 to 200)_
- **Use as FPS limit**: Also holds the frame rate at the target
- **Rounding**: Which side of the target it may land on _(choices: At most target, Around target, At least target)_
- **Allow 1X**: Makes none when the game is fast enough alone
- **Debug View**: Shows XeFG's working pictures
- **Force Borderless**: XeFG makes no frames in full screen, so it is held on while XeFG is the FG Output
- **UI Composition**: Leaves the HUD out of the made frames. Try it if a see-through HUD breaks up

**XeFG rectangle**

- **Rect Left**: Left edge of the part that gets made frames
- **Rect Top**: Top edge of that part
- **Rect Width**: Width of that part
- **Rect Height**: Height of that part
- **Reset FG Rect**: Back to the whole screen _(a button)_

### DLSS, Flip Meter (FG Output)

Settings of DLSSG as FG Output, and of the Flip Meter.

**DLSSG settings**

- **Frame Gen**: 2X = one made frame after each drawn one, 3X two, 4X three
- **Force Dynamic MFG**: Changes the number of made frames by itself to hold a target
- **DMFG FPS Target**: The frame rate it aims for _(0 to 200)_
- **Reset Target**: Takes the target off _(a button)_
- **Use Game's Reflex Markers**: Uses the game's own timing marks _(the game sends none)_

**Flip Meter settings**

- **Frame Gen**: How many frames the card's own pacing adds
- **Constant FPS**: One steady frame rate, filled up with made frames. Set it a little under your refresh rate _(0 to 480)_
- **Driver pacing**: Whether the driver spaces the frames
- **Latency**: The delay measured
- **Create .reg file**: Writes the file Windows needs to switch driver pacing on _(a button)_

**Nvngx FG replacement**

- **Enable Debug View**: Shows its working pictures
- **Interpolated frames only**: Shows only the made frames
- **FFX FG**: Which version of AMD's frame generation stands in _(choices: FSR 4.0.0, FSR 3.1.6)_
- **Change FG**: Switches to that version _(a button)_
- **Allow Async**: Faster on some cards, may crash with a steady HUD
- **Debug View**: Shows AMD's working pictures
- **Enable Watermark**: Shows AMD's mark on made frames

**Dispatch flags**

- **Raw DispatchFlags**: All the switches below as one number
- **Show Debug**: Needed for the views below to show
- **Antighosting (GB)**: Less smearing around moving things
- **Temporal HUD pin**: Holds the HUD still over time
- **HUD interpolation**: Makes frames of the HUD too
- **Ignore UI texture**: Ignores the game's HUD picture
- **Pin backbuffer**: Holds on to the last finished picture
- **Antighosting red tint**: Tints where smearing was cut
- **Antighosting split screen**: Half the screen with, half without
- **Frame index line**: A line that shows which frame this is
- **HUD detection**: Shows what it takes for the HUD
- **Disocclusion tint**: Tints parts that were just uncovered
- **Artifacts detection**: Shows where it sees faults
- **Camera MV debug**: Shows camera movement
- **Generic visualization**: A general working view

### Reprojection (FG Output)

Moves the last picture with your mouse. Still being made by OptiScaler.

**Reprojection settings**

- **Reprojection**: Moves the last picture along with your mouse, to feel quicker
- **Active**: Working now
- **State**: What it is doing
- **Follow**: Follow the mouse or the game's camera _(choices: Auto, Mouse, Game camera)_
- **Edge fill**: What fills the edges that open up _(choices: Unmoved image, Soft edge, Strech edge, Debug)_
- **Edge blend**: How the edge is blended _(choices: Dithering, Noise, Crossfade, None)_

**Hands and weapon**

- **Show static elements**: Paints what is kept still
- **Depth cutoff**: Closer than this stays still, like your hands _(0 to 1)_
- **Cutoff expand**: Grows the still part by a few pixels _(0 to 8)_

**Filling the gaps**

- **Remember surroundings**: Fills gaps from what you just looked at
- **Auto (distance scale)**: Works out distances by itself
- **Distance scale**: Distances by hand _(0 to 10000)_

**Mouse**

- **Read mouse as late as possible**: Cuts the delay a little more
- **Detect third person**: Stops following the mouse in third person
- **Sees**: First or third person

**Game camera**

- **Keep up with**: How much of the movement it follows _(choices: Turning and moving, Turning only, around the character, Turning only)_
- **Auto (longest wait)**: Works out the wait by itself
- **Longest wait**: How long a frame may wait for the camera _(0 to 10)_
- **Unreal Engine camera**: Whether the game's camera was found
- **Game camera search**: How the search is going

### FPS Overlay (Appearance)

What it shows and where.

**FPS overlay**

- **FPS Overlay Enabled**: Shows the frame rate over the game
- **Horizontal**: One line in place of a list
- **Overlay Position**: Which corner it sits in _(choices: Top Left, Top Right, Bottom Left, Bottom Right, Top Center, Bottom Center, Custom)_
- **Overlay Type**: How much it shows _(choices: Just FPS, Simple, Detailed, Detailed + Graph, Full, Full + Graph, Low latency timings, Custom)_
- **Horizontal Position**: Across, when the position is Custom _(0 to 1)_
- **Vertical Position**: Down, when the position is Custom _(0 to 1)_
- **Scale**: How large it is _(0.5 to 3)_

**Rows**

- **FPS**: A row with the frame rate
- **Upscale Ratio**: A row with the size drawn
- **Frame Time**: A row with milliseconds a frame
- **Frame Time Graph**: Frame times as a line
- **Upscaler Time**: A row with the upscaler's own time
- **Upscaler Time Graph**: The upscaler's time as a line
- **Low Latency Timings**: A row with the delay
- **FPS Row**: What the first row says _(choices: Just FPS, With Frame Time, With Average FPS)_
- **Row Spacing**: Space between rows _(-1 to 32)_
- **Hide API**: Leaves out DirectX or Vulkan
- **Hide Upscaler**: Leaves out the upscaler's name
- **Upscale Ratio in Presets**: Adds the size to every type
- **Hide Averages**: Leaves out the averages
- **Reset Spacing**: Puts the rows back _(a button)_

### Customise (Appearance)

Letters, colours and ready-made looks.

**Presets**

- **Default**: A ready-made look _(a button)_
- **Classic**: A ready-made look _(a button)_
- **Afterburner**: A ready-made look _(a button)_
- **Strip**: A ready-made look _(a button)_
- **Lemon zest**: A ready-made look _(a button)_

**Layout**

- **Compact Labels**: Shorter names
- **Background Alpha**: How solid its background is _(0 to 1)_
- **Graph Height**: How tall the lines are _(0.5 to 3)_
- **Corner Rounding**: Round corners _(0 to 16)_

**Text**

- **Font**: The letters it uses _(choices: Menu font, Bahnschrift, Consolas, Segoe UI)_
- **Custom Font File**: A custom font file
- **Font Size**: Size of the letters _(7 to 48)_
- **Letter Spacing**: Space between letters _(-2 to 8)_
- **Label Size**: Size of the names _(0.5 to 2)_
- **Value Size**: Size of the numbers _(0.5 to 2)_
- **Update Interval**: How often the numbers change, in milliseconds _(0 to 1000)_
- **Text Shadow**: Makes it readable over a bright picture _(choices: Off, Shadow, Outline)_
- **Shadow Strength**: How dark that shadow is _(0 to 1)_

**Colors**

- **Use Theme**: Takes the colours from Theme and color
- **Labels**: Colour of the names
- **Values**: Colour of the numbers
- **Graph**: Colour of the lines
- **Background**: Colour of the background
- **Shadow**: Colour of the shadow
- **Reset Appearance**: Puts its whole look back _(a button)_

**Share settings**

- **Copy Code**: Copies this look as a code you can send _(a button)_
- **Paste Code**: Uses a code someone sent you _(a button)_

## Raid

### Rules (The raid)

How the next raid is played.

**The next raid**

- **Raid length**: How long the next raid lasts _(choices: Default (25 min), 15 min, 30 min, 45 min, 60 min, 90 min, 120 min, No limit)_
- **Space gate arrives**: When the way out opens _(choices: Default (5 min in), At once, 5 min in, 10 min in, 15 min in)_
- **Raid conditions**: Changes some of the settings here for one raid; yours come back after it _(choices: Normal, Baron hunt, Hunted, Busy sky, Capital ships, Baron's last stand, Minefield, Lockdown, Prison riot, Wandering squads, Scavenger's luck)_
- **Women among enemies and crew**: People made from now on _(0 to 100)_

**What happens**

- **Rival crews in space**: Off = no rival ships, boarding or ship fights
- **Busy start: rivals come at you sooner**: Rival crews launch within 15 s, the first ship fight comes after 5-15 s, and one crew attacks you after 15 s of flying. On by default: players asked for faster action.
- **Location difficulty tiers**: Mines get fewer guards; the Navy Outpost, Capital Ship, Planet Killer and Fortress more and better kitted; mid stations unchanged. Takes effect at the next station you visit. Untested
- **Retake squads**: Clear most of a station's guards and, a minute or two later, a better-kitted squad comes in to retake it and hunts you; bigger at harder stations, none at mines. Once per station a raid. Untested
- **Keep contract progress when you die**: A death ends the raid as a disconnect so contracts, campaign and XP count; your gear is still lost. Untested
- **Soldiers speak**: Voice lines of the AI

### How many (The raid)

Lower numbers also give a better frame rate.

**Rival crews**

- **Rival crews in each raid**: 0 = every free player slot (11). _(0 to 30)_
- **People in a rival crew**: The next raid rolls a number between the two _(1 to 6)_
- **Stations a crew raids before leaving**: The next raid rolls a number between the two _(1 to 6)_
- **Station space per crew**: Lower = big stations hold more crews before others look elsewhere _(5000 to 60000 m2)_
- **How much a busy station puts crews off**: 1 = not at all (crews go by size alone); lower = crews spread out more _(0.05 to 1)_

**Fights between other crews**

- **Fights between other crews per raid**: Other crews fighting each other where you can see. 0 = none _(0 to 20)_
- **Time between those fights**: Each time somewhere between the two _(20 to 900 s)_
- **Ships on each side in those fights**: 1 = one on one; more = a battle _(1 to 8)_

**Guards and civilians**

- **Guards at a mid-size station**: Small stations get as few as half, big ones up to 1.5x. Takes effect at the next station you visit _(0 to 40)_
- **Civilians at mines, ports and prisons**: Miners, workers and prisoners who run instead of fighting. Per station, from the next station you enter. 0 = none _(0 to 10)_
- **Most enemies awake around you**: More crews wait aboard their ship until some are down. Lower = better frame rate. 0 = no limit _(0 to 40)_
- **Far-off guards sleep beyond**: Guards at peace this far from you stop until you come back. 0 = never (costs frame rate) _(0 to 40000 m)_
- **Guards run when their leader dies**: 0 = they never run _(0 to 180 s)_
- **Running guards fight back this close**: Closer than this they turn and shoot _(0 to 3000 m)_

**Places**

- **Downed Capital Ship location odds**: 1 = default (about 3 raids in 10 on the Penal map, 1 in 5 on the Asteroid map). 3 = about half to two thirds, 20 = nearly every raid, 0 = never. Higher also means fewer decorations, minefields and Mini Mines there. _(0 to 50)_

### Loot, gear, traders (The raid)

What lies around, what people carry, what is for sale.

**Loot**

- **Floor loot**: 1 = default odds. Lower = spawners skipped; higher = empty spawners roll again. _(0 to 3x)_
- **Loot on bodies**: 1 = normal. Scales the meds and items in a guard's or rival's bag (not their ammo) and the chance of a pocket item. Takes effect for bodies rolled after the change _(0 to 3x)_

**What enemies and recruits carry**

- **Gear follows your level**: 1 = on: better-armed enemies and recruits as you level up. 0 = off: the same odds at every level
- **Typical gear at level 1**: 0 = the cheapest gear in the game, 1 = the dearest. Most people roll a bit below this _(0 to 1)_
- **Typical gear at the top level**: Raise both to make everyone better armed _(0 to 1)_
- **Share of people below the typical gear**: 0.7 = most are worse armed than the typical gear for your level; lower = tougher _(0 to 1)_
- **Chance of any gear at all**: The odd geared rival early on, or a poorly armed one late _(0 to 0.5)_

**Traders**

- **Traders sell more gear**: Most guns, armour, helmets and bags, unlocked by faction level (boss gear stays loot). Turning it off needs a restart
- **Trader prices**: 100 = default prices. Higher makes buying a pricier route than looting; your faction discount still applies _(50 to 400 %)_

### Side by side (Enemies)

The four kinds of enemy, one column each.

- **How often soldiers miss**: Lower = better shots. Most of the difference is between 0.45 and 0.85 _(0 to 1)_
- **How often elite guards miss**: Lower = better shots. Most of the difference is between 0.45 and 0.85 _(0 to 1)_
- **How often bosses miss**: Lower = better shots. Most of the difference is between 0.45 and 0.85 _(0 to 1)_
- **How often rival crews miss**: Lower = better shots. Most of the difference is between 0.45 and 0.85 _(0 to 1)_
- **Time to shoot after spotting you**: Each time somewhere between the two _(0 to 4 s)_
- **Time to shoot after spotting you**: Each time somewhere between the two _(0 to 4 s)_
- **Time to shoot after spotting you**: Each time somewhere between the two _(0 to 4 s)_
- **Time to shoot after spotting you**: Each time somewhere between the two _(0 to 4 s)_
- **Time to spot you**: 1 = normal. Higher = slower to notice you _(0.2 to 4)_
- **Time to spot you**: 1 = normal. Higher = slower to notice you _(0.2 to 4)_
- **Time to spot you**: 1 = normal. Higher = slower to notice you _(0.2 to 4)_
- **Time to spot you**: 1 = normal. Higher = slower to notice you _(0.2 to 4)_
- **How far they can see**: Beyond this they do not see you _(2000 to 30000 m)_
- **How far they can see**: Beyond this they do not see you _(2000 to 30000 m)_
- **How far they can see**: Beyond this they do not see you _(2000 to 30000 m)_
- **How far they can see**: Beyond this they do not see you _(2000 to 30000 m)_
- **How wide they can see**: To each side of where they look _(20 to 120 deg)_
- **How wide they can see**: To each side of where they look _(20 to 120 deg)_
- **How wide they can see**: To each side of where they look _(20 to 120 deg)_
- **How wide they can see**: To each side of where they look _(20 to 120 deg)_
- **How well they hear**: 1 = normal. Higher = they hear you from further away _(0 to 2)_
- **How well they hear**: 1 = normal. Higher = they hear you from further away _(0 to 2)_
- **How well they hear**: 1 = normal. Higher = they hear you from further away _(0 to 2)_
- **How well they hear**: 1 = normal. Higher = they hear you from further away _(0 to 2)_
- **How badly they guess where a sound came from**: 0 = they know exactly where you are _(0 to 3)_
- **How badly they guess where a sound came from**: 0 = they know exactly where you are _(0 to 3)_
- **How badly they guess where a sound came from**: 0 = they know exactly where you are _(0 to 3)_
- **How badly they guess where a sound came from**: 0 = they know exactly where you are _(0 to 3)_
- **Speed moving sideways or backwards**: Compared to walking forwards (1 = just as fast) _(0.1 to 1)_
- **Speed moving sideways or backwards**: Compared to walking forwards (1 = just as fast) _(0.1 to 1)_
- **Speed moving sideways or backwards**: Compared to walking forwards (1 = just as fast) _(0.1 to 1)_
- **Speed moving sideways or backwards**: Compared to walking forwards (1 = just as fast) _(0.1 to 1)_

### Personalities (Enemies)

Each enemy has one of eight characters.

- **Timid: boldness**: Higher = uses cover less and pushes toward you more _(0.1 to 4)_
- **Timid: stays in the open**: Higher = fights longer without cover _(0.1 to 4)_
- **Timid: runs to check noises**: Chance they run (not walk) to a noise they heard _(0 to 1)_
- **Cowardly: boldness**: Higher = uses cover less and pushes toward you more _(0.1 to 4)_
- **Cowardly: stays in the open**: Higher = fights longer without cover _(0.1 to 4)_
- **Cowardly: runs to check noises**: Chance they run (not walk) to a noise they heard _(0 to 1)_
- **Sneaky: boldness**: Higher = uses cover less and pushes toward you more _(0.1 to 4)_
- **Sneaky: stays in the open**: Higher = fights longer without cover _(0.1 to 4)_
- **Sneaky: runs to check noises**: Chance they run (not walk) to a noise they heard _(0 to 1)_
- **Steady: boldness**: Higher = uses cover less and pushes toward you more _(0.1 to 4)_
- **Steady: stays in the open**: Higher = fights longer without cover _(0.1 to 4)_
- **Steady: runs to check noises**: Chance they run (not walk) to a noise they heard _(0 to 1)_
- **Defensive: boldness**: Higher = uses cover less and pushes toward you more _(0.1 to 4)_
- **Defensive: stays in the open**: Higher = fights longer without cover _(0.1 to 4)_
- **Defensive: runs to check noises**: Chance they run (not walk) to a noise they heard _(0 to 1)_
- **Aggressive: boldness**: Higher = uses cover less and pushes toward you more _(0.1 to 4)_
- **Aggressive: stays in the open**: Higher = fights longer without cover _(0.1 to 4)_
- **Aggressive: runs to check noises**: Chance they run (not walk) to a noise they heard _(0 to 1)_
- **Fearless: boldness**: Higher = uses cover less and pushes toward you more _(0.1 to 4)_
- **Fearless: stays in the open**: Higher = fights longer without cover _(0.1 to 4)_
- **Fearless: runs to check noises**: Chance they run (not walk) to a noise they heard _(0 to 1)_
- **Reckless: boldness**: Higher = uses cover less and pushes toward you more _(0.1 to 4)_
- **Reckless: stays in the open**: Higher = fights longer without cover _(0.1 to 4)_
- **Reckless: runs to check noises**: Chance they run (not walk) to a noise they heard _(0 to 1)_

**Talking**

- **Hurt, timid enemies beg for their life**: Chance, once per person, near you and under a quarter health. They hold fire, then run. 0 = never _(0 to 1)_
- **Begging starts below this share of health**: How badly hurt they must be _(0.05 to 0.6)_
- **Bold enemies taunt after a kill or a hit**: Chance each time (and not too often). 0 = silent _(0 to 1)_

### Aim (Enemies)

Counts for every enemy, on top of Side by side.

**How good they are**

- **How different enemies' aim is**: 0 = every enemy aims equally well. Higher = some are sharpshooters, some are bad shots _(0 to 1)_
- **Their worst possible aim**: Lower = even their worst shots are fairly accurate (lowering this makes them harder) _(0.3 to 1.5)_
- **Worse aim at long range**: How much more they miss for every 10 metres away you are _(0 to 0.5)_
- **Good and bad moments**: How much an enemy's aim gets better or worse from moment to moment _(0 to 1)_
- **Length of a good or bad moment**: Each time somewhere between the two _(0.5 to 30 s)_

**The first shots**

- **Time to get their aim in**: After spotting you, enemies miss more until this time has passed _(0 to 6 s)_
- **How badly the first shots miss**: 1 = no worse than usual. Higher = first shots miss more _(1 to 4)_

**What throws them off**

- **Worse aim while they move**: 1 = no effect. Higher = they miss more while walking or running _(1 to 3)_
- **Worse aim when you move**: 1 = no effect. Higher = moving makes you harder to hit _(1 to 3)_
- **Worse aim right after being hit**: 1 = no effect. Higher = getting shot throws their aim off more _(1 to 3)_
- **How long being hit throws them off**: Then their aim is back to normal _(0 to 6 s)_

**Pauses**

- **Pauses in their shooting**: Share of the time an enemy who can see you holds fire. Their aim stops getting worse past a point; this keeps making them easier. Raising their worst possible aim above 0.85 adds pauses too _(0 to 0.8)_
- **Length of a pause**: Each time somewhere between the two _(0.1 to 5 s)_

### Moving (Enemies)

How they move in a fight and between fights.

**In a gunfight**

- **Time between side-steps**: In a gunfight, enemies step left and right to be harder to hit _(0.2 to 10 s)_
- **Side-step length**: Each time somewhere between the two _(50 to 1500 m)_
- **Speed while shooting and moving**: 1 = slow. Higher = they move faster while firing _(1 to 3.5)_
- **Longest time crouching in the open**: Then they stand up again _(0 to 6 s)_
- **Time standing before crouching again**: Higher = they crouch less often _(0 to 30 s)_
- **Close noise that starts a fight**: Any noise you make this close makes them attack straight away _(50 to 1000 m)_

**Coming for you**

- **Time between moves toward you**: When they've lost sight of you _(1 to 20 s)_
- **How close they get to where they last saw you**: Lower = they come right up to the spot _(100 to 2000 m)_

**Walking**

- **Walking speed**: When patrolling and walking around _(1 to 3)_
- **Fastest leg movement**: Caps the two speeds above so legs never cycle unnaturally fast _(1 to 2.5)_

### Cover (Enemies)

When they hide, where, and what they do there.

**Going for cover**

- **Chance they look for cover**: 0 = never, 1 = always. Bold enemies use cover less _(0 to 1)_
- **Chance they look for cover after being hit**: 0 = never, 1 = always _(0 to 1)_
- **Chance they run to cover while you can see them**: Running is faster but they can't shoot. Otherwise they walk and shoot _(0 to 1)_
- **Chance they run to cover while hidden from you**: Otherwise they walk _(0 to 1)_
- **Running speed**: How fast they run to cover _(300 to 800)_
- **Time fighting in the open before trying cover again**: Lower = they go back to cover sooner _(0 to 20 s)_
- **How often they look for cover**: Lower = they react quicker, and it costs a little speed _(0.25 to 6 s)_

**Which cover**

- **How far they look for cover**: Cover further off is not looked at _(200 to 3000 m)_
- **How far they look when nothing is nearby**: Only while you can't see them _(200 to 5000 m)_
- **Furthest cover they'll go to while you can see them**: Lower = they only take cover close by _(200 to 3000 m)_
- **Longest run to cover while you can see them**: After this they give up and fight _(0.5 to 10 s)_
- **How much they avoid low cover**: 0 = low cover is as good as tall cover. Higher = they prefer tall cover _(0 to 2000)_
- **How near and far from you their cover may be**: Each time somewhere between the two _(0 to 10000 m)_

**Behind it**

- **Time hiding between peeks**: Each time somewhere between the two _(0.1 to 10 s)_
- **Time leaning out to shoot**: Each time somewhere between the two _(0.1 to 10 s)_
- **Speed of leaning out and back**: Higher = they pop out faster _(100 to 900)_
- **Peeks without seeing you before they move**: After this many, they leave that cover and find another _(1 to 6)_
- **Hide again if hit within**: If shot this recently, they duck back behind cover _(0 to 3 s)_

**Reloading and healing**

- **Reload in cover when the magazine is down to this share**: They go to cover and reload before running dry. 0 = only when empty, in the open _(0 to 0.6)_
- **Times each enemy heals in cover**: 0 = they never heal _(0 to 5)_
- **They heal below this share of health**: Only if not shot for a few seconds, and cover is near _(0.05 to 0.9)_
- **Heal only when not shot for**: How long it must have been quiet _(0 to 20 s)_
- **Healing takes**: You can catch them while they do it _(1 to 20 s)_
- **They heal back up to this share of health**: 100% = fully healed _(0.1 to 1)_
- **Bold enemies rush you while you reload or heal**: Chads and GigaChads fighting you close in for this long. 0 = never _(0 to 10 s)_

### Senses (Enemies)

What they notice, and what they do about it.

**Noticing**

- **How far away they notice people**: Beyond this they ignore everyone _(1000 to 20000 m)_
- **How far away they hear gunshots**: A loud gun. Quieter ones carry less _(1000 to 30000 m)_
- **How far enemies' own gunshots carry**: Share of the range above. Lower = fights between them draw in fewer others _(0.1 to 1)_
- **How much the gun's calibre changes how far its shot carries**: 0 = every gun as loud (the range above). 1 = pistols short, rifles long, machine guns longest _(0 to 1)_
- **How far suppressed gunshots carry**: Share of the range. 1 = a suppressor makes no difference _(0.05 to 1)_

**Looking around**

- **Time checking out a noise**: Each time somewhere between the two _(0 to 30 s)_
- **How far they wander when nothing's happening**: From the place they started _(200 to 6000 m)_
- **Wait between wanders**: Each time somewhere between the two _(0 to 60 s)_

### Rival ships (In space)

What rival crews fly and how they behave.

**The Red Baron**

- **The Red Baron in every raid**: 1 = always: one rival crew is the Red Baron's, in his strike frigate, and he hunts any ship he sees. Below 1 = his chance per raid. _(0 to 1)_
- **Baron chance added per raid without him**: 0 = off. Each raid he doesn't fly raises his chance by this much; a raid with him resets it. Counted per save. _(0 to 0.5)_
- **Most the Baron's chance can rise to**: The ceiling for the rise above. _(0 to 1)_
- **Chance a crew's captain poses as the Red Baron**: 0 = never. Per raid, one ordinary crew's captain wears the Baron's head and coat; he fights like any rival and the log calls him an impostor. Never with the real Baron on. _(0 to 1)_

**What they fly**

- **Capital ship odds**: 1 = normal. Multiplies how often an ordinary crew flies a Capital Ship or a Dreadnought. Takes effect for ships launched after the change _(0 to 10x)_
- **Commando crews on capital ships**: 0 = none. Share of crews on capital ships that are Central Powers commandos: Panzer armour, StG 44s and MG42s. Takes effect for crews launched after the change _(0 to 1)_

**What they do**

- **Crews that head straight for a station**: 0 = none, 1 = all. They only fight if shot at _(0 to 1)_
- **Chance a crew attacks a ship it sees**: Aggressive crews attack more often _(0 to 1)_
- **Chance one crew member boards**: Only for crews of 2 or more _(0 to 1)_
- **Chance the whole crew boards**: Otherwise some stay with the ship _(0 to 1)_
- **Board once the target's hull is below**: Half is 50%. _(0 to 1)_
- **Run away once their own hull is below**: Half is 50%. Each crew rolls between these two _(0 to 1)_

**Fixed guns**

- **Range of their ship guns**: They hold fire until you are this close _(1000 to 20000 m)_
- **How far off the nose they fire**: Higher = they shoot without facing you _(5 to 90 deg)_

### Ship guns (In space)

Rival gunners. Your own gunner is under Crew.

**Rival gunners**

- **Rival gunners' skill**: 0 = beginner, 1 = expert. Each crew gets a skill between these. _(0 to 1)_
- **How far the first shots miss**: For a beginner, on a new target. Experts miss by about a third of this _(0 to 20 deg)_
- **How fast they correct their aim**: Higher = they find the range in fewer shots _(0 to 1)_
- **How badly they aim ahead of a moving ship**: 0 = perfectly _(0 to 1)_
- **How much your turning throws them off**: Higher = dodging by turning works better _(0 to 5)_
- **How much their aim drifts**: Higher = shots stray more _(0 to 6 deg)_

**Turrets**

- **Shell spread, all turrets**: 1 = normal. 0 = every shell goes exactly where it's aimed _(0 to 4)_
- **Shell spread for a beginner**: Times the turret's normal spread _(0 to 4)_
- **Shell spread for an expert**: Times the turret's normal spread _(0 to 4)_
- **Turret turning speed**: 1 = normal _(0.5 to 10)_
- **How close to on-target before firing**: Lower = gunners wait for a better shot _(0.5 to 10 deg)_

### Recoil (You)

How your guns kick.

- **Recoil settings on**: On = the rows here work. Off = the game's own recoil and nothing else
- **Recoil, all guns**: 1 = default. 0.5 = half, 2 = double. Aimed shots (the climb and the sideways drift), and the hip when 'Shots at the hip kick the view' is on _(0 to 3x)_
- **Recoil while aiming down sights**: On top of the row above, aimed shots only (climb and sideways drift); hip fire is not changed _(0 to 2x)_
- **Aimed shots use each gun's aim down sights value**: Off = the game's own aimed kick (the gun's hip number, VerticalRecoilADS is never read). On = VerticalRecoilADS (the Jackhammer kicks 0.3, not 2.0)

**At the hip**

- **Shots at the hip kick the view**: Off = no kick at the hip like the game. On = the gun's VerticalRecoil with the crouch, moving and in air modifiers
- **Hip recoil**: 1 = the gun's own hip number. Only when the row above is on _(0 to 3x)_

**By fire rate**

- **Least recoil for the fastest guns**: 1 = fire rate makes no difference (default). Lower = faster guns kick less, down to this share _(0.2 to 1)_
- **Full recoil up to this fire rate**: 0.12 = 500 RPM. Faster automatic guns kick less, by how much faster. Only matters when the next row is under 1 _(0.06 to 0.2 s)_

### Tools and effects (You)

What your tools do, and what shots leave behind.

**Tools**

- **Blowtorch burns door locks**: The torch burns bolts and vault locks
- **Blowtorch lasts three times longer**: Two thirds of each spent charge comes back
- **Mine defusing**: The defusing board, what a mine gives, and towing the nuclear one. A board already open is finished
- **Step height**: 1 = default. Higher lets you walk up taller steps and ledges without jumping (not the vault). Untested _(1 to 2)_

**Bullet holes**

- **Bullet holes in walls and floors**: Concrete, metal, wood, glass and snow. Blood on a bot is the game's own
- **How long a bullet hole lasts**: Then it fades out _(10 to 300 s)_
- **Most bullet holes at once**: The oldest go first. Lower = better frame rate in long firefights _(0 to 500)_
- **Bullet hole size (cm, half width)**: 5 = a 10 cm hole _(2 to 12)_

**Sounds**

- **Impact sounds playing at once**: 6 = a shotgun's pellet impacts no longer cut its boom. 0 = default 20 (the boom clips from the second shot at a close wall) _(0 to 20)_
- **MG42: one shot sound per bullet**: Looped guns stop playing their burst sound on every bullet. Off until tested: please try it and tell us

**Superstition**

- **Gate superstition: two taps**: 1 = tap Space exactly twice just before the space gate and a gold coin lands in your gift box (once or three times: only a remark). 0 = off
- **Gate taps count this far back**: How long before entering the gate a boost (Shift) press still counts _(2 to 15 s)_

### Saved sets (Your sets)

Keep your raid settings under a name, or start over.

**Difficulty**

- **Easy**: Everyone reacts slowly and misses often _(a button)_
- **Normal**: Default _(a button)_
- **Hard**: Everyone is quicker and shoots better _(a button)_
- **Very Hard**: They rarely miss _(a button)_

**Yours**

- **Name**: What to call this set
- **Save as it is now**: Keeps your raid settings under that name _(a button)_
- **Load**: Puts a saved set back _(a button)_
- **Delete**: Throws a saved set away _(a button)_

**Start over**

- **Put every PvE setting back**: Every raid, crew and map setting back to default _(a button)_

## Crew

### How they fight (Your crew)

How your crewmates behave and how good they are.

**Beside you**

- **How close they stay to you**: Lower = right behind you _(150 to 1000 m)_
- **How far they'll go from you in a fight**: Past this they stop fighting and come back to you _(800 to 6000 m)_

**Health**

- **Health at crew level 1**: Enemies have 100 _(100 to 600)_
- **Extra health per crew level**: Added for each level they gain _(0 to 100)_

**Against a rival**

- **Misses compared to rivals, crew level 1**: 1 = the same as a rival. Lower = better than a rival _(0 to 1.5)_
- **Misses compared to rivals, crew level 5**: 1 = the same as a rival. Lower = better _(0 to 1.5)_
- **Reaction time compared to rivals, crew level 1**: 1 = the same as a rival. Lower = better than a rival _(0 to 1.5)_
- **Reaction time compared to rivals, crew level 5**: 1 = the same as a rival. Lower = better _(0 to 1.5)_
- **Time to spot enemies compared to rivals, crew level 1**: 1 = the same as a rival. Lower = better than a rival _(0 to 1.5)_
- **Time to spot enemies compared to rivals, crew level 5**: 1 = the same as a rival. Lower = better _(0 to 1.5)_

### Your gunner (Your crew)

The one who works your turrets.

**Skill**

- **Gunner's skill at crew level 1**: 0 = beginner, 1 = expert _(0 to 1)_
- **Gunner's skill at crew level 5**: 0% = beginner, 100% = expert _(0 to 1)_

- **Gunner's time to start shooting**: On your ship's turrets, at a new target _(0 to 5 s)_
- **How much gunners differ from each other**: 0 = all the same at the same level _(0 to 1)_

**Reach**

- **Your gunner's range**: x each turret's normal range. 1 = same as rival gunners _(0.5 to 3x)_
- **How far your gunner turns the turrets**: Past this the gunner cannot aim _(30 to 180 deg)_
- **How far above or below your gunner still fires**: Past what the barrels can tilt _(0 to 75 deg)_

### Your ship (Your ship)

The Rustbucket you fly.

**Rustbucket**

- **Top speed**: 1 = default 1000 cm/s. Very fast ships outrun rival AI and ram hard _(0.5 to 3x)_
- **Acceleration**: 1 = default _(0.5 to 4x)_

**Boost: hold Shift at the helm**

- **Boost: top speed**: Hold Shift (Run) at the Rustbucket's helm _(1 to 4x)_
- **Boost: acceleration**: How hard the boost pushes _(1 to 8x)_
- **Boost: how long**: Then it has to rest _(1 to 15 s)_
- **Boost: wait before the next**: Counted from the end of the boost _(0 to 60 s)_

**Mending**

- **Blowtorch repairs your ship**: Pipes and ship parts mend under the flame
- **Extinguisher mends the hull at the game's rate**: Off leaves it at about a third

## Map and HUD

### Map (Map)

The mini map and the full one.

**Both**

- **Minimap and full map**: Off takes both away. The crew health readout stays
- **Theme**: This menu, the mine board and Crew Health wear it too
- **Floor plans**: Which drawings the maps use
- **Objective Marker**: The lamp beside the job you follow, on the mine board _(choices: Neon tube, Cold cathode, Caged lamp, Alarm beacon)_
- **Transparency**: Higher is more see-through _(30 to 100)_

**Mini Map**

- **Mini Map size**: How large the mini map is _(60 to 160)_
- **Minimal Mini Map**: No frame: the plan, the way, and your tasks as words

### Marks and layers (Map)

What is drawn on the maps.

**Mini Map**

- **Tasks and Location**: The next step of your contracts and the way to it
- **Where your kills fell**: A mark where each one fell
- **Where you dropped things**: A mark on things you left
- **Locked doors**: A lock on doors that need a key card, a blowtorch or a hack, gone once open
- **Your crewmates**: Shows them on the mini map

**Full map**

- **Rooms**: Names of the rooms
- **Ways out**: Where you can leave
- **Vaults, depots**: Vaults and depots
- **Task spots**: Where your contracts want you
- **Doors**: Doors and what opens them
- **Valuables**: Places worth a look
- **Containers**: Boxes and lockers
- **Bodies**: Bodies that can be searched
- **Machines**: Machines you can use
- **Breach spawns**: Where boarders break in
- **Unsure spots**: Spots we are not sure of yet
- **Grid**: Lines to tell places by
- **Way to task**: The way to the task you follow
- **Crew**: Your crewmates
- **Kills, drops**: Your kills, and things you dropped

### Crew Health (HUD)

The heart monitors under the mini map.

- **Crew Health**: A heart monitor with name and health for each crewmate, under the mini map
- **Size**: How large the monitors are _(60 to 160)_
- **Transparency**: Higher is more see-through _(30 to 100)_
- **Minimal crew health**: A name and a heart trace, no plate

### Hints, lore and death screen (HUD)

Hints, lore lines and the death screen. Our mod adds these.

- **First-time hints**: A short line on screen the first time you reach the lobby, a raid, the helm, a mine or hire crew; each once per save
- **Lore line when you reach a place**: Shown on the minimap for a few seconds
- **Lore line on the loading screen**: A line about the place while it loads
- **Death screen: who killed you**: After a death: who shot you, with what, from how far
- **Raid facts on the game's end screen**: Death details and the raid summary go on the game's own results screen; the mod's panels only show if it can't be found

### Lobby (HUD)

What our mod adds in the lobby.

- **Raid summary in the lobby**: After a raid: kills, crew, contract events
- **Handler briefings on contracts**: A line in the handler's voice under a contract in the lobby

**Stash**

- **Stash tools**: SORT, search, SELL SHOWN and the K and J keys. Restart the game to remove buttons already shown
- **Stash SORT: black screen while sorting**: Hides the items jumping around while the stash sorts; gone after 8 s at most

## System

### Keys, colours (System)

The keys, and the look OptiScaler uses for its messages and frame rate display.

**Keys**

- **Menu**: Opens and closes this menu _(a key)_
- **FPS Overlay**: Shows or hides the frame rate _(a key)_
- **FPS Overlay Cycle**: Steps through the kinds of display _(a key)_
- **Frame Generation**: Switches frame generation on and off _(a key)_

**Size**

- **Menu Scale**: How large this menu is _(choices: Auto (1.0), 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.7, 1.8, 1.9, 2.0)_

**Theme and color**

- **Theme**: OptiScaler's own look, used by its messages and its frame rate display _(choices: Dark, Light, Modern)_
- **Background Alpha**: How solid it is _(0 to 1)_
- **Accent Colour**: Ready colours
- **Background Colour**: Ready colours
- **Custom Accent Color**: Any colour
- **Custom BG Colour**: Any colour
- **Corner Rounding**: Round corners _(0 to 16)_
- **Background Blur**: Blurs the game behind it
- **Blur Strength**: How much _(0 to 4)_
- **Reset Accent Color**: Puts the colour back _(a button)_
- **Reset BG Colour**: Puts the colour back _(a button)_

### Favourites (System)

Tick the boxes you use most and they are gathered on this page.

**Boxes to show**

- **Upscaling: Upscalers**
- **Upscaling: Sharpness**
- **Upscaling: Upscale Ratio Override**
- **Upscaling: Output Scaling**
- **Upscaling: Per shader GPU times**
- **Upscaling: Magnifier**
- **Frame Gen: Frame Generation**
- **Frame Gen: FSR FG Settings**
- **Frame Gen: XeFG Settings**
- **Frame Gen: DLSSG Settings**
- **Frame Gen: Flip Meter Settings**
- **Frame Gen: Reprojection Settings**
- **Frame Gen: OptiFG Settings**
- **Frame Gen: Nvngx FG replacement**
- **Latency: Framerate**
- **Latency: Low Latency**
- **Latency: V-Sync**
- **Textures: Mipmap Bias**
- **Textures: Anisotropic Filtering**
- **Compatibility: Init Flags**
- **Compatibility: FSR Common Settings**
- **Compatibility: Upscaler Inputs**
- **Compatibility: Spoofing**
- **Compatibility: Startup**
- **Compatibility: Shaders**
- **Compatibility: Resource Barriers**
- **Compatibility: Root Signatures**
- **Menu: Menu Scale**
- **Menu: Theme and Color**
- **Menu: FPS Overlay**
- **Menu: Keybinds**
- **Quirks / ASI: Active Quirks**
- **Quirks / ASI: Loaded ASI Plugins**
- **Status: System**
- **Status: Detected**
- **Status: Hooks**
- **Status: Init Flags (active)**
- **Status: Logging**

**Favourites**

- **Show Favourites**: Shows the ticked boxes on this page
- **Reset Favourites**: Empties your page _(a button)_

### Status and log (OptiScaler)

What OptiScaler found and what it is doing.

**Logging**

- **To File**: Writes OptiScaler.log beside the game
- **To Console**: Opens a window with the log
- **Single File**: One file, not one for each start
- **Log Level**: How much is written. Trace slows the game _(choices: Trace, Debug, Information, Warning, Error)_

**System**

- **GPU**
- **Game**
- **API**
- **Swapchain**
- **Input**
- **Upscaler**
- **Render**
- **Output**
- **Display**
- **Frames**
- **Instances**
- **FG Input**
- **FG Output**
- **FG Nvngx**
- **Ratio override**
- **Mipmap bias**
- **Anisotropy**

**Detected**

- **nvngx.dll**
- **nvngx_dlss**
- **nvngx_dlssd**
- **nvngx replacement**
- **libxess**
- **FSR hooks**
- **FFX 3.1**
- **FFX SR**
- **FFX FG**
- **FFX Vk**
- **FFX Vk SR**
- **FFX Vk FG**
- **OptiPatcher**
- **Linux**
- **DLSS capable GPU**
- **FSR4 capable GPU**

**Hooks**

- **DXGI spoofing**
- **VLK spoofing**
- **VLK ext. spoofing**
- **Ntdll hooks**
- **Disable overlays**
- **ASI plugins**
- **Precomp. shaders**
- **Extended limits**
- **DRS min override**
- **DRS max override**
- **Compute root sig.**
- **Graphic root sig.**

**Init flags in use**

- **Auto exposure**
- **Depth inverted**
- **HDR**
- **Display res. MV**
- **Jitter cancel.**
- **Dynamic res.**
- **Output scaling**
- **Sharp. override**
- **V-Sync override**

**GPU time per shader**

- **Upscaler shaders**
- **Extra shaders**
