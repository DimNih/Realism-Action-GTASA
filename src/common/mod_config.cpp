#include "mod_config.h"

#include <mod/amlmod.h>
#include <mod/logger.h>

#include <sys/stat.h>
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <ctime>
#include <string>

namespace ModConfig {
namespace {

VehicleLightConfig g_vehicleLight;
DynamicLightConfig g_dynamicLight;
ComplexShadowConfig g_complexShadow;
SunShadowConfig g_sunShadow;
BloodStainConfig g_bloodStain;
HelmetConfig g_helmet;
NpcRescueConfig g_npcRescue;
CrashResponseConfig g_crashResponse;
RainUmbrellaConfig g_rainUmbrella;
TruckAirBrakeConfig g_truckAirBrake;
BeachLifeConfig g_beachLife;
CameraGarageConfig g_cameraGarage;

long long g_lastReloadUs = -10000000LL;
bool g_initialized = false;

long long NowMicros() {
    timespec ts{};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<long long>(ts.tv_sec) * 1000000LL + ts.tv_nsec / 1000LL;
}

template <typename T>
T Clamp(T v, T lo, T hi) {
    return std::max(lo, std::min(hi, v));
}

int ToInt(float v) {
    return static_cast<int>(v + (v >= 0.0f ? 0.5f : -0.5f));
}

bool ToBool(float v) {
    return v > 0.5f;
}

std::string BaseConfigDir() {
    const char* base = aml ? aml->GetAndroidDataPath() : nullptr;
    if (!base || !base[0]) return {};
    return std::string(base) + "/BetaRealismAction";
}

void EnsureDir(const std::string& dir) {
    if (dir.empty()) return;
    if (mkdir(dir.c_str(), 0775) != 0 && errno != EEXIST) {
        // Ignore non-fatal directory creation failures on read-only paths.
    }
}

template <typename Handler>
bool ParseIniFile(const std::string& path, Handler&& onKey) {
    FILE* file = std::fopen(path.c_str(), "r");
    if (!file) return false;
    char line[256];
    while (std::fgets(line, sizeof(line), file)) {
        // Skip comments and blank lines
        const char* p = line;
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0' || *p == '\n' || *p == '\r' || *p == ';' || *p == '#' || *p == '[') continue;

        char key[64]{};
        float value = 0.0f;
        if (std::sscanf(p, " %63[A-Za-z0-9_] = %f", key, &value) != 2) continue;
        std::string k(key);
        for (char& ch : k) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        onKey(k, value);
    }
    std::fclose(file);
    return true;
}

bool FileExists(const std::string& path) {
    FILE* f = std::fopen(path.c_str(), "r");
    if (!f) return false;
    std::fclose(f);
    return true;
}

void WriteDefaultVehicleLight(const std::string& path, const VehicleLightConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - VehicleLight Config\n"
        "enabled=%d\n"
        "intensity=%.2f\n"
        "range=%.1f\n"
        "bloom=%.2f\n"
        "white=%.2f\n"
        "bounce=%.2f\n"
        "volumetric=%.2f\n"
        "albedo=%d\n"
        "shadow=%d\n"
        "rear=%d\n"
        "debug=%d\n",
        c.enabled ? 1 : 0, c.intensity, c.range, c.bloom, c.white, c.bounce,
        c.volumetric, c.albedo, c.shadow, c.rear, c.debug);
    std::fclose(f);
}

void WriteDefaultDynamicLight(const std::string& path, const DynamicLightConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - DynamicLight (World Lights) Config\n"
        "enabled=%d\n"
        "world=%.2f\n"
        "capture_distance=%.1f\n"
        "max_lights=%d\n",
        c.enabled ? 1 : 0, c.world, c.captureDistance, c.maxLights);
    std::fclose(f);
}

void WriteDefaultComplexShadow(const std::string& path, const ComplexShadowConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - ComplexShadow (Ground Decal) Config\n"
        "enabled=%d\n"
        "strength=%.2f\n"
        "range=%.1f\n"
        "dff=%d\n"
        "vehicles=%d\n"
        "peds=%d\n"
        "orient=%d\n",
        c.enabled ? 1 : 0, c.strength, c.range, c.dff ? 1 : 0,
        c.vehicles ? 1 : 0, c.peds ? 1 : 0, c.orient);
    std::fclose(f);
}

