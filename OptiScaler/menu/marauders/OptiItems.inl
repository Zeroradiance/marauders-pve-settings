// Marauders PvE menu, added to OptiScaler in 2026. GPL-3.0, like OptiScaler: see LICENSE.
//
// The items of our menu that are no plain value of OptiScaler's file, done the way OptiScaler's own tabs do them.
// Included by menu_common.cpp, as they use its state.

static void Told(ImGuiToastType type, const char* words)
{
    ImGuiToast toast { type, 8000 };
    toast.setContent("%s", words);
    ImGui::InsertNotification(toast);
}

static std::optional<int> Typed(const std::string& text)
{
    char* end = nullptr;
    const long number = std::strtol(text.c_str(), &end, 10);
    if (end == text.c_str())
        return std::nullopt;
    return (int) std::clamp(number, -1000000L, 1000000L);
}

static std::optional<float> TypedPart(const std::string& text)
{
    char* end = nullptr;
    const float number = std::strtof(text.c_str(), &end);
    if (end == text.c_str() || !std::isfinite(number))
        return std::nullopt;
    return number;
}

// The part of the screen that gets made frames: left, top, width, height
static CustomOptional<int, NoDefault>* FgRect(Config* config, const std::string& id)
{
    if (id == "6012" || id == "6334")
        return &config->FGRectLeft;
    if (id == "6017" || id == "6339")
        return &config->FGRectTop;
    if (id == "6021" || id == "6343")
        return &config->FGRectWidth;
    if (id == "6026" || id == "6348")
        return &config->FGRectHeight;
    return nullptr;
}

static float CalculatedCap(int rate)
{
    constexpr float margin = 0.3f; // in ms
    float cap = std::round(10000.f / (1000.f / (float) rate + margin)) / 10.f;
    const auto output = InputCommon::active_output();
    if (output == LowLatencyMode::AntiLag2 || output == LowLatencyMode::AntiLagVk)
        cap = std::round(cap);
    return cap;
}

static int OverlayPresetIndex(const std::string& id)
{
    static const char* ids[] = { "9654", "9654-2", "9654-3", "9654-4", "9654-5" };
    static_assert(std::size(ids) == std::size(overlayPresets));
    for (int i = 0; i < (int) std::size(ids); i++)
        if (id == ids[i])
            return i;
    return -1;
}

// The reprojection at work, however it is done
static auto ActiveReprojection(const State& state)
{
    auto output = state.CurrentFG();
    return output != nullptr && output->HasReprojection() ? output->GetReproject()
                                                          : NvngxReprojection_Dx12::GetReproject();
}

static std::string ReprojectionState(const State& state)
{
    auto output = state.CurrentFG();
    const bool own = output != nullptr && output->HasReprojection();
    const auto reproject = ActiveReprojection(state);
    const auto mode = reproject ? reproject->ActiveMode() : ReprojectionMode::Mouse;
    const bool running = own ? output->IsActive() : NvngxReprojection_Dx12::IsRunning();
    const bool following = own ? output->IsReprojectionActive() : NvngxReprojection_Dx12::IsReprojectionActive();

    if (running && following)
        return mode == ReprojectionMode::CameraRotation || mode == ReprojectionMode::CameraTranslation
                   ? "Following the game camera"
                   : "Following the mouse";
    if (running && reproject && reproject->IsBypassed())
        return Config::Instance()->ReprojectionSourceMode.value_or_default() == ReprojectionSource::Mouse
                   ? "Paused, third person detected"
                   : "Paused, the game camera doesn't come in time";
    return "Not active";
}

static const std::vector<bool>& OverlayFontsThere()
{
    static const std::vector<bool> there = []()
    {
        std::vector<bool> exists;
        for (const auto& [name, file] : overlayFonts)
            exists.push_back(std::filesystem::exists(OverlayFontPath(file)));
        return exists;
    }();
    return there;
}

// The rows of the FPS overlay in the order of OverlayRow
static int OverlayRowIndex(const std::string& id)
{
    if (id == "9510")
        return 0;
    if (id.starts_with("9510-"))
        return std::atoi(id.c_str() + 5) - 1;
    return -1;
}

