/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BurstWindowStrategy.h"

#include <string>
#include <unordered_set>

#include "Creature.h"
#include "Group.h"
#include "ObjectAccessor.h"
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
    NPC_BURST_YOGG_SARON = 33288,
    NPC_BURST_VX_001 = 33651,
    NPC_BURST_BRAIN_OF_YOGG_SARON = 33890,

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

    NPC_BURST_ICE_TOMB = 36980
};

std::unordered_set<uint32> const noVictimBosses = {NPC_BURST_VX_001, NPC_BURST_YOGG_SARON,
                                                   NPC_BURST_BRAIN_OF_YOGG_SARON};

std::unordered_set<uint32> const factionChampions = {
    34441, 34444, 34445, 34447, 34448, 34449, 34450, 34451, 34453, 34454, 34455, 34456, 34458, 34459,
    34460, 34461, 34463, 34465, 34466, 34467, 34468, 34469, 34470, 34471, 34472, 34473, 34474, 34475};

std::unordered_set<uint32> const burstAdds = {
    NPC_BURST_IMMORTAL_GUARDIAN,    NPC_BURST_MARKED_IMMORTAL_GUARDIAN, NPC_BURST_CRUSHER_TENTACLE,
    NPC_BURST_CORRUPTOR_TENTACLE,   NPC_BURST_CONSTRICTOR_TENTACLE,     NPC_BURST_VOLATILE_OOZE,
    NPC_BURST_GAS_CLOUD};

std::unordered_set<uint32> const personalBurstAdds = {
    NPC_BURST_KOR_KRON_BATTLE_MAGE, NPC_BURST_KOR_KRON_AXETHROWER, NPC_BURST_KOR_KRON_ROCKETEER,
    NPC_BURST_KOR_KRON_REAVER,      NPC_BURST_KOR_KRON_SERGEANT,   NPC_BURST_SKYBREAKER_SORCERER,
    NPC_BURST_SKYBREAKER_RIFLEMAN,  NPC_BURST_SKYBREAKER_MORTAR_SOLDIER,
    NPC_BURST_SKYBREAKER_MARINE,    NPC_BURST_SKYBREAKER_SERGEANT, NPC_BURST_ICE_TOMB};

bool IsBossCreature(Unit* unit)
{
    Creature* creature = unit ? unit->ToCreature() : nullptr;
    return creature && (creature->IsDungeonBoss() || creature->isWorldBoss());
}
}

bool NoTankCanHoldBoss(Unit const* boss)
{
    return boss && (boss->GetVehicle() || noVictimBosses.count(boss->GetEntry()) ||
                    factionChampions.count(boss->GetEntry()));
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

    Group* group = bot->GetGroup();
    bool const isLust = name == "bloodlust" || name == "heroism";
    bool const forOthers = isLust || name == "hysteria";
    Unit* target = AI_VALUE(Unit*, "current target");

    // never for personal cooldowns, dps would burn them on trash while a tank holds a boss elsewhere
    if (forOthers && group && !IsBossCreature(target))
    {
        if (Player* mainTank = ObjectAccessor::GetPlayer(*bot, PlayerbotAI::GetMainTankGuid(group)))
            target = mainTank->GetVictim();
    }

    // every return below that skips TankHasHeldBoss must reset holdState, or a stale timer opens the next pull
    if (!IsBossCreature(target))
    {
        holdState.Reset();

        if (!sPlayerbotAIConfig.BurstOnBossOnly || !group || name == "shadowfiend")
            return 1.0f;

        if (!target || !PlayerbotAI::IsDps(bot))
            return 0.0f;

        if (burstAdds.count(target->GetEntry()))
            return 1.0f;

        // never for lust or hysteria, they read the main tank's target and he holds the gunship boarders
        return !forOthers && personalBurstAdds.count(target->GetEntry()) ? 1.0f : 0.0f;
    }

    // A main tank casting Hysteria still waits out the dwell, or it lands before the dps cooldowns.
    if (!group || (PlayerbotAI::IsMainTank(bot) && !forOthers) || NoTankCanHoldBoss(target))
    {
        holdState.Reset();
        return 1.0f;
    }

    return EncounterHelpers::TankHasHeldBoss(bot, target, holdState, isLust ? LUST_DWELL_MS : BURST_DWELL_MS) ? 1.0f
                                                                                                              : 0.0f;
}

void BurstWindowStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new HoldBurstUntilTankEngagedMultiplier(botAI));
}
