// The settings of Marauders PvE and of OptiScaler by tab, page and box, as the approved menu design has them.
// Made from the design; edit here from now on.
// clang-format off

static constexpr double kAuto = std::numeric_limits<double>::quiet_NaN();

static const double values_0[] = { kAuto, 0, 1, 2, 3, 4, 5 };
static const double values_1[] = { kAuto, 0, 1, 2, 3 };
static const double values_2[] = { 0, 1, 2, 3, 4, 5 };
static const double values_3[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16777215 };
static const double values_4[] = { 0, 10, 11, 12, 13, 16777215 };
static const double values_5[] = { 0, 1, 2, 3, 4, 5, 6, 16777215 };
static const double values_6[] = { 0, 4, 5, 6, 16777215 };
static const double values_7[] = { 0, 1 };
static const double values_8[] = { 0, 1, 2 };
static const double values_9[] = { 0, 1, 4, 7 };
static const double values_10[] = { kAuto, 1, 2, 4, 8, 16 };
static const double values_14[] = { kAuto, 0, 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 4194304, 16777216, 2755, 192, 0, 310, 65536, 131072, 262144, 524288, 2097152, 8388608 };
static const double values_15[] = { 0, 1, 2, 3 };
static const double values_16[] = { kAuto, 0, 1, 2, 3, 1000361000 };
static const double values_17[] = { 1, 2, 3, 4, 5 };
static const double values_18[] = { 1, 2, 8, 3, 6, 7 };
static const double values_19[] = { 0, 1, 2, 3, 4, 5, 6 };
static const double values_20[] = { 0, kAuto, 1, 2, 3 };
static const double values_21[] = { 2, 4, 1, 0 };
static const double values_22[] = { 1, 2, 3, 0 };
static const double values_23[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
static const double values_24[] = { 0, 1, 2, 3, 4 };
static const Cfg inputs_9978[] = { Of<&Config::EnableFsr2Inputs>::cfg, Of<&Config::UseFsr2Inputs>::cfg, Of<&Config::Fsr2Pattern>::cfg };
static const Cfg inputs_9979[] = { Of<&Config::EnableFsr3Inputs>::cfg, Of<&Config::UseFsr3Inputs>::cfg, Of<&Config::Fsr3Pattern>::cfg };
static const Cfg inputs_9980[] = { Of<&Config::EnableFfxInputs>::cfg, Of<&Config::UseFfxInputs>::cfg, {} };

static const Row row_0 = { "mode", "Drawn by", "", 'o', Keep::Upscaler, "mode", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "Off|OptiScaler|Built in: FSR 3.1 for DirectX 11|Built in: FSR 3.1 from AMD's file|Built in: FSR 4 from AMD's file|Built in: FSR 4, the small model|Built in: FSR 2.3 from AMD's file|Built in: XeSS|Measure only, change nothing", "off|dlss|fsr3|fsr31|fsr4|fsr4lite|fsr23|xess|watch", When::Now };
static const Row row_1 = { "dlsspreset", "Our pick of NVIDIA's model", "", 'o', Keep::Upscaler, "dlss_preset", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "NVIDIA's choice|J|K|L|M", "default|j|k|l|m", When::Now };
static const Row row_2 = { "Features:SHARPEN", "The game's Sharpen", "", 's', Keep::Tuning, "Features:SHARPEN", 0.0f, 2.0f, 0.1f, 0.5f, "%.1f", "", 0.0f, "", "", When::Now };
static const Row row_3 = { "modsharp", "Our mod's sharpening", "", 's', Keep::Upscaler, "sharpness", 0.0f, 1.0f, 0.05f, 0.0f, "%.2f", "", 0.0f, "", "", When::Now };
static const Row row_4 = { "sharpener", "Our mod's method", "", 'o', Keep::Upscaler, "sharpener", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "RCAS|CAS", "rcas|cas", When::Now };
static const Row row_5 = { "motionsharp", "Ours, where it moves", "", 's', Keep::Upscaler, "motion_sharpness", -1.0f, 1.0f, 0.05f, 0.0f, "%.2f", "", 0.0f, "", "", When::Now };
static const Row row_6 = { "preset", "Quality", "", 'o', Keep::Upscaler, "preset", 0.0f, 1.0f, 1.0f, 2.0f, "%.0f", "", 0.0f, "Native AA|Ultra quality|Quality|Balanced|Performance", "native|ultraquality|quality|balanced|performance", When::Now };
static const Row row_7 = { "scale", "Size of your own", "", 's', Keep::Upscaler, "scale", 49.0f, 100.0f, 1.0f, 49.0f, "%.0f%%", "By quality", 49.0f, "", "", When::Now };
static const Row row_8 = { "Features:RENDER_SCALE", "The game's render scale", "", 's', Keep::Tuning, "Features:RENDER_SCALE", 0.0f, 100.0f, 5.0f, 0.0f, "%.0f", "The game's", 0.0f, "", "", When::Now };
static const Row row_9 = { "Features:TAAU", "The game's own upscaling (TAAU)", "", 'c', Keep::Tuning, "Features:TAAU", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_10 = { "modbias", "Our texture softness", "", 's', Keep::Upscaler, "mip_bias", -3.0f, 3.0f, 0.1f, 0.0f, "%.1f", "The game's", 0.0f, "", "", When::Now };
static const Row row_11 = { "modaniso", "Our sharp floors at a slant", "", 's', Keep::Upscaler, "anisotropy", 0.0f, 16.0f, 1.0f, 0.0f, "%.0fx", "The game's", 0.0f, "", "", When::Now };
static const Row row_12 = { "Features:FOV", "Field of view", "", 's', Keep::Tuning, "Features:FOV", 0.0f, 120.0f, 1.0f, 0.0f, "%.0f", "The game's", 0.0f, "", "", When::Start };
static const Row row_13 = { "Features:ADS_ZOOM", "Aim zoom", "", 's', Keep::Tuning, "Features:ADS_ZOOM", 0.0f, 1.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_14 = { "Features:MOTION_BLUR", "Motion blur", "", 'c', Keep::Tuning, "Features:MOTION_BLUR", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_15 = { "Features:FP_MASK", "First-person mask", "", 'c', Keep::Tuning, "Features:FP_MASK", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_16 = { "Features:UNLIMITED_FPS", "No frame limit", "", 'c', Keep::Tuning, "Features:UNLIMITED_FPS", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_17 = { "directx", "DirectX", "", 'o', Keep::File, "config/directx.txt", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "11|12", "11|12", When::Start };
static const Row row_18 = { "length", "Raid length", "", 'o', Keep::File, "config/raid_length.txt", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "The game's own (25 min)|15 min|30 min|45 min|60 min|90 min|120 min|No limit", "default|15|30|45|60|90|120|none", When::Raid };
static const Row row_19 = { "gate", "Space gate arrives", "", 'o', Keep::File, "config/gate_time.txt", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "The game's own (5 min in)|At once|5 min in|10 min in|15 min in", "default|instant|5|10|15", When::Raid };
static const Row row_20 = { "condition", "Raid conditions", "", 'o', Keep::File, "config/raid_condition.txt", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "Normal|Baron hunt|Hunted|Busy sky|Capital ships|Baron's last stand|Minefield|Lockdown|Prison riot|Wandering squads|Scavenger's luck", "Normal|Baron hunt|Hunted|Busy sky|Capital ships|Baron's last stand|Minefield|Lockdown|Prison riot|Wandering squads|Scavenger's luck", When::Start };
static const Row row_21 = { "female", "Women among enemies and crew", "", 's', Keep::File, "config/female_share.txt", 0.0f, 100.0f, 5.0f, 35.0f, "%.0f%%", "", 0.0f, "", "", When::Now };
static const Row row_22 = { "Features:RIVAL_CREWS", "Rival crews in space", "", 'c', Keep::Tuning, "Features:RIVAL_CREWS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_23 = { "Features:BUSY_START", "Busy start: rivals come at you sooner", "", 'c', Keep::Tuning, "Features:BUSY_START", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_24 = { "Features:LOCATION_TIERS", "Location difficulty tiers", "", 'c', Keep::Tuning, "Features:LOCATION_TIERS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_25 = { "Features:RETAKE_SQUADS", "Retake squads", "", 'c', Keep::Tuning, "Features:RETAKE_SQUADS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_26 = { "Features:KEEP_PROGRESS_ON_DEATH", "Keep contract progress when you die", "", 'c', Keep::Tuning, "Features:KEEP_PROGRESS_ON_DEATH", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_27 = { "Features:SOLDIER_VOICES", "Soldiers speak", "", 'c', Keep::Tuning, "Features:SOLDIER_VOICES", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_28 = { "Spawns:CREWS", "Rival crews in each raid", "", 's', Keep::Tuning, "Spawns:CREWS", 0.0f, 30.0f, 1.0f, 5.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_29 = { "Spawns:CREW_SIZE", "People in a rival crew", "", 's', Keep::Tuning, "Spawns:CREW_SIZE.1", 1.0f, 6.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_30 = { "Spawns:CREW_SIZE.2", "People in a rival crew", "", 's', Keep::Tuning, "Spawns:CREW_SIZE.2", 1.0f, 6.0f, 1.0f, 4.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_31 = { "Spawns:STATIONS_PER_RAID", "Stations a crew raids before leaving", "", 's', Keep::Tuning, "Spawns:STATIONS_PER_RAID.1", 1.0f, 6.0f, 1.0f, 2.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_32 = { "Spawns:STATIONS_PER_RAID.2", "Stations a crew raids before leaving", "", 's', Keep::Tuning, "Spawns:STATIONS_PER_RAID.2", 1.0f, 6.0f, 1.0f, 4.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_33 = { "Spawns:STATION_AREA_PER_CREW", "Station space per crew", "", 's', Keep::Tuning, "Spawns:STATION_AREA_PER_CREW", 5000.0f, 60000.0f, 1000.0f, 25000.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_34 = { "Spawns:STATION_CROWD", "How much a busy station puts crews off", "", 's', Keep::Tuning, "Spawns:STATION_CROWD", 0.05f, 1.0f, 0.05f, 0.35f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_35 = { "Spawns:SKIRMISH_MAX", "Fights between other crews per raid", "", 's', Keep::Tuning, "Spawns:SKIRMISH_MAX", 0.0f, 20.0f, 1.0f, 3.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_36 = { "Spawns:SKIRMISH_EVERY", "Time between those fights", "", 's', Keep::Tuning, "Spawns:SKIRMISH_EVERY.1", 20.0f, 900.0f, 5.0f, 70.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_37 = { "Spawns:SKIRMISH_EVERY.2", "Time between those fights", "", 's', Keep::Tuning, "Spawns:SKIRMISH_EVERY.2", 20.0f, 900.0f, 5.0f, 150.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_38 = { "Spawns:SKIRMISH_SHIPS", "Ships on each side in those fights", "", 's', Keep::Tuning, "Spawns:SKIRMISH_SHIPS.1", 1.0f, 8.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_39 = { "Spawns:SKIRMISH_SHIPS.2", "Ships on each side in those fights", "", 's', Keep::Tuning, "Spawns:SKIRMISH_SHIPS.2", 1.0f, 8.0f, 1.0f, 3.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_40 = { "Spawns:MIN_DEFENDERS", "Guards at a mid-size station", "", 's', Keep::Tuning, "Spawns:MIN_DEFENDERS", 0.0f, 40.0f, 1.0f, 6.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_41 = { "Spawns:COUNT", "Civilians at mines, ports and prisons", "", 's', Keep::Tuning, "Spawns:COUNT", 0.0f, 10.0f, 1.0f, 3.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_42 = { "Spawns:AWAKE_MAX", "Most enemies awake around you", "", 's', Keep::Tuning, "Spawns:AWAKE_MAX", 0.0f, 40.0f, 1.0f, 16.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_43 = { "Spawns:PARK_RANGE", "Far-off guards sleep beyond", "", 's', Keep::Tuning, "Spawns:PARK_RANGE", 0.0f, 40000.0f, 500.0f, 15000.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_44 = { "Spawns:ROUT_SECONDS", "Guards run when their leader dies", "", 's', Keep::Tuning, "Spawns:ROUT_SECONDS.1", 0.0f, 180.0f, 5.0f, 25.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_45 = { "Spawns:ROUT_SECONDS.2", "Guards run when their leader dies", "", 's', Keep::Tuning, "Spawns:ROUT_SECONDS.2", 0.0f, 180.0f, 5.0f, 40.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_46 = { "Spawns:ROUT_FIRE_RANGE", "Running guards fight back this close", "", 's', Keep::Tuning, "Spawns:ROUT_FIRE_RANGE", 0.0f, 3000.0f, 100.0f, 600.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_47 = { "Spawns:CAPITAL_LOCATION", "Downed Capital Ship location odds", "", 's', Keep::Tuning, "Spawns:CAPITAL_LOCATION", 0.0f, 50.0f, 0.5f, 1.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_48 = { "Loot:FLOOR_LOOT", "Floor loot", "", 's', Keep::Tuning, "Loot:FLOOR_LOOT", 0.0f, 3.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_49 = { "Loot:BODY_LOOT", "Loot on bodies", "", 's', Keep::Tuning, "Loot:BODY_LOOT", 0.0f, 3.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_50 = { "Gear:SCALE_GEAR", "Gear follows your level", "", 'c', Keep::Tuning, "Gear:SCALE_GEAR", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_51 = { "Gear:TARGET.1", "Typical gear at level 1", "", 's', Keep::Tuning, "Gear:TARGET.1", 0.0f, 1.0f, 0.01f, 0.15f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_52 = { "Gear:TARGET.2", "Typical gear at the top level", "", 's', Keep::Tuning, "Gear:TARGET.2", 0.0f, 1.0f, 0.01f, 0.8f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_53 = { "Gear:DOWN_SHARE", "Share of people below the typical gear", "", 's', Keep::Tuning, "Gear:DOWN_SHARE", 0.0f, 1.0f, 0.01f, 0.7f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_54 = { "Gear:OUTLIER", "Chance of any gear at all", "", 's', Keep::Tuning, "Gear:OUTLIER", 0.0f, 0.5f, 0.01f, 0.06f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_55 = { "Features:VENDOR_STOCK", "Traders sell more gear", "", 'c', Keep::Tuning, "Features:VENDOR_STOCK", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_56 = { "Features:VENDOR_PRICE", "Trader prices", "", 's', Keep::Tuning, "Features:VENDOR_PRICE", 50.0f, 400.0f, 25.0f, 100.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_57 = { "Soldiers:miss", "How often soldiers miss", "", 's', Keep::Tuning, "Soldiers:miss", 0.0f, 1.0f, 0.01f, 0.6f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_58 = { "Guards:miss", "How often elite guards miss", "", 's', Keep::Tuning, "Guards:miss", 0.0f, 1.0f, 0.01f, 0.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_59 = { "Bosses:miss", "How often bosses miss", "", 's', Keep::Tuning, "Bosses:miss", 0.0f, 1.0f, 0.01f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_60 = { "Rivals:miss", "How often rival crews miss", "", 's', Keep::Tuning, "Rivals:miss", 0.0f, 1.0f, 0.01f, 0.35f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_61 = { "Soldiers:reaction", "Time to shoot after spotting you", "", 's', Keep::Tuning, "Soldiers:reaction.1", 0.0f, 4.0f, 0.05f, 0.6f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_62 = { "Soldiers:reaction.2", "Time to shoot after spotting you", "", 's', Keep::Tuning, "Soldiers:reaction.2", 0.0f, 4.0f, 0.05f, 1.1f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_63 = { "Guards:reaction", "Time to shoot after spotting you", "", 's', Keep::Tuning, "Guards:reaction.1", 0.0f, 4.0f, 0.05f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_64 = { "Guards:reaction.2", "Time to shoot after spotting you", "", 's', Keep::Tuning, "Guards:reaction.2", 0.0f, 4.0f, 0.05f, 0.75f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_65 = { "Bosses:reaction", "Time to shoot after spotting you", "", 's', Keep::Tuning, "Bosses:reaction.1", 0.0f, 4.0f, 0.05f, 0.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_66 = { "Bosses:reaction.2", "Time to shoot after spotting you", "", 's', Keep::Tuning, "Bosses:reaction.2", 0.0f, 4.0f, 0.05f, 0.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_67 = { "Rivals:reaction", "Time to shoot after spotting you", "", 's', Keep::Tuning, "Rivals:reaction.1", 0.0f, 4.0f, 0.05f, 0.15f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_68 = { "Rivals:reaction.2", "Time to shoot after spotting you", "", 's', Keep::Tuning, "Rivals:reaction.2", 0.0f, 4.0f, 0.05f, 0.35f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_69 = { "Soldiers:spotTime", "Time to spot you", "", 's', Keep::Tuning, "Soldiers:spotTime", 0.2f, 4.0f, 0.05f, 1.6f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_70 = { "Guards:spotTime", "Time to spot you", "", 's', Keep::Tuning, "Guards:spotTime", 0.2f, 4.0f, 0.05f, 1.35f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_71 = { "Bosses:spotTime", "Time to spot you", "", 's', Keep::Tuning, "Bosses:spotTime", 0.2f, 4.0f, 0.05f, 1.15f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_72 = { "Rivals:spotTime", "Time to spot you", "", 's', Keep::Tuning, "Rivals:spotTime", 0.2f, 4.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_73 = { "Soldiers:sight", "How far they can see", "", 's', Keep::Tuning, "Soldiers:sight", 2000.0f, 30000.0f, 100.0f, 11250.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_74 = { "Guards:sight", "How far they can see", "", 's', Keep::Tuning, "Guards:sight", 2000.0f, 30000.0f, 100.0f, 12000.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_75 = { "Bosses:sight", "How far they can see", "", 's', Keep::Tuning, "Bosses:sight", 2000.0f, 30000.0f, 100.0f, 15000.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_76 = { "Rivals:sight", "How far they can see", "", 's', Keep::Tuning, "Rivals:sight", 2000.0f, 30000.0f, 100.0f, 15000.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_77 = { "Soldiers:halfAngle", "How wide they can see", "", 's', Keep::Tuning, "Soldiers:halfAngle", 20.0f, 120.0f, 1.0f, 75.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_78 = { "Guards:halfAngle", "How wide they can see", "", 's', Keep::Tuning, "Guards:halfAngle", 20.0f, 120.0f, 1.0f, 75.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_79 = { "Bosses:halfAngle", "How wide they can see", "", 's', Keep::Tuning, "Bosses:halfAngle", 20.0f, 120.0f, 1.0f, 80.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_80 = { "Rivals:halfAngle", "How wide they can see", "", 's', Keep::Tuning, "Rivals:halfAngle", 20.0f, 120.0f, 1.0f, 80.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_81 = { "Soldiers:hearing", "How well they hear", "", 's', Keep::Tuning, "Soldiers:hearing", 0.0f, 2.0f, 0.01f, 0.66f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_82 = { "Guards:hearing", "How well they hear", "", 's', Keep::Tuning, "Guards:hearing", 0.0f, 2.0f, 0.01f, 0.8f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_83 = { "Bosses:hearing", "How well they hear", "", 's', Keep::Tuning, "Bosses:hearing", 0.0f, 2.0f, 0.01f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_84 = { "Rivals:hearing", "How well they hear", "", 's', Keep::Tuning, "Rivals:hearing", 0.0f, 2.0f, 0.01f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_85 = { "Soldiers:dispersion", "How badly they guess where a sound came from", "", 's', Keep::Tuning, "Soldiers:dispersion", 0.0f, 3.0f, 0.01f, 1.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_86 = { "Guards:dispersion", "How badly they guess where a sound came from", "", 's', Keep::Tuning, "Guards:dispersion", 0.0f, 3.0f, 0.01f, 1.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_87 = { "Bosses:dispersion", "How badly they guess where a sound came from", "", 's', Keep::Tuning, "Bosses:dispersion", 0.0f, 3.0f, 0.01f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_88 = { "Rivals:dispersion", "How badly they guess where a sound came from", "", 's', Keep::Tuning, "Rivals:dispersion", 0.0f, 3.0f, 0.01f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_89 = { "Soldiers:strafe", "Speed moving sideways or backwards", "", 's', Keep::Tuning, "Soldiers:strafe", 0.1f, 1.0f, 0.01f, 0.75f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_90 = { "Guards:strafe", "Speed moving sideways or backwards", "", 's', Keep::Tuning, "Guards:strafe", 0.1f, 1.0f, 0.01f, 0.8f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_91 = { "Bosses:strafe", "Speed moving sideways or backwards", "", 's', Keep::Tuning, "Bosses:strafe", 0.1f, 1.0f, 0.01f, 0.85f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_92 = { "Rivals:strafe", "Speed moving sideways or backwards", "", 's', Keep::Tuning, "Rivals:strafe", 0.1f, 1.0f, 0.01f, 0.9f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_93 = { "Personalities:Timmy:aggression", "Timid: boldness", "", 's', Keep::Tuning, "Personalities:Timmy:aggression", 0.1f, 4.0f, 0.05f, 0.7f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_94 = { "Personalities:Timmy:holdGround", "Timid: stays in the open", "", 's', Keep::Tuning, "Personalities:Timmy:holdGround", 0.1f, 4.0f, 0.05f, 0.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_95 = { "Personalities:Timmy:sprintSearch", "Timid: runs to check noises", "", 's', Keep::Tuning, "Personalities:Timmy:sprintSearch", 0.0f, 1.0f, 0.01f, 0.2f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_96 = { "Personalities:Coward:aggression", "Cowardly: boldness", "", 's', Keep::Tuning, "Personalities:Coward:aggression", 0.1f, 4.0f, 0.05f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_97 = { "Personalities:Coward:holdGround", "Cowardly: stays in the open", "", 's', Keep::Tuning, "Personalities:Coward:holdGround", 0.1f, 4.0f, 0.05f, 0.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_98 = { "Personalities:Coward:sprintSearch", "Cowardly: runs to check noises", "", 's', Keep::Tuning, "Personalities:Coward:sprintSearch", 0.0f, 1.0f, 0.01f, 0.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_99 = { "Personalities:Rat:aggression", "Sneaky: boldness", "", 's', Keep::Tuning, "Personalities:Rat:aggression", 0.1f, 4.0f, 0.05f, 0.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_100 = { "Personalities:Rat:holdGround", "Sneaky: stays in the open", "", 's', Keep::Tuning, "Personalities:Rat:holdGround", 0.1f, 4.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_101 = { "Personalities:Rat:sprintSearch", "Sneaky: runs to check noises", "", 's', Keep::Tuning, "Personalities:Rat:sprintSearch", 0.0f, 1.0f, 0.01f, 0.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_102 = { "Personalities:Normal:aggression", "Steady: boldness", "", 's', Keep::Tuning, "Personalities:Normal:aggression", 0.1f, 4.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_103 = { "Personalities:Normal:holdGround", "Steady: stays in the open", "", 's', Keep::Tuning, "Personalities:Normal:holdGround", 0.1f, 4.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_104 = { "Personalities:Normal:sprintSearch", "Steady: runs to check noises", "", 's', Keep::Tuning, "Personalities:Normal:sprintSearch", 0.0f, 1.0f, 0.01f, 0.1f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_105 = { "Personalities:SnappingTurtle:aggression", "Defensive: boldness", "", 's', Keep::Tuning, "Personalities:SnappingTurtle:aggression", 0.1f, 4.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_106 = { "Personalities:SnappingTurtle:holdGround", "Defensive: stays in the open", "", 's', Keep::Tuning, "Personalities:SnappingTurtle:holdGround", 0.1f, 4.0f, 0.05f, 1.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_107 = { "Personalities:SnappingTurtle:sprintSearch", "Defensive: runs to check noises", "", 's', Keep::Tuning, "Personalities:SnappingTurtle:sprintSearch", 0.0f, 1.0f, 0.01f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_108 = { "Personalities:Chad:aggression", "Aggressive: boldness", "", 's', Keep::Tuning, "Personalities:Chad:aggression", 0.1f, 4.0f, 0.05f, 1.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_109 = { "Personalities:Chad:holdGround", "Aggressive: stays in the open", "", 's', Keep::Tuning, "Personalities:Chad:holdGround", 0.1f, 4.0f, 0.05f, 1.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_110 = { "Personalities:Chad:sprintSearch", "Aggressive: runs to check noises", "", 's', Keep::Tuning, "Personalities:Chad:sprintSearch", 0.0f, 1.0f, 0.01f, 0.6f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_111 = { "Personalities:GigaChad:aggression", "Fearless: boldness", "", 's', Keep::Tuning, "Personalities:GigaChad:aggression", 0.1f, 4.0f, 0.05f, 1.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_112 = { "Personalities:GigaChad:holdGround", "Fearless: stays in the open", "", 's', Keep::Tuning, "Personalities:GigaChad:holdGround", 0.1f, 4.0f, 0.05f, 1.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_113 = { "Personalities:GigaChad:sprintSearch", "Fearless: runs to check noises", "", 's', Keep::Tuning, "Personalities:GigaChad:sprintSearch", 0.0f, 1.0f, 0.01f, 0.75f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_114 = { "Personalities:Wreckless:aggression", "Reckless: boldness", "", 's', Keep::Tuning, "Personalities:Wreckless:aggression", 0.1f, 4.0f, 0.05f, 3.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_115 = { "Personalities:Wreckless:holdGround", "Reckless: stays in the open", "", 's', Keep::Tuning, "Personalities:Wreckless:holdGround", 0.1f, 4.0f, 0.05f, 2.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_116 = { "Personalities:Wreckless:sprintSearch", "Reckless: runs to check noises", "", 's', Keep::Tuning, "Personalities:Wreckless:sprintSearch", 0.0f, 1.0f, 0.01f, 0.9f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_117 = { "Personalities:BEG_CHANCE", "Hurt, timid enemies beg for their life", "", 's', Keep::Tuning, "Personalities:BEG_CHANCE", 0.0f, 1.0f, 0.05f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_118 = { "Personalities:BEG_HP", "Begging starts below this share of health", "", 's', Keep::Tuning, "Personalities:BEG_HP", 0.05f, 0.6f, 0.05f, 0.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_119 = { "Personalities:TAUNT_CHANCE", "Bold enemies taunt after a kill or a hit", "", 's', Keep::Tuning, "Personalities:TAUNT_CHANCE", 0.0f, 1.0f, 0.05f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_120 = { "Aim:AIM_SKILL_SPREAD", "How different enemies' aim is", "", 's', Keep::Tuning, "Aim:AIM_SKILL_SPREAD", 0.0f, 1.0f, 0.01f, 0.3f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_121 = { "Aim:AIM_MISS_MAX", "Their worst possible aim", "", 's', Keep::Tuning, "Aim:AIM_MISS_MAX", 0.3f, 1.5f, 0.01f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_122 = { "Aim:AIM_RANGE_PER_10M", "Worse aim at long range", "", 's', Keep::Tuning, "Aim:AIM_RANGE_PER_10M", 0.0f, 0.5f, 0.01f, 0.04f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_123 = { "Aim:AIM_STREAK", "Good and bad moments", "", 's', Keep::Tuning, "Aim:AIM_STREAK", 0.0f, 1.0f, 0.01f, 0.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_124 = { "Aim:AIM_STREAK_SECONDS", "Length of a good or bad moment", "", 's', Keep::Tuning, "Aim:AIM_STREAK_SECONDS.1", 0.5f, 30.0f, 0.1f, 1.5f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_125 = { "Aim:AIM_STREAK_SECONDS.2", "Length of a good or bad moment", "", 's', Keep::Tuning, "Aim:AIM_STREAK_SECONDS.2", 0.5f, 30.0f, 0.1f, 5.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_126 = { "Aim:AIM_SETTLE_SECONDS", "Time to get their aim in", "", 's', Keep::Tuning, "Aim:AIM_SETTLE_SECONDS", 0.0f, 6.0f, 0.1f, 2.5f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_127 = { "Aim:AIM_SETTLE_PENALTY", "How badly the first shots miss", "", 's', Keep::Tuning, "Aim:AIM_SETTLE_PENALTY", 1.0f, 4.0f, 0.05f, 1.8f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_128 = { "Aim:AIM_MOVING", "Worse aim while they move", "", 's', Keep::Tuning, "Aim:AIM_MOVING", 1.0f, 3.0f, 0.05f, 1.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_129 = { "Aim:AIM_TARGET_MOVING", "Worse aim when you move", "", 's', Keep::Tuning, "Aim:AIM_TARGET_MOVING", 1.0f, 3.0f, 0.05f, 1.3f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_130 = { "Aim:AIM_UNDER_FIRE", "Worse aim right after being hit", "", 's', Keep::Tuning, "Aim:AIM_UNDER_FIRE", 1.0f, 3.0f, 0.05f, 1.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_131 = { "Aim:AIM_UNDER_FIRE_SECONDS", "How long being hit throws them off", "", 's', Keep::Tuning, "Aim:AIM_UNDER_FIRE_SECONDS", 0.0f, 6.0f, 0.1f, 1.5f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_132 = { "Aim:AIM_HOLD_FIRE", "Pauses in their shooting", "", 's', Keep::Tuning, "Aim:AIM_HOLD_FIRE", 0.0f, 0.8f, 0.01f, 0.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_133 = { "Aim:AIM_HOLD_SECONDS", "Length of a pause", "", 's', Keep::Tuning, "Aim:AIM_HOLD_SECONDS.1", 0.1f, 5.0f, 0.1f, 0.4f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_134 = { "Aim:AIM_HOLD_SECONDS.2", "Length of a pause", "", 's', Keep::Tuning, "Aim:AIM_HOLD_SECONDS.2", 0.1f, 5.0f, 0.1f, 1.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_135 = { "Fighting:STRAFE_SECONDS", "Time between side-steps", "", 's', Keep::Tuning, "Fighting:STRAFE_SECONDS.1", 0.2f, 10.0f, 0.1f, 2.5f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_136 = { "Fighting:STRAFE_SECONDS.2", "Time between side-steps", "", 's', Keep::Tuning, "Fighting:STRAFE_SECONDS.2", 0.2f, 10.0f, 0.1f, 4.5f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_137 = { "Fighting:STRAFE_DIST", "Side-step length", "", 's', Keep::Tuning, "Fighting:STRAFE_DIST.1", 50.0f, 1500.0f, 10.0f, 100.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_138 = { "Fighting:STRAFE_DIST.2", "Side-step length", "", 's', Keep::Tuning, "Fighting:STRAFE_DIST.2", 50.0f, 1500.0f, 10.0f, 250.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_139 = { "Fighting:STRAFE_ANIM_SCALE", "Speed while shooting and moving", "", 's', Keep::Tuning, "Fighting:STRAFE_ANIM_SCALE", 1.0f, 3.5f, 0.05f, 2.2f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_140 = { "Fighting:CROUCH_MAX", "Longest time crouching in the open", "", 's', Keep::Tuning, "Fighting:CROUCH_MAX", 0.0f, 6.0f, 0.1f, 1.2f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_141 = { "Fighting:CROUCH_COOLDOWN", "Time standing before crouching again", "", 's', Keep::Tuning, "Fighting:CROUCH_COOLDOWN", 0.0f, 30.0f, 0.5f, 10.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_142 = { "Fighting:POINT_BLANK", "Close noise that starts a fight", "", 's', Keep::Tuning, "Fighting:POINT_BLANK", 50.0f, 1000.0f, 10.0f, 300.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_143 = { "Fighting:REPOSITION_SECONDS", "Time between moves toward you", "", 's', Keep::Tuning, "Fighting:REPOSITION_SECONDS.1", 1.0f, 20.0f, 1.0f, 3.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_144 = { "Fighting:REPOSITION_SECONDS.2", "Time between moves toward you", "", 's', Keep::Tuning, "Fighting:REPOSITION_SECONDS.2", 1.0f, 20.0f, 1.0f, 7.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_145 = { "Fighting:ADVANCE_RADIUS", "How close they get to where they last saw you", "", 's', Keep::Tuning, "Fighting:ADVANCE_RADIUS", 100.0f, 2000.0f, 25.0f, 400.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_146 = { "Fighting:MOVE_ANIM_SCALE", "Walking speed", "", 's', Keep::Tuning, "Fighting:MOVE_ANIM_SCALE", 1.0f, 3.0f, 0.05f, 1.45f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_147 = { "Fighting:LEG_RATE_MAX", "Fastest leg movement", "", 's', Keep::Tuning, "Fighting:LEG_RATE_MAX", 1.0f, 2.5f, 0.05f, 1.6f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_148 = { "Cover:COVER_SEEK_CHANCE", "Chance they look for cover", "", 's', Keep::Tuning, "Cover:COVER_SEEK_CHANCE", 0.0f, 1.0f, 0.01f, 0.95f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_149 = { "Cover:COVER_HURT_CHANCE", "Chance they look for cover after being hit", "", 's', Keep::Tuning, "Cover:COVER_HURT_CHANCE", 0.0f, 1.0f, 0.01f, 0.99f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_150 = { "Cover:SPRINT_EXPOSED_CHANCE", "Chance they run to cover while you can see them", "", 's', Keep::Tuning, "Cover:SPRINT_EXPOSED_CHANCE", 0.0f, 1.0f, 0.01f, 0.15f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_151 = { "Cover:SPRINT_UNSEEN_CHANCE", "Chance they run to cover while hidden from you", "", 's', Keep::Tuning, "Cover:SPRINT_UNSEEN_CHANCE", 0.0f, 1.0f, 0.01f, 0.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_152 = { "Cover:SPRINT_SPEED", "Running speed", "", 's', Keep::Tuning, "Cover:SPRINT_SPEED", 300.0f, 800.0f, 10.0f, 550.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_153 = { "Cover:OPEN_FIGHT_SECONDS", "Time fighting in the open before trying cover again", "", 's', Keep::Tuning, "Cover:OPEN_FIGHT_SECONDS", 0.0f, 20.0f, 0.25f, 1.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_154 = { "Cover:COVER_RETRY", "How often they look for cover", "", 's', Keep::Tuning, "Cover:COVER_RETRY", 0.25f, 6.0f, 0.25f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_155 = { "Cover:COVER_SEARCH", "How far they look for cover", "", 's', Keep::Tuning, "Cover:COVER_SEARCH", 200.0f, 3000.0f, 25.0f, 1100.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_156 = { "Cover:COVER_SEARCH_FAR", "How far they look when nothing is nearby", "", 's', Keep::Tuning, "Cover:COVER_SEARCH_FAR", 200.0f, 5000.0f, 25.0f, 2200.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_157 = { "Cover:EXPOSED_COVER_DIST", "Furthest cover they'll go to while you can see them", "", 's', Keep::Tuning, "Cover:EXPOSED_COVER_DIST", 200.0f, 3000.0f, 25.0f, 1200.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_158 = { "Cover:EXPOSED_RUN_SECONDS", "Longest run to cover while you can see them", "", 's', Keep::Tuning, "Cover:EXPOSED_RUN_SECONDS", 0.5f, 10.0f, 0.25f, 3.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_159 = { "Cover:LOW_COVER_PENALTY", "How much they avoid low cover", "", 's', Keep::Tuning, "Cover:LOW_COVER_PENALTY", 0.0f, 2000.0f, 25.0f, 500.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_160 = { "Cover:COVER_PLAYER_DIST", "How near and far from you their cover may be", "", 's', Keep::Tuning, "Cover:COVER_PLAYER_DIST.1", 0.0f, 10000.0f, 25.0f, 350.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_161 = { "Cover:COVER_PLAYER_DIST.2", "How near and far from you their cover may be", "", 's', Keep::Tuning, "Cover:COVER_PLAYER_DIST.2", 0.0f, 10000.0f, 25.0f, 4000.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_162 = { "Cover:HIDE_SECONDS", "Time hiding between peeks", "", 's', Keep::Tuning, "Cover:HIDE_SECONDS.1", 0.1f, 10.0f, 0.1f, 0.7f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_163 = { "Cover:HIDE_SECONDS.2", "Time hiding between peeks", "", 's', Keep::Tuning, "Cover:HIDE_SECONDS.2", 0.1f, 10.0f, 0.1f, 1.6f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_164 = { "Cover:PEEK_SECONDS", "Time leaning out to shoot", "", 's', Keep::Tuning, "Cover:PEEK_SECONDS.1", 0.1f, 10.0f, 0.1f, 0.9f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_165 = { "Cover:PEEK_SECONDS.2", "Time leaning out to shoot", "", 's', Keep::Tuning, "Cover:PEEK_SECONDS.2", 0.1f, 10.0f, 0.1f, 1.8f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_166 = { "Cover:PEEK_SPEED", "Speed of leaning out and back", "", 's', Keep::Tuning, "Cover:PEEK_SPEED", 100.0f, 900.0f, 10.0f, 450.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_167 = { "Cover:COVER_BLIND_PEEKS", "Peeks without seeing you before they move", "", 's', Keep::Tuning, "Cover:COVER_BLIND_PEEKS", 1.0f, 6.0f, 1.0f, 2.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_168 = { "Cover:HURT_DUCK_SECONDS", "Hide again if hit within", "", 's', Keep::Tuning, "Cover:HURT_DUCK_SECONDS", 0.0f, 3.0f, 0.1f, 0.6f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_169 = { "Cover:BOT_LOW_MAG", "Reload in cover when the magazine is down to this share", "", 's', Keep::Tuning, "Cover:BOT_LOW_MAG", 0.0f, 0.6f, 0.05f, 0.15f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_170 = { "Cover:BOT_HEAL_COUNT", "Times each enemy heals in cover", "", 's', Keep::Tuning, "Cover:BOT_HEAL_COUNT", 0.0f, 5.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_171 = { "Cover:BOT_HEAL_HP", "They heal below this share of health", "", 's', Keep::Tuning, "Cover:BOT_HEAL_HP", 0.05f, 0.9f, 0.05f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_172 = { "Cover:BOT_HEAL_QUIET", "Heal only when not shot for", "", 's', Keep::Tuning, "Cover:BOT_HEAL_QUIET", 0.0f, 20.0f, 0.5f, 4.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_173 = { "Cover:BOT_HEAL_SECONDS", "Healing takes", "", 's', Keep::Tuning, "Cover:BOT_HEAL_SECONDS", 1.0f, 20.0f, 0.5f, 5.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_174 = { "Cover:BOT_HEAL_TO", "They heal back up to this share of health", "", 's', Keep::Tuning, "Cover:BOT_HEAL_TO", 0.1f, 1.0f, 0.05f, 0.7f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_175 = { "Cover:BOT_PUSH_SECONDS", "Bold enemies rush you while you reload or heal", "", 's', Keep::Tuning, "Cover:BOT_PUSH_SECONDS", 0.0f, 10.0f, 0.5f, 2.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_176 = { "Senses:PERCEIVE_RANGE", "How far away they notice people", "", 's', Keep::Tuning, "Senses:PERCEIVE_RANGE", 1000.0f, 20000.0f, 100.0f, 7000.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_177 = { "Senses:GUNSHOT_RANGE", "How far away they hear gunshots", "", 's', Keep::Tuning, "Senses:GUNSHOT_RANGE", 1000.0f, 30000.0f, 100.0f, 10000.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_178 = { "Senses:BOT_GUNSHOT_SCALE", "How far enemies' own gunshots carry", "", 's', Keep::Tuning, "Senses:BOT_GUNSHOT_SCALE", 0.1f, 1.0f, 0.05f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_179 = { "Senses:CALIBRE_EFFECT", "How much the gun's calibre changes how far its shot carries", "", 's', Keep::Tuning, "Senses:CALIBRE_EFFECT", 0.0f, 1.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_180 = { "Senses:SUPPRESSED_GUNSHOT", "How far suppressed gunshots carry", "", 's', Keep::Tuning, "Senses:SUPPRESSED_GUNSHOT", 0.05f, 1.0f, 0.05f, 0.35f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_181 = { "Senses:LOOK_AROUND", "Time checking out a noise", "", 's', Keep::Tuning, "Senses:LOOK_AROUND.1", 0.0f, 30.0f, 0.5f, 3.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_182 = { "Senses:LOOK_AROUND.2", "Time checking out a noise", "", 's', Keep::Tuning, "Senses:LOOK_AROUND.2", 0.0f, 30.0f, 0.5f, 6.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_183 = { "Senses:PATROL_RADIUS", "How far they wander when nothing's happening", "", 's', Keep::Tuning, "Senses:PATROL_RADIUS", 200.0f, 6000.0f, 50.0f, 1800.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_184 = { "Senses:PATROL_PAUSE", "Wait between wanders", "", 's', Keep::Tuning, "Senses:PATROL_PAUSE.1", 0.0f, 60.0f, 0.5f, 4.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_185 = { "Senses:PATROL_PAUSE.2", "Wait between wanders", "", 's', Keep::Tuning, "Senses:PATROL_PAUSE.2", 0.0f, 60.0f, 0.5f, 12.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_186 = { "Crews:BARON", "The Red Baron in every raid", "", 's', Keep::Tuning, "Crews:BARON", 0.0f, 1.0f, 0.05f, 0.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_187 = { "Crews:BARON_RISE", "Baron chance added per raid without him", "", 's', Keep::Tuning, "Crews:BARON_RISE", 0.0f, 0.5f, 0.01f, 0.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_188 = { "Crews:BARON_MAX", "Most the Baron's chance can rise to", "", 's', Keep::Tuning, "Crews:BARON_MAX", 0.0f, 1.0f, 0.05f, 0.6f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_189 = { "Crews:IMPOSTOR_CHANCE", "Chance a crew's captain poses as the Red Baron", "", 's', Keep::Tuning, "Crews:IMPOSTOR_CHANCE", 0.0f, 1.0f, 0.01f, 0.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_190 = { "Crews:CAPITAL_ODDS", "Capital ship odds", "", 's', Keep::Tuning, "Crews:CAPITAL_ODDS", 0.0f, 10.0f, 0.1f, 1.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_191 = { "Crews:COMMANDO_CREWS", "Commando crews on capital ships", "", 's', Keep::Tuning, "Crews:COMMANDO_CREWS", 0.0f, 1.0f, 0.05f, 0.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_192 = { "Crews:RUSHERS", "Crews that head straight for a station", "", 's', Keep::Tuning, "Crews:RUSHERS", 0.0f, 1.0f, 0.01f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_193 = { "Crews:ATTACK_CHANCE", "Chance a crew attacks a ship it sees", "", 's', Keep::Tuning, "Crews:ATTACK_CHANCE", 0.0f, 1.0f, 0.01f, 0.45f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_194 = { "Crews:BOARD_ONE", "Chance one crew member boards", "", 's', Keep::Tuning, "Crews:BOARD_ONE", 0.0f, 1.0f, 0.01f, 0.45f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_195 = { "Crews:BOARD_ALL", "Chance the whole crew boards", "", 's', Keep::Tuning, "Crews:BOARD_ALL", 0.0f, 1.0f, 0.01f, 0.15f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_196 = { "Crews:BREACH_HULL", "Board once the target's hull is below", "", 's', Keep::Tuning, "Crews:BREACH_HULL", 0.0f, 1.0f, 0.01f, 0.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_197 = { "Crews:FLEE_HULL", "Run away once their own hull is below", "", 's', Keep::Tuning, "Crews:FLEE_HULL.1", 0.0f, 1.0f, 0.01f, 0.1f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_198 = { "Crews:FLEE_HULL.2", "Run away once their own hull is below", "", 's', Keep::Tuning, "Crews:FLEE_HULL.2", 0.0f, 1.0f, 0.01f, 0.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_199 = { "Crews:GUN_RANGE", "Range of their ship guns", "", 's', Keep::Tuning, "Crews:GUN_RANGE", 1000.0f, 20000.0f, 100.0f, 6500.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_200 = { "Crews:GUN_CONE", "How far off the nose they fire", "", 's', Keep::Tuning, "Crews:GUN_CONE", 5.0f, 90.0f, 1.0f, 25.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_201 = { "Ship guns:GUN_SKILL", "Rival gunners' skill", "", 's', Keep::Tuning, "Ship guns:GUN_SKILL.1", 0.0f, 1.0f, 0.01f, 0.3f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_202 = { "Ship guns:GUN_SKILL.2", "Rival gunners' skill", "", 's', Keep::Tuning, "Ship guns:GUN_SKILL.2", 0.0f, 1.0f, 0.01f, 0.9f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_203 = { "Ship guns:GUN_FIRST_MISS", "How far the first shots miss", "", 's', Keep::Tuning, "Ship guns:GUN_FIRST_MISS", 0.0f, 20.0f, 0.25f, 10.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_204 = { "Ship guns:GUN_SETTLE", "How fast they correct their aim", "", 's', Keep::Tuning, "Ship guns:GUN_SETTLE", 0.0f, 1.0f, 0.01f, 0.3f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_205 = { "Ship guns:GUN_LEAD_ERROR", "How badly they aim ahead of a moving ship", "", 's', Keep::Tuning, "Ship guns:GUN_LEAD_ERROR", 0.0f, 1.0f, 0.01f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_206 = { "Ship guns:GUN_JINK", "How much your turning throws them off", "", 's', Keep::Tuning, "Ship guns:GUN_JINK", 0.0f, 5.0f, 0.05f, 2.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_207 = { "Ship guns:GUN_WANDER", "How much their aim drifts", "", 's', Keep::Tuning, "Ship guns:GUN_WANDER", 0.0f, 6.0f, 0.05f, 2.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_208 = { "Ship guns:TURRET_SPREAD", "Shell spread, all turrets", "", 's', Keep::Tuning, "Ship guns:TURRET_SPREAD", 0.0f, 4.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_209 = { "Ship guns:GUN_SPREAD_SKILL.1", "Shell spread for a beginner", "", 's', Keep::Tuning, "Ship guns:GUN_SPREAD_SKILL.1", 0.0f, 4.0f, 0.05f, 2.5f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_210 = { "Ship guns:GUN_SPREAD_SKILL.2", "Shell spread for an expert", "", 's', Keep::Tuning, "Ship guns:GUN_SPREAD_SKILL.2", 0.0f, 4.0f, 0.05f, 0.8f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_211 = { "Ship guns:TURRET_SWING", "Turret turning speed", "", 's', Keep::Tuning, "Ship guns:TURRET_SWING", 0.5f, 10.0f, 0.1f, 3.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_212 = { "Ship guns:TURRET_ON_AIM", "How close to on-target before firing", "", 's', Keep::Tuning, "Ship guns:TURRET_ON_AIM", 0.5f, 10.0f, 0.1f, 2.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_213 = { "Recoil:RECOIL_FIX", "Recoil settings on", "", 'c', Keep::Tuning, "Recoil:RECOIL_FIX", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_214 = { "Recoil:RECOIL_MULT", "Recoil, all guns", "", 's', Keep::Tuning, "Recoil:RECOIL_MULT", 0.0f, 3.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_215 = { "Recoil:RECOIL_ADS_MULT", "Recoil while aiming down sights", "", 's', Keep::Tuning, "Recoil:RECOIL_ADS_MULT", 0.0f, 2.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_216 = { "Recoil:ADS_VALUES", "Aimed shots use each gun's aim down sights value", "", 'c', Keep::Tuning, "Recoil:ADS_VALUES", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_217 = { "Recoil:HIP_KICK", "Shots at the hip kick the view", "", 'c', Keep::Tuning, "Recoil:HIP_KICK", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_218 = { "Recoil:HIP_SCALE", "Hip recoil", "", 's', Keep::Tuning, "Recoil:HIP_SCALE", 0.0f, 3.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_219 = { "Recoil:MIN_SCALE", "Least recoil for the fastest guns", "", 's', Keep::Tuning, "Recoil:MIN_SCALE", 0.2f, 1.0f, 0.05f, 1.0f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_220 = { "Recoil:REF_INTERVAL", "Full recoil up to this fire rate", "", 's', Keep::Tuning, "Recoil:REF_INTERVAL", 0.06f, 0.2f, 0.005f, 0.12f, "%.3f", "", 0.0f, "", "", When::Start };
static const Row row_221 = { "Features:DOOR_BURNING", "Blowtorch burns door locks", "", 'c', Keep::Tuning, "Features:DOOR_BURNING", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_222 = { "Features:TOOL_REFUND", "Blowtorch lasts three times longer", "", 'c', Keep::Tuning, "Features:TOOL_REFUND", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_223 = { "Features:MINE_DEFUSE", "Mine defusing", "", 'c', Keep::Tuning, "Features:MINE_DEFUSE", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_224 = { "Features:CLIMB_HEIGHT", "Step height", "", 's', Keep::Tuning, "Features:CLIMB_HEIGHT", 1.0f, 2.0f, 0.1f, 1.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_225 = { "Effects:BULLET_HOLES", "Bullet holes in walls and floors", "", 'c', Keep::Tuning, "Effects:BULLET_HOLES", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_226 = { "Effects:HOLE_SECONDS", "How long a bullet hole lasts", "", 's', Keep::Tuning, "Effects:HOLE_SECONDS", 10.0f, 300.0f, 5.0f, 60.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_227 = { "Effects:MAX_HOLES", "Most bullet holes at once", "", 's', Keep::Tuning, "Effects:MAX_HOLES", 0.0f, 500.0f, 10.0f, 250.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_228 = { "Effects:HOLE_SIZE", "Bullet hole size (cm, half width)", "", 's', Keep::Tuning, "Effects:HOLE_SIZE", 2.0f, 12.0f, 0.5f, 5.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_229 = { "Effects:IMPACT_VOICES", "Impact sounds playing at once", "", 's', Keep::Tuning, "Effects:IMPACT_VOICES", 0.0f, 20.0f, 1.0f, 6.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_230 = { "Features:MG42_SOUND_FIX", "MG42: one shot sound per bullet", "", 'c', Keep::Tuning, "Features:MG42_SOUND_FIX", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_231 = { "Effects:GATE_TAPS", "Gate superstition: two taps", "", 'c', Keep::Tuning, "Effects:GATE_TAPS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_232 = { "Effects:TAP_WINDOW", "Gate taps count this far back", "", 's', Keep::Tuning, "Effects:TAP_WINDOW", 2.0f, 15.0f, 1.0f, 6.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_233 = { "ai-Easy", "Easy", "", 's', Keep::Tuning, "all it lists", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_234 = { "mine-load", "Load", "", 's', Keep::Tuning, "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_235 = { "resetall", "Put every PvE setting back", "", 's', Keep::Tuning, "emptied", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_236 = { "Your crew:FOLLOW_NEAR", "How close they stay to you", "", 's', Keep::Tuning, "Your crew:FOLLOW_NEAR", 150.0f, 1000.0f, 10.0f, 350.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_237 = { "Your crew:LEASH", "How far they'll go from you in a fight", "", 's', Keep::Tuning, "Your crew:LEASH", 800.0f, 6000.0f, 100.0f, 2800.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_238 = { "Your crew:BASE_HP", "Health at crew level 1", "", 's', Keep::Tuning, "Your crew:BASE_HP", 100.0f, 600.0f, 10.0f, 200.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_239 = { "Your crew:HP_PER_LEVEL", "Extra health per crew level", "", 's', Keep::Tuning, "Your crew:HP_PER_LEVEL", 0.0f, 100.0f, 5.0f, 25.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_240 = { "Your crew:miss.1", "Misses compared to rivals, crew level 1", "", 's', Keep::Tuning, "Your crew:miss.1", 0.0f, 1.5f, 0.05f, 0.65f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_241 = { "Your crew:miss.2", "Misses compared to rivals, crew level 5", "", 's', Keep::Tuning, "Your crew:miss.2", 0.0f, 1.5f, 0.05f, 0.4f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_242 = { "Your crew:reaction.1", "Reaction time compared to rivals, crew level 1", "", 's', Keep::Tuning, "Your crew:reaction.1", 0.0f, 1.5f, 0.05f, 0.65f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_243 = { "Your crew:reaction.2", "Reaction time compared to rivals, crew level 5", "", 's', Keep::Tuning, "Your crew:reaction.2", 0.0f, 1.5f, 0.05f, 0.35f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_244 = { "Your crew:spotTime.1", "Time to spot enemies compared to rivals, crew level 1", "", 's', Keep::Tuning, "Your crew:spotTime.1", 0.0f, 1.5f, 0.05f, 0.75f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_245 = { "Your crew:spotTime.2", "Time to spot enemies compared to rivals, crew level 5", "", 's', Keep::Tuning, "Your crew:spotTime.2", 0.0f, 1.5f, 0.05f, 0.45f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_246 = { "Your crew:GUN_SKILL.1", "Gunner's skill at crew level 1", "", 's', Keep::Tuning, "Your crew:GUN_SKILL.1", 0.0f, 1.0f, 0.01f, 0.2f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_247 = { "Your crew:GUN_SKILL.2", "Gunner's skill at crew level 5", "", 's', Keep::Tuning, "Your crew:GUN_SKILL.2", 0.0f, 1.0f, 0.01f, 0.9f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_248 = { "Your crew:GUN_REACT", "Gunner's time to start shooting", "", 's', Keep::Tuning, "Your crew:GUN_REACT.1", 0.0f, 5.0f, 0.1f, 0.8f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_249 = { "Your crew:GUN_REACT.2", "Gunner's time to start shooting", "", 's', Keep::Tuning, "Your crew:GUN_REACT.2", 0.0f, 5.0f, 0.1f, 1.8f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_250 = { "Your crew:GUN_TALENT", "How much gunners differ from each other", "", 's', Keep::Tuning, "Your crew:GUN_TALENT", 0.0f, 1.0f, 0.01f, 0.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_251 = { "Ship guns:GUNNER_RANGE", "Your gunner's range", "", 's', Keep::Tuning, "Ship guns:GUNNER_RANGE", 0.5f, 3.0f, 0.05f, 1.75f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_252 = { "Ship guns:GUNNER_ARC", "How far your gunner turns the turrets", "", 's', Keep::Tuning, "Ship guns:GUNNER_ARC", 30.0f, 180.0f, 5.0f, 170.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_253 = { "Ship guns:GUNNER_PITCH_SLACK", "How far above or below your gunner still fires", "", 's', Keep::Tuning, "Ship guns:GUNNER_PITCH_SLACK", 0.0f, 75.0f, 1.0f, 45.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_254 = { "Crews:RUSTBUCKET_SPEED", "Top speed", "", 's', Keep::Tuning, "Crews:RUSTBUCKET_SPEED", 0.5f, 3.0f, 0.05f, 1.25f, "%.2f", "", 0.0f, "", "", When::Start };
static const Row row_255 = { "Crews:RUSTBUCKET_ACCEL", "Acceleration", "", 's', Keep::Tuning, "Crews:RUSTBUCKET_ACCEL", 0.5f, 4.0f, 0.1f, 1.5f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_256 = { "Crews:BOOST_SPEED", "Boost: top speed", "", 's', Keep::Tuning, "Crews:BOOST_SPEED", 1.0f, 4.0f, 0.1f, 1.8f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_257 = { "Crews:BOOST_ACCEL", "Boost: acceleration", "", 's', Keep::Tuning, "Crews:BOOST_ACCEL", 1.0f, 8.0f, 0.5f, 4.0f, "%.1f", "", 0.0f, "", "", When::Start };
static const Row row_258 = { "Crews:BOOST_SECONDS", "Boost: how long", "", 's', Keep::Tuning, "Crews:BOOST_SECONDS", 1.0f, 15.0f, 1.0f, 4.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_259 = { "Crews:BOOST_COOLDOWN", "Boost: wait before the next", "", 's', Keep::Tuning, "Crews:BOOST_COOLDOWN", 0.0f, 60.0f, 1.0f, 12.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_260 = { "Features:SHIP_REPAIR", "Blowtorch repairs your ship", "", 'c', Keep::Tuning, "Features:SHIP_REPAIR", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_261 = { "Features:EXTINGUISHER_REPAIR", "Extinguisher mends the hull at the game's rate", "", 'c', Keep::Tuning, "Features:EXTINGUISHER_REPAIR", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_262 = { "Features:MINIMAP", "Minimap and full map", "", 'c', Keep::Tuning, "Features:MINIMAP", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_263 = { "maplook", "Look", "", 'o', Keep::File, "config/map_look.txt", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "Hull plate|Field chart|Helm scope", "hull|chart|scope", When::Now };
static const Row row_264 = { "mapsource", "Floor plans", "", 'o', Keep::File, "config/map_source.txt", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "New maps|Ahtu's|Game scans", "maps|ahtu|scan", When::Now };
static const Row row_265 = { "maplight", "Light beside the job you follow", "", 'o', Keep::File, "config/map_light.txt", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "Neon tube|Cold cathode|Caged lamp|Alarm beacon", "tube|cathode|bulkhead|beacon", When::Now };
static const Row row_266 = { "mapsolid", "How solid the map is", "", 's', Keep::File, "config/map_solid.txt", 30.0f, 100.0f, 5.0f, 100.0f, "%.0f%%", "", 0.0f, "", "", When::Now };
static const Row row_267 = { "mapsize", "Small map size", "", 's', Keep::File, "config/map_size.txt", 60.0f, 160.0f, 5.0f, 100.0f, "%.0f%%", "", 0.0f, "", "", When::Now };
static const Row row_268 = { "mapminimal", "Minimal small map", "", 'c', Keep::File, "config/map_minimal.txt", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_269 = { "Features:MAP_TASKS", "Task list and route", "", 'c', Keep::Tuning, "Features:MAP_TASKS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_270 = { "Features:MAP_KILLS", "Where your kills fell", "", 'c', Keep::Tuning, "Features:MAP_KILLS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_271 = { "Features:MAP_DROPS", "Where you dropped things", "", 'c', Keep::Tuning, "Features:MAP_DROPS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_272 = { "Features:MAP_DOORS", "Locked doors", "", 'c', Keep::Tuning, "Features:MAP_DOORS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_273 = { "Features:MAP_CREW", "Your crewmates", "", 'c', Keep::Tuning, "Features:MAP_CREW", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_274 = { "layer-rooms", "Rooms", "", 'c', Keep::Layer, "rooms", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_275 = { "layer-exits", "Ways out", "", 'c', Keep::Layer, "exits", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_276 = { "layer-vaults", "Vaults, depots", "", 'c', Keep::Layer, "vaults", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_277 = { "layer-tasks", "Task spots", "", 'c', Keep::Layer, "tasks", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_278 = { "layer-doors", "Doors", "", 'c', Keep::Layer, "doors", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_279 = { "layer-valuables", "Valuables", "", 'c', Keep::Layer, "valuables", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_280 = { "layer-containers", "Containers", "", 'c', Keep::Layer, "containers", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_281 = { "layer-bodies", "Bodies", "", 'c', Keep::Layer, "bodies", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_282 = { "layer-gear", "Machines", "", 'c', Keep::Layer, "gear", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_283 = { "layer-spawns", "Breach spawns", "", 'c', Keep::Layer, "spawns", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_284 = { "layer-unsure", "Unsure spots", "", 'c', Keep::Layer, "unsure", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_285 = { "layer-grid", "Grid", "", 'c', Keep::Layer, "grid", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_286 = { "layer-way", "Way to task", "", 'c', Keep::Layer, "way", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_287 = { "layer-crew", "Crew", "", 'c', Keep::Layer, "crew", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_288 = { "layer-kills", "Kills, drops", "", 'c', Keep::Layer, "kills", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_289 = { "Features:CREW_HUD", "Crew health readout in raids", "", 'c', Keep::Tuning, "Features:CREW_HUD", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_290 = { "crewsize", "Size", "", 's', Keep::File, "config/crew_size.txt", 60.0f, 160.0f, 5.0f, 100.0f, "%.0f%%", "", 0.0f, "", "", When::Now };
static const Row row_291 = { "crewsolid", "How solid they are", "", 's', Keep::File, "config/crew_solid.txt", 30.0f, 100.0f, 5.0f, 100.0f, "%.0f%%", "", 0.0f, "", "", When::Now };
static const Row row_292 = { "crewminimal", "Minimal crew health", "", 'c', Keep::File, "config/crew_minimal.txt", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_293 = { "Features:HINTS", "First-time hints", "", 'c', Keep::Tuning, "Features:HINTS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_294 = { "Features:LORE_ARRIVAL", "Lore line when you reach a place", "", 'c', Keep::Tuning, "Features:LORE_ARRIVAL", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_295 = { "Features:LORE_LOADING", "Lore line on the loading screen", "", 'c', Keep::Tuning, "Features:LORE_LOADING", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_296 = { "Features:DEATH_SCREEN", "Death screen: who killed you", "", 'c', Keep::Tuning, "Features:DEATH_SCREEN", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_297 = { "Features:END_SCREEN", "Raid facts on the game's end screen", "", 'c', Keep::Tuning, "Features:END_SCREEN", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_298 = { "Features:RAID_SUMMARY", "Raid summary in the lobby", "", 'c', Keep::Tuning, "Features:RAID_SUMMARY", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_299 = { "Features:BRIEFINGS", "Handler briefings on contracts", "", 'c', Keep::Tuning, "Features:BRIEFINGS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_300 = { "Features:STASH_TOOLS", "Stash tools", "", 'c', Keep::Tuning, "Features:STASH_TOOLS", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_301 = { "Features:SORT_FADE", "Stash SORT: black screen while sorting", "", 'c', Keep::Tuning, "Features:SORT_FADE", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_302 = { "f9-dump", "Save one frame's working pictures", "", 'b', Keep::Bridge, "bridge/upscaler_dump", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_303 = { "f9-again", "Try the upscaler again", "", 'b', Keep::Bridge, "bridge/upscaler_failed", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", 0.0f, "", "", When::Now };
static const Row row_304 = { "Features:FRAME_LOG", "Frame times in the log", "", 'c', Keep::Tuning, "Features:FRAME_LOG", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };
static const Row row_305 = { "Features:DEBUG_MENU", "F9 opens this page", "", 'c', Keep::Tuning, "Features:DEBUG_MENU", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", 0.0f, "", "", When::Start };

static const Item items_upscaler_0[] = {
    { "mode", 'o', "Drawn by", "OptiScaler is the usual one. The others are built into our mod and skip OptiScaler", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "Off|OptiScaler|Built in: FSR 3.1 for DirectX 11|Built in: FSR 3.1 from AMD's file|Built in: FSR 4 from AMD's file|Built in: FSR 4, the small model|Built in: FSR 2.3 from AMD's file|Built in: XeSS|Measure only, change nothing", nullptr, &row_0, nullptr, nullptr, 0, false },
    { "modenow", 'p', "In use now", "What is enlarging the picture now", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_upscaler_1[] = {
    { "4081", 'o', "Upscaler", "What enlarges the picture. The same choice as Upscaler under Everyday", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "FSR 4.1.2|FSR 3.1.6|XeSS|FSR 2.2|DLSS", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "4272", 'o', "FFX Upscaler", "Which version of AMD's FSR does the work", "n:fsr", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "FSR 4.1.2|FSR 3.1.6|FSR 2.3.4", nullptr, nullptr, nullptr, &Of<&Config::FfxUpscalerIndex>::cfg, 0, true },
    { "4096", 'p', "Draws at -> shown at", "The size the game draws, and the size you see", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "4445", 'c', "Upscaler Debug View", "Lays FSR's working pictures over the game: movement top left, blending top right", "n:fsr", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrDebugView>::cfg, 0, false },
};
static const Item items_upscaler_2[] = {
    { "4155", 'c', "Don't Use NTShared", "How DirectX 11 pictures are handed to a DirectX 12 upscaler. On is the safe way", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DontUseNTShared>::cfg, 0, true },
};
static const Item items_upscaler_3[] = {
    { "4348", 'o', "FSR4 Preset", "FSR 4 tuned for one quality step: 0 native, 1 Quality, 2 Balanced, 3 Performance. Default follows your Quality", "n:fsr4", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Default|Preset 0|Preset 1|Preset 2|Preset 3|Preset 4|Preset 5", values_0, nullptr, nullptr, &Of<&Config::Fsr4Preset>::cfg, 0, true },
    { "4402", 'o', "FSR4 Model", "Which FSR 4 network runs. INT8 is the lighter one, for older cards. Auto picks for your card", "n:fsr4", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Auto|FP8|INT8|INT8 RDNA2|INT8 Lite", values_1, nullptr, nullptr, &Of<&Config::Fsr4Model>::cfg, 0, true },
    { "4310", 'o', "Input Color Space", "How colours are handed to FSR 4. Change it only if colours look wrong", "n:fsr4", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Linear (Default)|Non-Linear|Non-Linear sRGB|Non-Linear PQ", nullptr, nullptr, nullptr, nullptr, 0, true },
    { "4471", 'c', "Watermark", "Shows a small FSR 4 mark, to prove it is running", "n:fsr4", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::Fsr4EnableWatermark>::cfg, 0, false },
};
static const Item items_upscaler_4[] = {
    { "4496", 'b', "Stability", "Sets the sliders for a calm picture that may smear a little", "n:fsr3", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "4507", 'b', "Motion", "Sets the sliders for a clean picture in movement that may shimmer a little", "n:fsr3", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "4518", 'b', "Default", "Puts the FSR 3 sliders back", "n:fsr3", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "4539", 's', "Velocity Factor", "Lower: calmer bright spots, more smearing. Higher: less smearing, more shimmer", "n:fsr3", 0.0f, 1.0f, 0.01f, 0.5f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrVelocity>::cfg, 0, false },
    { "4550", 's', "Reactive Scale", "Higher values cut smearing behind moving things", "n:fsr3", 0.0f, 1.0f, 0.001f, 0.333f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrReactiveScale>::cfg, 0, false },
    { "4558", 's', "Shading Scale", "How quickly changes in light are picked up", "n:fsr3", 0.0f, 1.0f, 0.001f, 0.5f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrShadingScale>::cfg, 0, false },
    { "4566", 's', "Acc. Added Per Frame", "How fast newly uncovered parts of the picture fill in. Lower cuts smearing", "n:fsr3", 0.0f, 1.0f, 0.001f, 0.333f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrAccAddPerFrame>::cfg, 0, false },
    { "4578", 's', "Min. Disocclusion Acc.", "Higher calms white flicker around thin swaying things. Too high smears", "n:fsr3", -1.0f, 1.0f, 0.001f, 0.0f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrMinDisOccAcc>::cfg, 0, false },
};
static const Item items_upscaler_5[] = {
    { "4203", 'o', "Network Models", "Which XeSS network runs. Hardly makes a difference", "n:xessi", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "KPSS|SPLAT|MODEL_3|MODEL_4|MODEL_5|MODEL_6", values_2, nullptr, nullptr, &Of<&Config::NetworkModel>::cfg, 0, true },
    { "4219", 'c', "Dump (Shift+Del)", "Saves what XeSS works with to files, for fault reports", "n:xessi", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "4226", 'i', "frames", "How many frames that save covers", "n:xessi", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_upscaler_6[] = {
    { "4172", 'c', "Use CopyResource for Inputs", "Another way to copy pictures in, for Vulkan games", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "4176", 'c', "Use CopyResource for Output", "Another way to copy pictures out, for Vulkan games", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_upscaler_7[] = {
    { "4069", 'o', "Ray Reconstruction", "Cleans up ray tracing. Marauders has no ray tracing", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Auto|Off|XeSS|FSR 4", nullptr, nullptr, nullptr, &Of<&Config::RRRegularUpscaler>::cfg, 0, false },
};
static const Card cards_upscaler[] = {
    { "Who draws", "", "", items_upscaler_0, (int) std::size(items_upscaler_0) },
    { "Upscaler", "", "", items_upscaler_1, (int) std::size(items_upscaler_1) },
    { "Dx11 with Dx12", "n:dx11", "", items_upscaler_2, (int) std::size(items_upscaler_2) },
    { "FSR 4", "", "", items_upscaler_3, (int) std::size(items_upscaler_3) },
    { "FSR 3 tuning", "", "", items_upscaler_4, (int) std::size(items_upscaler_4) },
    { "XeSS", "", "", items_upscaler_5, (int) std::size(items_upscaler_5) },
    { "Vulkan with Dx12", "x:Vulkan games only", "", items_upscaler_6, (int) std::size(items_upscaler_6) },
    { "Ray reconstruction", "x:the game has no ray tracing", "", items_upscaler_7, (int) std::size(items_upscaler_7) },
};
static const Item items_dlss_0[] = {
    { "4648", 'c', "Render Presets Override", "Use the DLSS model chosen here, not NVIDIA's own pick", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::RenderPresetOverride>::cfg, 0, false },
    { "4659", 'o', "Override Preset", "One DLSS model for every quality step", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET A|PRESET B|PRESET C|PRESET D|PRESET E|PRESET F|PRESET G|PRESET H|PRESET I|PRESET J|PRESET K|PRESET L|PRESET M|PRESET N|PRESET O|Latest", values_3, nullptr, nullptr, &Of<&Config::RenderPresetForAll>::cfg, 0, false },
    { "4667", 'b', "Apply Changes", "Starts DLSS again with these choices", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_dlss_1[] = {
    { "4718", 'o', "DLAA Preset", "DLSS model at Native AA", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET J|PRESET K|PRESET L|PRESET M|Latest", values_4, nullptr, nullptr, &Of<&Config::RenderPresetDLAA>::cfg, 0, false },
    { "4719", 'o', "UltraQ Preset", "DLSS model at Ultra Quality", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET J|PRESET K|PRESET L|PRESET M|Latest", values_4, nullptr, nullptr, &Of<&Config::RenderPresetUltraQuality>::cfg, 0, false },
    { "4720", 'o', "Quality Preset", "DLSS model at Quality", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET J|PRESET K|PRESET L|PRESET M|Latest", values_4, nullptr, nullptr, &Of<&Config::RenderPresetQuality>::cfg, 0, false },
    { "4721", 'o', "Balanced Preset", "DLSS model at Balanced", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET J|PRESET K|PRESET L|PRESET M|Latest", values_4, nullptr, nullptr, &Of<&Config::RenderPresetBalanced>::cfg, 0, false },
    { "4722", 'o', "Perf Preset", "DLSS model at Performance", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET J|PRESET K|PRESET L|PRESET M|Latest", values_4, nullptr, nullptr, &Of<&Config::RenderPresetPerformance>::cfg, 0, false },
    { "4723", 'o', "UltraP Preset", "DLSS model at Ultra Performance", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET J|PRESET K|PRESET L|PRESET M|Latest", values_4, nullptr, nullptr, &Of<&Config::RenderPresetUltraPerformance>::cfg, 0, false },
    { "4696", 'c', "Use Generic App Id with DLSS", "Try this if NVIDIA's app keeps putting its own model back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::UseGenericAppIdWithDlss>::cfg, 's', false },
};
static const Item items_dlss_2[] = {
    { "4630", 'c', "Render Presets Override", "The same, for ray tracing clean-up", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DLSSDRenderPresetOverride>::cfg, 0, false },
    { "4640", 'o', "Override Preset", "One ray reconstruction model for every step", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET A|PRESET B|PRESET C|PRESET D|PRESET E|PRESET F|Latest", values_5, nullptr, nullptr, &Of<&Config::DLSSDRenderPresetForAll>::cfg, 0, false },
    { "4709", 'o', "DLAA Preset", "Ray reconstruction model at Native AA", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET D|PRESET E|PRESET F|Latest", values_6, nullptr, nullptr, &Of<&Config::DLSSDRenderPresetDLAA>::cfg, 0, false },
    { "4710", 'o', "UltraQ Preset", "Ray reconstruction model at Ultra Quality", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET D|PRESET E|PRESET F|Latest", values_6, nullptr, nullptr, &Of<&Config::DLSSDRenderPresetUltraQuality>::cfg, 0, false },
    { "4711", 'o', "Quality Preset", "Ray reconstruction model at Quality", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET D|PRESET E|PRESET F|Latest", values_6, nullptr, nullptr, &Of<&Config::DLSSDRenderPresetQuality>::cfg, 0, false },
    { "4712", 'o', "Balanced Preset", "Ray reconstruction model at Balanced", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET D|PRESET E|PRESET F|Latest", values_6, nullptr, nullptr, &Of<&Config::DLSSDRenderPresetBalanced>::cfg, 0, false },
    { "4713", 'o', "Perf Preset", "Ray reconstruction model at Performance", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET D|PRESET E|PRESET F|Latest", values_6, nullptr, nullptr, &Of<&Config::DLSSDRenderPresetPerformance>::cfg, 0, false },
    { "4714", 'o', "UltraP Preset", "Ray reconstruction model at Ultra Performance", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "DEFAULT|PRESET D|PRESET E|PRESET F|Latest", values_6, nullptr, nullptr, &Of<&Config::DLSSDRenderPresetUltraPerformance>::cfg, 0, false },
};
static const Item items_dlss_3[] = {
    { "dlsspreset", 'o', "Our pick of NVIDIA's model", "Letters are NVIDIA's own names for its models", "n:nvidia", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "NVIDIA's choice|J|K|L|M", nullptr, &row_1, nullptr, nullptr, 0, false },
};
static const Card cards_dlss[] = {
    { "DLSS presets", "n:dlss", "", items_dlss_0, (int) std::size(items_dlss_0) },
    { "Preset for each quality", "n:dlss", "", items_dlss_1, (int) std::size(items_dlss_1) },
    { "DLSS ray reconstruction presets", "x:the game has no ray tracing", "", items_dlss_2, (int) std::size(items_dlss_2) },
    { "Through our mod", "", "", items_dlss_3, (int) std::size(items_dlss_3) },
};
static const Item items_sharp_0[] = {
    { "8081", 'c', "Override", "Use the strength set here, not the one the game sends", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::OverrideSharpness>::cfg, 0, true },
    { "8107", 's', "Strength", "How much the picture is sharpened. The same as Sharpness under Everyday", "n:sharpon", 0.0f, 1.0f, 0.001f, 0.0f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::Sharpness>::cfg, 0, false },
    { "8141", 'o', "Method", "Which sharpener runs. The upscaler's own is fine for most people", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Upscaler's default|RCAS|Depth Aware (RCAS)|Depth Aware (DAS)|Neural (BaBa)|OptiSharpen", nullptr, nullptr, nullptr, nullptr, 0, true },
    { "8188", 'c', "Clamp Output", "Stops bright halos around edges", "n:method", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DAClampOutput>::cfg, 0, false },
    { "8099", 'p', "In use now", "The strength at work now", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_sharp_1[] = {
    { "8181", 'c', "Enable Motion Adaptive Sharpness", "Sharpen more or less where the picture moves", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MotionSharpnessEnabled>::cfg, 0, false },
    { "8473", 's', "MotionSharpness", "Below 0 = softer in movement, above 0 = sharper", "n:mas", -1.0f, 1.0f, 0.001f, 0.2f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MotionSharpness>::cfg, 0, false },
    { "8482", 's', "MotionThreshold", "How much must move before it counts. Higher ignores small movement", "n:mas", 0.0f, 100.0f, 0.05f, 0.0f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MotionThreshold>::cfg, 0, false },
    { "8490", 's', "MotionRange", "How gently the change comes in. Higher is smoother", "n:mas", 0.01f, 100.0f, 0.049995f, 10.0f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MotionScaleLimit>::cfg, 0, false },
    { "8205", 'c', "MAS Debug", "Paints it: red is sharpened more, green less", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MotionSharpnessDebug>::cfg, 0, false },
};
static const Item items_sharp_2[] = {
    { "8438", 'c', "Contrast Enabled", "Holds sharpening back where light meets dark", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ContrastEnabled>::cfg, 0, false },
    { "8446", 's', "Contrast", "How much it holds back", "n:contrast", 0.0f, 2.0f, 0.01f, 0.0f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::Contrast>::cfg, 0, false },
};
static const Item items_sharp_3[] = {
    { "8386", 's', "Depth Bias", "Higher: less flicker, softer edges. Lower: finer detail, more noise", "", 0.0001f, 0.003f, 0.0001f, 0.001f, "%.4f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DADepthBias>::cfg, 0, false },
    { "8396", 's', "Depth Scale", "Higher: fewer halos around objects. Lower: sharper edges", "", 25.0f, 400.0f, 0.1875f, 100.0f, "%.1f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DADepthScale>::cfg, 0, false },
    { "8428", 'b', "Reset Depth Values", "Puts both depth sliders back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_sharp_4[] = {
    { "8219", 'o', "Neural Model", "A sharpens evenly, B favours edges", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Model A (standard)|Model B (edge-enhanced)", values_7, nullptr, nullptr, &Of<&Config::BabaNeuralModel>::cfg, 0, false },
    { "8226", 's', "Edge Response", "How strongly edges are treated", "", -1.0f, 1.0f, 0.01f, 0.0f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::BabaNeuralEdgeResponse>::cfg, 0, false },
    { "8238", 'o', "Debug View", "Shows what the sharpener changes in place of the picture", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Normal|Sharpening map|Residual map", values_8, nullptr, nullptr, &Of<&Config::BabaNeuralDebugView>::cfg, 0, false },
    { "8247", 'b', "Reset Neural Values", "Puts the neural sliders back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_sharp_5[] = {
    { "8268", 'o', "Model", "Natural is balanced. B50-E1 has fewer dark outlines. Crisp is the sharpest", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "Natural D10|B50-E1|Crisp D10 p50", values_8, nullptr, nullptr, &Of<&Config::OptiSharpenModel>::cfg, 0, false },
    { "8291", 's', "Texture Strength", "Brings out fine texture, even with Strength at 0", "", 0.0f, 3.0f, 0.01f, 1.5f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::OptiSharpenTexture>::cfg, 0, false },
    { "8295", 'b', "Light", "Fine texture, light", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "8299", 'b', "Strong", "Fine texture, strong", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "8320", 'o', "Limiter Preset", "For OptiScaler's testers", "x:only in OptiScaler test builds", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "PRODUCTION|LOW-P OFF|ALL OFF", values_8, nullptr, nullptr, &Of<&Config::LimiterPreset>::cfg, 0, false },
    { "8333", 's', "Strength PRODUCTION", "For OptiScaler's testers", "x:only in OptiScaler test builds", 0.0f, 1.0f, 0.001f, 0.4f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "8333-2", 's', "Strength LOW-P OFF", "For OptiScaler's testers", "x:only in OptiScaler test builds", 0.0f, 1.0f, 0.001f, 0.4f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "8333-3", 's', "Strength ALL OFF", "For OptiScaler's testers", "x:only in OptiScaler test builds", 0.0f, 1.0f, 0.001f, 0.4f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "8341", 'c', "Show Preset Name", "For OptiScaler's testers", "x:only in OptiScaler test builds", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::LimiterShowPreset>::cfg, 0, false },
    { "8348", 'o', "Debug View", "Shows what the sharpener changes in place of the picture", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Normal|Sharpening map|Change magnitude", values_8, nullptr, nullptr, &Of<&Config::OptiSharpenDebugView>::cfg, 0, false },
    { "8357", 'b', "Reset OptiSharpen Values", "Puts the OptiSharpen settings back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_sharp_6[] = {
    { "Features:SHARPEN", 's', "The game's Sharpen", "0 = none (the game's). Counters the soft look of the game's anti-aliasing; 0.5-1 is a good range, higher can look grainy", "", 0.0f, 2.0f, 0.1f, 0.5f, "%.1f", "", "", 0.0f, "", nullptr, &row_2, nullptr, nullptr, 0, false },
    { "modsharp", 's', "Our mod's sharpening", "Runs after any upscaler", "n:dx11", 0.0f, 1.0f, 0.05f, 0.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_3, nullptr, nullptr, 0, false },
    { "sharpener", 'm', "Our mod's method", "RCAS is the one FSR uses. CAS is AMD's older one", "n:dx11", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "RCAS|CAS", nullptr, &row_4, nullptr, nullptr, 0, false },
    { "motionsharp", 's', "Ours, where it moves", "Below 0 = softer in motion", "n:dx11", -1.0f, 1.0f, 0.05f, 0.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_5, nullptr, nullptr, 0, false },
};
static const Card cards_sharp[] = {
    { "Sharpness", "", "", items_sharp_0, (int) std::size(items_sharp_0) },
    { "Change with movement", "n:method", "", items_sharp_1, (int) std::size(items_sharp_1) },
    { "Contrast", "n:rcas", "", items_sharp_2, (int) std::size(items_sharp_2) },
    { "Depth Aware", "n:da", "", items_sharp_3, (int) std::size(items_sharp_3) },
    { "Neural (BaBa)", "n:baba", "", items_sharp_4, (int) std::size(items_sharp_4) },
    { "OptiSharpen", "n:opti", "", items_sharp_5, (int) std::size(items_sharp_5) },
    { "Other sharpening", "", "", items_sharp_6, (int) std::size(items_sharp_6) },
};
static const Item items_size_0[] = {
    { "8526", 'c', "Override all", "One size for every quality step. Wins over Quality under Everyday", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::UpscaleRatioOverrideEnabled>::cfg, 0, false },
    { "8540", 'c', "Override per quality preset", "A size of its own for each quality step", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::QualityRatioOverrideEnabled>::cfg, 0, false },
    { "8559", 's', "All Ratios", "Shrink by this much. 1.5 on 2560x1440 draws 1707x960", "n:ratioall", 1.0f, 3.0f, 0.001f, 1.5f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::UpscaleRatioOverrideValue>::cfg, 0, false },
    { "8566", 's', "DLAA", "Shrink at Native AA", "n:ratioq", 1.0f, 3.0f, 0.001f, 1.0f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::QualityRatio_DLAA>::cfg, 0, false },
    { "8574", 's', "Quality", "Shrink at Quality", "n:ratioq", 1.0f, 3.0f, 0.001f, 1.5f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::QualityRatio_Quality>::cfg, 0, false },
    { "8578", 's', "Balanced", "Shrink at Balanced", "n:ratioq", 1.0f, 3.0f, 0.001f, 1.7f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::QualityRatio_Balanced>::cfg, 0, false },
    { "8582", 's', "Performance", "Shrink at Performance", "n:ratioq", 1.0f, 3.0f, 0.001f, 2.0f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::QualityRatio_Performance>::cfg, 0, false },
    { "8570", 's', "Ultra Quality", "Shrink at Ultra Quality", "x:our mod never asks for it", 1.0f, 3.0f, 0.001f, 1.3f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::QualityRatio_UltraQuality>::cfg, 0, false },
    { "8586", 's', "Ultra Performance", "Shrink at Ultra Performance", "x:our mod never asks for it", 1.0f, 3.0f, 0.001f, 3.0f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::QualityRatio_UltraPerformance>::cfg, 0, false },
    { "9108", 'c', "Enable Extended Limits", "Lets the sliders here go further than is sensible", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ExtendedLimits>::cfg, 0, false },
};
static const Item items_size_1[] = {
    { "8619", 'c', "Enable", "Enlarges past your screen, then shrinks back: sharper, but slower", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::OutputScalingEnabled>::cfg, 0, false },
    { "8660", 'o', "Downscaler", "What shrinks it back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "FSR1|Bicubic|Lanczos3|MAGIC", values_9, nullptr, nullptr, &Of<&Config::OutputScalingDownscaler>::cfg, 0, false },
    { "8694", 's', "Ratio", "How far past your screen. Below 1 is cheaper, above 1 sharper", "", 0.5f, 3.0f, 0.01f, 1.5f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::OutputScalingMultiplier>::cfg, 0, false },
    { "8671", 'b', "Apply Change", "Starts it with these values", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, true },
    { "8699", 'p', "Output scaling is", "What it is doing now", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_size_2[] = {
    { "9103", 'c', "DRS Override Minimum", "The smallest size a game may drop to", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DrsMinOverrideEnabled>::cfg, 0, false },
    { "9114", 'c', "DRS Override Maximum", "The largest size a game may use", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DrsMaxOverrideEnabled>::cfg, 0, false },
};
static const Item items_size_3[] = {
    { "preset", 'o', "Quality", "The same as Quality under Everyday", "", 0.0f, 1.0f, 1.0f, 2.0f, "%.0f", "", "", 0.0f, "Native AA|Ultra quality|Quality|Balanced|Performance", nullptr, &row_6, nullptr, nullptr, 0, false },
    { "scale", 's', "Size of your own", "In place of Quality. DLSS takes only 50, 58, 67 and 100", "", 49.0f, 100.0f, 1.0f, 49.0f, "%.0f%%", "", "By quality", 49.0f, "", nullptr, &row_7, nullptr, nullptr, 0, false },
    { "Features:RENDER_SCALE", 's', "The game's render scale", "0 = the game's own resolution scale (its Settings slider). 50-100 renders at that % and upscales (with TAAU on); it then overrides the game's slider until you restart the game", "", 0.0f, 100.0f, 5.0f, 0.0f, "%.0f", "", "The game's", 0.0f, "", nullptr, &row_8, nullptr, nullptr, 0, false },
    { "Features:TAAU", 'c', "The game's own upscaling (TAAU)", "Off = the game's. Below 100 % resolution scale the image is upsampled inside the anti-aliasing (temporal upsampling): sharper and without speckles. No change at 100 %", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_9, nullptr, nullptr, 0, false },
};
static const Card cards_size[] = {
    { "Upscale ratio override", "", "", items_size_0, (int) std::size(items_size_0) },
    { "Output scaling", "", "", items_size_1, (int) std::size(items_size_1) },
    { "Dynamic resolution limits", "x:our mod does not use dynamic resolution", "", items_size_2, (int) std::size(items_size_2) },
    { "The mod's and the game's own size", "", "", items_size_3, (int) std::size(items_size_3) },
};
static const Item items_textures_0[] = {
    { "10275", 's', "Mipmap Bias", "Below 0 = sharper, busier textures. Above 0 = softer, calmer", "", -15.0f, 15.0f, 0.015f, 0.0f, "%.6f", "", "Off", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MipmapBiasOverride>::cfg, 0, false },
    { "10328", 'b', "Set", "Uses the value set here", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10341", 'b', "Reset", "Back to the game's own", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10355", 'b', "Calculate Mipmap Bias", "Opens the calculator below", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10287", 'c', "MB Fixed Override", "The same value for every texture", "n:mip", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MipmapBiasFixedOverride>::cfg, 0, false },
    { "10303", 'c', "MB Scale Override", "Multiplies the game's value instead of adding to it", "n:mip", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MipmapBiasScaleOverride>::cfg, 0, false },
    { "10316", 'c', "MB Override All Textures", "Changes every texture, not only the ones the game sharpened", "n:mip", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MipmapBiasOverrideAll>::cfg, 0, false },
    { "10379", 'p', "Current", "The value at work now", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_textures_1[] = {
    { "11804", 'i', "Display Width", "Your screen's width", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11890", 'i', "Render Width", "The width the game draws", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11831", 'o', "Upscaler Quality", "Works the width out from a quality step", "", 0.0f, 1.0f, 1.0f, 3.0f, "%.0f", "", "", 0.0f, "Ultra Performance|Performance|Balanced|Quality|Ultra Quality|DLAA", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11884", 's', "Upscaler Ratio", "Works the width out from a ratio", "", 1.0f, 3.0f, 0.01f, 1.5f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11893", 's', "Mipmap Bias", "The value that fits", "", -15.0f, 0.0f, 0.0075f, -0.585f, "%.6f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11911", 'b', "Use Value", "Puts the result in Mipmap Bias", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11919", 'b', "Close", "Closes the calculator", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_textures_2[] = {
    { "10409", 'o', "Force Anisotropic Filtering", "Keeps floors sharp when seen at a slant. 16 is best and costs little", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Auto|1|2|4|8|16", values_10, nullptr, nullptr, &Of<&Config::AnisotropyOverride>::cfg, 0, false },
    { "10435", 'c', "Modify Compare", "Also for textures used in shadow tests", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::AnisotropyModifyComp>::cfg, 0, false },
    { "10443", 'c', "Modify Min/Max", "Also for the lowest and highest filters", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::AnisotropyModifyMinMax>::cfg, 0, false },
    { "10449", 'c', "Skip Point Filters", "Leaves pixel-exact textures alone", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::AnisotropySkipPointFilter>::cfg, 0, false },
};
static const Item items_textures_3[] = {
    { "modbias", 's', "Our texture softness", "Above 0 = softer and calmer, below 0 = sharper and busier", "", -3.0f, 3.0f, 0.1f, 0.0f, "%.1f", "", "The game's", 0.0f, "", nullptr, &row_10, nullptr, nullptr, 0, false },
    { "modaniso", 's', "Our sharp floors at a slant", "Up to 16x", "", 0.0f, 16.0f, 1.0f, 0.0f, "%.0fx", "", "The game's", 0.0f, "", nullptr, &row_11, nullptr, nullptr, 0, false },
};
static const Card cards_textures[] = {
    { "Mipmap bias", "", "", items_textures_0, (int) std::size(items_textures_0) },
    { "Mipmap calculator", "", "", items_textures_1, (int) std::size(items_textures_1) },
    { "Anisotropic filtering", "", "", items_textures_2, (int) std::size(items_textures_2) },
    { "Our mod's own", "", "", items_textures_3, (int) std::size(items_textures_3) },
};
static const Item items_view_0[] = {
    { "Features:FOV", 's', "Field of view", "0 = the game's own. 70-120 widens or narrows the view (values under 70 count as 70). Untested", "", 0.0f, 120.0f, 1.0f, 0.0f, "%.0f", "deg", "The game's", 0.0f, "", nullptr, &row_12, nullptr, nullptr, 's', false },
    { "Features:ADS_ZOOM", 's', "Aim zoom", "1 = the game's zoom when aiming, 0 = no FOV change when aiming, between = less zoom. Untested", "", 0.0f, 1.0f, 0.05f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_13, nullptr, nullptr, 's', false },
    { "Features:MOTION_BLUR", 'c', "Motion blur", "Smears the picture as you turn", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_14, nullptr, nullptr, 0, false },
    { "Features:FP_MASK", 'c', "First-person mask", "On = the game's. Off = hidden. The mask and goggles frame you see in raids; hide it for VR (UEVR), where it sits in front of your eyes", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_15, nullptr, nullptr, 's', false },
};
static const Card cards_view[] = {
    { "Your eyes", "", "", items_view_0, (int) std::size(items_view_0) },
};
static const Item items_magnifier_0[] = {
    { "8892", 'c', "Enable Magnifier", "A magnifying glass over the game, to compare settings", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MagnifierEnabled>::cfg, 0, false },
    { "8898", 's', "Size", "How large the glass is", "", 5.0f, 50.0f, 0.1f, 15.0f, "%.1f%% of screen", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MagnifierSize>::cfg, 0, false },
    { "8902", 's', "Zoom Factor", "How much it enlarges", "", 2.0f, 20.0f, 1.0f, 4.0f, "%.0fx", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MagnifierZoomFactor>::cfg, 0, false },
    { "8906", 's', "Border Size", "How thick its edge is", "", 0.0f, 2.0f, 0.01f, 0.3f, "%.2f%% of screen", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MagnifierBorderSize>::cfg, 0, false },
};
static const Item items_magnifier_1[] = {
    { "8916", 's', "Static Pos X", "Where it sits, across", "", 0.0f, 100.0f, 0.1f, 50.0f, "%.1f%%", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MagnifierStaticPosX>::cfg, 0, false },
    { "8920", 's', "Static Pos Y", "Where it sits, down", "", 0.0f, 100.0f, 0.1f, 50.0f, "%.1f%%", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MagnifierStaticPosY>::cfg, 0, false },
    { "8941", 's', "Cursor Offset X", "How far beside the pointer", "", -300.0f, 300.0f, 1.0f, 0.0f, "%.0f px", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MagnifierCursorOffsetX>::cfg, 0, false },
    { "8945", 's', "Cursor Offset Y", "How far below the pointer", "", -300.0f, 300.0f, 1.0f, 0.0f, "%.0f px", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MagnifierCursorOffsetY>::cfg, 0, false },
    { "8932", 'b', "Set Static Position", "Keeps the glass in one place", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "8923", 'b', "Reset Static Position (Follow Cursor)", "Lets it follow the pointer again", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_magnifier[] = {
    { "Magnifier", "", "", items_magnifier_0, (int) std::size(items_magnifier_0) },
    { "Position", "", "", items_magnifier_1, (int) std::size(items_magnifier_1) },
};
static const Item items_fixes_0[] = {
    { "8731", 'R', "Auto Exposure", "Try this if colours flicker or things smear", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::AutoExposure>::cfg, 0, true },
    { "8744", 'R', "Depth Inverted", "How the game counts depth. Leave it alone", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DepthInverted>::cfg, 0, true },
    { "8753", 'R', "HDR", "Try this if the picture has a purple tint", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::HDR>::cfg, 0, false },
    { "8762", 'R', "Jitter Cancellation", "Mends movement that shakes slightly", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::JitterCancellation>::cfg, 0, false },
    { "8771", 'R', "Display Res. MV", "Movement at full screen size. Wrong here blurs the top left of the screen", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DisplayResolution>::cfg, 0, false },
    { "8792", 'R', "Dynamic Res. (DRS)", "For games that change size while you play", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DynamicResolution>::cfg, 0, false },
};
static const Item items_fixes_1[] = {
    { "8813", 'c', "Disable Reactive Mask", "Ignores the game's mask of see-through things", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DisableReactiveMask>::cfg, 0, false },
    { "8841", 'c', "Use Reactive Mask as Transparency Mask", "Uses that mask for glass and smoke too", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrUseMaskForTransparency>::cfg, 0, false },
    { "8858", 's', "React. Mask Bias", "How strongly the mask counts", "", 0.0f, 0.9f, 0.01f, 0.45f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DlssReactiveMaskBias>::cfg, 0, false },
    { "8866", 'c', "Use Binary Reactive Mask", "The mask is all or nothing", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DlssReactiveMaskBias>::cfg, 0, false },
};
static const Item items_fixes_2[] = {
    { "7639", 'c', "Use FSR Input Values", "Use the camera values the game sends to FSR", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrUseFsrInputValues>::cfg, 0, false },
};
static const Item items_fixes_3[] = {
    { "7658", 'r', "Use Vert. Fov", "Give the view as a height", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrVerticalFov>::cfg, 0, false },
    { "7667", 'r', "Use Horz. Fov", "Give the view as a width", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrHorizontalFov>::cfg, 0, false },
    { "7676", 's', "Vert. FOV", "How tall the view is", "", 0.0f, 180.0f, 0.1f, 60.0f, "%.1f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrVerticalFov>::cfg, 0, false },
    { "7683", 's', "Horz. FOV", "How wide the view is", "", 0.0f, 180.0f, 0.1f, 0.0f, "%.1f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrHorizontalFov>::cfg, 0, false },
    { "7695", 's', "Camera Near", "The nearest thing drawn", "", 0.1f, 500000.0f, 249.99995f, 0.1f, "%.1f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrCameraNear>::cfg, 0, false },
    { "7700", 's', "Camera Far", "The furthest thing drawn", "", 0.1f, 500000.0f, 249.99995f, 100000.0f, "%.1f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FsrCameraFar>::cfg, 0, false },
    { "7705", 'b', "Reset Camera Values", "Back to the game's values", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7714", 'p', "Now", "What is used now", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_fixes[] = {
    { "Init flags", "", "", items_fixes_0, (int) std::size(items_fixes_0) },
    { "Reactive mask", "x:our mod sends no mask", "", items_fixes_1, (int) std::size(items_fixes_1) },
    { "FSR common settings", "n:fsr", "", items_fixes_2, (int) std::size(items_fixes_2) },
    { "FoV and camera", "n:fsr", "", items_fixes_3, (int) std::size(items_fixes_3) },
};
static const Item items_inputs_0[] = {
    { "9978", 'I', "FSR2", "Listen for FSR 2 from the game", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, inputs_9978, 's', false },
    { "9979", 'I', "FSR3", "Listen for FSR 3 from the game", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, inputs_9979, 's', false },
    { "9980", 'I', "FFX", "Listen for newer FSR from the game", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, inputs_9980, 's', false },
};
static const Item items_inputs_1[] = {
    { "9026", 'c', "DXGI Spoofing", "Tells the game you have an NVIDIA card. Froze Marauders at start when tried", "w:froze Marauders at start when tried", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DxgiSpoofing>::cfg, 's', false },
    { "9032", 'c', "Ntdll Hooks", "Lets OptiScaler step in when files are loaded", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::UseNtdllHooks>::cfg, 's', false },
    { "9040", 'c', "VLK Spoofing", "Pretends to be an NVIDIA card in Vulkan games", "x:Vulkan games only", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::VulkanSpoofing>::cfg, 's', false },
    { "9046", 'c', "VLK Extension Spoofing", "The same, for Vulkan extensions", "x:Vulkan games only", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::VulkanExtensionSpoofing>::cfg, 's', false },
    { "9053", 'c', "Disable Overlays", "Keeps Steam's and others' overlays out", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DisableOverlays>::cfg, 's', false },
};
static const Item items_inputs_2[] = {
    { "9070", 'c', "Load ASI plugins", "Loads extra .asi files. Our DirectX 12 start needs this on", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::LoadAsiPlugins>::cfg, 's', false },
    { "9074", 'c', "Disable Splash message", "Hides OptiScaler's message at start", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::DisableSplash>::cfg, 's', false },
    { "9078", 'c', "Check for Update", "Looks for a newer OptiScaler at start", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::CheckForUpdate>::cfg, 's', false },
    { "3928", 'b', "Open release page", "Opens OptiScaler's downloads in your browser", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_inputs_3[] = {
    { "9095", 'c', "Use Precompiled Shaders", "Uses ready-made shaders, for a faster start", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::UsePrecompiledShaders>::cfg, 0, false },
};
static const Item items_inputs_4[] = {
    { "8993", 'p', "Changed by OptiScaler for this game", "Settings OptiScaler changed because it knows the game", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_inputs_5[] = {
    { "9003", 'p', "Plugins", "Extra files loaded now", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_inputs[] = {
    { "Upscaler inputs", "n:otherinput", "", items_inputs_0, (int) std::size(items_inputs_0) },
    { "Spoofing and hooks", "", "", items_inputs_1, (int) std::size(items_inputs_1) },
    { "Startup", "", "", items_inputs_2, (int) std::size(items_inputs_2) },
    { "Shaders", "", "", items_inputs_3, (int) std::size(items_inputs_3) },
    { "Active quirks", "", "", items_inputs_4, (int) std::size(items_inputs_4) },
    { "Loaded ASI plugins", "", "", items_inputs_5, (int) std::size(items_inputs_5) },
};
static const Item items_barriers_0[] = {
    { "9132", 'o', "Color", "State of the colour picture. Leave on AUTO", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "AUTO|COMMON|VERTEX_AND_CONSTANT_BUFFER|INDEX_BUFFER|RENDER_TARGET|UNORDERED_ACCESS|DEPTH_WRITE|DEPTH_READ|NON_PIXEL_SHADER_RESOURCE|PIXEL_SHADER_RESOURCE|STREAM_OUT|INDIRECT_ARGUMENT|COPY_DEST|COPY_SOURCE|RESOLVE_DEST|RESOLVE_SOURCE|RAYTRACING_ACCELERATION_STRUCTURE|SHADING_RATE_SOURCE|GENERIC_READ|ALL_SHADER_RESOURCE|PRESENT|PREDICATION|VIDEO_DECODE_READ|VIDEO_DECODE_WRITE|VIDEO_PROCESS_READ|VIDEO_PROCESS_WRITE|VIDEO_ENCODE_READ|VIDEO_ENCODE_WRITE", values_14, nullptr, nullptr, &Of<&Config::ColorResourceBarrier>::cfg, 0, false },
    { "9135", 'o', "Depth", "State of the depth picture. Leave on AUTO", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "AUTO|COMMON|VERTEX_AND_CONSTANT_BUFFER|INDEX_BUFFER|RENDER_TARGET|UNORDERED_ACCESS|DEPTH_WRITE|DEPTH_READ|NON_PIXEL_SHADER_RESOURCE|PIXEL_SHADER_RESOURCE|STREAM_OUT|INDIRECT_ARGUMENT|COPY_DEST|COPY_SOURCE|RESOLVE_DEST|RESOLVE_SOURCE|RAYTRACING_ACCELERATION_STRUCTURE|SHADING_RATE_SOURCE|GENERIC_READ|ALL_SHADER_RESOURCE|PRESENT|PREDICATION|VIDEO_DECODE_READ|VIDEO_DECODE_WRITE|VIDEO_PROCESS_READ|VIDEO_PROCESS_WRITE|VIDEO_ENCODE_READ|VIDEO_ENCODE_WRITE", values_14, nullptr, nullptr, &Of<&Config::DepthResourceBarrier>::cfg, 0, false },
    { "9138", 'o', "Motion", "State of the movement picture. Leave on AUTO", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "AUTO|COMMON|VERTEX_AND_CONSTANT_BUFFER|INDEX_BUFFER|RENDER_TARGET|UNORDERED_ACCESS|DEPTH_WRITE|DEPTH_READ|NON_PIXEL_SHADER_RESOURCE|PIXEL_SHADER_RESOURCE|STREAM_OUT|INDIRECT_ARGUMENT|COPY_DEST|COPY_SOURCE|RESOLVE_DEST|RESOLVE_SOURCE|RAYTRACING_ACCELERATION_STRUCTURE|SHADING_RATE_SOURCE|GENERIC_READ|ALL_SHADER_RESOURCE|PRESENT|PREDICATION|VIDEO_DECODE_READ|VIDEO_DECODE_WRITE|VIDEO_PROCESS_READ|VIDEO_PROCESS_WRITE|VIDEO_ENCODE_READ|VIDEO_ENCODE_WRITE", values_14, nullptr, nullptr, &Of<&Config::MVResourceBarrier>::cfg, 0, false },
    { "9141", 'o', "Exposure", "State of the brightness picture. Leave on AUTO", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "AUTO|COMMON|VERTEX_AND_CONSTANT_BUFFER|INDEX_BUFFER|RENDER_TARGET|UNORDERED_ACCESS|DEPTH_WRITE|DEPTH_READ|NON_PIXEL_SHADER_RESOURCE|PIXEL_SHADER_RESOURCE|STREAM_OUT|INDIRECT_ARGUMENT|COPY_DEST|COPY_SOURCE|RESOLVE_DEST|RESOLVE_SOURCE|RAYTRACING_ACCELERATION_STRUCTURE|SHADING_RATE_SOURCE|GENERIC_READ|ALL_SHADER_RESOURCE|PRESENT|PREDICATION|VIDEO_DECODE_READ|VIDEO_DECODE_WRITE|VIDEO_PROCESS_READ|VIDEO_PROCESS_WRITE|VIDEO_ENCODE_READ|VIDEO_ENCODE_WRITE", values_14, nullptr, nullptr, &Of<&Config::ExposureResourceBarrier>::cfg, 0, false },
    { "9144", 'o', "Mask", "State of the mask. Leave on AUTO", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "AUTO|COMMON|VERTEX_AND_CONSTANT_BUFFER|INDEX_BUFFER|RENDER_TARGET|UNORDERED_ACCESS|DEPTH_WRITE|DEPTH_READ|NON_PIXEL_SHADER_RESOURCE|PIXEL_SHADER_RESOURCE|STREAM_OUT|INDIRECT_ARGUMENT|COPY_DEST|COPY_SOURCE|RESOLVE_DEST|RESOLVE_SOURCE|RAYTRACING_ACCELERATION_STRUCTURE|SHADING_RATE_SOURCE|GENERIC_READ|ALL_SHADER_RESOURCE|PRESENT|PREDICATION|VIDEO_DECODE_READ|VIDEO_DECODE_WRITE|VIDEO_PROCESS_READ|VIDEO_PROCESS_WRITE|VIDEO_ENCODE_READ|VIDEO_ENCODE_WRITE", values_14, nullptr, nullptr, &Of<&Config::MaskResourceBarrier>::cfg, 0, false },
    { "9147", 'o', "Output", "State of the finished picture. Leave on AUTO", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "AUTO|COMMON|VERTEX_AND_CONSTANT_BUFFER|INDEX_BUFFER|RENDER_TARGET|UNORDERED_ACCESS|DEPTH_WRITE|DEPTH_READ|NON_PIXEL_SHADER_RESOURCE|PIXEL_SHADER_RESOURCE|STREAM_OUT|INDIRECT_ARGUMENT|COPY_DEST|COPY_SOURCE|RESOLVE_DEST|RESOLVE_SOURCE|RAYTRACING_ACCELERATION_STRUCTURE|SHADING_RATE_SOURCE|GENERIC_READ|ALL_SHADER_RESOURCE|PRESENT|PREDICATION|VIDEO_DECODE_READ|VIDEO_DECODE_WRITE|VIDEO_PROCESS_READ|VIDEO_PROCESS_WRITE|VIDEO_ENCODE_READ|VIDEO_ENCODE_WRITE", values_14, nullptr, nullptr, &Of<&Config::OutputResourceBarrier>::cfg, 0, false },
};
static const Item items_barriers_1[] = {
    { "9161", 'c', "Restore Compute Root Signature", "Puts the game's compute setup back after upscaling. Try it if effects vanish", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::RestoreComputeSignature>::cfg, 0, false },
    { "9164", 'c', "Restore Graphic Root Signature", "Puts the game's drawing setup back after upscaling. Try it if things vanish", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::RestoreGraphicSignature>::cfg, 0, false },
};
static const Card cards_barriers[] = {
    { "Resource barriers", "n:dx12own", "", items_barriers_0, (int) std::size(items_barriers_0) },
    { "Root signatures", "n:dx12", "", items_barriers_1, (int) std::size(items_barriers_1) },
};
static const Item items_rate_0[] = {
    { "Features:UNLIMITED_FPS", 'c', "No frame limit", "Takes off the game's cap (144 at most) and its smoothing, which holds you near 120", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_16, nullptr, nullptr, 0, false },
    { "smoothing", 'c', "Frame rate smoothing", "The game's own, holds you near 120", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 's', false },
    { "directx", 'm', "DirectX", "12 is experimental", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "11|12", nullptr, &row_17, nullptr, nullptr, 's', false },
};
static const Item items_rate_1[] = {
    { "7790", 's', "FPS Limit", "Holds the game to this many frames a second. 0 = no limit. The same as Frame limit under Everyday", "", 0.0f, 200.0f, 1.0f, 0.0f, "%.0f", "", "None", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FramerateLimit>::cfg, 0, false },
    { "7792", 'b', "Apply Limit", "Uses the limit set here", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7799", 'b', "Reset Limit", "Takes the limit off", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7773", 'p', "Current method", "What is holding the frame rate now", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_rate_2[] = {
    { "7812", 'i', "Refresh Rate", "How many times a second your screen refreshes", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7824", 'p', "Calculated cap", "A limit just under the refresh rate, so a G-Sync or FreeSync screen stays smooth", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7828", 'b', "Set as FPS Limit", "Uses that number as the limit", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_rate_3[] = {
    { "10023", 'o', "V-Sync Through", "Which part handles V-Sync on Linux. Vulkan is the usual one", "n:linux", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "DXGI|Vulkan", values_7, nullptr, nullptr, &Of<&Config::VsyncThroughVulkan>::cfg, 0, false },
    { "10060", 'c', "Override Vsync", "Use the V-Sync chosen here, not the game's", "n:dxgi", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::OverrideVsync>::cfg, 's', false },
    { "10075", 'c', "V-Sync On", "No tearing, a little more delay", "n:dxgi", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ForceVsync>::cfg, 0, false },
    { "10090", 'c', "V-Sync Off", "Least delay, may tear", "n:dxgi", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ForceVsync>::cfg, 0, false },
    { "10121", 'o', "Sync Int.", "Shows each frame for this many screen refreshes", "n:dxgi", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "0|1|2|3", values_15, nullptr, nullptr, &Of<&Config::VsyncInterval>::cfg, 0, false },
    { "10162", 'b', "Reset", "Back to the game's V-Sync", "n:dxgi", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10192", 'o', "Present Mode", "How frames are handed to the screen. Immediate: least delay. FIFO: no tearing. Mailbox: between them", "n:vkpresent", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Game's|Immediate|Mailbox|FIFO|FIFO Relaxed|FIFO Latest Ready", values_16, nullptr, nullptr, &Of<&Config::VulkanPresentMode>::cfg, 0, false },
    { "10251", 'p', "Game's present mode", "What the game asked for", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_rate[] = {
    { "The game's own", "", "", items_rate_0, (int) std::size(items_rate_0) },
    { "Frame rate", "", "", items_rate_1, (int) std::size(items_rate_1) },
    { "VRR frame cap calculator", "", "", items_rate_2, (int) std::size(items_rate_2) },
    { "V-Sync", "", "", items_rate_3, (int) std::size(items_rate_3) },
};
static const Item items_latency_0[] = {
    { "7893", 'p', "Active input", "Where the timing comes from", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7897", 'p', "Active output", "What is cutting the delay now", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7937", 'o', "Input", "Which timing to listen to", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Auto|FSR Anti-Lag 2.0|Reflex|XeLL|UeLowLatency", values_17, nullptr, nullptr, &Of<&Config::LowLatencyInput>::cfg, 0, false },
    { "8021", 'o', "Output", "Which method cuts the delay", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Auto|LatencyFleX 1|LatencyFleX 2|FSR Anti-Lag 2.0|Reflex|FPS Limiter", values_18, nullptr, nullptr, &Of<&Config::LowLatencyOutput>::cfg, 0, false },
    { "8065", 'o', "Force State", "Off, on, or as the game says", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Follow in-game|Force Disable|Force Enable", values_8, nullptr, nullptr, &Of<&Config::FN_ForceReflex>::cfg, 0, false },
    { "8057", 'o', "LatencyFleX 1 mode", "How hard LatencyFleX 1 pushes. Aggressive may stutter", "n:lfx1", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Conservative|Aggressive|Reflex ID", values_8, nullptr, nullptr, &Of<&Config::FN_LatencyFlex1Mode>::cfg, 0, false },
};
static const Card cards_latency[] = {
    { "Low latency", "", "", items_latency_0, (int) std::size(items_latency_0) },
};
static const Item items_fg_0[] = {
    { "xTheupscalersdataOptiFG", 'p', "The upscaler's data (OptiFG)", "The way that works today", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "xFSRframegenerationinput", 'p', "FSR frame generation input", "Will hand over a picture without the HUD, so the HUD needs no fixing", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "xDLSSframegenerationinput", 'p', "DLSS frame generation input", "The same, through NVIDIA's Streamline", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_fg_1[] = {
    { "5321", 'o', "FG Input", "What the made frames are worked out from. Only OptiFG works in Marauders today", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "None|OptiFG (Upscaler)|DLSSG via Streamline (not built yet)|DLSSG via Nvngx|FSR 3.1 FG (not built yet)|FSR 3.0 FG|XeFG", values_19, nullptr, nullptr, &Of<&Config::FGInput>::cfg, 0, false },
    { "5335", 'o', "FG Output", "What makes the frames", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "None|FSR FG|DLSSG|XeFG|Reprojection (WIP)|Flip Meter (WIP)", values_2, nullptr, nullptr, &Of<&Config::FGOutput>::cfg, 0, false },
    { "5343", 'o', "FG Nvngx Replacement", "What stands in for NVIDIA's on another card", "n:dlssgout", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "None (Real DLSSG)|Nukem's|Enabler|FSR 3/4 FG", values_15, nullptr, nullptr, &Of<&Config::FGNvngxReplacement>::cfg, 0, false },
    { "5360", 'o', "FSR FG Provider", "Which copy of AMD's frame generation is used", "n:fsrfg", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Default", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "4793", 'p', "Status", "Whether frames are being made now", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "5522", 'c', "Show Detected UI", "Paints what it takes for the HUD pink. Only the HUD should be pink", "n:fg", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "5532", 'c', "Draw UI over", "Try this if the HUD goes missing", "n:fg", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDrawUIOverFG>::cfg, 0, false },
    { "5546", 'c', "UI Premult. alpha", "Turn off if the HUD is too bright", "n:fg", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGUIPremultipliedAlpha>::cfg, 0, false },
};
static const Item items_fg_2[] = {
    { "4904", 'o', "Overlap", "Starts on the next frame before this one is shown", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Off|Safe (3X and up)|Aggressive (2X too)", values_8, nullptr, nullptr, &Of<&Config::FGOverlap>::cfg, 0, false },
    { "4872", 'c', "Overlap", "The same, for Vulkan games", "x:Vulkan games only", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGOverlap>::cfg, 0, false },
    { "4927", 's', "Max overlapped frames", "How many frames may overlap", "", 0.0f, 8.0f, 1.0f, 3.0f, "%.0f", "", "No limit", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGOverlapMaxFrames>::cfg, 0, false },
};
static const Item items_fg_3[] = {
    { "5693", 'c', "Skip Reset", "Ignores the game's signal that the view jumped", "n:fg", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGSkipReset>::cfg, 0, false },
    { "5703", 'i', "Frame Ahead", "How many frames it may run ahead. May stop it switching on and off; may cause faults", "n:fg", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "5728", 'o', "FT Input", "Where frame times come from. Try another if frames come unevenly", "n:fg", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Input|Opti|Zero", values_8, nullptr, nullptr, &Of<&Config::FTInput>::cfg, 0, false },
    { "5755", 's', "Hud Cutoff", "How different a spot must be to count as HUD", "n:fsrfg", 0.0f, 1.0f, 0.01f, 0.0f, "%.2f", "", "Auto", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudCutoff>::cfg, 0, false },
};
static const Item items_fg_4[] = {
    { "5580", 'c', "Disable UI texture", "Ignores the game's HUD picture", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDisableUI>::cfg, 0, false },
    { "5599", 'c', "Disable HUDless", "Ignores the game's picture without HUD", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDisableHudless>::cfg, 0, false },
    { "5618", 'c', "Depth as ValidNow", "Keeps a copy of the depth picture. Uses more video memory", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDepthValidNow>::cfg, 0, false },
    { "5627", 'c', "Velocity as ValidNow", "Keeps a copy of the movement picture. Uses more video memory", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGVelocityValidNow>::cfg, 0, false },
    { "5634", 'c', "HUDless as ValidNow", "Keeps a copy of the picture without HUD. Uses more video memory", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudlessValidNow>::cfg, 0, false },
    { "5643", 'c', "Accept First HUDless", "Uses only the first picture without HUD", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGOnlyAcceptFirstHudless>::cfg, 0, false },
    { "5652", 'c', "Skip Config for HUDless", "Skips it at setup", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FSRFGSkipConfigForHudless>::cfg, 0, false },
    { "5660", 'c', "Skip Dispatch for HUDless", "Skips it on each frame", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FSRFGSkipDispatchForHudless>::cfg, 0, false },
    { "5682", 'c', "Fix broken visuals", "Copies the depth picture. Mends broken pictures on some AMD cards, may stutter", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGMakeDepthCopy>::cfg, 0, false },
    { "5447", 'm', "Override XeFG Ratio", "How many frames XeFG makes in games that bring it", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "Off|Default|2X|3X|4X", values_20, nullptr, nullptr, &Of<&Config::FGXeFGOverrideInterpolationCount>::cfg, 0, false },
    { "5464", 'm', "Override DLSSG Ratio", "How many frames DLSSG makes in games that bring it", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "Off|Default|2X|3X|4X", values_20, nullptr, nullptr, &Of<&Config::FGDLSSGOverrideInterpolationCount>::cfg, 0, false },
    { "5485", 'c', "Force Dynamic MFG", "Lets the number of made frames change by itself", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDLSSGOverrideForceDMFG>::cfg, 0, false },
    { "5494", 's', "DMFG FPS Target", "The frame rate it aims for", "", 0.0f, 200.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDLSSGFramerateTargetDMFG>::cfg, 0, false },
    { "5498", 'b', "Apply Target", "Uses that target", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "5506", 'b', "Reset Target", "Takes the target off", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_fg[] = {
    { "What the frames are made from", "", "", items_fg_0, (int) std::size(items_fg_0) },
    { "Frame generation", "w:in this game only OptiFG works as the input. Not tried in Marauders yet", "", items_fg_1, (int) std::size(items_fg_1) },
    { "Overlap (experimental)", "n:dlssgout", "", items_fg_2, (int) std::size(items_fg_2) },
    { "Advanced", "", "", items_fg_3, (int) std::size(items_fg_3) },
    { "For games with their own frame generation", "x:Marauders has none", "", items_fg_4, (int) std::size(items_fg_4) },
};
static const Item items_optifg_0[] = {
    { "7019", 'c', "HUDFix", "Keeps the HUD from ghosting. The same as Keep the HUD steady under Everyday", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHUDFix>::cfg, 0, false },
    { "7034", 'i', "Limit", "How many tries before it takes the picture without HUD. High values may crash", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7047", 'b', "Res", "Starts the count again", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7053", 'c', "Extended", "Looks at more kinds of picture. May crash or slow down", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHUDFixExtended>::cfg, 0, false },
    { "7064", 'c', "Immediate Capture", "Takes the picture earlier. Finds more, also wrong ones", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGImmediateCapture>::cfg, 0, false },
    { "7078", 'c', "Scale Depth to fix DLSS RR", "Mends depth for DLSS ray reconstruction", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGEnableDepthScale>::cfg, 0, false },
    { "7083", 'c', "Flip (Unity)", "Turns movement and depth the right way up, for Unity games", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGResourceFlip>::cfg, 0, false },
    { "7090", 'c', "Flip HUDless", "Turns the picture without HUD the right way up", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudlessFlip>::cfg, 0, false },
    { "7097", 'c', "Flip Use Offset", "Moves it by the difference in height", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGResourceFlipOffset>::cfg, 0, false },
    { "7344", 'c', "UI Texture", "For Vulkan games", "x:Vulkan games only", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHUDFixUITexture>::cfg, 0, false },
    { "7353", 'c', "Unblend UI", "For Vulkan games", "x:Vulkan games only", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHUDFixUIUnblend>::cfg, 0, false },
};
static const Item items_optifg_1[] = {
    { "7109", 'c', "Disable HUDFix Resource Tracking", "Lighter on the processor, but the HUD may ghost", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDisableHUDFix>::cfg, 's', false },
    { "7125", 'c', "Resource Blocking", "Leaves out rarely used pictures. Try it if the HUD flickers", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGResourceBlocking>::cfg, 0, false },
    { "7137", 'c', "Relaxed Resource Check", "Also takes pictures up to 32 pixels off in size", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGRelaxedResolutionCheck>::cfg, 0, false },
    { "7148", 'c', "FG Create List", "Writes down which pictures it finds", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7157", 'c', "FG Use List", "Uses only the pictures on that list", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7173", 'b', "Reset List", "Empties the list", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7271", 'i', "FG Scale Depth Max", "Depth is divided by this", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7284", 'c', "FG Use Mutex for Present", "Keeps frame generation and the game in step. Off may crash", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGUseMutexForSwapchain>::cfg, 0, false },
};
static const Item items_optifg_2[] = {
    { "7190", 'c', "Always Track Heaps", "Watches more of the game's memory. Slower", "n:dx12", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGAlwaysTrackHeaps>::cfg, 0, false },
    { "7203", 'c', "Disable RTV Tracking", "Leaves out render targets", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudfixDisableRTV>::cfg, 0, false },
    { "7211", 'c', "Disable SRV Tracking", "Leaves out textures being read", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudfixDisableSRV>::cfg, 0, false },
    { "7217", 'c', "Disable UAV Tracking", "Leaves out textures being written", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudfixDisableUAV>::cfg, 0, false },
    { "7225", 'c', "Disable OM Tracking", "Leaves out targets as they are set", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudfixDisableOM>::cfg, 0, false },
    { "7231", 'c', "Disable SCR Tracking", "Leaves out compute tables", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudfixDisableSCR>::cfg, 0, false },
    { "7239", 'c', "Disable SGR Tracking", "Leaves out drawing tables", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudfixDisableSGR>::cfg, 0, false },
    { "7247", 'c', "Disable DI Tracking", "Leaves out plain draws", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudfixDisableDI>::cfg, 0, false },
    { "7255", 'c', "Disable DII Tracking", "Leaves out indexed draws", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudfixDisableDII>::cfg, 0, false },
    { "7261", 'c', "Disable Dispatch Tracking", "Leaves out compute work", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGHudfixDisableDispatch>::cfg, 0, false },
};
static const Item items_optifg_3[] = {
    { "11968", 'p', "1a2b3c4d, 2560x1440", "A picture without HUD that was found, and how often", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11983", 'b', "Disable", "Leaves this one out", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11994", 'b', "Clear", "Empties the list", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "12002", 'b', "Close", "Closes the list", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_optifg[] = {
    { "OptiFG settings", "n:optifg", "", items_optifg_0, (int) std::size(items_optifg_0) },
    { "Advanced", "n:optifg", "", items_optifg_1, (int) std::size(items_optifg_1) },
    { "Tracking", "n:optifg", "", items_optifg_2, (int) std::size(items_optifg_2) },
    { "HUDless resources (list made by FG Create List)", "n:optifg", "", items_optifg_3, (int) std::size(items_optifg_3) },
};
static const Item items_fsrfg_0[] = {
    { "5887", 'o', "FFX FG Version", "Which version of AMD's frame generation", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "FSR 4.0.0|FSR 3.1.6", values_7, nullptr, nullptr, &Of<&Config::FfxFGIndex>::cfg, 0, false },
    { "5908", 'm', "Frame Gen", "2X = one made frame after each drawn one", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Off|2X", nullptr, nullptr, nullptr, &Of<&Config::FGEnabled>::cfg, 0, false },
    { "5911", 'c', "Allow Async", "Faster on some cards, but may crash together with a steady HUD", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGAsync>::cfg, 0, false },
    { "5929", 'c', "Disable HW Flip Metering", "Uses software timing in place of the card's", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FSRFGDisableFlipMetering>::cfg, 0, false },
};
static const Item items_fsrfg_1[] = {
    { "5957", 'c', "Debug View", "Shows the working pictures of frame generation", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDebugView>::cfg, 0, false },
    { "5975", 'c', "Enable Watermark", "Shows AMD's mark on made frames", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FSRFGEnableWatermark>::cfg, 0, false },
    { "5990", 'c', "FG Only Generated", "Shows only the made frames, to look for faults", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "5994", 'c', "Debug Reset Lines", "Marks frames where it started afresh", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDebugResetLines>::cfg, 0, false },
    { "5998", 'c', "Debug Tear Lines", "Marks tearing", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDebugTearLines>::cfg, 0, false },
    { "6002", 'c', "Debug Pacing Lines", "Marks uneven timing", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDebugPacingLines>::cfg, 0, false },
};
static const Item items_fsrfg_2[] = {
    { "6012", 'i', "Rect Left", "Left edge of the part that gets made frames", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6017", 'i', "Rect Top", "Top edge of that part", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6021", 'i', "Rect Width", "Width of that part", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6026", 'i', "Rect Height", "Height of that part", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6035", 'b', "Reset FG Rect", "Back to the whole screen", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_fsrfg_3[] = {
    { "6060", 'c', "Enable Tuning", "Use the timing values below", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGFramePacingTuning>::cfg, 0, false },
    { "6070", 'i', "Safety Margins in ms", "Spare time kept before each frame. OptiScaler uses 0.01, AMD 0.1", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6077", 's', "Variance Factor", "How much uneven frame times count", "", 0.0f, 1.0f, 0.01f, 0.3f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGFPTVarianceFactor>::cfg, 0, false },
    { "6088", 'c', "Enable Hybrid Spin", "Rests the processor while waiting. The frame rate may climb slowly", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGFPTAllowHybridSpin>::cfg, 0, false },
    { "6095", 's', "Hybrid Spin Time", "How long it stays awake first. Not below 2", "", 0.0f, 100.0f, 1.0f, 2.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGFPTHybridSpinTime>::cfg, 0, false },
    { "6104", 'c', "Enable WaitForSingleObjectOnFence", "Another way of waiting that rests the processor", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGFPTAllowWaitForSingleObjectOnFence>::cfg, 0, false },
    { "6112", 'b', "Apply Timing Changes", "Uses the timing values above", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_fsrfg[] = {
    { "FSR FG settings", "n:fsrfg", "", items_fsrfg_0, (int) std::size(items_fsrfg_0) },
    { "Debug", "n:fsrfg", "", items_fsrfg_1, (int) std::size(items_fsrfg_1) },
    { "FG rectangle", "n:fsrfg", "", items_fsrfg_2, (int) std::size(items_fsrfg_2) },
    { "Frame pacing tuning", "n:fsrfg", "", items_fsrfg_3, (int) std::size(items_fsrfg_3) },
};
static const Item items_xefg_0[] = {
    { "6181", 'c', "Ignore Init Checks", "Starts XeFG even if its own checks say no. May crash", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGXeFGIgnoreInitChecks>::cfg, 0, false },
    { "6203", 'm', "Frame Gen", "2X = one made frame after each drawn one, 3X two, 4X three", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Off|2X|3X|4X", nullptr, nullptr, nullptr, &Of<&Config::FGXeFGInterpolationCount>::cfg, 0, false },
    { "6209", 'c', "Dynamic MFG", "Changes the number of made frames by itself to hold a target", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGXeFGDynamicMFG>::cfg, 0, false },
    { "6225", 's', "Target FPS", "The frame rate it aims for", "", 0.0f, 200.0f, 1.0f, 0.0f, "%.0f", "", "Auto", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGXeFGFramerateTargetDMFG>::cfg, 0, false },
    { "6246", 'c', "Use as FPS limit", "Also holds the frame rate at the target", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGXeFGTargetAsCapDMFG>::cfg, 0, false },
    { "6260", 'o', "Rounding", "Which side of the target it may land on", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "At most target|Around target|At least target", values_8, nullptr, nullptr, &Of<&Config::FGXeFGRoundingDMFG>::cfg, 0, false },
    { "6272", 'c', "Allow 1X", "Makes none when the game is fast enough alone", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGXeFGDynamicAllow1X>::cfg, 0, false },
    { "6285", 'c', "Debug View", "Shows XeFG's working pictures", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGXeFGDebugView>::cfg, 0, false },
    { "6301", 'c', "Force Borderless", "XeFG makes no frames in full screen, so it is held on while XeFG is the maker", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGXeFGForceBorderless>::cfg, 's', false },
    { "6313", 'c', "UI Composition", "Leaves the HUD out of the made frames. Try it if a see-through HUD breaks up", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGXeFGUIComposition>::cfg, 0, false },
};
static const Item items_xefg_1[] = {
    { "6334", 'i', "Rect Left", "Left edge of the part that gets made frames", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6339", 'i', "Rect Top", "Top edge of that part", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6343", 'i', "Rect Width", "Width of that part", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6348", 'i', "Rect Height", "Height of that part", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6357", 'b', "Reset FG Rect", "Back to the whole screen", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_xefg[] = {
    { "XeFG settings", "n:xefg", "", items_xefg_0, (int) std::size(items_xefg_0) },
    { "XeFG rectangle", "n:xefg", "", items_xefg_1, (int) std::size(items_xefg_1) },
};
static const Item items_dlssg_0[] = {
    { "6397", 'm', "Frame Gen", "2X = one made frame after each drawn one, 3X two, 4X three", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Off|2X|3X|4X", nullptr, nullptr, nullptr, &Of<&Config::FGDLSSGInterpolationCount>::cfg, 0, false },
    { "6407", 'c', "Force Dynamic MFG", "Changes the number of made frames by itself to hold a target", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDLSSGForceDMFG>::cfg, 0, false },
    { "6416", 's', "DMFG FPS Target", "The frame rate it aims for", "", 0.0f, 200.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDLSSGFramerateTargetDMFG>::cfg, 0, false },
    { "6420", 'b', "Apply Target", "Uses that target", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6427", 'b', "Reset Target", "Takes the target off", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6440", 'c', "Use Game's Reflex Markers", "Uses the game's own timing marks", "x:the game sends none", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDLSSGUseGamesReflexMarkers>::cfg, 0, false },
};
static const Item items_dlssg_1[] = {
    { "6466", 'm', "Frame Gen", "How many frames the card's own pacing adds", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Off|2X|3X|4X", nullptr, nullptr, nullptr, &Of<&Config::FGFlipMeterInterpolationCount>::cfg, 0, false },
    { "6471", 's', "Constant FPS", "One steady frame rate, filled up with made frames. Set it a little under your refresh rate", "", 0.0f, 480.0f, 1.0f, 0.0f, "%.0f", "", "Off", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGFlipMeterTargetFps>::cfg, 0, false },
    { "6586", 'p', "Driver pacing", "Whether the driver spaces the frames", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6580", 'p', "Latency", "The delay measured", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6624", 'b', "Create .reg file", "Writes the file Windows needs to switch driver pacing on", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_dlssg_2[] = {
    { "7526", 'c', "Enable Debug View", "Shows its working pictures", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7530", 'c', "Interpolated frames only", "Shows only the made frames", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7546", 'o', "FFX FG", "Which version of AMD's frame generation stands in", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "FSR 4.0.0|FSR 3.1.6", values_7, nullptr, nullptr, &Of<&Config::FfxFGIndex>::cfg, 0, false },
    { "7563", 'b', "Change FG", "Switches to that version", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7571", 'c', "Allow Async", "Faster on some cards, may crash with a steady HUD", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGAsync>::cfg, 0, false },
    { "7585", 'c', "Debug View", "Shows AMD's working pictures", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGDebugView>::cfg, 0, false },
    { "7608", 'c', "Enable Watermark", "Shows AMD's mark on made frames", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FSRFGEnableWatermark>::cfg, 0, false },
};
static const Item items_dlssg_3[] = {
    { "7473", 't', "Raw DispatchFlags", "All the switches below as one number", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "7478", 'c', "Show Debug", "Needed for the views below to show", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGShowDebug>::cfg, 0, false },
    { "7494", 'c', "Antighosting (GB)", "Less smearing around moving things", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-2", 'c', "Temporal HUD pin", "Holds the HUD still over time", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-3", 'c', "HUD interpolation", "Makes frames of the HUD too", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-4", 'c', "Ignore UI texture", "Ignores the game's HUD picture", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-5", 'c', "Pin backbuffer", "Holds on to the last finished picture", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-6", 'c', "Antighosting red tint", "Tints where smearing was cut", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-7", 'c', "Antighosting split screen", "Half the screen with, half without", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-8", 'c', "Frame index line", "A line that shows which frame this is", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-9", 'c', "HUD detection", "Shows what it takes for the HUD", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-10", 'c', "Disocclusion tint", "Tints parts that were just uncovered", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-11", 'c', "Artifacts detection", "Shows where it sees faults", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-12", 'c', "Camera MV debug", "Shows camera movement", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
    { "7494-13", 'c', "Generic visualization", "A general working view", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::NvngxFGDispatchFlags>::cfg, 0, false },
};
static const Card cards_dlssg[] = {
    { "DLSSG settings", "n:dlssgout", "", items_dlssg_0, (int) std::size(items_dlssg_0) },
    { "Flip Meter settings", "n:dx12", "", items_dlssg_1, (int) std::size(items_dlssg_1) },
    { "Nvngx FG replacement", "n:dx12", "", items_dlssg_2, (int) std::size(items_dlssg_2) },
    { "Dispatch flags", "n:dx12", "", items_dlssg_3, (int) std::size(items_dlssg_3) },
};
static const Item items_reproj_0[] = {
    { "6685", 'm', "Reprojection", "Moves the last picture along with your mouse, to feel quicker", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Off|On", nullptr, nullptr, nullptr, &Of<&Config::FGEnabled>::cfg, 0, false },
    { "6690", 'c', "Active", "Working now", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6680", 'p', "State", "What it is doing", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6717", 'o', "Follow", "Follow the mouse or the game's camera", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Auto|Mouse|Game camera", values_8, nullptr, nullptr, &Of<&Config::ReprojectionSourceMode>::cfg, 0, false },
    { "6746", 'o', "Edge fill", "What fills the edges that open up", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Unmoved image|Soft edge|Strech edge|Debug", values_21, nullptr, nullptr, &Of<&Config::ReprojectionFillMode>::cfg, 0, false },
    { "6755", 'o', "Edge blend", "How the edge is blended", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Dithering|Noise|Crossfade|None", values_22, nullptr, nullptr, &Of<&Config::ReprojectionEdgeBlend>::cfg, 0, false },
};
static const Item items_reproj_1[] = {
    { "6769", 'c', "Show static elements", "Paints what is kept still", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6774", 's', "Depth cutoff", "Closer than this stays still, like your hands", "", 0.0f, 1.0f, 0.001f, 0.1f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ReprojectionDepthCutoff>::cfg, 0, false },
    { "6784", 's', "Cutoff expand", "Grows the still part by a few pixels", "", 0.0f, 8.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ReprojectionCutoffExpand>::cfg, 0, false },
};
static const Item items_reproj_2[] = {
    { "6792", 'c', "Remember surroundings", "Fills gaps from what you just looked at", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ReprojectionDirectionCache>::cfg, 0, false },
    { "6804", 'c', "Auto (distance scale)", "Works out distances by itself", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ReprojectionParallaxAuto>::cfg, 0, false },
    { "6828", 's', "Distance scale", "Distances by hand", "", 0.0f, 10000.0f, 5.0f, 0.0f, "%.1f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ReprojectionParallaxScale>::cfg, 0, false },
};
static const Item items_reproj_3[] = {
    { "6844", 'c', "Read mouse as late as possible", "Cuts the delay a little more", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ReprojectionLateLatch>::cfg, 0, false },
    { "6851", 'c', "Detect third person", "Stops following the mouse in third person", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ReprojectionThirdPersonDetection>::cfg, 0, false },
    { "6872", 'p', "Sees", "First or third person", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_reproj_4[] = {
    { "6896", 'o', "Keep up with", "How much of the movement it follows", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Turning and moving|Turning only, around the character|Turning only", values_8, nullptr, nullptr, &Of<&Config::ReprojectionTranslationMode>::cfg, 0, false },
    { "6905", 'c', "Auto (longest wait)", "Works out the wait by itself", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ReprojectionCameraWaitMs>::cfg, 0, false },
    { "6920", 's', "Longest wait", "How long a frame may wait for the camera", "", 0.0f, 10.0f, 0.1f, 0.0f, "%.1f ms", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ReprojectionCameraWaitMs>::cfg, 0, false },
    { "6951", 'p', "Unreal Engine camera", "Whether the game's camera was found", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "6984", 'p', "Game camera search", "How the search is going", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_reproj[] = {
    { "Reprojection settings", "x:needs a game with DLSS frame generation", "", items_reproj_0, (int) std::size(items_reproj_0) },
    { "Hands and weapon", "x:needs a game with DLSS frame generation", "", items_reproj_1, (int) std::size(items_reproj_1) },
    { "Filling the gaps", "x:needs a game with DLSS frame generation", "", items_reproj_2, (int) std::size(items_reproj_2) },
    { "Mouse", "x:needs a game with DLSS frame generation", "", items_reproj_3, (int) std::size(items_reproj_3) },
    { "Game camera", "x:needs a game with DLSS frame generation", "", items_reproj_4, (int) std::size(items_reproj_4) },
};
static const Item items_overlay_0[] = {
    { "9382", 'c', "FPS Overlay Enabled", "Shows the frame rate over the game", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ShowFps>::cfg, 0, false },
    { "9388", 'c', "Horizontal", "One line in place of a list", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayHorizontal>::cfg, 0, false },
    { "9395", 'o', "Overlay Position", "Which corner it sits in", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Top Left|Top Right|Bottom Left|Bottom Right|Top Center|Bottom Center|Custom", values_19, nullptr, nullptr, &Of<&Config::FpsOverlayPosition>::cfg, 0, false },
    { "9424", 'o', "Overlay Type", "How much it shows", "", 0.0f, 1.0f, 1.0f, 5.0f, "%.0f", "", "", 0.0f, "Just FPS|Simple|Detailed|Detailed + Graph|Full|Full + Graph|Low latency timings|Custom", values_23, nullptr, nullptr, &Of<&Config::FpsOverlayType>::cfg, 0, false },
    { "9409", 's', "Horizontal Position", "Across, when the position is Custom", "n:poscustom", 0.0f, 1.0f, 0.001f, 0.0f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayPosX>::cfg, 0, false },
    { "9413", 's', "Vertical Position", "Down, when the position is Custom", "n:poscustom", 0.0f, 1.0f, 0.001f, 0.0f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayPosY>::cfg, 0, false },
    { "9454", 's', "Scale", "How large it is", "", 0.5f, 3.0f, 0.1f, 1.0f, "%.1f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsScale>::cfg, 0, false },
};
static const Item items_overlay_1[] = {
    { "9510", 'W', "FPS", "A row with the frame rate", "n:typecustom", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9510-2", 'W', "Upscale Ratio", "A row with the size drawn", "n:typecustom", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9510-3", 'W', "Frame Time", "A row with milliseconds a frame", "n:typecustom", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9510-4", 'W', "Frame Time Graph", "Frame times as a line", "n:typecustom", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9510-5", 'W', "Upscaler Time", "A row with the upscaler's own time", "n:typecustom", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9510-6", 'W', "Upscaler Time Graph", "The upscaler's time as a line", "n:typecustom", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9510-7", 'W', "Low Latency Timings", "A row with the delay", "n:typecustom", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9550", 'o', "FPS Row", "What the first row says", "n:typecustom", 0.0f, 1.0f, 1.0f, 2.0f, "%.0f", "", "", 0.0f, "Just FPS|With Frame Time|With Average FPS", values_8, nullptr, nullptr, &Of<&Config::FpsOverlayFpsRowType>::cfg, 0, false },
    { "9576", 's', "Row Spacing", "Space between rows", "", -1.0f, 32.0f, 1.0f, 4.0f, "%.0f px", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayRowSpacing>::cfg, 0, false },
    { "9557", 'c', "Hide API", "Leaves out DirectX or Vulkan", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayHideApi>::cfg, 0, false },
    { "9559", 'c', "Hide Upscaler", "Leaves out the upscaler's name", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayHideUpscaler>::cfg, 0, false },
    { "9563", 'c', "Upscale Ratio in Presets", "Adds the size to every type", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayShowRatio>::cfg, 0, false },
    { "9569", 'c', "Hide Averages", "Leaves out the averages", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayHideAverages>::cfg, 0, false },
    { "9586", 'b', "Reset Spacing", "Puts the rows back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_overlay[] = {
    { "FPS overlay", "", "", items_overlay_0, (int) std::size(items_overlay_0) },
    { "Rows", "", "", items_overlay_1, (int) std::size(items_overlay_1) },
};
static const Item items_look_0[] = {
    { "9654", 'b', "Default", "A ready-made look", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9654-2", 'b', "Classic", "A ready-made look", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9654-3", 'b', "Afterburner", "A ready-made look", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9654-4", 'b', "Strip", "A ready-made look", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9654-5", 'b', "Lemon zest", "A ready-made look", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_look_1[] = {
    { "9662", 'c', "Compact Labels", "Shorter names", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayCompactLabels>::cfg, 0, false },
    { "9666", 's', "Background Alpha", "How solid its background is", "", 0.0f, 1.0f, 0.01f, 0.85f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayAlpha>::cfg, 0, false },
    { "9670", 's', "Graph Height", "How tall the lines are", "", 0.5f, 3.0f, 0.1f, 1.0f, "%.1fx", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayGraphHeight>::cfg, 0, false },
    { "9682", 's', "Corner Rounding", "Round corners", "", 0.0f, 16.0f, 1.0f, 0.0f, "%.0f px", "", "Square", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayRounding>::cfg, 0, false },
};
static const Item items_look_2[] = {
    { "9709", 'o', "Font", "The letters it uses", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Menu font|Bahnschrift|Consolas|Segoe UI", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9730", 't', "Custom Font File", "A font file of your own", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9759", 's', "Font Size", "Size of the letters", "", 7.0f, 48.0f, 1.0f, 18.0f, "%.0f px", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayFontSize>::cfg, 0, false },
    { "9772", 's', "Letter Spacing", "Space between letters", "", -2.0f, 8.0f, 0.1f, 0.0f, "%.1f px", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayLetterSpacing>::cfg, 0, false },
    { "9779", 's', "Label Size", "Size of the names", "", 0.5f, 2.0f, 0.01f, 1.0f, "%.2fx", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayLabelScale>::cfg, 0, false },
    { "9782", 's', "Value Size", "Size of the numbers", "", 0.5f, 2.0f, 0.01f, 1.0f, "%.2fx", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayValueScale>::cfg, 0, false },
    { "9786", 's', "Update Interval", "How often the numbers change, in milliseconds", "", 0.0f, 1000.0f, 1.0f, 0.0f, "%.0f ms", "", "Every frame", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayUpdateInterval>::cfg, 0, false },
    { "9795", 'o', "Text Shadow", "Makes it readable over a bright picture", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "Off|Shadow|Outline", values_8, nullptr, nullptr, &Of<&Config::FpsOverlayShadowType>::cfg, 0, false },
    { "9800", 's', "Shadow Strength", "How dark that shadow is", "n:shadow", 0.0f, 1.0f, 0.01f, 0.4f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayShadowStrength>::cfg, 0, false },
};
static const Item items_look_3[] = {
    { "9840", 'c', "Use Theme", "Takes the colours from Theme and color", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::OverlaysUseTheme>::cfg, 0, false },
    { "9846", 'C', "Labels", "Colour of the names", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayLabelColor>::cfg, 0, false },
    { "9847", 'C', "Values", "Colour of the numbers", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayValueColor>::cfg, 0, false },
    { "9848", 'C', "Graph", "Colour of the lines", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayGraphColor>::cfg, 0, false },
    { "9849", 'C', "Background", "Colour of the background", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayBGColor>::cfg, 0, false },
    { "9853", 'C', "Shadow", "Colour of the shadow", "n:shadow", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsOverlayShadowColor>::cfg, 0, false },
    { "9858", 'b', "Reset Appearance", "Puts its whole look back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_look_4[] = {
    { "9887", 'b', "Copy Code", "Copies this look as a code you can send", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9897", 'b', "Paste Code", "Uses a code someone sent you", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_look[] = {
    { "Presets", "", "", items_look_0, (int) std::size(items_look_0) },
    { "Layout", "", "", items_look_1, (int) std::size(items_look_1) },
    { "Text", "", "", items_look_2, (int) std::size(items_look_2) },
    { "Colors", "", "", items_look_3, (int) std::size(items_look_3) },
    { "Share settings", "", "", items_look_4, (int) std::size(items_look_4) },
};
static const Item items_rules_0[] = {
    { "length", 'o', "Raid length", "How long the next raid lasts", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "The game's own (25 min)|15 min|30 min|45 min|60 min|90 min|120 min|No limit", nullptr, &row_18, nullptr, nullptr, 'r', false },
    { "gate", 'o', "Space gate arrives", "When the way out opens", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "The game's own (5 min in)|At once|5 min in|10 min in|15 min in", nullptr, &row_19, nullptr, nullptr, 'r', false },
    { "condition", 'o', "Raid conditions", "Changes some of the settings here for one raid; yours come back after it", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Normal|Baron hunt|Hunted|Busy sky|Capital ships|Baron's last stand|Minefield|Lockdown|Prison riot|Wandering squads|Scavenger's luck", nullptr, &row_20, nullptr, nullptr, 's', false },
    { "female", 's', "Women among enemies and crew", "People made from now on", "", 0.0f, 100.0f, 5.0f, 35.0f, "%.0f%%", "", "", 0.0f, "", nullptr, &row_21, nullptr, nullptr, 0, false },
};
static const Item items_rules_1[] = {
    { "Features:RIVAL_CREWS", 'c', "Rival crews in space", "Off = no rival ships, boarding or ship fights", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_22, nullptr, nullptr, 's', false },
    { "Features:BUSY_START", 'c', "Busy start: rivals come at you sooner", "Rival crews launch within 15 s, the first ship fight comes after 5-15 s, and one crew attacks you after 15 s of flying. On by default: players asked for faster action.", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_23, nullptr, nullptr, 's', false },
    { "Features:LOCATION_TIERS", 'c', "Location difficulty tiers", "Mines get fewer guards; the Navy Outpost, Capital Ship, Planet Killer and Fortress more and better kitted; mid stations unchanged. Takes effect at the next station you visit. Untested", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_24, nullptr, nullptr, 's', false },
    { "Features:RETAKE_SQUADS", 'c', "Retake squads", "Clear most of a station's guards and, a minute or two later, a better-kitted squad comes in to retake it and hunts you; bigger at harder stations, none at mines. Once per station a raid. Untested", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_25, nullptr, nullptr, 's', false },
    { "Features:KEEP_PROGRESS_ON_DEATH", 'c', "Keep contract progress when you die", "A death ends the raid as a disconnect so contracts, campaign and XP count; your gear is still lost. Untested", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_26, nullptr, nullptr, 's', false },
    { "Features:SOLDIER_VOICES", 'c', "Soldiers speak", "Voice lines of the AI", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_27, nullptr, nullptr, 's', false },
};
static const Card cards_rules[] = {
    { "The next raid", "", "", items_rules_0, (int) std::size(items_rules_0) },
    { "What happens", "", "", items_rules_1, (int) std::size(items_rules_1) },
};
static const Item items_many_0[] = {
    { "Spawns:CREWS", 's', "Rival crews in each raid", "0 = every free player slot (11).", "", 0.0f, 30.0f, 1.0f, 5.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_28, nullptr, nullptr, 's', false },
    { "Spawns:CREW_SIZE", 'g', "People in a rival crew", "The next raid rolls a number between the two", "", 1.0f, 6.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_29, &row_30, nullptr, 's', false },
    { "Spawns:STATIONS_PER_RAID", 'g', "Stations a crew raids before leaving", "The next raid rolls a number between the two", "", 1.0f, 6.0f, 1.0f, 2.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_31, &row_32, nullptr, 's', false },
    { "Spawns:STATION_AREA_PER_CREW", 's', "Station space per crew", "Lower = big stations hold more crews before others look elsewhere", "", 5000.0f, 60000.0f, 1000.0f, 25000.0f, "%.0f", "m2", "", 0.0f, "", nullptr, &row_33, nullptr, nullptr, 's', false },
    { "Spawns:STATION_CROWD", 's', "How much a busy station puts crews off", "1 = not at all (crews go by size alone); lower = crews spread out more", "", 0.05f, 1.0f, 0.05f, 0.35f, "%.2f", "", "", 0.0f, "", nullptr, &row_34, nullptr, nullptr, 's', false },
};
static const Item items_many_1[] = {
    { "Spawns:SKIRMISH_MAX", 's', "Fights between other crews per raid", "Other crews fighting each other where you can see. 0 = none", "", 0.0f, 20.0f, 1.0f, 3.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_35, nullptr, nullptr, 's', false },
    { "Spawns:SKIRMISH_EVERY", 'g', "Time between those fights", "Each time somewhere between the two", "", 20.0f, 900.0f, 5.0f, 70.0f, "%.0f", "s", "", 0.0f, "", nullptr, &row_36, &row_37, nullptr, 's', false },
    { "Spawns:SKIRMISH_SHIPS", 'g', "Ships on each side in those fights", "1 = one on one; more = a battle", "", 1.0f, 8.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_38, &row_39, nullptr, 's', false },
};
static const Item items_many_2[] = {
    { "Spawns:MIN_DEFENDERS", 's', "Guards at a mid-size station", "Small stations get as few as half, big ones up to 1.5x. Takes effect at the next station you visit", "", 0.0f, 40.0f, 1.0f, 6.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_40, nullptr, nullptr, 's', false },
    { "Spawns:COUNT", 's', "Civilians at mines, ports and prisons", "Miners, workers and prisoners who run instead of fighting. Per station, from the next station you enter. 0 = none", "", 0.0f, 10.0f, 1.0f, 3.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_41, nullptr, nullptr, 's', false },
    { "Spawns:AWAKE_MAX", 's', "Most enemies awake around you", "More crews wait aboard their ship until some are down. Lower = better frame rate. 0 = no limit", "", 0.0f, 40.0f, 1.0f, 16.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_42, nullptr, nullptr, 's', false },
    { "Spawns:PARK_RANGE", 's', "Far-off guards sleep beyond", "Guards at peace this far from you stop until you come back. 0 = never (costs frame rate)", "", 0.0f, 40000.0f, 500.0f, 15000.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_43, nullptr, nullptr, 's', false },
    { "Spawns:ROUT_SECONDS", 'g', "Guards run when their leader dies", "0 = they never run", "", 0.0f, 180.0f, 5.0f, 25.0f, "%.0f", "s", "", 0.0f, "", nullptr, &row_44, &row_45, nullptr, 's', false },
    { "Spawns:ROUT_FIRE_RANGE", 's', "Running guards fight back this close", "Closer than this they turn and shoot", "", 0.0f, 3000.0f, 100.0f, 600.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_46, nullptr, nullptr, 's', false },
};
static const Item items_many_3[] = {
    { "Spawns:CAPITAL_LOCATION", 's', "Downed Capital Ship location odds", "1 = the game's own (about 3 raids in 10 on the Penal map, 1 in 5 on the Asteroid map). 3 = about half to two thirds, 20 = nearly every raid, 0 = never. Higher also means fewer decorations, minefields and Mini Mines there.", "", 0.0f, 50.0f, 0.5f, 1.0f, "%.1f", "", "", 0.0f, "", nullptr, &row_47, nullptr, nullptr, 's', false },
};
static const Card cards_many[] = {
    { "Rival crews", "", "", items_many_0, (int) std::size(items_many_0) },
    { "Fights between other crews", "", "", items_many_1, (int) std::size(items_many_1) },
    { "Guards and civilians", "", "", items_many_2, (int) std::size(items_many_2) },
    { "Places", "", "", items_many_3, (int) std::size(items_many_3) },
};
static const Item items_loot_0[] = {
    { "Loot:FLOOR_LOOT", 's', "Floor loot", "1 = the game's own odds. Lower = spawners skipped; higher = empty spawners roll again.", "", 0.0f, 3.0f, 0.05f, 1.0f, "%.2f", "x", "", 0.0f, "", nullptr, &row_48, nullptr, nullptr, 's', false },
    { "Loot:BODY_LOOT", 's', "Loot on bodies", "1 = normal. Scales the meds and items in a guard's or rival's bag (not their ammo) and the chance of a pocket item. Takes effect for bodies rolled after the change", "", 0.0f, 3.0f, 0.05f, 1.0f, "%.2f", "x", "", 0.0f, "", nullptr, &row_49, nullptr, nullptr, 's', false },
};
static const Item items_loot_1[] = {
    { "Gear:SCALE_GEAR", 'c', "Gear follows your level", "1 = on: better-armed enemies and recruits as you level up. 0 = off: the same odds at every level", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_50, nullptr, nullptr, 's', false },
    { "Gear:TARGET.1", 's', "Typical gear at level 1", "0 = the cheapest gear in the game, 1 = the dearest. Most people roll a bit below this", "", 0.0f, 1.0f, 0.01f, 0.15f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_51, nullptr, nullptr, 's', false },
    { "Gear:TARGET.2", 's', "Typical gear at the top level", "Raise both to make everyone better armed", "", 0.0f, 1.0f, 0.01f, 0.8f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_52, nullptr, nullptr, 's', false },
    { "Gear:DOWN_SHARE", 's', "Share of people below the typical gear", "0.7 = most are worse armed than the typical gear for your level; lower = tougher", "", 0.0f, 1.0f, 0.01f, 0.7f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_53, nullptr, nullptr, 's', false },
    { "Gear:OUTLIER", 's', "Chance of any gear at all", "The odd geared rival early on, or a poorly armed one late", "", 0.0f, 0.5f, 0.01f, 0.06f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_54, nullptr, nullptr, 's', false },
};
static const Item items_loot_2[] = {
    { "Features:VENDOR_STOCK", 'c', "Traders sell more gear", "Most guns, armour, helmets and bags, unlocked by faction level (boss gear stays loot). Turning it off needs a restart", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_55, nullptr, nullptr, 's', false },
    { "Features:VENDOR_PRICE", 's', "Trader prices", "100 = the game's prices. Higher makes buying a pricier route than looting; your faction discount still applies", "", 50.0f, 400.0f, 25.0f, 100.0f, "%.0f", "%", "", 0.0f, "", nullptr, &row_56, nullptr, nullptr, 's', false },
};
static const Card cards_loot[] = {
    { "Loot", "", "", items_loot_0, (int) std::size(items_loot_0) },
    { "What enemies and recruits carry", "", "", items_loot_1, (int) std::size(items_loot_1) },
    { "Traders", "", "", items_loot_2, (int) std::size(items_loot_2) },
};
static const Item items_kinds_0[] = {
    { "Soldiers:miss", 's', "How often soldiers miss", "Lower = better shots. Most of the difference is between 0.45 and 0.85", "", 0.0f, 1.0f, 0.01f, 0.6f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_57, nullptr, nullptr, 's', false },
    { "Guards:miss", 's', "How often elite guards miss", "Lower = better shots. Most of the difference is between 0.45 and 0.85", "", 0.0f, 1.0f, 0.01f, 0.5f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_58, nullptr, nullptr, 's', false },
    { "Bosses:miss", 's', "How often bosses miss", "Lower = better shots. Most of the difference is between 0.45 and 0.85", "", 0.0f, 1.0f, 0.01f, 0.4f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_59, nullptr, nullptr, 's', false },
    { "Rivals:miss", 's', "How often rival crews miss", "Lower = better shots. Most of the difference is between 0.45 and 0.85", "", 0.0f, 1.0f, 0.01f, 0.35f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_60, nullptr, nullptr, 's', false },
    { "Soldiers:reaction", 'g', "Time to shoot after spotting you", "Each time somewhere between the two", "", 0.0f, 4.0f, 0.05f, 0.6f, "%.2f", "s", "", 0.0f, "", nullptr, &row_61, &row_62, nullptr, 's', false },
    { "Guards:reaction", 'g', "Time to shoot after spotting you", "Each time somewhere between the two", "", 0.0f, 4.0f, 0.05f, 0.4f, "%.2f", "s", "", 0.0f, "", nullptr, &row_63, &row_64, nullptr, 's', false },
    { "Bosses:reaction", 'g', "Time to shoot after spotting you", "Each time somewhere between the two", "", 0.0f, 4.0f, 0.05f, 0.25f, "%.2f", "s", "", 0.0f, "", nullptr, &row_65, &row_66, nullptr, 's', false },
    { "Rivals:reaction", 'g', "Time to shoot after spotting you", "Each time somewhere between the two", "", 0.0f, 4.0f, 0.05f, 0.15f, "%.2f", "s", "", 0.0f, "", nullptr, &row_67, &row_68, nullptr, 's', false },
    { "Soldiers:spotTime", 's', "Time to spot you", "1 = normal. Higher = slower to notice you", "", 0.2f, 4.0f, 0.05f, 1.6f, "%.2f", "", "", 0.0f, "", nullptr, &row_69, nullptr, nullptr, 's', false },
    { "Guards:spotTime", 's', "Time to spot you", "1 = normal. Higher = slower to notice you", "", 0.2f, 4.0f, 0.05f, 1.35f, "%.2f", "", "", 0.0f, "", nullptr, &row_70, nullptr, nullptr, 's', false },
    { "Bosses:spotTime", 's', "Time to spot you", "1 = normal. Higher = slower to notice you", "", 0.2f, 4.0f, 0.05f, 1.15f, "%.2f", "", "", 0.0f, "", nullptr, &row_71, nullptr, nullptr, 's', false },
    { "Rivals:spotTime", 's', "Time to spot you", "1 = normal. Higher = slower to notice you", "", 0.2f, 4.0f, 0.05f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_72, nullptr, nullptr, 's', false },
    { "Soldiers:sight", 's', "How far they can see", "Beyond this they do not see you", "", 2000.0f, 30000.0f, 100.0f, 11250.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_73, nullptr, nullptr, 's', false },
    { "Guards:sight", 's', "How far they can see", "Beyond this they do not see you", "", 2000.0f, 30000.0f, 100.0f, 12000.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_74, nullptr, nullptr, 's', false },
    { "Bosses:sight", 's', "How far they can see", "Beyond this they do not see you", "", 2000.0f, 30000.0f, 100.0f, 15000.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_75, nullptr, nullptr, 's', false },
    { "Rivals:sight", 's', "How far they can see", "Beyond this they do not see you", "", 2000.0f, 30000.0f, 100.0f, 15000.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_76, nullptr, nullptr, 's', false },
    { "Soldiers:halfAngle", 's', "How wide they can see", "To each side of where they look", "", 20.0f, 120.0f, 1.0f, 75.0f, "%.0f", "deg", "", 0.0f, "", nullptr, &row_77, nullptr, nullptr, 's', false },
    { "Guards:halfAngle", 's', "How wide they can see", "To each side of where they look", "", 20.0f, 120.0f, 1.0f, 75.0f, "%.0f", "deg", "", 0.0f, "", nullptr, &row_78, nullptr, nullptr, 's', false },
    { "Bosses:halfAngle", 's', "How wide they can see", "To each side of where they look", "", 20.0f, 120.0f, 1.0f, 80.0f, "%.0f", "deg", "", 0.0f, "", nullptr, &row_79, nullptr, nullptr, 's', false },
    { "Rivals:halfAngle", 's', "How wide they can see", "To each side of where they look", "", 20.0f, 120.0f, 1.0f, 80.0f, "%.0f", "deg", "", 0.0f, "", nullptr, &row_80, nullptr, nullptr, 's', false },
    { "Soldiers:hearing", 's', "How well they hear", "1 = normal. Higher = they hear you from further away", "", 0.0f, 2.0f, 0.01f, 0.66f, "%.2f", "", "", 0.0f, "", nullptr, &row_81, nullptr, nullptr, 's', false },
    { "Guards:hearing", 's', "How well they hear", "1 = normal. Higher = they hear you from further away", "", 0.0f, 2.0f, 0.01f, 0.8f, "%.2f", "", "", 0.0f, "", nullptr, &row_82, nullptr, nullptr, 's', false },
    { "Bosses:hearing", 's', "How well they hear", "1 = normal. Higher = they hear you from further away", "", 0.0f, 2.0f, 0.01f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_83, nullptr, nullptr, 's', false },
    { "Rivals:hearing", 's', "How well they hear", "1 = normal. Higher = they hear you from further away", "", 0.0f, 2.0f, 0.01f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_84, nullptr, nullptr, 's', false },
    { "Soldiers:dispersion", 's', "How badly they guess where a sound came from", "0 = they know exactly where you are", "", 0.0f, 3.0f, 0.01f, 1.5f, "%.2f", "", "", 0.0f, "", nullptr, &row_85, nullptr, nullptr, 's', false },
    { "Guards:dispersion", 's', "How badly they guess where a sound came from", "0 = they know exactly where you are", "", 0.0f, 3.0f, 0.01f, 1.25f, "%.2f", "", "", 0.0f, "", nullptr, &row_86, nullptr, nullptr, 's', false },
    { "Bosses:dispersion", 's', "How badly they guess where a sound came from", "0 = they know exactly where you are", "", 0.0f, 3.0f, 0.01f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_87, nullptr, nullptr, 's', false },
    { "Rivals:dispersion", 's', "How badly they guess where a sound came from", "0 = they know exactly where you are", "", 0.0f, 3.0f, 0.01f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_88, nullptr, nullptr, 's', false },
    { "Soldiers:strafe", 's', "Speed moving sideways or backwards", "Compared to walking forwards (1 = just as fast)", "", 0.1f, 1.0f, 0.01f, 0.75f, "%.2f", "", "", 0.0f, "", nullptr, &row_89, nullptr, nullptr, 's', false },
    { "Guards:strafe", 's', "Speed moving sideways or backwards", "Compared to walking forwards (1 = just as fast)", "", 0.1f, 1.0f, 0.01f, 0.8f, "%.2f", "", "", 0.0f, "", nullptr, &row_90, nullptr, nullptr, 's', false },
    { "Bosses:strafe", 's', "Speed moving sideways or backwards", "Compared to walking forwards (1 = just as fast)", "", 0.1f, 1.0f, 0.01f, 0.85f, "%.2f", "", "", 0.0f, "", nullptr, &row_91, nullptr, nullptr, 's', false },
    { "Rivals:strafe", 's', "Speed moving sideways or backwards", "Compared to walking forwards (1 = just as fast)", "", 0.1f, 1.0f, 0.01f, 0.9f, "%.2f", "", "", 0.0f, "", nullptr, &row_92, nullptr, nullptr, 's', false },
};
static const Card cards_kinds[] = {
    { "", "", "kinds", items_kinds_0, (int) std::size(items_kinds_0) },
};
static const Item items_people_0[] = {
    { "Personalities:Timmy:aggression", 's', "Timid: boldness", "Higher = uses cover less and pushes toward you more", "", 0.1f, 4.0f, 0.05f, 0.7f, "%.2f", "", "", 0.0f, "", nullptr, &row_93, nullptr, nullptr, 's', false },
    { "Personalities:Timmy:holdGround", 's', "Timid: stays in the open", "Higher = fights longer without cover", "", 0.1f, 4.0f, 0.05f, 0.5f, "%.2f", "", "", 0.0f, "", nullptr, &row_94, nullptr, nullptr, 's', false },
    { "Personalities:Timmy:sprintSearch", 's', "Timid: runs to check noises", "Chance they run (not walk) to a noise they heard", "", 0.0f, 1.0f, 0.01f, 0.2f, "%.2f", "", "", 0.0f, "", nullptr, &row_95, nullptr, nullptr, 's', false },
    { "Personalities:Coward:aggression", 's', "Cowardly: boldness", "Higher = uses cover less and pushes toward you more", "", 0.1f, 4.0f, 0.05f, 0.4f, "%.2f", "", "", 0.0f, "", nullptr, &row_96, nullptr, nullptr, 's', false },
    { "Personalities:Coward:holdGround", 's', "Cowardly: stays in the open", "Higher = fights longer without cover", "", 0.1f, 4.0f, 0.05f, 0.25f, "%.2f", "", "", 0.0f, "", nullptr, &row_97, nullptr, nullptr, 's', false },
    { "Personalities:Coward:sprintSearch", 's', "Cowardly: runs to check noises", "Chance they run (not walk) to a noise they heard", "", 0.0f, 1.0f, 0.01f, 0.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_98, nullptr, nullptr, 's', false },
    { "Personalities:Rat:aggression", 's', "Sneaky: boldness", "Higher = uses cover less and pushes toward you more", "", 0.1f, 4.0f, 0.05f, 0.5f, "%.2f", "", "", 0.0f, "", nullptr, &row_99, nullptr, nullptr, 's', false },
    { "Personalities:Rat:holdGround", 's', "Sneaky: stays in the open", "Higher = fights longer without cover", "", 0.1f, 4.0f, 0.05f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_100, nullptr, nullptr, 's', false },
    { "Personalities:Rat:sprintSearch", 's', "Sneaky: runs to check noises", "Chance they run (not walk) to a noise they heard", "", 0.0f, 1.0f, 0.01f, 0.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_101, nullptr, nullptr, 's', false },
    { "Personalities:Normal:aggression", 's', "Steady: boldness", "Higher = uses cover less and pushes toward you more", "", 0.1f, 4.0f, 0.05f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_102, nullptr, nullptr, 's', false },
    { "Personalities:Normal:holdGround", 's', "Steady: stays in the open", "Higher = fights longer without cover", "", 0.1f, 4.0f, 0.05f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_103, nullptr, nullptr, 's', false },
    { "Personalities:Normal:sprintSearch", 's', "Steady: runs to check noises", "Chance they run (not walk) to a noise they heard", "", 0.0f, 1.0f, 0.01f, 0.1f, "%.2f", "", "", 0.0f, "", nullptr, &row_104, nullptr, nullptr, 's', false },
    { "Personalities:SnappingTurtle:aggression", 's', "Defensive: boldness", "Higher = uses cover less and pushes toward you more", "", 0.1f, 4.0f, 0.05f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_105, nullptr, nullptr, 's', false },
    { "Personalities:SnappingTurtle:holdGround", 's', "Defensive: stays in the open", "Higher = fights longer without cover", "", 0.1f, 4.0f, 0.05f, 1.5f, "%.2f", "", "", 0.0f, "", nullptr, &row_106, nullptr, nullptr, 's', false },
    { "Personalities:SnappingTurtle:sprintSearch", 's', "Defensive: runs to check noises", "Chance they run (not walk) to a noise they heard", "", 0.0f, 1.0f, 0.01f, 0.4f, "%.2f", "", "", 0.0f, "", nullptr, &row_107, nullptr, nullptr, 's', false },
    { "Personalities:Chad:aggression", 's', "Aggressive: boldness", "Higher = uses cover less and pushes toward you more", "", 0.1f, 4.0f, 0.05f, 1.25f, "%.2f", "", "", 0.0f, "", nullptr, &row_108, nullptr, nullptr, 's', false },
    { "Personalities:Chad:holdGround", 's', "Aggressive: stays in the open", "Higher = fights longer without cover", "", 0.1f, 4.0f, 0.05f, 1.5f, "%.2f", "", "", 0.0f, "", nullptr, &row_109, nullptr, nullptr, 's', false },
    { "Personalities:Chad:sprintSearch", 's', "Aggressive: runs to check noises", "Chance they run (not walk) to a noise they heard", "", 0.0f, 1.0f, 0.01f, 0.6f, "%.2f", "", "", 0.0f, "", nullptr, &row_110, nullptr, nullptr, 's', false },
    { "Personalities:GigaChad:aggression", 's', "Fearless: boldness", "Higher = uses cover less and pushes toward you more", "", 0.1f, 4.0f, 0.05f, 1.5f, "%.2f", "", "", 0.0f, "", nullptr, &row_111, nullptr, nullptr, 's', false },
    { "Personalities:GigaChad:holdGround", 's', "Fearless: stays in the open", "Higher = fights longer without cover", "", 0.1f, 4.0f, 0.05f, 1.25f, "%.2f", "", "", 0.0f, "", nullptr, &row_112, nullptr, nullptr, 's', false },
    { "Personalities:GigaChad:sprintSearch", 's', "Fearless: runs to check noises", "Chance they run (not walk) to a noise they heard", "", 0.0f, 1.0f, 0.01f, 0.75f, "%.2f", "", "", 0.0f, "", nullptr, &row_113, nullptr, nullptr, 's', false },
    { "Personalities:Wreckless:aggression", 's', "Reckless: boldness", "Higher = uses cover less and pushes toward you more", "", 0.1f, 4.0f, 0.05f, 3.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_114, nullptr, nullptr, 's', false },
    { "Personalities:Wreckless:holdGround", 's', "Reckless: stays in the open", "Higher = fights longer without cover", "", 0.1f, 4.0f, 0.05f, 2.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_115, nullptr, nullptr, 's', false },
    { "Personalities:Wreckless:sprintSearch", 's', "Reckless: runs to check noises", "Chance they run (not walk) to a noise they heard", "", 0.0f, 1.0f, 0.01f, 0.9f, "%.2f", "", "", 0.0f, "", nullptr, &row_116, nullptr, nullptr, 's', false },
};
static const Item items_people_1[] = {
    { "Personalities:BEG_CHANCE", 's', "Hurt, timid enemies beg for their life", "Chance, once per person, near you and under a quarter health. They hold fire, then run. 0 = never", "", 0.0f, 1.0f, 0.05f, 0.4f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_117, nullptr, nullptr, 's', false },
    { "Personalities:BEG_HP", 's', "Begging starts below this share of health", "How badly hurt they must be", "", 0.05f, 0.6f, 0.05f, 0.25f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_118, nullptr, nullptr, 's', false },
    { "Personalities:TAUNT_CHANCE", 's', "Bold enemies taunt after a kill or a hit", "Chance each time (and not too often). 0 = silent", "", 0.0f, 1.0f, 0.05f, 0.4f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_119, nullptr, nullptr, 's', false },
};
static const Card cards_people[] = {
    { "", "", "people", items_people_0, (int) std::size(items_people_0) },
    { "Talking", "", "", items_people_1, (int) std::size(items_people_1) },
};
static const Item items_aim_0[] = {
    { "Aim:AIM_SKILL_SPREAD", 's', "How different enemies' aim is", "0 = every enemy aims equally well. Higher = some are sharpshooters, some are bad shots", "", 0.0f, 1.0f, 0.01f, 0.3f, "%.2f", "", "", 0.0f, "", nullptr, &row_120, nullptr, nullptr, 's', false },
    { "Aim:AIM_MISS_MAX", 's', "Their worst possible aim", "Lower = even their worst shots are fairly accurate (lowering this makes them harder)", "", 0.3f, 1.5f, 0.01f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_121, nullptr, nullptr, 's', false },
    { "Aim:AIM_RANGE_PER_10M", 's', "Worse aim at long range", "How much more they miss for every 10 metres away you are", "", 0.0f, 0.5f, 0.01f, 0.04f, "%.2f", "", "", 0.0f, "", nullptr, &row_122, nullptr, nullptr, 's', false },
    { "Aim:AIM_STREAK", 's', "Good and bad moments", "How much an enemy's aim gets better or worse from moment to moment", "", 0.0f, 1.0f, 0.01f, 0.25f, "%.2f", "", "", 0.0f, "", nullptr, &row_123, nullptr, nullptr, 's', false },
    { "Aim:AIM_STREAK_SECONDS", 'g', "Length of a good or bad moment", "Each time somewhere between the two", "", 0.5f, 30.0f, 0.1f, 1.5f, "%.1f", "s", "", 0.0f, "", nullptr, &row_124, &row_125, nullptr, 's', false },
};
static const Item items_aim_1[] = {
    { "Aim:AIM_SETTLE_SECONDS", 's', "Time to get their aim in", "After spotting you, enemies miss more until this time has passed", "", 0.0f, 6.0f, 0.1f, 2.5f, "%.1f", "s", "", 0.0f, "", nullptr, &row_126, nullptr, nullptr, 's', false },
    { "Aim:AIM_SETTLE_PENALTY", 's', "How badly the first shots miss", "1 = no worse than usual. Higher = first shots miss more", "", 1.0f, 4.0f, 0.05f, 1.8f, "%.2f", "", "", 0.0f, "", nullptr, &row_127, nullptr, nullptr, 's', false },
};
static const Item items_aim_2[] = {
    { "Aim:AIM_MOVING", 's', "Worse aim while they move", "1 = no effect. Higher = they miss more while walking or running", "", 1.0f, 3.0f, 0.05f, 1.4f, "%.2f", "", "", 0.0f, "", nullptr, &row_128, nullptr, nullptr, 's', false },
    { "Aim:AIM_TARGET_MOVING", 's', "Worse aim when you move", "1 = no effect. Higher = moving makes you harder to hit", "", 1.0f, 3.0f, 0.05f, 1.3f, "%.2f", "", "", 0.0f, "", nullptr, &row_129, nullptr, nullptr, 's', false },
    { "Aim:AIM_UNDER_FIRE", 's', "Worse aim right after being hit", "1 = no effect. Higher = getting shot throws their aim off more", "", 1.0f, 3.0f, 0.05f, 1.25f, "%.2f", "", "", 0.0f, "", nullptr, &row_130, nullptr, nullptr, 's', false },
    { "Aim:AIM_UNDER_FIRE_SECONDS", 's', "How long being hit throws them off", "Then their aim is back to normal", "", 0.0f, 6.0f, 0.1f, 1.5f, "%.1f", "s", "", 0.0f, "", nullptr, &row_131, nullptr, nullptr, 's', false },
};
static const Item items_aim_3[] = {
    { "Aim:AIM_HOLD_FIRE", 's', "Pauses in their shooting", "Share of the time an enemy who can see you holds fire. Their aim stops getting worse past a point; this keeps making them easier. Raising their worst possible aim above 0.85 adds pauses too", "", 0.0f, 0.8f, 0.01f, 0.0f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_132, nullptr, nullptr, 's', false },
    { "Aim:AIM_HOLD_SECONDS", 'g', "Length of a pause", "Each time somewhere between the two", "", 0.1f, 5.0f, 0.1f, 0.4f, "%.1f", "s", "", 0.0f, "", nullptr, &row_133, &row_134, nullptr, 's', false },
};
static const Card cards_aim[] = {
    { "How good they are", "", "", items_aim_0, (int) std::size(items_aim_0) },
    { "The first shots", "", "", items_aim_1, (int) std::size(items_aim_1) },
    { "What throws them off", "", "", items_aim_2, (int) std::size(items_aim_2) },
    { "Pauses", "", "", items_aim_3, (int) std::size(items_aim_3) },
};
static const Item items_moving_0[] = {
    { "Fighting:STRAFE_SECONDS", 'g', "Time between side-steps", "In a gunfight, enemies step left and right to be harder to hit", "", 0.2f, 10.0f, 0.1f, 2.5f, "%.1f", "s", "", 0.0f, "", nullptr, &row_135, &row_136, nullptr, 's', false },
    { "Fighting:STRAFE_DIST", 'g', "Side-step length", "Each time somewhere between the two", "", 50.0f, 1500.0f, 10.0f, 100.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_137, &row_138, nullptr, 's', false },
    { "Fighting:STRAFE_ANIM_SCALE", 's', "Speed while shooting and moving", "1 = slow. Higher = they move faster while firing", "", 1.0f, 3.5f, 0.05f, 2.2f, "%.2f", "", "", 0.0f, "", nullptr, &row_139, nullptr, nullptr, 's', false },
    { "Fighting:CROUCH_MAX", 's', "Longest time crouching in the open", "Then they stand up again", "", 0.0f, 6.0f, 0.1f, 1.2f, "%.1f", "s", "", 0.0f, "", nullptr, &row_140, nullptr, nullptr, 's', false },
    { "Fighting:CROUCH_COOLDOWN", 's', "Time standing before crouching again", "Higher = they crouch less often", "", 0.0f, 30.0f, 0.5f, 10.0f, "%.1f", "s", "", 0.0f, "", nullptr, &row_141, nullptr, nullptr, 's', false },
    { "Fighting:POINT_BLANK", 's', "Close noise that starts a fight", "Any noise you make this close makes them attack straight away", "", 50.0f, 1000.0f, 10.0f, 300.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_142, nullptr, nullptr, 's', false },
};
static const Item items_moving_1[] = {
    { "Fighting:REPOSITION_SECONDS", 'g', "Time between moves toward you", "When they've lost sight of you", "", 1.0f, 20.0f, 1.0f, 3.0f, "%.0f", "s", "", 0.0f, "", nullptr, &row_143, &row_144, nullptr, 's', false },
    { "Fighting:ADVANCE_RADIUS", 's', "How close they get to where they last saw you", "Lower = they come right up to the spot", "", 100.0f, 2000.0f, 25.0f, 400.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_145, nullptr, nullptr, 's', false },
};
static const Item items_moving_2[] = {
    { "Fighting:MOVE_ANIM_SCALE", 's', "Walking speed", "When patrolling and walking around", "", 1.0f, 3.0f, 0.05f, 1.45f, "%.2f", "", "", 0.0f, "", nullptr, &row_146, nullptr, nullptr, 's', false },
    { "Fighting:LEG_RATE_MAX", 's', "Fastest leg movement", "Caps the two speeds above so legs never cycle unnaturally fast", "", 1.0f, 2.5f, 0.05f, 1.6f, "%.2f", "", "", 0.0f, "", nullptr, &row_147, nullptr, nullptr, 's', false },
};
static const Card cards_moving[] = {
    { "In a gunfight", "", "", items_moving_0, (int) std::size(items_moving_0) },
    { "Coming for you", "", "", items_moving_1, (int) std::size(items_moving_1) },
    { "Walking", "", "", items_moving_2, (int) std::size(items_moving_2) },
};
static const Item items_cover_0[] = {
    { "Cover:COVER_SEEK_CHANCE", 's', "Chance they look for cover", "0 = never, 1 = always. Bold enemies use cover less", "", 0.0f, 1.0f, 0.01f, 0.95f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_148, nullptr, nullptr, 's', false },
    { "Cover:COVER_HURT_CHANCE", 's', "Chance they look for cover after being hit", "0 = never, 1 = always", "", 0.0f, 1.0f, 0.01f, 0.99f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_149, nullptr, nullptr, 's', false },
    { "Cover:SPRINT_EXPOSED_CHANCE", 's', "Chance they run to cover while you can see them", "Running is faster but they can't shoot. Otherwise they walk and shoot", "", 0.0f, 1.0f, 0.01f, 0.15f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_150, nullptr, nullptr, 's', false },
    { "Cover:SPRINT_UNSEEN_CHANCE", 's', "Chance they run to cover while hidden from you", "Otherwise they walk", "", 0.0f, 1.0f, 0.01f, 0.5f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_151, nullptr, nullptr, 's', false },
    { "Cover:SPRINT_SPEED", 's', "Running speed", "How fast they run to cover", "", 300.0f, 800.0f, 10.0f, 550.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_152, nullptr, nullptr, 's', false },
    { "Cover:OPEN_FIGHT_SECONDS", 's', "Time fighting in the open before trying cover again", "Lower = they go back to cover sooner", "", 0.0f, 20.0f, 0.25f, 1.5f, "%.2f", "s", "", 0.0f, "", nullptr, &row_153, nullptr, nullptr, 's', false },
    { "Cover:COVER_RETRY", 's', "How often they look for cover", "Lower = they react quicker, and it costs a little speed", "", 0.25f, 6.0f, 0.25f, 1.0f, "%.2f", "s", "", 0.0f, "", nullptr, &row_154, nullptr, nullptr, 's', false },
};
static const Item items_cover_1[] = {
    { "Cover:COVER_SEARCH", 's', "How far they look for cover", "Cover further off is not looked at", "", 200.0f, 3000.0f, 25.0f, 1100.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_155, nullptr, nullptr, 's', false },
    { "Cover:COVER_SEARCH_FAR", 's', "How far they look when nothing is nearby", "Only while you can't see them", "", 200.0f, 5000.0f, 25.0f, 2200.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_156, nullptr, nullptr, 's', false },
    { "Cover:EXPOSED_COVER_DIST", 's', "Furthest cover they'll go to while you can see them", "Lower = they only take cover close by", "", 200.0f, 3000.0f, 25.0f, 1200.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_157, nullptr, nullptr, 's', false },
    { "Cover:EXPOSED_RUN_SECONDS", 's', "Longest run to cover while you can see them", "After this they give up and fight", "", 0.5f, 10.0f, 0.25f, 3.0f, "%.2f", "s", "", 0.0f, "", nullptr, &row_158, nullptr, nullptr, 's', false },
    { "Cover:LOW_COVER_PENALTY", 's', "How much they avoid low cover", "0 = low cover is as good as tall cover. Higher = they prefer tall cover", "", 0.0f, 2000.0f, 25.0f, 500.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_159, nullptr, nullptr, 's', false },
    { "Cover:COVER_PLAYER_DIST", 'g', "How near and far from you their cover may be", "Each time somewhere between the two", "", 0.0f, 10000.0f, 25.0f, 350.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_160, &row_161, nullptr, 's', false },
};
static const Item items_cover_2[] = {
    { "Cover:HIDE_SECONDS", 'g', "Time hiding between peeks", "Each time somewhere between the two", "", 0.1f, 10.0f, 0.1f, 0.7f, "%.1f", "s", "", 0.0f, "", nullptr, &row_162, &row_163, nullptr, 's', false },
    { "Cover:PEEK_SECONDS", 'g', "Time leaning out to shoot", "Each time somewhere between the two", "", 0.1f, 10.0f, 0.1f, 0.9f, "%.1f", "s", "", 0.0f, "", nullptr, &row_164, &row_165, nullptr, 's', false },
    { "Cover:PEEK_SPEED", 's', "Speed of leaning out and back", "Higher = they pop out faster", "", 100.0f, 900.0f, 10.0f, 450.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_166, nullptr, nullptr, 's', false },
    { "Cover:COVER_BLIND_PEEKS", 's', "Peeks without seeing you before they move", "After this many, they leave that cover and find another", "", 1.0f, 6.0f, 1.0f, 2.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_167, nullptr, nullptr, 's', false },
    { "Cover:HURT_DUCK_SECONDS", 's', "Hide again if hit within", "If shot this recently, they duck back behind cover", "", 0.0f, 3.0f, 0.1f, 0.6f, "%.1f", "s", "", 0.0f, "", nullptr, &row_168, nullptr, nullptr, 's', false },
};
static const Item items_cover_3[] = {
    { "Cover:BOT_LOW_MAG", 's', "Reload in cover when the magazine is down to this share", "They go to cover and reload before running dry. 0 = only when empty, in the open", "", 0.0f, 0.6f, 0.05f, 0.15f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_169, nullptr, nullptr, 's', false },
    { "Cover:BOT_HEAL_COUNT", 's', "Times each enemy heals in cover", "0 = they never heal", "", 0.0f, 5.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_170, nullptr, nullptr, 's', false },
    { "Cover:BOT_HEAL_HP", 's', "They heal below this share of health", "Only if not shot for a few seconds, and cover is near", "", 0.05f, 0.9f, 0.05f, 0.4f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_171, nullptr, nullptr, 's', false },
    { "Cover:BOT_HEAL_QUIET", 's', "Heal only when not shot for", "How long it must have been quiet", "", 0.0f, 20.0f, 0.5f, 4.0f, "%.1f", "s", "", 0.0f, "", nullptr, &row_172, nullptr, nullptr, 's', false },
    { "Cover:BOT_HEAL_SECONDS", 's', "Healing takes", "You can catch them while they do it", "", 1.0f, 20.0f, 0.5f, 5.0f, "%.1f", "s", "", 0.0f, "", nullptr, &row_173, nullptr, nullptr, 's', false },
    { "Cover:BOT_HEAL_TO", 's', "They heal back up to this share of health", "100% = fully healed", "", 0.1f, 1.0f, 0.05f, 0.7f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_174, nullptr, nullptr, 's', false },
    { "Cover:BOT_PUSH_SECONDS", 's', "Bold enemies rush you while you reload or heal", "Chads and GigaChads fighting you close in for this long. 0 = never", "", 0.0f, 10.0f, 0.5f, 2.0f, "%.1f", "s", "", 0.0f, "", nullptr, &row_175, nullptr, nullptr, 's', false },
};
static const Card cards_cover[] = {
    { "Going for cover", "", "", items_cover_0, (int) std::size(items_cover_0) },
    { "Which cover", "", "", items_cover_1, (int) std::size(items_cover_1) },
    { "Behind it", "", "", items_cover_2, (int) std::size(items_cover_2) },
    { "Reloading and healing", "", "", items_cover_3, (int) std::size(items_cover_3) },
};
static const Item items_senses_0[] = {
    { "Senses:PERCEIVE_RANGE", 's', "How far away they notice people", "Beyond this they ignore everyone", "", 1000.0f, 20000.0f, 100.0f, 7000.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_176, nullptr, nullptr, 's', false },
    { "Senses:GUNSHOT_RANGE", 's', "How far away they hear gunshots", "A loud gun. Quieter ones carry less", "", 1000.0f, 30000.0f, 100.0f, 10000.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_177, nullptr, nullptr, 's', false },
    { "Senses:BOT_GUNSHOT_SCALE", 's', "How far enemies' own gunshots carry", "Share of the range above. Lower = fights between them draw in fewer others", "", 0.1f, 1.0f, 0.05f, 0.4f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_178, nullptr, nullptr, 's', false },
    { "Senses:CALIBRE_EFFECT", 's', "How much the gun's calibre changes how far its shot carries", "0 = every gun as loud (the range above). 1 = pistols short, rifles long, machine guns longest", "", 0.0f, 1.0f, 0.05f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_179, nullptr, nullptr, 's', false },
    { "Senses:SUPPRESSED_GUNSHOT", 's', "How far suppressed gunshots carry", "Share of the range. 1 = a suppressor makes no difference", "", 0.05f, 1.0f, 0.05f, 0.35f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_180, nullptr, nullptr, 's', false },
};
static const Item items_senses_1[] = {
    { "Senses:LOOK_AROUND", 'g', "Time checking out a noise", "Each time somewhere between the two", "", 0.0f, 30.0f, 0.5f, 3.0f, "%.1f", "s", "", 0.0f, "", nullptr, &row_181, &row_182, nullptr, 's', false },
    { "Senses:PATROL_RADIUS", 's', "How far they wander when nothing's happening", "From the place they started", "", 200.0f, 6000.0f, 50.0f, 1800.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_183, nullptr, nullptr, 's', false },
    { "Senses:PATROL_PAUSE", 'g', "Wait between wanders", "Each time somewhere between the two", "", 0.0f, 60.0f, 0.5f, 4.0f, "%.1f", "s", "", 0.0f, "", nullptr, &row_184, &row_185, nullptr, 's', false },
};
static const Card cards_senses[] = {
    { "Noticing", "", "", items_senses_0, (int) std::size(items_senses_0) },
    { "Looking around", "", "", items_senses_1, (int) std::size(items_senses_1) },
};
static const Item items_ships_0[] = {
    { "Crews:BARON", 's', "The Red Baron in every raid", "1 = always: one rival crew is the Red Baron's, in his strike frigate, and he hunts any ship he sees. Below 1 = his chance per raid.", "", 0.0f, 1.0f, 0.05f, 0.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_186, nullptr, nullptr, 's', false },
    { "Crews:BARON_RISE", 's', "Baron chance added per raid without him", "0 = off. Each raid he doesn't fly raises his chance by this much; a raid with him resets it. Counted per save.", "", 0.0f, 0.5f, 0.01f, 0.0f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_187, nullptr, nullptr, 's', false },
    { "Crews:BARON_MAX", 's', "Most the Baron's chance can rise to", "The ceiling for the rise above.", "", 0.0f, 1.0f, 0.05f, 0.6f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_188, nullptr, nullptr, 's', false },
    { "Crews:IMPOSTOR_CHANCE", 's', "Chance a crew's captain poses as the Red Baron", "0 = never. Per raid, one ordinary crew's captain wears the Baron's head and coat; he fights like any rival and the log calls him an impostor. Never with the real Baron on.", "", 0.0f, 1.0f, 0.01f, 0.25f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_189, nullptr, nullptr, 's', false },
};
static const Item items_ships_1[] = {
    { "Crews:CAPITAL_ODDS", 's', "Capital ship odds", "1 = normal. Multiplies how often an ordinary crew flies a Capital Ship or a Dreadnought. Takes effect for ships launched after the change", "", 0.0f, 10.0f, 0.1f, 1.0f, "%.1f", "x", "", 0.0f, "", nullptr, &row_190, nullptr, nullptr, 's', false },
    { "Crews:COMMANDO_CREWS", 's', "Commando crews on capital ships", "0 = none. Share of crews on capital ships that are Central Powers commandos: Panzer armour, StG 44s and MG42s. Takes effect for crews launched after the change", "", 0.0f, 1.0f, 0.05f, 0.0f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_191, nullptr, nullptr, 's', false },
};
static const Item items_ships_2[] = {
    { "Crews:RUSHERS", 's', "Crews that head straight for a station", "0 = none, 1 = all. They only fight if shot at", "", 0.0f, 1.0f, 0.01f, 0.4f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_192, nullptr, nullptr, 's', false },
    { "Crews:ATTACK_CHANCE", 's', "Chance a crew attacks a ship it sees", "Aggressive crews attack more often", "", 0.0f, 1.0f, 0.01f, 0.45f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_193, nullptr, nullptr, 's', false },
    { "Crews:BOARD_ONE", 's', "Chance one crew member boards", "Only for crews of 2 or more", "", 0.0f, 1.0f, 0.01f, 0.45f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_194, nullptr, nullptr, 's', false },
    { "Crews:BOARD_ALL", 's', "Chance the whole crew boards", "Otherwise some stay with the ship", "", 0.0f, 1.0f, 0.01f, 0.15f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_195, nullptr, nullptr, 's', false },
    { "Crews:BREACH_HULL", 's', "Board once the target's hull is below", "Half is 50%.", "", 0.0f, 1.0f, 0.01f, 0.5f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_196, nullptr, nullptr, 's', false },
    { "Crews:FLEE_HULL", 'g', "Run away once their own hull is below", "Half is 50%. Each crew rolls between these two", "", 0.0f, 1.0f, 0.01f, 0.1f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_197, &row_198, nullptr, 's', false },
};
static const Item items_ships_3[] = {
    { "Crews:GUN_RANGE", 's', "Range of their ship guns", "They hold fire until you are this close", "", 1000.0f, 20000.0f, 100.0f, 6500.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_199, nullptr, nullptr, 's', false },
    { "Crews:GUN_CONE", 's', "How far off the nose they fire", "Higher = they shoot without facing you", "", 5.0f, 90.0f, 1.0f, 25.0f, "%.0f", "deg", "", 0.0f, "", nullptr, &row_200, nullptr, nullptr, 's', false },
};
static const Card cards_ships[] = {
    { "The Red Baron", "", "", items_ships_0, (int) std::size(items_ships_0) },
    { "What they fly", "", "", items_ships_1, (int) std::size(items_ships_1) },
    { "What they do", "", "", items_ships_2, (int) std::size(items_ships_2) },
    { "Fixed guns", "", "", items_ships_3, (int) std::size(items_ships_3) },
};
static const Item items_guns_0[] = {
    { "Ship guns:GUN_SKILL", 'g', "Rival gunners' skill", "0 = beginner, 1 = expert. Each crew gets a skill between these.", "", 0.0f, 1.0f, 0.01f, 0.3f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_201, &row_202, nullptr, 's', false },
    { "Ship guns:GUN_FIRST_MISS", 's', "How far the first shots miss", "For a beginner, on a new target. Experts miss by about a third of this", "", 0.0f, 20.0f, 0.25f, 10.0f, "%.2f", "deg", "", 0.0f, "", nullptr, &row_203, nullptr, nullptr, 's', false },
    { "Ship guns:GUN_SETTLE", 's', "How fast they correct their aim", "Higher = they find the range in fewer shots", "", 0.0f, 1.0f, 0.01f, 0.3f, "%.2f", "", "", 0.0f, "", nullptr, &row_204, nullptr, nullptr, 's', false },
    { "Ship guns:GUN_LEAD_ERROR", 's', "How badly they aim ahead of a moving ship", "0 = perfectly", "", 0.0f, 1.0f, 0.01f, 0.4f, "%.2f", "", "", 0.0f, "", nullptr, &row_205, nullptr, nullptr, 's', false },
    { "Ship guns:GUN_JINK", 's', "How much your turning throws them off", "Higher = dodging by turning works better", "", 0.0f, 5.0f, 0.05f, 2.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_206, nullptr, nullptr, 's', false },
    { "Ship guns:GUN_WANDER", 's', "How much their aim drifts", "Higher = shots stray more", "", 0.0f, 6.0f, 0.05f, 2.5f, "%.2f", "deg", "", 0.0f, "", nullptr, &row_207, nullptr, nullptr, 's', false },
};
static const Item items_guns_1[] = {
    { "Ship guns:TURRET_SPREAD", 's', "Shell spread, all turrets", "1 = normal. 0 = every shell goes exactly where it's aimed", "", 0.0f, 4.0f, 0.05f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_208, nullptr, nullptr, 's', false },
    { "Ship guns:GUN_SPREAD_SKILL.1", 's', "Shell spread for a beginner", "Times the turret's normal spread", "", 0.0f, 4.0f, 0.05f, 2.5f, "%.2f", "", "", 0.0f, "", nullptr, &row_209, nullptr, nullptr, 's', false },
    { "Ship guns:GUN_SPREAD_SKILL.2", 's', "Shell spread for an expert", "Times the turret's normal spread", "", 0.0f, 4.0f, 0.05f, 0.8f, "%.2f", "", "", 0.0f, "", nullptr, &row_210, nullptr, nullptr, 's', false },
    { "Ship guns:TURRET_SWING", 's', "Turret turning speed", "1 = normal", "", 0.5f, 10.0f, 0.1f, 3.0f, "%.1f", "", "", 0.0f, "", nullptr, &row_211, nullptr, nullptr, 's', false },
    { "Ship guns:TURRET_ON_AIM", 's', "How close to on-target before firing", "Lower = gunners wait for a better shot", "", 0.5f, 10.0f, 0.1f, 2.0f, "%.1f", "deg", "", 0.0f, "", nullptr, &row_212, nullptr, nullptr, 's', false },
};
static const Card cards_guns[] = {
    { "Rival gunners", "", "", items_guns_0, (int) std::size(items_guns_0) },
    { "Turrets", "", "", items_guns_1, (int) std::size(items_guns_1) },
};
static const Item items_recoil_0[] = {
    { "Recoil:RECOIL_FIX", 'c', "Recoil settings on", "On = the rows here work. Off = the game's own recoil and nothing else", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_213, nullptr, nullptr, 's', false },
    { "Recoil:RECOIL_MULT", 's', "Recoil, all guns", "1 = the game's own. 0.5 = half, 2 = double. Aimed shots (the climb and the sideways drift), and the hip when 'Shots at the hip kick the view' is on", "", 0.0f, 3.0f, 0.05f, 1.0f, "%.2f", "x", "", 0.0f, "", nullptr, &row_214, nullptr, nullptr, 's', false },
    { "Recoil:RECOIL_ADS_MULT", 's', "Recoil while aiming down sights", "On top of the row above, aimed shots only (climb and sideways drift); hip fire is not changed", "", 0.0f, 2.0f, 0.05f, 1.0f, "%.2f", "x", "", 0.0f, "", nullptr, &row_215, nullptr, nullptr, 's', false },
    { "Recoil:ADS_VALUES", 'c', "Aimed shots use each gun's aim down sights value", "Off = the game's own aimed kick (the gun's hip number, VerticalRecoilADS is never read). On = VerticalRecoilADS (the Jackhammer kicks 0.3, not 2.0)", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_216, nullptr, nullptr, 's', false },
};
static const Item items_recoil_1[] = {
    { "Recoil:HIP_KICK", 'c', "Shots at the hip kick the view", "Off = no kick at the hip like the game. On = the gun's VerticalRecoil with the crouch, moving and in air modifiers", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_217, nullptr, nullptr, 's', false },
    { "Recoil:HIP_SCALE", 's', "Hip recoil", "1 = the gun's own hip number. Only when the row above is on", "", 0.0f, 3.0f, 0.05f, 1.0f, "%.2f", "x", "", 0.0f, "", nullptr, &row_218, nullptr, nullptr, 's', false },
};
static const Item items_recoil_2[] = {
    { "Recoil:MIN_SCALE", 's', "Least recoil for the fastest guns", "1 = fire rate makes no difference (the game's own). Lower = faster guns kick less, down to this share", "", 0.2f, 1.0f, 0.05f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, &row_219, nullptr, nullptr, 's', false },
    { "Recoil:REF_INTERVAL", 's', "Full recoil up to this fire rate", "0.12 = 500 RPM. Faster automatic guns kick less, by how much faster. Only matters when the next row is under 1", "", 0.06f, 0.2f, 0.005f, 0.12f, "%.3f", "s", "", 0.0f, "", nullptr, &row_220, nullptr, nullptr, 's', false },
};
static const Card cards_recoil[] = {
    { "", "", "", items_recoil_0, (int) std::size(items_recoil_0) },
    { "At the hip", "", "", items_recoil_1, (int) std::size(items_recoil_1) },
    { "By fire rate", "", "", items_recoil_2, (int) std::size(items_recoil_2) },
};
static const Item items_tools_0[] = {
    { "Features:DOOR_BURNING", 'c', "Blowtorch burns door locks", "The torch burns bolts and vault locks", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_221, nullptr, nullptr, 0, false },
    { "Features:TOOL_REFUND", 'c', "Blowtorch lasts three times longer", "Two thirds of each spent charge comes back", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_222, nullptr, nullptr, 0, false },
    { "Features:MINE_DEFUSE", 'c', "Mine defusing", "The defusing board, what a mine gives, and towing the nuclear one. A board already open is finished", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_223, nullptr, nullptr, 0, false },
    { "Features:CLIMB_HEIGHT", 's', "Step height", "1 = the game's. Higher lets you walk up taller steps and ledges without jumping (not the vault). Untested", "", 1.0f, 2.0f, 0.1f, 1.0f, "%.1f", "", "", 0.0f, "", nullptr, &row_224, nullptr, nullptr, 's', false },
};
static const Item items_tools_1[] = {
    { "Effects:BULLET_HOLES", 'c', "Bullet holes in walls and floors", "Concrete, metal, wood, glass and snow. Blood on a bot is the game's own", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_225, nullptr, nullptr, 's', false },
    { "Effects:HOLE_SECONDS", 's', "How long a bullet hole lasts", "Then it fades out", "", 10.0f, 300.0f, 5.0f, 60.0f, "%.0f", "s", "", 0.0f, "", nullptr, &row_226, nullptr, nullptr, 's', false },
    { "Effects:MAX_HOLES", 's', "Most bullet holes at once", "The oldest go first. Lower = better frame rate in long firefights", "", 0.0f, 500.0f, 10.0f, 250.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_227, nullptr, nullptr, 's', false },
    { "Effects:HOLE_SIZE", 's', "Bullet hole size (cm, half width)", "5 = a 10 cm hole", "", 2.0f, 12.0f, 0.5f, 5.0f, "%.1f", "", "", 0.0f, "", nullptr, &row_228, nullptr, nullptr, 's', false },
};
static const Item items_tools_2[] = {
    { "Effects:IMPACT_VOICES", 's', "Impact sounds playing at once", "6 = a shotgun's pellet impacts no longer cut its boom. 0 = the game's own 20 (the boom clips from the second shot at a close wall)", "", 0.0f, 20.0f, 1.0f, 6.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_229, nullptr, nullptr, 's', false },
    { "Features:MG42_SOUND_FIX", 'c', "MG42: one shot sound per bullet", "Looped guns stop playing their burst sound on every bullet. Off until tested: please try it and tell us", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_230, nullptr, nullptr, 's', false },
};
static const Item items_tools_3[] = {
    { "Effects:GATE_TAPS", 'c', "Gate superstition: two taps", "1 = tap Space exactly twice just before the space gate and a gold coin lands in your gift box (once or three times: only a remark). 0 = off", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_231, nullptr, nullptr, 's', false },
    { "Effects:TAP_WINDOW", 's', "Gate taps count this far back", "How long before entering the gate a boost (Shift) press still counts", "", 2.0f, 15.0f, 1.0f, 6.0f, "%.0f", "s", "", 0.0f, "", nullptr, &row_232, nullptr, nullptr, 's', false },
};
static const Card cards_tools[] = {
    { "Tools", "", "", items_tools_0, (int) std::size(items_tools_0) },
    { "Bullet holes", "", "", items_tools_1, (int) std::size(items_tools_1) },
    { "Sounds", "", "", items_tools_2, (int) std::size(items_tools_2) },
    { "Superstition", "", "", items_tools_3, (int) std::size(items_tools_3) },
};
static const Item items_presets_0[] = {
    { "ai-Easy", 'b', "Easy", "Everyone reacts slowly and misses often", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_233, nullptr, nullptr, 0, false },
    { "ai-Normal", 'b', "Normal", "The usual", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_233, nullptr, nullptr, 0, false },
    { "ai-Hard", 'b', "Hard", "Everyone is quicker and shoots better", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_233, nullptr, nullptr, 0, false },
    { "ai-Very Hard", 'b', "Very Hard", "They rarely miss", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_233, nullptr, nullptr, 0, false },
};
static const Item items_presets_1[] = {
    { "mine-name", 't', "Name", "What to call this set", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "mine-save", 'b', "Save as it is now", "Keeps your raid settings under that name", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "mine-load", 'b', "Load", "Puts a saved set back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_234, nullptr, nullptr, 0, false },
    { "mine-delete", 'b', "Delete", "Throws a saved set away", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_presets_2[] = {
    { "resetall", 'b', "Put every PvE setting back", "Every raid, crew and map setting back to the usual", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_235, nullptr, nullptr, 0, false },
};
static const Card cards_presets[] = {
    { "Difficulty", "", "", items_presets_0, (int) std::size(items_presets_0) },
    { "Yours", "", "", items_presets_1, (int) std::size(items_presets_1) },
    { "Start over", "", "", items_presets_2, (int) std::size(items_presets_2) },
};
static const Item items_fight_0[] = {
    { "Your crew:FOLLOW_NEAR", 's', "How close they stay to you", "Lower = right behind you", "", 150.0f, 1000.0f, 10.0f, 350.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_236, nullptr, nullptr, 's', false },
    { "Your crew:LEASH", 's', "How far they'll go from you in a fight", "Past this they stop fighting and come back to you", "", 800.0f, 6000.0f, 100.0f, 2800.0f, "%.0f", "m", "", 0.0f, "", nullptr, &row_237, nullptr, nullptr, 's', false },
};
static const Item items_fight_1[] = {
    { "Your crew:BASE_HP", 's', "Health at crew level 1", "Enemies have 100", "", 100.0f, 600.0f, 10.0f, 200.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_238, nullptr, nullptr, 's', false },
    { "Your crew:HP_PER_LEVEL", 's', "Extra health per crew level", "Added for each level they gain", "", 0.0f, 100.0f, 5.0f, 25.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_239, nullptr, nullptr, 's', false },
};
static const Item items_fight_2[] = {
    { "Your crew:miss.1", 's', "Misses compared to rivals, crew level 1", "1 = the same as a rival. Lower = better than a rival", "", 0.0f, 1.5f, 0.05f, 0.65f, "%.2f", "", "", 0.0f, "", nullptr, &row_240, nullptr, nullptr, 's', false },
    { "Your crew:miss.2", 's', "Misses compared to rivals, crew level 5", "1 = the same as a rival. Lower = better", "", 0.0f, 1.5f, 0.05f, 0.4f, "%.2f", "", "", 0.0f, "", nullptr, &row_241, nullptr, nullptr, 's', false },
    { "Your crew:reaction.1", 's', "Reaction time compared to rivals, crew level 1", "1 = the same as a rival. Lower = better than a rival", "", 0.0f, 1.5f, 0.05f, 0.65f, "%.2f", "", "", 0.0f, "", nullptr, &row_242, nullptr, nullptr, 's', false },
    { "Your crew:reaction.2", 's', "Reaction time compared to rivals, crew level 5", "1 = the same as a rival. Lower = better", "", 0.0f, 1.5f, 0.05f, 0.35f, "%.2f", "", "", 0.0f, "", nullptr, &row_243, nullptr, nullptr, 's', false },
    { "Your crew:spotTime.1", 's', "Time to spot enemies compared to rivals, crew level 1", "1 = the same as a rival. Lower = better than a rival", "", 0.0f, 1.5f, 0.05f, 0.75f, "%.2f", "", "", 0.0f, "", nullptr, &row_244, nullptr, nullptr, 's', false },
    { "Your crew:spotTime.2", 's', "Time to spot enemies compared to rivals, crew level 5", "1 = the same as a rival. Lower = better", "", 0.0f, 1.5f, 0.05f, 0.45f, "%.2f", "", "", 0.0f, "", nullptr, &row_245, nullptr, nullptr, 's', false },
};
static const Card cards_fight[] = {
    { "Beside you", "", "", items_fight_0, (int) std::size(items_fight_0) },
    { "Health", "", "", items_fight_1, (int) std::size(items_fight_1) },
    { "Against a rival", "", "levels", items_fight_2, (int) std::size(items_fight_2) },
};
static const Item items_gunner_0[] = {
    { "Your crew:GUN_SKILL.1", 's', "Gunner's skill at crew level 1", "0 = beginner, 1 = expert", "", 0.0f, 1.0f, 0.01f, 0.2f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_246, nullptr, nullptr, 's', false },
    { "Your crew:GUN_SKILL.2", 's', "Gunner's skill at crew level 5", "0% = beginner, 100% = expert", "", 0.0f, 1.0f, 0.01f, 0.9f, "%.2f", "pct", "", 0.0f, "", nullptr, &row_247, nullptr, nullptr, 's', false },
};
static const Item items_gunner_1[] = {
    { "Your crew:GUN_REACT", 'g', "Gunner's time to start shooting", "On your ship's turrets, at a new target", "", 0.0f, 5.0f, 0.1f, 0.8f, "%.1f", "s", "", 0.0f, "", nullptr, &row_248, &row_249, nullptr, 's', false },
    { "Your crew:GUN_TALENT", 's', "How much gunners differ from each other", "0 = all the same at the same level", "", 0.0f, 1.0f, 0.01f, 0.25f, "%.2f", "", "", 0.0f, "", nullptr, &row_250, nullptr, nullptr, 's', false },
};
static const Item items_gunner_2[] = {
    { "Ship guns:GUNNER_RANGE", 's', "Your gunner's range", "x each turret's normal range. 1 = same as rival gunners", "", 0.5f, 3.0f, 0.05f, 1.75f, "%.2f", "x", "", 0.0f, "", nullptr, &row_251, nullptr, nullptr, 's', false },
    { "Ship guns:GUNNER_ARC", 's', "How far your gunner turns the turrets", "Past this the gunner cannot aim", "", 30.0f, 180.0f, 5.0f, 170.0f, "%.0f", "deg", "", 0.0f, "", nullptr, &row_252, nullptr, nullptr, 's', false },
    { "Ship guns:GUNNER_PITCH_SLACK", 's', "How far above or below your gunner still fires", "Past what the barrels can tilt", "", 0.0f, 75.0f, 1.0f, 45.0f, "%.0f", "deg", "", 0.0f, "", nullptr, &row_253, nullptr, nullptr, 's', false },
};
static const Card cards_gunner[] = {
    { "Skill", "", "levels", items_gunner_0, (int) std::size(items_gunner_0) },
    { "", "", "", items_gunner_1, (int) std::size(items_gunner_1) },
    { "Reach", "", "", items_gunner_2, (int) std::size(items_gunner_2) },
};
static const Item items_ship_0[] = {
    { "Crews:RUSTBUCKET_SPEED", 's', "Top speed", "1 = the game's 1000 cm/s. Very fast ships outrun rival AI and ram hard", "", 0.5f, 3.0f, 0.05f, 1.25f, "%.2f", "x", "", 0.0f, "", nullptr, &row_254, nullptr, nullptr, 's', false },
    { "Crews:RUSTBUCKET_ACCEL", 's', "Acceleration", "1 = the game's", "", 0.5f, 4.0f, 0.1f, 1.5f, "%.1f", "x", "", 0.0f, "", nullptr, &row_255, nullptr, nullptr, 's', false },
};
static const Item items_ship_1[] = {
    { "Crews:BOOST_SPEED", 's', "Boost: top speed", "Hold Shift (Run) at the Rustbucket's helm", "", 1.0f, 4.0f, 0.1f, 1.8f, "%.1f", "x", "", 0.0f, "", nullptr, &row_256, nullptr, nullptr, 's', false },
    { "Crews:BOOST_ACCEL", 's', "Boost: acceleration", "How hard the boost pushes", "", 1.0f, 8.0f, 0.5f, 4.0f, "%.1f", "x", "", 0.0f, "", nullptr, &row_257, nullptr, nullptr, 's', false },
    { "Crews:BOOST_SECONDS", 's', "Boost: how long", "Then it has to rest", "", 1.0f, 15.0f, 1.0f, 4.0f, "%.0f", "s", "", 0.0f, "", nullptr, &row_258, nullptr, nullptr, 's', false },
    { "Crews:BOOST_COOLDOWN", 's', "Boost: wait before the next", "Counted from the end of the boost", "", 0.0f, 60.0f, 1.0f, 12.0f, "%.0f", "s", "", 0.0f, "", nullptr, &row_259, nullptr, nullptr, 's', false },
};
static const Item items_ship_2[] = {
    { "Features:SHIP_REPAIR", 'c', "Blowtorch repairs your ship", "Pipes and ship parts mend under the flame", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_260, nullptr, nullptr, 0, false },
    { "Features:EXTINGUISHER_REPAIR", 'c', "Extinguisher mends the hull at the game's rate", "Off leaves it at about a third", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_261, nullptr, nullptr, 0, false },
};
static const Card cards_ship[] = {
    { "Rustbucket", "", "", items_ship_0, (int) std::size(items_ship_0) },
    { "Boost: hold Shift at the helm", "", "", items_ship_1, (int) std::size(items_ship_1) },
    { "Mending", "", "", items_ship_2, (int) std::size(items_ship_2) },
};
static const Item items_map_0[] = {
    { "Features:MINIMAP", 'c', "Minimap and full map", "Off takes both away. The crew health readout stays", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_262, nullptr, nullptr, 0, false },
    { "maplook", 'm', "Look", "This menu, the mine board and the crew monitors wear it too", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Hull plate|Field chart|Helm scope", nullptr, &row_263, nullptr, nullptr, 0, false },
    { "mapsource", 'm', "Floor plans", "Which drawings the maps use", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "New maps|Ahtu's|Game scans", nullptr, &row_264, nullptr, nullptr, 0, false },
    { "maplight", 'o', "Light beside the job you follow", "The lamp beside the job you follow, on the mine board", "n:hull", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Neon tube|Cold cathode|Caged lamp|Alarm beacon", nullptr, &row_265, nullptr, nullptr, 0, false },
    { "mapsolid", 's', "How solid the map is", "Lower is more see-through", "", 30.0f, 100.0f, 5.0f, 100.0f, "%.0f%%", "", "", 0.0f, "", nullptr, &row_266, nullptr, nullptr, 0, false },
};
static const Item items_map_1[] = {
    { "mapsize", 's', "Small map size", "How large the small map is", "", 60.0f, 160.0f, 5.0f, 100.0f, "%.0f%%", "", "", 0.0f, "", nullptr, &row_267, nullptr, nullptr, 0, false },
    { "mapminimal", 'c', "Minimal small map", "No frame: the plan, the way, and your tasks as words", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_268, nullptr, nullptr, 0, false },
};
static const Card cards_map[] = {
    { "Both", "", "", items_map_0, (int) std::size(items_map_0) },
    { "Small map", "", "", items_map_1, (int) std::size(items_map_1) },
};
static const Item items_marks_0[] = {
    { "Features:MAP_TASKS", 'c', "Task list and route", "The next step of your contracts and the way to it", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_269, nullptr, nullptr, 0, false },
    { "Features:MAP_KILLS", 'c', "Where your kills fell", "A mark where each one fell", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_270, nullptr, nullptr, 0, false },
    { "Features:MAP_DROPS", 'c', "Where you dropped things", "A mark on things you left", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_271, nullptr, nullptr, 0, false },
    { "Features:MAP_DOORS", 'c', "Locked doors", "A lock on doors that need a key card, a blowtorch or a hack, gone once open", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_272, nullptr, nullptr, 0, false },
    { "Features:MAP_CREW", 'c', "Your crewmates", "Shows them on the small map", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_273, nullptr, nullptr, 0, false },
};
static const Item items_marks_1[] = {
    { "layer-rooms", 'c', "Rooms", "Names of the rooms", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_274, nullptr, nullptr, 0, false },
    { "layer-exits", 'c', "Ways out", "Where you can leave", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_275, nullptr, nullptr, 0, false },
    { "layer-vaults", 'c', "Vaults, depots", "Vaults and depots", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_276, nullptr, nullptr, 0, false },
    { "layer-tasks", 'c', "Task spots", "Where your contracts want you", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_277, nullptr, nullptr, 0, false },
    { "layer-doors", 'c', "Doors", "Doors and what opens them", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_278, nullptr, nullptr, 0, false },
    { "layer-valuables", 'c', "Valuables", "Places worth a look", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_279, nullptr, nullptr, 0, false },
    { "layer-containers", 'c', "Containers", "Boxes and lockers", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_280, nullptr, nullptr, 0, false },
    { "layer-bodies", 'c', "Bodies", "Bodies that can be searched", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_281, nullptr, nullptr, 0, false },
    { "layer-gear", 'c', "Machines", "Machines you can use", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_282, nullptr, nullptr, 0, false },
    { "layer-spawns", 'c', "Breach spawns", "Where boarders break in", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_283, nullptr, nullptr, 0, false },
    { "layer-unsure", 'c', "Unsure spots", "Spots we are not sure of yet", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_284, nullptr, nullptr, 0, false },
    { "layer-grid", 'c', "Grid", "Lines to tell places by", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_285, nullptr, nullptr, 0, false },
    { "layer-way", 'c', "Way to task", "The way to the task you follow", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_286, nullptr, nullptr, 0, false },
    { "layer-crew", 'c', "Crew", "Your crewmates", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_287, nullptr, nullptr, 0, false },
    { "layer-kills", 'c', "Kills, drops", "Your kills, and things you dropped", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_288, nullptr, nullptr, 0, false },
};
static const Card cards_marks[] = {
    { "Small map", "", "", items_marks_0, (int) std::size(items_marks_0) },
    { "Full map", "", "", items_marks_1, (int) std::size(items_marks_1) },
};
static const Item items_monitors_0[] = {
    { "Features:CREW_HUD", 'c', "Crew health readout in raids", "A heart monitor with name and health for each crewmate, under the small map", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_289, nullptr, nullptr, 0, false },
    { "crewsize", 's', "Size", "How large the monitors are", "", 60.0f, 160.0f, 5.0f, 100.0f, "%.0f%%", "", "", 0.0f, "", nullptr, &row_290, nullptr, nullptr, 0, false },
    { "crewsolid", 's', "How solid they are", "Lower is more see-through", "", 30.0f, 100.0f, 5.0f, 100.0f, "%.0f%%", "", "", 0.0f, "", nullptr, &row_291, nullptr, nullptr, 0, false },
    { "crewminimal", 'c', "Minimal crew health", "A name and a heart trace, no plate", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_292, nullptr, nullptr, 0, false },
};
static const Card cards_monitors[] = {
    { "", "", "", items_monitors_0, (int) std::size(items_monitors_0) },
};
static const Item items_words_0[] = {
    { "Features:HINTS", 'c', "First-time hints", "A short line on screen the first time you reach the lobby, a raid, the helm, a mine or hire crew; each once per save", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_293, nullptr, nullptr, 's', false },
    { "Features:LORE_ARRIVAL", 'c', "Lore line when you reach a place", "Shown on the minimap for a few seconds", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_294, nullptr, nullptr, 0, false },
    { "Features:LORE_LOADING", 'c', "Lore line on the loading screen", "A line about the place while it loads", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_295, nullptr, nullptr, 's', false },
    { "Features:DEATH_SCREEN", 'c', "Death screen: who killed you", "After a death: who shot you, with what, from how far", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_296, nullptr, nullptr, 's', false },
    { "Features:END_SCREEN", 'c', "Raid facts on the game's end screen", "Death details and the raid summary go on the game's own results screen; the mod's panels only show if it can't be found", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_297, nullptr, nullptr, 's', false },
};
static const Card cards_words[] = {
    { "", "", "", items_words_0, (int) std::size(items_words_0) },
};
static const Item items_lobby_0[] = {
    { "Features:RAID_SUMMARY", 'c', "Raid summary in the lobby", "After a raid: kills, crew, contract events", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_298, nullptr, nullptr, 's', false },
    { "Features:BRIEFINGS", 'c', "Handler briefings on contracts", "A line in the handler's voice under a contract in the lobby", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_299, nullptr, nullptr, 's', false },
};
static const Item items_lobby_1[] = {
    { "Features:STASH_TOOLS", 'c', "Stash tools", "SORT, search, SELL SHOWN and the K and J keys. Restart the game to remove buttons already shown", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_300, nullptr, nullptr, 's', false },
    { "Features:SORT_FADE", 'c', "Stash SORT: black screen while sorting", "Hides the items jumping around while the stash sorts; gone after 8 s at most", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_301, nullptr, nullptr, 's', false },
};
static const Card cards_lobby[] = {
    { "", "", "", items_lobby_0, (int) std::size(items_lobby_0) },
    { "Stash", "", "", items_lobby_1, (int) std::size(items_lobby_1) },
};
static const Item items_menu_0[] = {
    { "10476", 'k', "Menu", "Opens and closes this menu", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::ShortcutKey>::cfg, 0, false },
    { "10477", 'k', "FPS Overlay", "Shows or hides the frame rate", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsShortcutKey>::cfg, 0, false },
    { "10478", 'k', "FPS Overlay Cycle", "Steps through the kinds of display", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FpsCycleShortcutKey>::cfg, 0, false },
    { "10479", 'k', "Frame Generation", "Switches frame generation on and off", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::FGShortcutKey>::cfg, 0, false },
};
static const Item items_menu_1[] = {
    { "10518", 'o', "Menu Scale", "How large this menu is", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Auto (1.0)|0.5|0.6|0.7|0.8|0.9|1.0|1.1|1.2|1.3|1.4|1.5|1.6|1.7|1.8|1.9|2.0", nullptr, nullptr, nullptr, &Of<&Config::MenuScale>::cfg, 0, false },
};
static const Item items_menu_2[] = {
    { "9237", 'o', "Theme", "OptiScaler's own look, used by its messages and its frame rate display", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Dark|Light|Modern", values_8, nullptr, nullptr, &Of<&Config::Theme>::cfg, 0, false },
    { "9330", 's', "Background Alpha", "How solid it is", "", 0.0f, 1.0f, 0.001f, 0.93f, "%.3f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MenuBGColorA>::cfg, 0, false },
    { "9286", 'w', "Accent Colour", "Ready colours", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9314", 'w', "Background Colour", "Ready colours", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9292", 'C', "Custom Accent Color", "Any colour", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9319", 'C', "Custom BG Colour", "Any colour", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9337", 's', "Corner Rounding", "Round corners", "", 0.0f, 16.0f, 1.0f, 0.0f, "%.0f px", "", "Square", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MenuRounding>::cfg, 0, false },
    { "9345", 'c', "Background Blur", "Blurs the game behind it", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MenuBlur>::cfg, 0, false },
    { "9351", 's', "Blur Strength", "How much", "", 0.0f, 4.0f, 0.01f, 1.0f, "%.2f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::MenuBlurStrength>::cfg, 0, false },
    { "9302", 'b', "Reset Accent Color", "Puts the colour back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "9359", 'b', "Reset BG Colour", "Puts the colour back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_menu[] = {
    { "Keys", "", "", items_menu_0, (int) std::size(items_menu_0) },
    { "Size", "", "", items_menu_1, (int) std::size(items_menu_1) },
    { "Theme and color", "", "", items_menu_2, (int) std::size(items_menu_2) },
};
static const Item items_custom_0[] = {
    { "11081", 'c', "Show Custom tab", "Adds a page of your own under Advanced", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::CustomTabEnabled>::cfg, 0, false },
    { "11146", 'b', "Reset Custom Tab", "Empties your page", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11070", 'b', "Customise this tab", "Pick the boxes on it, below", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_custom_1[] = {
    { "11125", 'c', "Upscaling: Upscalers", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-2", 'c', "Upscaling: Sharpness", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-3", 'c', "Upscaling: Upscale Ratio Override", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-4", 'c', "Upscaling: Output Scaling", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-5", 'c', "Upscaling: Per shader GPU times", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-6", 'c', "Upscaling: Magnifier", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-7", 'c', "Frame Gen: Frame Generation", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-8", 'c', "Frame Gen: FSR FG Settings", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-9", 'c', "Frame Gen: XeFG Settings", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-10", 'c', "Frame Gen: DLSSG Settings", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-11", 'c', "Frame Gen: Flip Meter Settings", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-12", 'c', "Frame Gen: Reprojection Settings", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-13", 'c', "Frame Gen: OptiFG Settings", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-14", 'c', "Frame Gen: Nvngx FG replacement", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-15", 'c', "Latency: Framerate", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-16", 'c', "Latency: Low Latency", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-17", 'c', "Latency: V-Sync", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-18", 'c', "Textures: Mipmap Bias", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-19", 'c', "Textures: Anisotropic Filtering", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-20", 'c', "Compatibility: Init Flags", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-21", 'c', "Compatibility: FSR Common Settings", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-22", 'c', "Compatibility: Upscaler Inputs", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-23", 'c', "Compatibility: Spoofing", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-24", 'c', "Compatibility: Startup", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-25", 'c', "Compatibility: Shaders", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-26", 'c', "Compatibility: Resource Barriers", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-27", 'c', "Compatibility: Root Signatures", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-28", 'c', "Menu: Menu Scale", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-29", 'c', "Menu: Theme and Color", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-30", 'c', "Menu: FPS Overlay", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-31", 'c', "Menu: Keybinds", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-32", 'c', "Quirks / ASI: Active Quirks", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-33", 'c', "Quirks / ASI: Loaded ASI Plugins", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-34", 'c', "Status: System", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-35", 'c', "Status: Detected", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-36", 'c', "Status: Hooks", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-37", 'c', "Status: Init Flags (active)", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11125-38", 'c', "Status: Logging", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_custom[] = {
    { "Custom tab", "", "", items_custom_0, (int) std::size(items_custom_0) },
    { "Boxes to show", "n:customtab", "", items_custom_1, (int) std::size(items_custom_1) },
};
static const Item items_status_0[] = {
    { "9184", 'c', "To File", "Writes OptiScaler.log beside the game", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::LogToFile>::cfg, 0, false },
    { "9191", 'c', "To Console", "Opens a window with the log", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::LogToConsole>::cfg, 0, false },
    { "9198", 'c', "Single File", "One file, not one for each start", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, &Of<&Config::LogSingleFile>::cfg, 0, false },
    { "9207", 'o', "Log Level", "How much is written. Trace slows the game", "", 0.0f, 1.0f, 1.0f, 2.0f, "%.0f", "", "", 0.0f, "Trace|Debug|Information|Warning|Error", values_24, nullptr, nullptr, &Of<&Config::LogLevel>::cfg, 0, false },
};
static const Item items_status_1[] = {
    { "10720", 'p', "GPU", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10721", 'p', "Game", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10760", 'p', "API", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10764", 'p', "Swapchain", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10765", 'p', "Input", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10769", 'p', "Upscaler", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10771", 'p', "Render", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10772", 'p', "Output", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10774", 'p', "Display", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10776", 'p', "Frames", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10780", 'p', "Instances", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10795", 'p', "FG Input", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10801", 'p', "FG Output", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10805", 'p', "FG Nvngx", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10806", 'p', "Ratio override", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10807", 'p', "Mipmap bias", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10810", 'p', "Anisotropy", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_status_2[] = {
    { "10603", 'f', "nvngx.dll", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10604", 'f', "nvngx_dlss", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10605", 'f', "nvngx_dlssd", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10606", 'f', "nvngx replacement", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10607", 'f', "libxess", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10608", 'f', "FSR hooks", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10609", 'f', "FFX 3.1", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10610", 'f', "FFX SR", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10611", 'f', "FFX FG", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10612", 'f', "FFX Vk", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10613", 'f', "FFX Vk SR", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10614", 'f', "FFX Vk FG", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10615", 'f', "OptiPatcher", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10616", 'f', "Linux", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10617", 'f', "DLSS capable GPU", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10618", 'f', "FSR4 capable GPU", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_status_3[] = {
    { "10828", 'f', "DXGI spoofing", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10829", 'f', "VLK spoofing", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10830", 'f', "VLK ext. spoofing", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10831", 'f', "Ntdll hooks", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10832", 'f', "Disable overlays", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10833", 'f', "ASI plugins", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10834", 'f', "Precomp. shaders", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10835", 'f', "Extended limits", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10836", 'f', "DRS min override", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10837", 'f', "DRS max override", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10838", 'f', "Compute root sig.", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10839", 'f', "Graphic root sig.", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_status_4[] = {
    { "10875", 'f', "Auto exposure", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10876", 'f', "Depth inverted", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10877", 'f', "HDR", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10878", 'f', "Display res. MV", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10879", 'f', "Jitter cancel.", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10880", 'f', "Dynamic res.", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10881", 'f', "Output scaling", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10882", 'f', "Sharp. override", "", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "10883", 'f', "V-Sync override", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_status_5[] = {
    { "11641", 'p', "Upscaler #1, 2560x1440", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "11663", 'p', "Extra shaders", "", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Card cards_status[] = {
    { "Logging", "", "", items_status_0, (int) std::size(items_status_0) },
    { "System", "", "", items_status_1, (int) std::size(items_status_1) },
    { "Detected", "", "", items_status_2, (int) std::size(items_status_2) },
    { "Hooks", "", "", items_status_3, (int) std::size(items_status_3) },
    { "Init flags in use", "", "", items_status_4, (int) std::size(items_status_4) },
    { "GPU time per shader", "", "", items_status_5, (int) std::size(items_status_5) },
};
static const Item items_debug_0[] = {
    { "f9-god", 'c', "God mode", "You can't be hurt or tired. Stays on until you turn it off", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-bottomless", 'c', "Bottomless mags", "Guns never run dry", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-noclip", 'c', "No collision", "Walk through walls and fly. Off at every map change", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-body", 'm', "Your body", "Also a launcher setting", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Man|Woman", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-unstuck", 'b', "Unstuck", "Back to where you last stood, or the nearest floor", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-outfit", 'b', "Wear the next hidden outfit", "Looks the game doesn't list. Appearance changes you back", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_debug_1[] = {
    { "f9-givegun", 'o', "Gun", "Loaded, into a free gun slot", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "STG44|Mat 49|MP40|Sten|Thompson|Carl Gustav m/45|PPSh|Uzi|MAC-10|Klobb|Grease Gun|Sterling|Reising|BAR|Johnson|SVT-40|M1 Carbine Para|MAS 44|De Lisle|EM-2|FAL|M16|Stoner|Daewoo K1|Krasa|AC14|SVU|MG42|Bren|DP-28|Liberator|Trench gun|Sawed-off|Double barrel|Jackhammer|LPO flamethrower|China Lake|Blowtorch|Terminator|Heavy Liberator|Heavy MG42|Heavy Thompson|Thompson Special|APS|Custom Mat 49|M712 Special|Sterling Special|Sterling (short)|Viper Mk1|Mini Thumper|M1911 G|Luger P08|M1911|M712|Webley|Welrod|SPP-1|Obrez|Flare gun", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-giveammo", 'o', "Ammo", "A full stack, into a free pocket cell", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "9mm, 60|.45 ACP, 60|7.62mm, 60|5.56mm, 60|.30-06, 60|7.62x54R, 60|.32, 60|10mm, 60|12 gauge, 20|40mm, 3|Flares, 5|Flame fuel, 100|Darts, 40", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-gun", 'b', "Give me a soldier's gun", "With ammo", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_debug_2[] = {
    { "f9-soldier", 'o', "Spawn", "Appears 15 m in front of you", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "Soldier|Guard|Military", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-freeze", 'c', "Freeze AI", "Every soldier stops moving and shooting; your crew doesn't", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-attack", 'b', "Send a rival crew at me", "The nearest crew attacks your ship", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_debug_3[] = {
    { "f9-extract", 'b', "Extract now", "Leave with everything you carry. Closes the menu", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-gates", 'b', "Open the gates now", "No waiting for the escape gates", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-quickdeploy", 'b', "Quick deploy", "Leave your ship for the nearest station. Closes the menu", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-testraid", 'b', "Start a test raid", "A land raid without your stash gear. Closes the menu", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-zthskip", 'b', "Skip Zero to Hero step", "Completes the chapter step the game's way", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_debug_4[] = {
    { "f9-dump", 'b', "Save one frame's working pictures", "What went into the upscaler and what came out, in the bridge folder", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_302, nullptr, nullptr, 0, false },
    { "f9-again", 'b', "Try the upscaler again", "After a start that died the mod leaves it off. Counts from the next start", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_303, nullptr, nullptr, 's', false },
    { "f9-bulletholes", 'c', "Bullet holes", "The same as under Raid, Advanced, Tools and effects", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_225, nullptr, nullptr, 's', false },
};
static const Item items_debug_5[] = {
    { "Features:FRAME_LOG", 'c', "Frame times in the log", "Helps us find stutter: please leave it on if you report one", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_304, nullptr, nullptr, 's', false },
    { "f9-profile", 'c', "Time each part of the mod", "Every 10 s into bridge/profile.txt. Costs a little speed", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "f9-rate", 'p', "The mod's frame rate log", "Always on", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
};
static const Item items_debug_6[] = {
    { "f9-keys", 'b', "Key list", "The mod's keys on screen. Closes the menu", "", 0.0f, 1.0f, 1.0f, 0.0f, "%.0f", "", "", 0.0f, "", nullptr, nullptr, nullptr, nullptr, 0, false },
    { "Features:DEBUG_MENU", 'c', "F9 opens this page", "Off takes the Debug tab away too", "", 0.0f, 1.0f, 1.0f, 1.0f, "%.0f", "", "", 0.0f, "", nullptr, &row_305, nullptr, nullptr, 's', false },
};
static const Card kDebugCards[] = {
    { "You", "", "", items_debug_0, (int) std::size(items_debug_0) },
    { "Guns and ammo", "", "", items_debug_1, (int) std::size(items_debug_1) },
    { "Enemies", "", "", items_debug_2, (int) std::size(items_debug_2) },
    { "The raid", "", "", items_debug_3, (int) std::size(items_debug_3) },
    { "Finding faults in the picture", "", "", items_debug_4, (int) std::size(items_debug_4) },
    { "Finding stutter", "", "", items_debug_5, (int) std::size(items_debug_5) },
    { "Help", "", "", items_debug_6, (int) std::size(items_debug_6) },
};

static const Page kPages[] = {
    { "picture", "upscaler", "Upscaler", "Picture", "What enlarges the picture, and how it is tuned.", cards_upscaler, (int) std::size(cards_upscaler) },
    { "picture", "dlss", "DLSS", "Picture", "NVIDIA's models. All of this needs an RTX card.", cards_dlss, (int) std::size(cards_dlss) },
    { "picture", "sharp", "Sharpness", "Picture", "One sharpener is enough. If two are on, they add up.", cards_sharp, (int) std::size(cards_sharp) },
    { "picture", "size", "Size and scaling", "Picture", "The exact size the game draws. Quality under Everyday is enough for most people.", cards_size, (int) std::size(cards_size) },
    { "picture", "textures", "Textures", "Picture", "How sharp or calm surfaces are. Counts from the next start or a new size.", cards_textures, (int) std::size(cards_textures) },
    { "picture", "view", "View", "Picture", "What you see and how it moves.", cards_view, (int) std::size(cards_view) },
    { "picture", "magnifier", "Magnifier", "Picture", "A magnifying glass, to compare settings closely.", cards_magnifier, (int) std::size(cards_magnifier) },
    { "picture", "fixes", "Picture fixes", "Game fixes", "Only if the picture looks wrong. Marauders needs none of these today.", cards_fixes, (int) std::size(cards_fixes) },
    { "picture", "inputs", "Inputs and hooks", "Game fixes", "How OptiScaler gets into the game. Counts from the next start.", cards_inputs, (int) std::size(cards_inputs) },
    { "picture", "barriers", "Barriers, root sig.", "Game fixes", "For fault finding with an OptiScaler developer. Leave on AUTO.", cards_barriers, (int) std::size(cards_barriers) },
    { "rate", "rate", "Frame rate, V-Sync", "Frames", "How many frames, and when they are shown.", cards_rate, (int) std::size(cards_rate) },
    { "rate", "latency", "Low latency", "Frames", "The delay between your mouse and the screen.", cards_latency, (int) std::size(cards_latency) },
    { "rate", "fg", "Frame generation", "Frames", "Puts made frames between the drawn ones. DirectX 12 only.", cards_fg, (int) std::size(cards_fg) },
    { "rate", "optifg", "OptiFG", "Frames", "How the HUD is kept out of the made frames.", cards_optifg, (int) std::size(cards_optifg) },
    { "rate", "fsrfg", "FSR", "Makers", "Settings of FSR as the maker.", cards_fsrfg, (int) std::size(cards_fsrfg) },
    { "rate", "xefg", "XeFG", "Makers", "Settings of XeFG as the maker.", cards_xefg, (int) std::size(cards_xefg) },
    { "rate", "dlssg", "DLSS, Flip Meter", "Makers", "Settings of DLSS as the maker, and of the Flip Meter.", cards_dlssg, (int) std::size(cards_dlssg) },
    { "rate", "reproj", "Reprojection", "Makers", "Moves the last picture with your mouse. Still being made by OptiScaler.", cards_reproj, (int) std::size(cards_reproj) },
    { "rate", "overlay", "Frame rate display", "On your screen", "What it shows and where.", cards_overlay, (int) std::size(cards_overlay) },
    { "rate", "look", "Its look", "On your screen", "Letters, colours and ready-made looks.", cards_look, (int) std::size(cards_look) },
    { "raid", "rules", "Rules", "The raid", "How the next raid is played.", cards_rules, (int) std::size(cards_rules) },
    { "raid", "many", "How many", "The raid", "Lower numbers also give a better frame rate.", cards_many, (int) std::size(cards_many) },
    { "raid", "loot", "Loot, gear, traders", "The raid", "What lies around, what people carry, what is for sale.", cards_loot, (int) std::size(cards_loot) },
    { "raid", "kinds", "Side by side", "Enemies", "The four kinds of enemy, one column each.", cards_kinds, (int) std::size(cards_kinds) },
    { "raid", "people", "Personalities", "Enemies", "Each enemy has one of eight characters.", cards_people, (int) std::size(cards_people) },
    { "raid", "aim", "Aim", "Enemies", "Counts for every enemy, on top of Side by side.", cards_aim, (int) std::size(cards_aim) },
    { "raid", "moving", "Moving", "Enemies", "How they move in a fight and between fights.", cards_moving, (int) std::size(cards_moving) },
    { "raid", "cover", "Cover", "Enemies", "When they hide, where, and what they do there.", cards_cover, (int) std::size(cards_cover) },
    { "raid", "senses", "Senses", "Enemies", "What they notice, and what they do about it.", cards_senses, (int) std::size(cards_senses) },
    { "raid", "ships", "Rival ships", "In space", "What rival crews fly and how they behave.", cards_ships, (int) std::size(cards_ships) },
    { "raid", "guns", "Ship guns", "In space", "Rival gunners. Your own gunner is under Crew.", cards_guns, (int) std::size(cards_guns) },
    { "raid", "recoil", "Recoil", "You", "How your guns kick.", cards_recoil, (int) std::size(cards_recoil) },
    { "raid", "tools", "Tools and effects", "You", "What your tools do, and what shots leave behind.", cards_tools, (int) std::size(cards_tools) },
    { "raid", "presets", "Saved sets", "Your sets", "Keep your raid settings under a name, or start over.", cards_presets, (int) std::size(cards_presets) },
    { "crew", "fight", "How they fight", "Your crew", "How your crewmates behave and how good they are.", cards_fight, (int) std::size(cards_fight) },
    { "crew", "gunner", "Your gunner", "Your crew", "The one who works your turrets.", cards_gunner, (int) std::size(cards_gunner) },
    { "crew", "ship", "Your ship", "Your ship", "The Rustbucket you fly.", cards_ship, (int) std::size(cards_ship) },
    { "map", "map", "Map", "Map", "The small map and the full one.", cards_map, (int) std::size(cards_map) },
    { "map", "marks", "Marks and layers", "Map", "What is drawn on the maps.", cards_marks, (int) std::size(cards_marks) },
    { "map", "monitors", "Crew monitors", "On your screen", "The heart monitors under the small map.", cards_monitors, (int) std::size(cards_monitors) },
    { "map", "words", "Words in a raid", "On your screen", "Lines and screens our mod adds. The game has none of these itself.", cards_words, (int) std::size(cards_words) },
    { "map", "lobby", "Lobby", "On your screen", "What our mod adds in the lobby.", cards_lobby, (int) std::size(cards_lobby) },
    { "menu", "menu", "Keys, colours", "Menu", "The keys, and the look OptiScaler uses for its messages and frame rate display.", cards_menu, (int) std::size(cards_menu) },
    { "menu", "custom", "A page of your own", "Menu", "Boxes you use often, together on one page.", cards_custom, (int) std::size(cards_custom) },
    { "menu", "status", "Status and log", "OptiScaler", "What OptiScaler found and what it is doing.", cards_status, (int) std::size(cards_status) },
};

static const PresetValue difficulty_0[] = {
    { "Aim:AIM_HOLD_FIRE", 0.3f },
    { "Aim:AIM_MOVING", 1.6f },
    { "Aim:AIM_SETTLE_PENALTY", 2.2f },
    { "Aim:AIM_SETTLE_SECONDS", 3.5f },
    { "Aim:AIM_TARGET_MOVING", 1.45f },
    { "Aim:AIM_UNDER_FIRE", 1.4f },
    { "Bosses:dispersion", 1.4f },
    { "Bosses:hearing", 0.75f },
    { "Bosses:miss", 0.6f },
    { "Bosses:reaction.1", 0.4f },
    { "Bosses:reaction.2", 0.8f },
    { "Bosses:sight", 11300.0f },
    { "Bosses:spotTime", 1.7f },
    { "Guards:dispersion", 1.75f },
    { "Guards:hearing", 0.6f },
    { "Guards:miss", 0.75f },
    { "Guards:reaction.1", 0.65f },
    { "Guards:reaction.2", 1.2f },
    { "Guards:sight", 9000.0f },
    { "Guards:spotTime", 2.05f },
    { "Rivals:dispersion", 1.4f },
    { "Rivals:hearing", 0.75f },
    { "Rivals:miss", 0.52f },
    { "Rivals:reaction.1", 0.25f },
    { "Rivals:reaction.2", 0.55f },
    { "Rivals:sight", 11300.0f },
    { "Rivals:spotTime", 1.5f },
    { "Soldiers:dispersion", 2.1f },
    { "Soldiers:hearing", 0.5f },
    { "Soldiers:miss", 0.9f },
    { "Soldiers:reaction.1", 0.95f },
    { "Soldiers:reaction.2", 1.75f },
    { "Soldiers:sight", 8400.0f },
    { "Soldiers:spotTime", 2.4f },
    { nullptr, 0.0f }
};
static const PresetValue difficulty_1[] = {
    { nullptr, 0.0f }
};
static const PresetValue difficulty_2[] = {
    { "Aim:AIM_MISS_MAX", 0.8f },
    { "Aim:AIM_MOVING", 1.1f },
    { "Aim:AIM_SETTLE_PENALTY", 1.25f },
    { "Aim:AIM_SETTLE_SECONDS", 1.0f },
    { "Aim:AIM_UNDER_FIRE", 1.15f },
    { "Bosses:dispersion", 0.8f },
    { "Bosses:hearing", 1.15f },
    { "Bosses:miss", 0.3f },
    { "Bosses:reaction.1", 0.15f },
    { "Bosses:reaction.2", 0.35f },
    { "Bosses:sight", 17300.0f },
    { "Bosses:spotTime", 0.9f },
    { "Guards:dispersion", 1.0f },
    { "Guards:hearing", 0.92f },
    { "Guards:miss", 0.38f },
    { "Guards:reaction.1", 0.3f },
    { "Guards:reaction.2", 0.5f },
    { "Guards:sight", 13800.0f },
    { "Guards:spotTime", 1.1f },
    { "Rivals:dispersion", 0.8f },
    { "Rivals:hearing", 1.15f },
    { "Rivals:miss", 0.26f },
    { "Rivals:reaction.1", 0.1f },
    { "Rivals:reaction.2", 0.25f },
    { "Rivals:sight", 17300.0f },
    { "Rivals:spotTime", 0.8f },
    { "Soldiers:dispersion", 1.2f },
    { "Soldiers:hearing", 0.76f },
    { "Soldiers:miss", 0.45f },
    { "Soldiers:reaction.1", 0.4f },
    { "Soldiers:reaction.2", 0.75f },
    { "Soldiers:sight", 12900.0f },
    { "Soldiers:spotTime", 1.3f },
    { nullptr, 0.0f }
};
static const PresetValue difficulty_3[] = {
    { "Aim:AIM_MISS_MAX", 0.6f },
    { "Aim:AIM_MOVING", 1.05f },
    { "Aim:AIM_SETTLE_PENALTY", 1.1f },
    { "Aim:AIM_SETTLE_SECONDS", 0.6f },
    { "Aim:AIM_TARGET_MOVING", 1.0f },
    { "Aim:AIM_UNDER_FIRE", 1.05f },
    { "Bosses:dispersion", 0.6f },
    { "Bosses:hearing", 1.3f },
    { "Bosses:miss", 0.22f },
    { "Bosses:reaction.1", 0.1f },
    { "Bosses:reaction.2", 0.25f },
    { "Bosses:sight", 19500.0f },
    { "Bosses:spotTime", 0.7f },
    { "Guards:dispersion", 0.75f },
    { "Guards:hearing", 1.04f },
    { "Guards:miss", 0.28f },
    { "Guards:reaction.1", 0.2f },
    { "Guards:reaction.2", 0.35f },
    { "Guards:sight", 15600.0f },
    { "Guards:spotTime", 0.8f },
    { "Rivals:dispersion", 0.6f },
    { "Rivals:hearing", 1.3f },
    { "Rivals:miss", 0.19f },
    { "Rivals:reaction.1", 0.05f },
    { "Rivals:reaction.2", 0.15f },
    { "Rivals:sight", 19500.0f },
    { "Rivals:spotTime", 0.6f },
    { "Soldiers:dispersion", 0.9f },
    { "Soldiers:hearing", 0.86f },
    { "Soldiers:miss", 0.33f },
    { "Soldiers:reaction.1", 0.25f },
    { "Soldiers:reaction.2", 0.5f },
    { "Soldiers:sight", 14600.0f },
    { "Soldiers:spotTime", 0.95f },
    { nullptr, 0.0f }
};
static const Difficulty kDifficulties[] = {
    { "Easy", difficulty_0 },
    { "Normal", difficulty_1 },
    { "Hard", difficulty_2 },
    { "Very Hard", difficulty_3 },
};