void WriteDefaultSunShadow(const std::string& path, const SunShadowConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - SunShadow (Shader Depth Shadow) Config\n"
        "enabled=%d\n"
        "strength=%.2f\n"
        "range=%.1f\n"
        "map_size=%d\n"
        "soft=%.2f\n"
        "ambient=%.2f\n"
        "self_shade=%.2f\n"
        "thick=%.2f\n"
        "density=%d\n"
        "contact=%d\n"
        "quality=%d\n"
        "native=%d\n"
        "mesh=%d\n"
        "mesh_count=%d\n"
        "splat=%d\n"
        "sun_source=%d\n"
        "debug=%d\n",
        c.enabled ? 1 : 0, c.strength, c.range, c.mapSize, c.soft, c.ambient,
        c.selfShade, c.thick, c.density, c.contact ? 1 : 0, c.quality ? 1 : 0,
        c.nativeShadow ? 1 : 0, c.mesh ? 1 : 0, c.meshCount, c.splat,
        c.sunSource, c.debug);
    std::fclose(f);
}

void WriteDefaultBloodStain(const std::string& path, const BloodStainConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - BloodStain Config\n"
        "enabled=%d\n"
        "force_tier2=%d\n"
        "log_calibration=%d\n"
        "bullets_only=%d\n"
        "max_stains=%d\n"
        "soak_ms=%u\n"
        "life_ms=%u\n"
        "fade_ms=%u\n"
        "max_radius=%.2f\n"
        "max_draw_distance=%.1f\n",
        c.enabled ? 1 : 0, c.forceTier2 ? 1 : 0, c.logCalibration ? 1 : 0,
        c.bulletsOnly ? 1 : 0, c.maxStains, c.soakMs, c.lifeMs, c.fadeMs,
        c.maxRadius, c.maxDrawDistance);
    std::fclose(f);
}

void WriteDefaultHelmet(const std::string& path, const HelmetConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - Helmet Config\n"
        "enabled=%d\n",
        c.enabled ? 1 : 0);
    std::fclose(f);
}

void WriteDefaultNpcRescue(const std::string& path, const NpcRescueConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - NpcRescue Config\n"
        "enabled=%d\n"
        "scan_radius=%.1f\n"
        "responder_radius=%.1f\n"
        "max_responders=%d\n",
        c.enabled ? 1 : 0, c.scanRadius, c.responderRadius, c.maxResponders);
    std::fclose(f);
}

void WriteDefaultCrashResponse(const std::string& path, const CrashResponseConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - CrashResponse Config\n"
        "enabled=%d\n"
        "approach_radius=%.1f\n"
        "max_foot_responders=%d\n"
        "max_vehicle_responders=%d\n"
        "cooldown_frames=%d\n",
        c.enabled ? 1 : 0, c.approachRadius, c.maxFootResponders,
        c.maxVehicleResponders, c.cooldownFrames);
    std::fclose(f);
}

void WriteDefaultRainUmbrella(const std::string& path, const RainUmbrellaConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - RainUmbrella Config\n"
        "enabled=%d\n"
        "rain_threshold=%.2f\n"
        "search_radius=%.1f\n"
        "max_peds=%d\n"
        "chance_percent=%d\n",
        c.enabled ? 1 : 0, c.rainThreshold, c.searchRadius, c.maxPeds, c.chancePercent);
    std::fclose(f);
}

void WriteDefaultTruckAirBrake(const std::string& path, const TruckAirBrakeConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - TruckAirBrake Config\n"
        "enabled=%d\n"
        "brake_threshold=%.2f\n"
        "moving_threshold_kmh=%.1f\n"
        "squeal_gain=%.2f\n"
        "hiss_gain=%.2f\n"
        "post_squeal_hiss_delay_ms=%u\n",
        c.enabled ? 1 : 0, c.brakeThreshold, c.movingThresholdKmh,
        c.squealGain, c.hissGain, c.postSquealHissDelayMs);
    std::fclose(f);
}

void WriteDefaultBeachLife(const std::string& path, const BeachLifeConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - BeachLife Config\n"
        "enabled=%d\n"
        "search_radius=%.1f\n"
        "max_managed_peds=%d\n"
        "max_spawned_peds=%d\n"
        "spawn_cleanup_distance=%.1f\n",
        c.enabled ? 1 : 0, c.searchRadius, c.maxManagedPeds,
        c.maxSpawnedPeds, c.spawnCleanupDistance);
    std::fclose(f);
}

void WriteDefaultCameraGarage(const std::string& path, const CameraGarageConfig& c) {
    FILE* f = std::fopen(path.c_str(), "w");
    if (!f) return;
    std::fprintf(f,
        "; BetaRealismAction - CameraGarage Config\n"
        "enabled=%d\n",
        c.enabled ? 1 : 0);
    std::fclose(f);
}

