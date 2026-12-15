#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/entity/PlayerPed.h>

#include "common/mod_config.h"
#include "blood_stain_system.h"

MYMOD(net.dimnih.realismbloodstain, RealismBloodStain, 0.9.0, DimNih)

ON_MOD_LOAD() {
    logger->SetTag("RealismBloodStain");
    ModConfig::Initialize();
    BloodStainSystem::Initialize();
    Events::gameProcessEvent += []() {
        ModConfig::RefreshIfNeeded();
        BloodStainSystem::Process(FindPlayerPed(0));
    };
}

