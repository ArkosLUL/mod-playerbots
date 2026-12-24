/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BurstWindowStrategy.h"

#include <string>
#include <unordered_set>

#include "EncounterHelpers.h"
#include "Playerbots.h"

namespace
{
// matched against Action::getName(), so spell them like the NextAction in the class strategies
std::unordered_set<std::string> const burstCooldownNames = {
    "bloodlust", "heroism", "berserking", "blood fury", "use trinket", "use tinker", "offensive potion",
    "recklessness", "death wish",
    "adrenaline rush", "blade flurry", "killing spree",
    "arcane power", "icy veins", "combustion", "mirror image", "presence of mind",
    "metamorphosis",
    "rapid fire", "bestial wrath", "readiness",
    "shadowfiend", "power infusion",
    "berserk", "force of nature",
    "avenging wrath",
    "killing machine", "army of the dead", "summon gargoyle", "hysteria",
    "fire elemental totem", "elemental mastery"};

enum BurstWindowNpcs : uint32
{
    NPC_BURST_CRUSHER_TENTACLE = 33966,
    NPC_BURST_CONSTRICTOR_TENTACLE = 33983,
    NPC_BURST_CORRUPTOR_TENTACLE = 33985,
    NPC_BURST_IMMORTAL_GUARDIAN = 33988,
    NPC_BURST_MARKED_IMMORTAL_GUARDIAN = 36064,

    NPC_BURST_GAS_CLOUD = 37562,
    NPC_BURST_VOLATILE_OOZE = 37697,

    NPC_BURST_SKYBREAKER_MARINE = 36950,
    NPC_BURST_KOR_KRON_REAVER = 36957,
    NPC_BURST_KOR_KRON_SERGEANT = 36960,
    NPC_BURST_SKYBREAKER_SERGEANT = 36961,
    NPC_BURST_KOR_KRON_AXETHROWER = 36968,
    NPC_BURST_SKYBREAKER_RIFLEMAN = 36969,
    NPC_BURST_SKYBREAKER_MORTAR_SOLDIER = 36978,
    NPC_BURST_KOR_KRON_ROCKETEER = 36982,
    NPC_BURST_SKYBREAKER_SORCERER = 37116,
    NPC_BURST_KOR_KRON_BATTLE_MAGE = 37117,

    NPC_BURST_ICE_TOMB = 36980,

    NPC_BURST_VALKYR_SHADOWGUARD = 36609
};

std::unordered_set<uint32> const burstAdds = {
    NPC_BURST_IMMORTAL_GUARDIAN,    NPC_BURST_MARKED_IMMORTAL_GUARDIAN, NPC_BURST_CRUSHER_TENTACLE,
    NPC_BURST_CORRUPTOR_TENTACLE,   NPC_BURST_CONSTRICTOR_TENTACLE,     NPC_BURST_VOLATILE_OOZE,
    NPC_BURST_GAS_CLOUD};

std::unordered_set<uint32> const personalBurstAdds = {
    NPC_BURST_KOR_KRON_BATTLE_MAGE, NPC_BURST_KOR_KRON_AXETHROWER, NPC_BURST_KOR_KRON_ROCKETEER,
    NPC_BURST_KOR_KRON_REAVER,      NPC_BURST_KOR_KRON_SERGEANT,   NPC_BURST_SKYBREAKER_SORCERER,
    NPC_BURST_SKYBREAKER_RIFLEMAN,  NPC_BURST_SKYBREAKER_MORTAR_SOLDIER,
    NPC_BURST_SKYBREAKER_MARINE,    NPC_BURST_SKYBREAKER_SERGEANT, NPC_BURST_ICE_TOMB,
    NPC_BURST_VALKYR_SHADOWGUARD};
}

HoldBurstUntilTankEngagedMultiplier::HoldBurstUntilTankEngagedMultiplier(PlayerbotAI* botAI)
    : Multiplier(botAI, "hold burst until tank engaged")
{
    // built at every combat start, a timer left from a wipe would open the next pull at once
    RESET_AI_VALUE(EncounterHelpers::BurstHoldState, "boss tank hold");
}

float HoldBurstUntilTankEngagedMultiplier::GetValue(Action* action)
{
    if (!action)
        return 1.0f;

    std::string const name = action->getName();
    if (!burstCooldownNames.count(name))
        return 1.0f;

    if (name == "use trinket" && !PlayerbotAI::IsDps(bot))
        return 1.0f;

    if ((name == "avenging wrath" || name == "power infusion") && PlayerbotAI::IsHeal(bot))
        return 1.0f;

    bool const isLust = name == "bloodlust" || name == "heroism";
    bool const forOthers = isLust || name == "hysteria";
    Unit* target = EncounterHelpers::GetBurstTarget(botAI, forOthers);

    // keep this above the returns below, off a boss it clears the timer
    bool const released = EncounterHelpers::TankHoldReleasesBurst(botAI, target, isLust, forOthers);
    if (EncounterHelpers::IsBossCreature(target))
        return released ? 1.0f : 0.0f;

    if (!sPlayerbotAIConfig.BurstOnBossOnly || !bot->GetGroup() || name == "shadowfiend")
        return 1.0f;

    if (!target || !PlayerbotAI::IsDps(bot))
        return 0.0f;

    if (burstAdds.count(target->GetEntry()))
        return 1.0f;

    // never for lust or hysteria, they read the main tank's target and he holds the gunship boarders
    return !forOthers && personalBurstAdds.count(target->GetEntry()) ? 1.0f : 0.0f;
}

void BurstWindowStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new HoldBurstUntilTankEngagedMultiplier(botAI));
}
