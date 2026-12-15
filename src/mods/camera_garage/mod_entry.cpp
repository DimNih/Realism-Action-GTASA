#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/Events.h>

#include "common/mod_config.h"
#include "camera_garage_system.h"

MYMOD(net.dimnih.realismcameragarage, RealismCameraGarage, 0.9.0, DimNih)

ON_MOD_LOAD() {
    logger->SetTag("RealismCameraGarage");
    ModConfig::Initialize();
    CameraGarageSystem::Initialize();
    Events::gameProcessEvent += []() {
        ModConfig::RefreshIfNeeded();
    };
}