static std::vector<std::string> ProviderNames(const State& state)
{
    return CustomProviders::List(state.swapchainApi == API::Vulkan ? CustomProviders::Kind::FfxFgVk
                                                                   : CustomProviders::Kind::FfxFg);
}

// The calculator starts from the screen's width, as OptiScaler's window does
void MenuCommon::StartMipmapCalculator(RenderMenuContext& ctx)
{
    auto config = ctx.config;
    auto feature = ctx.currentFeature;
    if (!IsUpscalerActive(feature))
        return;

    _displayWidth = feature->DisplayWidth();
    if (config->OutputScalingEnabled.value_or_default())
        _displayWidth = static_cast<uint32_t>(_displayWidth * config->OutputScalingMultiplier.value_or_default());
    _renderWidth = static_cast<uint32_t>(_displayWidth / 3.0f);
    _mipmapUpscalerQuality = 0;
    _mipmapUpscalerRatio = 3.0f;
    _mipBiasCalculated = log2((float) _renderWidth / (float) _displayWidth);
}

// The box an item of "Boxes to show" stands for: "11125" is the first that can be picked, "11125-2" the second
const char* MenuCommon::PickableBox(const std::string& id)
{
    if (!id.starts_with("11125"))
        return nullptr;

    int wanted = id.size() > 6 ? std::atoi(id.c_str() + 6) : 1;
    size_t count = 0;
    const MenuBox* boxes = GetMenuBoxes(count);
    for (size_t i = 0; i < count; i++)
        if (boxes[i].pinnable && --wanted == 0)
            return boxes[i].id;
    return nullptr;
}

