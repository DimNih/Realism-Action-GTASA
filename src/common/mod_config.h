#pragma once

#include <cstdint>

namespace ModConfig {

struct VehicleLightConfig {
    bool enabled = true;
    float intensity = 0.72f;
    float volumetric = 0.0f;
    float range = 32.0f;
    int albedo = 1;
    int shadow = 0;
    int rear = 1;
    float bloom = 0.18f;
    float white = 0.38f;
    float bounce = 0.70f;
    int debug = 0;
};

struct DynamicLightConfig {
    bool enabled = true;
    float world = 0.30f;
    float captureDistance = 60.0f;
    int maxLights = 3;
};

struct ComplexShadowConfig {
    bool enabled = true;
    float strength = 1.10f;
    float range = 82.0f;
    bool dff = true;
    bool vehicles = true;
    bool peds = false;
    int orient = 0;
};

struct SunShadowConfig {
    bool enabled = true;
    float strength = 1.00f;
    float range = 70.0f;
    int mapSize = 1024;
    float soft = 1.00f;
    float ambient = 0.42f;
    float selfShade = 0.65f;
    float thick = 1.00f;
    int density = 3;
    bool contact = true;
    bool quality = false;
    bool nativeShadow = false;
    int debug = 0;
    int sunSource = 0;
    bool mesh = true;
    int meshCount = 48;
    int splat = 2;
};

struct BloodStainConfig {
    bool enabled = true;
    bool forceTier2 = false;
    bool logCalibration = true;
    bool bulletsOnly = true;
    int maxStains = 24;
    uint32_t soakMs = 1500;
    uint32_t lifeMs = 240000;
    uint32_t fadeMs = 30000;
    float maxRadius = 0.11f;
    float maxDrawDistance = 45.0f;
};

struct HelmetConfig {
    bool enabled = true;
};

struct NpcRescueConfig {
    bool enabled = true;
    float scanRadius = 25.0f;
    float responderRadius = 28.0f;
    int maxResponders = 5;
};

struct CrashResponseConfig {
    bool enabled = true;
    float approachRadius = 85.0f;
    int maxFootResponders = 8;
    int maxVehicleResponders = 4;
    int cooldownFrames = 300;
};

struct RainUmbrellaConfig {
    bool enabled = true;
    float rainThreshold = 0.05f;
    float searchRadius = 48.0f;
    int maxPeds = 12;
    int chancePercent = 48;
};

struct TruckAirBrakeConfig {
    bool enabled = true;
    float brakeThreshold = 0.08f;
    float movingThresholdKmh = 8.0f;
    float squealGain = 0.65f;
    float hissGain = 0.60f;
    uint32_t postSquealHissDelayMs = 2150;
};

struct BeachLifeConfig {
    bool enabled = true;
    float searchRadius = 38.0f;
    int maxManagedPeds = 16;
    int maxSpawnedPeds = 6;
    float spawnCleanupDistance = 82.0f;
};

struct CameraGarageConfig {
    bool enabled = true;
};

void Initialize();
void ReloadAll();
void RefreshIfNeeded();

const VehicleLightConfig& VehicleLight();
const DynamicLightConfig& DynamicLight();
const ComplexShadowConfig& ComplexShadow();
const SunShadowConfig& SunShadow();
const BloodStainConfig& BloodStain();
const HelmetConfig& Helmet();
const NpcRescueConfig& NpcRescue();
const CrashResponseConfig& CrashResponse();
const RainUmbrellaConfig& RainUmbrella();
const TruckAirBrakeConfig& TruckAirBrake();
const BeachLifeConfig& BeachLife();
const CameraGarageConfig& CameraGarage();

} // namespace ModConfig