void ApplyLegacyVehicleLightIni(const std::string& legacyPath,
                                VehicleLightConfig& vl,
                                DynamicLightConfig& dl,
                                ComplexShadowConfig& cs,
                                SunShadowConfig& ss) {
    ParseIniFile(legacyPath, [&](const std::string& k, float value) {
        if (k == "intensity") vl.intensity = Clamp(value, 0.0f, 1.25f);
        else if (k == "volumetric") vl.volumetric = Clamp(value, 0.0f, 0.08f);
        else if (k == "range") vl.range = Clamp(value, 10.0f, 80.0f);
        else if (k == "albedo") vl.albedo = ToBool(value) ? 1 : 0;
        else if (k == "shadow") vl.shadow = ToBool(value) ? 1 : 0;
        else if (k == "rear") vl.rear = ToBool(value) ? 1 : 0;
        else if (k == "bloom") vl.bloom = Clamp(value, 0.0f, 0.80f);
        else if (k == "white") vl.white = Clamp(value, 0.0f, 1.50f);
        else if (k == "bounce") vl.bounce = Clamp(value, 0.0f, 2.0f);
        else if (k == "debug") vl.debug = static_cast<int>(value);
        else if (k == "dynamic_light") dl.enabled = ToBool(value);
        else if (k == "world") dl.world = Clamp(value, 0.0f, 1.0f);
        else if (k == "shadow_building" || k == "complex_shadow") cs.enabled = ToBool(value);
        else if (k == "shadow_building_strength" || k == "complex_shadow_strength") cs.strength = Clamp(value, 0.0f, 1.5f);
        else if (k == "shadow_building_range" || k == "complex_shadow_range") cs.range = Clamp(value, 20.0f, 120.0f);
        else if (k == "complex_shadow_dff") cs.dff = ToBool(value);
        else if (k == "shadow_vehicles" || k == "complex_shadow_vehicles") cs.vehicles = ToBool(value);
        else if (k == "shadow_peds" || k == "complex_shadow_peds") cs.peds = ToBool(value);
        else if (k == "shadow_orient" || k == "complex_shadow_orient") cs.orient = Clamp(ToInt(value), 0, 7);
        else if (k == "sun_shadow") ss.enabled = ToBool(value);
        else if (k == "sun_shadow_strength") ss.strength = Clamp(value, 0.0f, 1.5f);
        else if (k == "sun_shadow_range") ss.range = Clamp(value, 25.0f, 150.0f);
        else if (k == "sun_shadow_map") ss.mapSize = Clamp(ToInt(value), 512, 1024);
        else if (k == "sun_shadow_soft") ss.soft = Clamp(value, 0.2f, 3.0f);
        else if (k == "sun_shadow_ambient") ss.ambient = Clamp(value, 0.0f, 0.9f);
        else if (k == "sun_shadow_selfshade") ss.selfShade = Clamp(value, 0.0f, 1.0f);
        else if (k == "sun_shadow_thick") ss.thick = Clamp(value, 0.0f, 2.0f);
        else if (k == "sun_shadow_density") ss.density = Clamp(ToInt(value), 1, 6);
        else if (k == "sun_shadow_contact") ss.contact = ToBool(value);
        else if (k == "sun_shadow_quality") ss.quality = ToBool(value);
        else if (k == "sun_shadow_native") ss.nativeShadow = ToBool(value);
        else if (k == "sun_shadow_debug") ss.debug = Clamp(ToInt(value), 0, 4);
        else if (k == "sun_source") ss.sunSource = ToBool(value) ? 1 : 0;
        else if (k == "sun_shadow_mesh") ss.mesh = ToBool(value);
        else if (k == "sun_shadow_mesh_count") ss.meshCount = Clamp(ToInt(value), 8, 64);
        else if (k == "sun_shadow_splat") ss.splat = Clamp(ToInt(value), 0, 2);
    });
}

} // namespace

void Initialize() {
    if (g_initialized) return;
    g_initialized = true;
    ReloadAll();
    const std::string dir = BaseConfigDir();
    if (!dir.empty()) {
        logger->Info("ModConfig: loaded per-mod configs from %s/*.ini", dir.c_str());
    }
}

