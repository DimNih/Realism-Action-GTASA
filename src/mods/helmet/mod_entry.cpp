#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/entity/PlayerPed.h>

#include "common/mod_config.h"
#include "helmet_system.h"

MYMOD(net.dimnih.realismhelmet, RealismHelmet, 0.9.0, DimNih)

ON_MOD_LOAD() {
    logger->SetTag("RealismHelmet");
    ModConfig::Initialize();
    Events::gameProcessEvent += []() {
        ModConfig::RefreshIfNeeded();
        HelmetSystem::Process(FindPlayerPed(0));
    };
}