bool MenuCommon::ReadMaraudersItem(RenderMenuContext& ctx, const std::string& id, Marauders::Live& live)
{
    auto& state = ctx.state;
    auto config = ctx.config;
    auto feature = ctx.currentFeature;

    auto box = [&live](std::string words, bool usable = true)
    {
        live.text = std::move(words);
        live.usable = usable;
        return true;
    };
    auto button = [&live](bool usable = true, const char* note = nullptr)
    {
        live.usable = usable;
        live.note = note;
        return true;
    };

    // Typed numbers and text
    if (auto rect = FgRect(config, id))
        return box(std::to_string(rect->value_or(0)));
    if (id == "4226")
        return box(std::to_string(state.xessDebugFrames));
    if (id == "5703")
        return box(std::to_string(config->FGAllowedFrameAhead.value_or_default()));
    if (id == "6070")
        return box(StrFmt("%.2f", config->FGFPTSafetyMarginInMs.value_or_default()),
                   config->FGFramePacingTuning.value_or_default());
    if (id == "7034")
        return box(std::to_string(config->FGHUDLimit.value_or_default()), config->FGHUDFix.value_or_default());
    if (id == "7271")
        return box(StrFmt("%.1f", config->FGDepthScaleMax.value_or_default()));
    if (id == "7812")
        return box(std::to_string(refreshRate));
    if (id == "7473")
        return box(StrFmt("%08X", config->NvngxFGDispatchFlags.value_or_default()));
    if (id == "9730")
        return box(config->FpsOverlayFont.value_or(""));

    // The menu theme's colours
    if (id == "9286" || id == "9314" || id == "9292" || id == "9319")
    {
        const bool accent = id == "9286" || id == "9292";
        const float colour[3] = {
            accent ? config->MenuAccentColorR.value_or_default() : config->MenuBGColorR.value_or_default(),
            accent ? config->MenuAccentColorG.value_or_default() : config->MenuBGColorG.value_or_default(),
            accent ? config->MenuAccentColorB.value_or_default() : config->MenuBGColorB.value_or_default(),
        };
        const uint32_t current = ColorToRgb(colour);
        live.usable = !modernTheme;
        live.note = "The Modern theme has its own colours";
        live.value = current;

        if (id == "9286" || id == "9314")
        {
            live.value = -1;
            for (const auto& [name, preset] : themePresets)
            {
                const float parts[3] = { preset.x, preset.y, preset.z };
                if (ColorToRgb(parts) == current)
                    live.value = (double) live.swatches.size();
                live.swatches.push_back(ColorToRgb(parts));
            }
        }
        return true;
    }

    // Mipmap calculator
    if (id == "11804" || id == "11890" || id == "11831" || id == "11884" || id == "11893" || id == "11911" ||
        id == "10355")
    {
        const bool active = IsUpscalerActive(feature);
        if (_displayWidth == 0)
            StartMipmapCalculator(ctx);
        live.usable = active;
        live.note = "Needs an upscaler at work";
        if (id == "11804")
            live.text = std::to_string(_displayWidth);
        else if (id == "11890")
            live.text = std::to_string(_renderWidth);
        else if (id == "11831")
        {
            live.value = _mipmapUpscalerQuality;
            live.usable = active && !config->UpscaleRatioOverrideEnabled.value_or_default();
        }
        else if (id == "11884")
            live.value = _mipmapUpscalerRatio;
        else if (id == "11893")
            live.value = _mipBiasCalculated;
        return true;
    }
    if (id == "10341")
        return button(config->MipmapBiasOverride.has_value());

    // Buttons
    if (id == "8295" || id == "8299" || id == "8923" || id == "7799" || id == "7828" || id == "10162")
        return button(id != "7828" || refreshRate > 0);
    if (id == "8932")
        return button(!config->MagnifierStaticPosX.has_value());
    if (id == "5498" || id == "5506")
        return button(config->FGDLSSGOverrideForceDMFG.value_or_default() &&
                      state.dlssgLastSetMode == sl::DLSSGMode::eDynamic);
    if (id == "6427")
        return button(config->FGDLSSGForceDMFG.value_or_default());
    if (id == "6035" || id == "6357")
        return button(config->FGRectLeft.has_value() || config->FGRectTop.has_value() ||
                      config->FGRectWidth.has_value() || config->FGRectHeight.has_value());
    if (id == "6112")
        return button(config->FGFramePacingTuning.value_or_default());
    if (id == "6624")
    {
        auto flipMeter = dynamic_cast<FlipMeterFG_Dx12*>(state.CurrentFG());
        auto swapChain = flipMeter != nullptr ? flipMeter->SwapChain() : nullptr;
        return button(swapChain != nullptr &&
                      (int) swapChain->MaxGeneratedFrames() < FlipMeterFG_Dx12::ProviderMaxInterpolationCount());
    }
    if (id == "7047")
        return button(config->FGHUDFix.value_or_default());
    if (id == "7173")
        return button(!state.fgResetCapturedResources);
    if (id == "7563")
        return button(config->FGEnabled.value_or_default());
    if (id == "9586" || id == "9858" || id == "9887" || id == "9897" || id == "9302" || id == "9359" ||
        OverlayPresetIndex(id) >= 0)
        return button();
    if (id == "3928")
        return button(ctx.versionStatus.updateAvailable && !ctx.versionStatus.latestUrl.empty());

    // The HUDless pictures found, one line each
    if (id == "11968")
    {
        std::scoped_lock lock(state.capturedHudlessesMutex);
        for (const auto& [resource, info] : state.capturedHudlesses)
        {
            live.options.push_back(StrFmt("%08x, %s->%s, Count: %llu", (size_t) resource,
                                          GetSourceString(info.captureInfo & 0xFF).c_str(),
                                          GetDispatchString(info.captureInfo & 0xFF00).c_str(), info.usageCount));
            live.swatches.push_back(info.enabled ? 1 : 0);
        }
        return true;
    }

    // Switches, lists and shown lines
    auto value = [&live](double number, bool usable = true)
    {
        live.value = number;
        live.usable = usable;
        return true;
    };
    auto line = [&live](std::string words)
    {
        live.text = std::move(words);
        return true;
    };
    const bool active = IsUpscalerActive(feature);

    if (id == "4172")
        return value(config->VulkanUseCopyForInputs.value_or_default());
    if (id == "4176")
        return value(config->VulkanUseCopyForOutput.value_or_default());
    if (id == "4219")
        return value(state.xessDebug);
    if (id == "5522" || id == "6769")
        return value(state.fgHudlessCompare);
    if (id == "5990")
        return value(state.fgOnlyGenerated);
    if (id == "6690")
        return value(config->FGReprojectionEnabled.value_or_default(), state.activeFgOutput != FGOutput::Reprojection);
    if (id == "7148")
        return value(state.fgCaptureResources, !state.fgResetCapturedResources);
    if (id == "7157")
        return value(state.fgOnlyUseCapturedResources, !state.fgResetCapturedResources);
    if (id == "7526")
        return value(state.dlssgDebugView);
    if (id == "7530")
        return value(state.dlssgInterpolatedOnly);
    if (const int row = OverlayRowIndex(id); row >= 0)
    {
        bool shown = false;
        for (const auto& entry : OverlayRows(config->FpsOverlayType.value_or_default()))
            if (entry.row == row)
                shown = entry.shown;
        return value(shown);
    }

    if (id == "5360")
    {
        const auto names = ProviderNames(state);
        const auto chosen = config->FSRFGProvider.value_or("");
        live.options = { "Default" };
        live.value = 0;
        for (const auto& name : names)
        {
            if (_stricmp(chosen.c_str(), name.c_str()) == 0)
                live.value = (double) live.options.size();
            live.options.push_back(name);
        }
        live.usable = !names.empty();
        live.note = "No other provider found";
        return true;
    }
    if (id == "9709")
    {
        const auto chosen = config->FpsOverlayFont.value_or("");
        live.options = { "Menu font" };
        live.value = chosen.empty() ? 0 : -1;
        for (size_t i = 0; i < std::size(overlayFonts); i++)
        {
            if (!OverlayFontsThere()[i])
                continue;
            if (_stricmp(overlayFonts[i].second, chosen.c_str()) == 0)
                live.value = (double) live.options.size();
            live.options.push_back(overlayFonts[i].first);
        }
        return true;
    }

    if (id == "8099")
        return line(!active                       ? "-"
                    : feature->Sharpness() > 0.0f ? StrFmt("%.3f", feature->Sharpness())
                                                  : std::string("disabled"));
    if (id == "10379")
        return line(StrFmt("%.3f / %.3f", state.lastMipBias, state.lastMipBiasMax));
    if (id == "7773")
        return line(FpsLimitMethod(state));
    if (id == "7824")
        return line(refreshRate > 0 ? StrFmt("%.1f", CalculatedCap(refreshRate)) : std::string("-"));
    if (id == "10251")
        return line(state.vkGamePresentMode >= 0 ? VulkanHooks::PresentModeName(state.vkGamePresentMode) : "-");
    if (id == "7893" || id == "7897")
    {
        LowLatencyInput input {};
        LowLatencyMode output {};
        InputCommon::get_currently_active(input, output);
        return line(id == "7893" ? GetMenuOptionLabel(lowLatencyInput, input)
                                 : GetMenuOptionLabel(lowLatencyOutput, output));
    }
    if (id == "xTheupscalersdataOptiFG")
        return line(state.activeFgInput == FGInput::Upscaler ? "In use" : "Not in use");
    if (id == "xFSRframegenerationinput")
        return line(state.activeFgInput == FGInput::FSRFG || state.activeFgInput == FGInput::FSRFG30 ? "In use"
                                                                                                     : "Not in use");
    if (id == "xXeSSframegenerationinput")
        return line(state.activeFgInput == FGInput::XeFG ? "In use" : "Not in use");
    if (id == "xDLSSframegenerationinput")
        return line(state.activeFgInput == FGInput::DLSSG || state.activeFgInput == FGInput::NvngxFG ? "In use"
                                                                                                     : "Not in use");
    if (id == "4793")
    {
        const bool dlssg = state.activeFgInput == FGInput::DLSSG || state.activeFgInput == FGInput::NvngxFG;
        if (dlssg && !ReflexHooks::isReflexHooked())
            return line("Reflex not hooked");
        const auto generated = FGGeneratedFrames(state);
        return line(generated.has_value() ? StrFmt("ON %dx", *generated + 1) : std::string("OFF"));
    }
    if (id == "6680")
        return line(ReprojectionState(state));
    if (id == "6586" || id == "6580")
    {
        auto flipMeter = dynamic_cast<FlipMeterFG_Dx12*>(state.CurrentFG());
        auto swapChain = flipMeter != nullptr ? flipMeter->SwapChain() : nullptr;
        if (swapChain == nullptr)
            return line("-");
        const auto status = swapChain->GetStatus();
        if (id == "6580")
            return line(status.metering ? StrFmt("%.1f ms", status.latencyMs) : std::string("-"));
        if (status.metering)
            return line(status.mode == AmdExtFlipMeterMode_FrameIndex ? "frame index mode" : "adaptive mode");
        return line(status.generatedFrames != 0 ? "Off, only the game's frames are shown" : "-");
    }
    if (id == "6872")
    {
        const auto reproject = ActiveReprojection(state);
        if (!reproject || !config->ReprojectionThirdPersonDetection.value_or_default())
            return line("-");
        const auto person = reproject->PersonState();
        return line(person == persondetect::Person::Third   ? "third person"
                    : person == persondetect::Person::First ? "first person"
                                                            : "not sure yet");
    }
    if (id == "6951")
    {
        const auto camera = UeCamera::GetStatus();
        switch (camera.state)
        {
        case UeCamera::State::Searching:
        case UeCamera::State::Checking:
            return line("looking for it");
        case UeCamera::State::Active:
            return line("in use");
        case UeCamera::State::Disabled:
            return line(StrFmt("not usable (%s)", camera.reason.c_str()));
        default:
            return line(StrFmt("off (%s)", camera.reason.c_str()));
        }
    }
    if (id == "6984")
    {
        const auto scan = CameraScan::GetStatus();
        switch (scan.state)
        {
        case CameraScan::State::Searching:
            return line(StrFmt("looking (%s)", scan.detail.c_str()));
        case CameraScan::State::Checking:
            return line("found, checking it");
        case CameraScan::State::Active:
            return line("found, in use");
        case CameraScan::State::Disabled:
            return line(StrFmt("not found (%s)", scan.reason.c_str()));
        default:
            return line(StrFmt("off (%s)", scan.reason.c_str()));
        }
    }
    if (id == "8699")
    {
        if (!active)
            return line("-");
        const float ratio = config->OutputScalingMultiplier.value_or_default();
        return line(StrFmt("%s, %ux%u (%.2f)", config->OutputScalingEnabled.value_or_default() ? "ENABLED" : "DISABLED",
                           (uint32_t) (feature->DisplayWidth() * ratio), (uint32_t) (feature->DisplayHeight() * ratio),
                           (float) feature->DisplayWidth() * ratio / (float) feature->RenderWidth()));
    }
    if (id == "7714")
        return line(StrFmt("Near: %.1f Far: %.1f", std::min(state.lastFsrCameraNear, 500000.0f),
                           std::min(state.lastFsrCameraFar, 500000.0f)));

    // The Custom page: the picked boxes in their order, and the switches that pick them
    if (id == "custom")
    {
        const auto pinned = config->CustomTabCards.value_or_default();
        size_t count = 0;
        const MenuBox* boxes = GetMenuBoxes(count);
        for (size_t i = 0; i < count; i++)
            if (boxes[i].pinnable && IsBoxPinned(pinned, boxes[i].id))
                live.options.push_back(boxes[i].id);
        return true;
    }
    if (const char* box = PickableBox(id))
        return value(IsBoxPinned(config->CustomTabCards.value_or_default(), box));
    if (id == "11146")
        return button();

    // Lists, a line each
    if (id == "8993")
    {
        for (const auto& quirk : state.detectedQuirks)
            live.options.push_back(quirk);
        return true;
    }
    if (id == "9003")
    {
        live.options = ListedAsiPlugins(state);
        return true;
    }
    if (id == "11641" || id == "11663")
    {
        std::vector<DetailedGpuTime> times;
        {
            std::lock_guard lock(state.frameTimeMutex);
            times = state.detailedGpuTimes;
        }
        for (const auto& [name, time, inUpscalerTime, instance] : times)
            if (inUpscalerTime == (id == "11641"))
                live.options.push_back(StrFmt("%s  %.2f ms", name.c_str(), time));
        return true;
    }

    return false;
}