void ReloadAll() {
    g_lastReloadUs = NowMicros();
    const char* androidBase = aml ? aml->GetAndroidDataPath() : nullptr;
    const std::string dir = BaseConfigDir();
    if (dir.empty()) return;
    EnsureDir(dir);

    VehicleLightConfig vl;
    DynamicLightConfig dl;
    ComplexShadowConfig cs;
    SunShadowConfig ss;
    BloodStainConfig bs;
    HelmetConfig hm;
    NpcRescueConfig nr;
    CrashResponseConfig cr;
    RainUmbrellaConfig ru;
    TruckAirBrakeConfig tb;
    BeachLifeConfig bl;
    CameraGarageConfig cg;

    // Backward compatibility: seed from legacy <AndroidDataPath>/VehicleLight.ini if present.
    if (androidBase && androidBase[0]) {
        const std::string legacyPath = std::string(androidBase) + "/VehicleLight.ini";
        if (FileExists(legacyPath)) {
            ApplyLegacyVehicleLightIni(legacyPath, vl, dl, cs, ss);
        }
    }

    // 1. VehicleLight.ini
    const std::string vlPath = dir + "/VehicleLight.ini";
    if (!ParseIniFile(vlPath, [&](const std::string& k, float value) {
            if (k == "enabled") vl.enabled = ToBool(value);
            else if (k == "intensity") vl.intensity = Clamp(value, 0.0f, 1.25f);
            else if (k == "volumetric") vl.volumetric = Clamp(value, 0.0f, 0.08f);
            else if (k == "range") vl.range = Clamp(value, 10.0f, 80.0f);
            else if (k == "albedo") vl.albedo = ToBool(value) ? 1 : 0;
            else if (k == "shadow") vl.shadow = ToBool(value) ? 1 : 0;
            else if (k == "rear") vl.rear = ToBool(value) ? 1 : 0;
            else if (k == "bloom") vl.bloom = Clamp(value, 0.0f, 0.80f);
            else if (k == "white") vl.white = Clamp(value, 0.0f, 1.50f);
            else if (k == "bounce") vl.bounce = Clamp(value, 0.0f, 2.0f);
            else if (k == "debug") vl.debug = static_cast<int>(value);
        })) {
        WriteDefaultVehicleLight(vlPath, vl);
    }

    // 2. DynamicLight.ini
    const std::string dlPath = dir + "/DynamicLight.ini";
    if (!ParseIniFile(dlPath, [&](const std::string& k, float value) {
            if (k == "enabled" || k == "dynamic_light") dl.enabled = ToBool(value);
            else if (k == "world") dl.world = Clamp(value, 0.0f, 1.0f);
            else if (k == "capture_distance") dl.captureDistance = Clamp(value, 15.0f, 120.0f);
            else if (k == "max_lights") dl.maxLights = Clamp(ToInt(value), 1, 6);
        })) {
        WriteDefaultDynamicLight(dlPath, dl);
    }

    // 3. ComplexShadow.ini
    const std::string csPath = dir + "/ComplexShadow.ini";
    if (!ParseIniFile(csPath, [&](const std::string& k, float value) {
            if (k == "enabled" || k == "shadow_building" || k == "complex_shadow") cs.enabled = ToBool(value);
            else if (k == "strength" || k == "shadow_building_strength" || k == "complex_shadow_strength") cs.strength = Clamp(value, 0.0f, 1.5f);
            else if (k == "range" || k == "shadow_building_range" || k == "complex_shadow_range") cs.range = Clamp(value, 20.0f, 120.0f);
            else if (k == "dff" || k == "complex_shadow_dff") cs.dff = ToBool(value);
            else if (k == "vehicles" || k == "shadow_vehicles" || k == "complex_shadow_vehicles") cs.vehicles = ToBool(value);
            else if (k == "peds" || k == "shadow_peds" || k == "complex_shadow_peds") cs.peds = ToBool(value);
            else if (k == "orient" || k == "shadow_orient" || k == "complex_shadow_orient") cs.orient = Clamp(ToInt(value), 0, 7);
        })) {
        WriteDefaultComplexShadow(csPath, cs);
    }

    // 4. SunShadow.ini
    const std::string ssPath = dir + "/SunShadow.ini";
    if (!ParseIniFile(ssPath, [&](const std::string& k, float value) {
            if (k == "enabled" || k == "sun_shadow") ss.enabled = ToBool(value);
            else if (k == "strength" || k == "sun_shadow_strength") ss.strength = Clamp(value, 0.0f, 1.5f);
            else if (k == "range" || k == "sun_shadow_range") ss.range = Clamp(value, 25.0f, 150.0f);
            else if (k == "map_size" || k == "sun_shadow_map") ss.mapSize = Clamp(ToInt(value), 512, 1024);
            else if (k == "soft" || k == "sun_shadow_soft") ss.soft = Clamp(value, 0.2f, 3.0f);
            else if (k == "ambient" || k == "sun_shadow_ambient") ss.ambient = Clamp(value, 0.0f, 0.9f);
            else if (k == "self_shade" || k == "sun_shadow_selfshade") ss.selfShade = Clamp(value, 0.0f, 1.0f);
            else if (k == "thick" || k == "sun_shadow_thick") ss.thick = Clamp(value, 0.0f, 2.0f);
            else if (k == "density" || k == "sun_shadow_density") ss.density = Clamp(ToInt(value), 1, 6);
            else if (k == "contact" || k == "sun_shadow_contact") ss.contact = ToBool(value);
            else if (k == "quality" || k == "sun_shadow_quality") ss.quality = ToBool(value);
            else if (k == "native" || k == "sun_shadow_native") ss.nativeShadow = ToBool(value);
            else if (k == "mesh" || k == "sun_shadow_mesh") ss.mesh = ToBool(value);
            else if (k == "mesh_count" || k == "sun_shadow_mesh_count") ss.meshCount = Clamp(ToInt(value), 8, 64);
            else if (k == "splat" || k == "sun_shadow_splat") ss.splat = Clamp(ToInt(value), 0, 2);
            else if (k == "sun_source") ss.sunSource = ToBool(value) ? 1 : 0;
            else if (k == "debug" || k == "sun_shadow_debug") ss.debug = Clamp(ToInt(value), 0, 4);
        })) {
        WriteDefaultSunShadow(ssPath, ss);
    }

    // 5. BloodStain.ini
    const std::string bsPath = dir + "/BloodStain.ini";
    if (!ParseIniFile(bsPath, [&](const std::string& k, float value) {
            if (k == "enabled") bs.enabled = ToBool(value);
            else if (k == "force_tier2") bs.forceTier2 = ToBool(value);
            else if (k == "log_calibration") bs.logCalibration = ToBool(value);
            else if (k == "bullets_only") bs.bulletsOnly = ToBool(value);
            else if (k == "max_stains") bs.maxStains = Clamp(ToInt(value), 1, 32);
            else if (k == "soak_ms") bs.soakMs = static_cast<uint32_t>(Clamp(ToInt(value), 100, 10000));
            else if (k == "life_ms") bs.lifeMs = static_cast<uint32_t>(Clamp(ToInt(value), 5000, 600000));
            else if (k == "fade_ms") bs.fadeMs = static_cast<uint32_t>(Clamp(ToInt(value), 1000, 120000));
            else if (k == "max_radius") bs.maxRadius = Clamp(value, 0.03f, 0.30f);
            else if (k == "max_draw_distance") bs.maxDrawDistance = Clamp(value, 10.0f, 120.0f);
        })) {
        WriteDefaultBloodStain(bsPath, bs);
    }

    // 6. Helmet.ini
    const std::string hmPath = dir + "/Helmet.ini";
    if (!ParseIniFile(hmPath, [&](const std::string& k, float value) {
            if (k == "enabled") hm.enabled = ToBool(value);
        })) {
        WriteDefaultHelmet(hmPath, hm);
    }

    // 7. NpcRescue.ini
    const std::string nrPath = dir + "/NpcRescue.ini";
    if (!ParseIniFile(nrPath, [&](const std::string& k, float value) {
            if (k == "enabled") nr.enabled = ToBool(value);
            else if (k == "scan_radius") nr.scanRadius = Clamp(value, 10.0f, 60.0f);
            else if (k == "responder_radius") nr.responderRadius = Clamp(value, 10.0f, 60.0f);
            else if (k == "max_responders") nr.maxResponders = Clamp(ToInt(value), 1, 10);
        })) {
        WriteDefaultNpcRescue(nrPath, nr);
    }

    // 8. CrashResponse.ini
    const std::string crPath = dir + "/CrashResponse.ini";
    if (!ParseIniFile(crPath, [&](const std::string& k, float value) {
            if (k == "enabled") cr.enabled = ToBool(value);
            else if (k == "approach_radius") cr.approachRadius = Clamp(value, 20.0f, 150.0f);
            else if (k == "max_foot_responders") cr.maxFootResponders = Clamp(ToInt(value), 0, 16);
            else if (k == "max_vehicle_responders") cr.maxVehicleResponders = Clamp(ToInt(value), 0, 8);
            else if (k == "cooldown_frames") cr.cooldownFrames = Clamp(ToInt(value), 30, 1800);
        })) {
        WriteDefaultCrashResponse(crPath, cr);
    }

    // 9. RainUmbrella.ini
    const std::string ruPath = dir + "/RainUmbrella.ini";
    if (!ParseIniFile(ruPath, [&](const std::string& k, float value) {
            if (k == "enabled") ru.enabled = ToBool(value);
            else if (k == "rain_threshold") ru.rainThreshold = Clamp(value, 0.01f, 1.0f);
            else if (k == "search_radius") ru.searchRadius = Clamp(value, 15.0f, 100.0f);
            else if (k == "max_peds") ru.maxPeds = Clamp(ToInt(value), 1, 24);
            else if (k == "chance_percent") ru.chancePercent = Clamp(ToInt(value), 1, 100);
        })) {
        WriteDefaultRainUmbrella(ruPath, ru);
    }

    // 10. TruckAirBrake.ini
    const std::string tbPath = dir + "/TruckAirBrake.ini";
    if (!ParseIniFile(tbPath, [&](const std::string& k, float value) {
            if (k == "enabled") tb.enabled = ToBool(value);
            else if (k == "brake_threshold") tb.brakeThreshold = Clamp(value, 0.01f, 0.50f);
            else if (k == "moving_threshold_kmh") tb.movingThresholdKmh = Clamp(value, 1.0f, 40.0f);
            else if (k == "squeal_gain") tb.squealGain = Clamp(value, 0.0f, 1.0f);
            else if (k == "hiss_gain") tb.hissGain = Clamp(value, 0.0f, 1.0f);
            else if (k == "post_squeal_hiss_delay_ms") tb.postSquealHissDelayMs = static_cast<uint32_t>(Clamp(ToInt(value), 0, 5000));
        })) {
        WriteDefaultTruckAirBrake(tbPath, tb);
    }

    // 11. BeachLife.ini
    const std::string blPath = dir + "/BeachLife.ini";
    if (!ParseIniFile(blPath, [&](const std::string& k, float value) {
            if (k == "enabled") bl.enabled = ToBool(value);
            else if (k == "search_radius") bl.searchRadius = Clamp(value, 15.0f, 80.0f);
            else if (k == "max_managed_peds") bl.maxManagedPeds = Clamp(ToInt(value), 1, 32);
            else if (k == "max_spawned_peds") bl.maxSpawnedPeds = Clamp(ToInt(value), 0, 12);
            else if (k == "spawn_cleanup_distance") bl.spawnCleanupDistance = Clamp(value, 30.0f, 160.0f);
        })) {
        WriteDefaultBeachLife(blPath, bl);
    }

    // 12. CameraGarage.ini
    const std::string cgPath = dir + "/CameraGarage.ini";
    if (!ParseIniFile(cgPath, [&](const std::string& k, float value) {
            if (k == "enabled") cg.enabled = ToBool(value);
        })) {
        WriteDefaultCameraGarage(cgPath, cg);
    }

    g_vehicleLight = vl;
    g_dynamicLight = dl;
    g_complexShadow = cs;
    g_sunShadow = ss;
    g_bloodStain = bs;
    g_helmet = hm;
    g_npcRescue = nr;
    g_crashResponse = cr;
    g_rainUmbrella = ru;
    g_truckAirBrake = tb;
    g_beachLife = bl;
    g_cameraGarage = cg;
}

void RefreshIfNeeded() {
    const long long now = NowMicros();
    if (now - g_lastReloadUs >= 4000000LL) {
        ReloadAll();
    }
}

const VehicleLightConfig& VehicleLight() { return g_vehicleLight; }
const DynamicLightConfig& DynamicLight() { return g_dynamicLight; }
const ComplexShadowConfig& ComplexShadow() { return g_complexShadow; }
const SunShadowConfig& SunShadow() { return g_sunShadow; }
const BloodStainConfig& BloodStain() { return g_bloodStain; }
const HelmetConfig& Helmet() { return g_helmet; }
const NpcRescueConfig& NpcRescue() { return g_npcRescue; }
const CrashResponseConfig& CrashResponse() { return g_crashResponse; }
const RainUmbrellaConfig& RainUmbrella() { return g_rainUmbrella; }
const TruckAirBrakeConfig& TruckAirBrake() { return g_truckAirBrake; }
const BeachLifeConfig& BeachLife() { return g_beachLife; }
const CameraGarageConfig& CameraGarage() { return g_cameraGarage; }

} // namespace ModConfig

