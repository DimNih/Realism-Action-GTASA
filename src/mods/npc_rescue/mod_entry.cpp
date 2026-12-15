#include <mod/amlmod.h>
#include <mod/logger.h>
#include <aml-psdk/game_sa/Events.h>

#include "common/mod_config.h"
#include "npc_rescue_system.h"

MYMOD(net.dimnih.npcrescue, NpcRescue, 0.9.0, DimNih)

ON_MOD_LOAD() {
    logger->SetTag("NpcRescue");
    ModConfig::Initialize();
    Events::gameProcessEvent += []() {
        ModConfig::RefreshIfNeeded();
        NpcRescueSystem::Process();
    };
}

