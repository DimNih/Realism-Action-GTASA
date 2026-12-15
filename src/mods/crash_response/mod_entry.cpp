#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/entity/PlayerPed.h>

#include "common/mod_config.h"
#include "crash_response_system.h"

MYMOD(net.dimnih.realismcrashresponse, RealismCrashResponse, 0.9.0, DimNih)

ON_MOD_LOAD() {
    logger->SetTag("RealismCrashResponse");
    ModConfig::Initialize();
    CrashResponseSystem::Initialize();
    Events::gameProcessEvent += []() {
        ModConfig::RefreshIfNeeded();
        CrashResponseSystem::Process(FindPlayerPed(0));
    };
}