void MenuCommon::WriteMaraudersText(RenderMenuContext& ctx, const std::string& id, const std::string& text)
{
    auto& state = ctx.state;
    auto config = ctx.config;

    if (id == "9730")
    {
        if (text.empty())
            config->FpsOverlayFont.reset();
        else
            config->FpsOverlayFont = text;
        return;
    }
    if (id == "7473")
    {
        char* end = nullptr;
        const auto flags = std::strtoul(text.c_str(), &end, 16);
        if (end != text.c_str())
            config->NvngxFGDispatchFlags = (uint32_t) flags;
        return;
    }
    if (id == "6070" || id == "7271")
    {
        if (const auto number = TypedPart(text))
        {
            if (id == "6070")
                config->FGFPTSafetyMarginInMs = *number;
            else
                config->FGDepthScaleMax = *number;
        }
        return;
    }

    const auto number = Typed(text);
    if (!number)
        return;

    if (auto rect = FgRect(config, id))
        *rect = *number;
    else if (id == "4226")
        state.xessDebugFrames = std::clamp(*number, 4, 999);
    else if (id == "5703")
        config->FGAllowedFrameAhead = std::clamp(*number, 1, 3);
    else if (id == "7034")
        config->FGHUDLimit = std::clamp(*number, 1, 999);
    else if (id == "7812")
        refreshRate = std::clamp(*number, 0, 1000);
    else if (id == "11804" || id == "11890")
    {
        if (*number <= 0 || _mipmapUpscalerRatio <= 0.0f)
            return;
        if (id == "11804")
        {
            _displayWidth = *number;
            _renderWidth = static_cast<uint32_t>(_displayWidth / _mipmapUpscalerRatio);
        }
        else
            _renderWidth = *number;
        if (_displayWidth > 0 && _renderWidth > 0)
            _mipBiasCalculated = log2((float) _renderWidth / (float) _displayWidth);
    }
}

