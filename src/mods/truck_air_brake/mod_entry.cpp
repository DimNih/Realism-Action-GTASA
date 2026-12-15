#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/entity/PlayerPed.h>

#include "common/mod_config.h"
#include "truck_air_brake_system.h"

MYMOD(net.dimnih.realismtruckairbrake, RealismTruckAirBrake, 0.9.0, DimNih)

ON_MOD_LOAD() {
    logger->SetTag("RealismTruckAirBrake");
    ModConfig::Initialize();
    Events::gameProcessEvent += []() {
        ModConfig::RefreshIfNeeded();
        TruckAirBrakeSystem::Process(FindPlayerPed(0));
    };
}

