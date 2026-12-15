#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/entity/PlayerPed.h>

#include "common/mod_config.h"
#include "beach_life_system.h"

MYMOD(net.dimnih.beachlife, BeachLife, 0.9.0, DimNih)

ON_MOD_LOAD() {
    logger->SetTag("BeachLife");
    ModConfig::Initialize();
    Events::gameProcessEvent += []() {
        ModConfig::RefreshIfNeeded();
        BeachLifeSystem::Process(FindPlayerPed(0));
    };
}

