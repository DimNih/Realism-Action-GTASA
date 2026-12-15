#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/Events.h>

#include "common/mod_config.h"
#include "dynamic_vehicle_light_system.h"
#include "dynamic_light_system.h"
#include "complex_shadow_system.h"

MYMOD(net.dimnih.dynamiclightshadow, DynamicLightShadow, 0.9.0, DimNih)

ON_MOD_LOAD() {
    logger->SetTag("DynamicLightShadow");
    ModConfig::Initialize();
    DynamicVehicleLightSystem::Initialize();
    DynamicLightSystem::Initialize();
    ComplexShadowSystem::Initialize();
    Events::gameProcessEvent += []() {
        ModConfig::RefreshIfNeeded();
    };
}