void MenuCommon::WriteMaraudersItem(RenderMenuContext& ctx, const std::string& id, double value)
{
    auto& state = ctx.state;
    auto config = ctx.config;

    auto reloadMipBias = [&state]()
    {
        state.lastMipBias = 100.0f;
        state.lastMipBiasMax = -100.0f;
    };
    // Restyled before the next frame, where OptiScaler does it
    auto setColour = [config](bool accent, uint32_t rgb)
    {
        const auto colour = RgbToColor(rgb);
        (accent ? config->MenuAccentColorR : config->MenuBGColorR) = colour.x;
        (accent ? config->MenuAccentColorG : config->MenuBGColorG) = colour.y;
        (accent ? config->MenuAccentColorB : config->MenuBGColorB) = colour.z;
        lastMenuScale = 0.0f;
    };
    auto ratioChanged = []()
    {
        _renderWidth = static_cast<uint32_t>(_displayWidth / _mipmapUpscalerRatio);
        if (_displayWidth > 0 && _renderWidth > 0)
            _mipBiasCalculated = log2((float) _renderWidth / (float) _displayWidth);
    };

    if (id == "9286" || id == "9314")
    {
        const int index = (int) value;
        if (index >= 0 && index < (int) std::size(themePresets))
        {
            const auto& preset = themePresets[index].second;
            const float parts[3] = { preset.x, preset.y, preset.z };
            setColour(id == "9286", ColorToRgb(parts));
        }
    }
    else if (id == "9292" || id == "9319")
        setColour(id == "9292", (uint32_t) value);
    else if (id == "9302")
    {
        config->MenuAccentColorR.reset();
        config->MenuAccentColorG.reset();
        config->MenuAccentColorB.reset();
        lastMenuScale = 0.0f;
    }
    else if (id == "9359")
    {
        config->MenuBGColorR.reset();
        config->MenuBGColorG.reset();
        config->MenuBGColorB.reset();
        config->MenuBGColorA.reset();
        lastMenuScale = 0.0f;
    }
    else if (id == "11831")
    {
        static constexpr float ratios[] = { 3.0f, 2.0f, 1.7f, 1.5f, 1.3f, 1.0f };
        const int quality = std::clamp((int) value, 0, 5);
        _mipmapUpscalerQuality = quality;
        float own = -1.0f;
        if (config->QualityRatioOverrideEnabled.value_or_default())
        {
            const float set[] = { config->QualityRatio_UltraPerformance.value_or(-1.0f),
                                  config->QualityRatio_Performance.value_or(-1.0f),
                                  config->QualityRatio_Balanced.value_or(-1.0f),
                                  config->QualityRatio_Quality.value_or(-1.0f),
                                  config->QualityRatio_UltraQuality.value_or(-1.0f) };
            if (quality < (int) std::size(set))
                own = set[quality];
        }
        _mipmapUpscalerRatio = own > 0.0f ? own : ratios[quality];
        ratioChanged();
    }
    else if (id == "11884")
    {
        _mipmapUpscalerRatio = std::max((float) value, 0.1f);
        ratioChanged();
    }
    else if (id == "11893")
        _mipBiasCalculated = (float) value;
    else if (id == "11911")
    {
        _mipBias = _mipBiasCalculated;
        config->MipmapBiasOverride = _mipBiasCalculated;
        reloadMipBias();
    }
    else if (id == "10355")
        StartMipmapCalculator(ctx);
    else if (id == "10341")
    {
        config->MipmapBiasOverride.reset();
        _mipBias = 0.0f;
        reloadMipBias();
    }
    else if (id == "8295")
        config->OptiSharpenTexture = 1.5f;
    else if (id == "8299")
        config->OptiSharpenTexture = 2.9f;
    else if (id == "8932")
    {
        config->MagnifierStaticPosX = 50.0f;
        config->MagnifierStaticPosY = 50.0f;
    }
    else if (id == "8923")
    {
        config->MagnifierStaticPosX.reset();
        config->MagnifierStaticPosY.reset();
    }
    else if (id == "7799")
    {
        _limitFps = 0.0f;
        config->FramerateLimit = _limitFps;
    }
    else if (id == "7828" && refreshRate > 0)
    {
        _limitFps = CalculatedCap(refreshRate);
        config->FramerateLimit = _limitFps;
    }
    else if (id == "10162")
    {
        if (state.dxgiOnVulkan && config->VsyncThroughVulkan.value_or_default())
            config->VulkanPresentMode.reset();
        config->ForceVsync.reset();
        // To prevent XeLL issues
        if (state.activeFgOutput == FGOutput::XeFG && state.currentFG != nullptr)
            state.WAR_xefgRequestFGToggle = true;
    }
    else if (id == "5498")
        StreamlineHooks::updateDlssgOptions();
    else if (id == "5506")
    {
        config->FGDLSSGFramerateTargetDMFG.reset();
        StreamlineHooks::updateDlssgOptions();
    }
    else if (id == "6427")
        config->FGDLSSGFramerateTargetDMFG.reset();
    else if (id == "6035" || id == "6357")
    {
        config->FGRectLeft.reset();
        config->FGRectTop.reset();
        config->FGRectWidth.reset();
        config->FGRectHeight.reset();
    }
    else if (id == "6112")
        state.fsrfgFramePaceTuningChanged = true;
    else if (id == "6624")
    {
        auto flipMeter = dynamic_cast<FlipMeterFG_Dx12*>(state.CurrentFG());
        if (auto swapChain = flipMeter != nullptr ? flipMeter->SwapChain() : nullptr)
        {
            const UINT frames =
                (UINT) std::clamp(std::max(FlipMeterFG_Dx12::ProviderMaxInterpolationCount(), 5), 1, 15);
            const auto file = swapChain->WriteMaxGenFramesRegFile(frames);
            if (file.has_value())
                Told(ImGuiToastType::Success,
                     StrFmt("Saved %s. Run it, then restart Windows", wstring_to_string(file->wstring()).c_str())
                         .c_str());
            else
                Told(ImGuiToastType::Error, StrFmt("Couldn't create it: %s", file.error().c_str()).c_str());
        }
    }
    else if (id == "7047")
        _showHudlessWindow = !_showHudlessWindow;
    else if (id == "7173")
    {
        state.fgResetCapturedResources = true;
        state.fgOnlyUseCapturedResources = false;
    }
    else if (id == "7563")
        state.fgChanged = true;
    else if (id == "9586")
    {
        if (config->FpsOverlayType.value_or_default() == FpsOverlay_Custom)
        {
            config->FpsOverlayRows.reset();
            config->FpsOverlayFpsRowType.reset();
            config->FpsOverlayHideApi.reset();
            config->FpsOverlayHideUpscaler.reset();
        }
        config->FpsOverlayRowSpacing.reset();
    }
    else if (const int preset = OverlayPresetIndex(id); preset >= 0)
        config->ApplyOverlaySettings(overlayPresets[preset].settings);
    else if (id == "9858")
        ResetOverlayAppearance(config);
    else if (id == "9887")
    {
        ImGui::SetClipboardText(config->ExportOverlaySettings().c_str());
        Told(ImGuiToastType::Success, "Copied to the clipboard");
    }
    else if (id == "9897")
    {
        const char* clipboard = ImGui::GetClipboardText();
        if (clipboard != nullptr && config->ImportOverlaySettings(clipboard))
            Told(ImGuiToastType::Success, "Applied");
        else
            Told(ImGuiToastType::Error, "No FPS overlay code in the clipboard");
    }
    else if (id == "3928")
        ImGui::GetPlatformIO().Platform_OpenInShellFn(ImGui::GetCurrentContext(), ctx.versionStatus.latestUrl.c_str());
    else if (id == "11983")
    {
        std::scoped_lock lock(state.capturedHudlessesMutex);
        int index = (int) value;
        for (auto it = state.capturedHudlesses.begin(); it != state.capturedHudlesses.end(); ++it, --index)
        {
            if (index == 0)
            {
                it->second.enabled = !it->second.enabled;
                break;
            }
        }
    }
    else if (const char* picked = PickableBox(id))
    {
        const auto pinned = config->CustomTabCards.value_or_default();
        std::string next;
        size_t count = 0;
        const MenuBox* boxes = GetMenuBoxes(count);
        for (size_t i = 0; i < count; i++)
        {
            const bool on = strcmp(boxes[i].id, picked) == 0 ? value >= 0.5 : IsBoxPinned(pinned, boxes[i].id);
            if (boxes[i].pinnable && on)
                next += (next.empty() ? "" : ",") + std::string(boxes[i].id);
        }
        config->CustomTabCards = next;
    }
    else if (id == "11146")
        config->CustomTabCards.reset();
    else if (id == "11994")
        state.clearCapturedHudlesses = true;
    else if (id == "4172")
        config->VulkanUseCopyForInputs = value >= 0.5;
    else if (id == "4176")
        config->VulkanUseCopyForOutput = value >= 0.5;
    else if (id == "4219")
        state.xessDebug = value >= 0.5;
    else if (id == "5522" || id == "6769")
        state.fgHudlessCompare = value >= 0.5;
    else if (id == "5990")
        state.fgOnlyGenerated = value >= 0.5;
    else if (id == "6690")
        config->FGReprojectionEnabled = value >= 0.5;
    else if (id == "7148")
    {
        state.fgCaptureResources = value >= 0.5;
        if (!state.fgCaptureResources)
            config->FGHUDLimit = 1;
        else
            state.fgOnlyUseCapturedResources = false;
    }
    else if (id == "7157")
    {
        state.fgOnlyUseCapturedResources = value >= 0.5;
        if (state.fgCaptureResources)
        {
            state.fgCaptureResources = false;
            config->FGHUDLimit = 1;
        }
    }
    else if (id == "7526")
    {
        state.dlssgDebugView = value >= 0.5;
        Nvngx_FG::setDebugView(state.dlssgDebugView);
    }
    else if (id == "7530")
    {
        state.dlssgInterpolatedOnly = value >= 0.5;
        Nvngx_FG::setInterpolatedOnly(state.dlssgInterpolatedOnly);
    }
    else if (const int row = OverlayRowIndex(id); row >= 0)
    {
        auto rows = OverlayRows(config->FpsOverlayType.value_or_default());
        for (auto& entry : rows)
            if (entry.row == row)
                entry.shown = value >= 0.5;
        SetOverlayRows(rows);
    }
    else if (id == "5360")
    {
        const auto names = ProviderNames(state);
        const int index = (int) value - 1;
        if (index >= 0 && index < (int) names.size())
            config->FSRFGProvider = names[index];
        else
            config->FSRFGProvider.reset();
    }
    else if (id == "9709")
    {
        int left = (int) value;
        if (left <= 0)
            config->FpsOverlayFont.reset();
        for (size_t i = 0; left > 0 && i < std::size(overlayFonts); i++)
            if (OverlayFontsThere()[i] && --left == 0)
                config->FpsOverlayFont = std::string(overlayFonts[i].second);
    }
}
