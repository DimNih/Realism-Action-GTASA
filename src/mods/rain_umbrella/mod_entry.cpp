#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/entity/PlayerPed.h>

#include "common/mod_config.h"
#include "rain_umbrella_system.h"

MYMOD(net.dimnih.betarainumbrella, BetaRainUmbrella, 0.9.0, DimNih)

ON_MOD_LOAD() {
    logger->SetTag("BetaRainUmbrella");
    ModConfig::Initialize();
    Events::gameProcessEvent += []() {
        ModConfig::RefreshIfNeeded();
        RainUmbrellaSystem::Process(FindPlayerPed(0));
    };
}

