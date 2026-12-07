/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperTargets.h"

#include <algorithm>
#include <vector>

#include "DeathwhisperBrake.h"
#include "DeathwhisperState.h"
#include "DeathwhisperTanks.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
bool Usable(Player* bot, Unit* unit)
{
    return unit && unit->IsAlive() && unit->IsInCombat() && !unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) &&
           bot->IsValidAttackTarget(unit);
}

bool IsLdwFightUnit(Unit* unit)
{
    switch (unit->GetEntry())
    {
        case NPC_LDW_CULT_FANATIC:
        case NPC_LDW_DEFORMED_FANATIC:
        case NPC_LDW_REANIMATED_FANATIC:
        case NPC_LDW_CULT_ADHERENT:
        case NPC_LDW_EMPOWERED_ADHERENT:
        case NPC_LDW_REANIMATED_ADHERENT:
        case NPC_LADY_DEATHWHISPER:
            return true;
        default:
            return false;
    }
}

int AddTier(Unit* add, bool physical)
{
    bool const shrouded = add->HasAura(SPELL_LDW_SHROUD_OF_THE_OCCULT);
    switch (add->GetEntry())
    {
        case NPC_LDW_EMPOWERED_ADHERENT:
            return physical ? 0 : (shrouded ? -1 : 3);
        case NPC_LDW_CULT_ADHERENT:
            return physical ? 1 : (shrouded ? -1 : 4);
        case NPC_LDW_REANIMATED_ADHERENT:
            return physical ? 2 : -1;
        case NPC_LDW_DEFORMED_FANATIC:
            return physical ? 3 : 1;
        case NPC_LDW_CULT_FANATIC:
            return physical ? 4 : 2;
        case NPC_LDW_REANIMATED_FANATIC:
            return physical ? -1 : 0;
        default:
            return -1;
    }
}

char const* AddName(Unit* add)
{
    switch (add->GetEntry())
    {
        case NPC_LDW_EMPOWERED_ADHERENT:
            return "empowered";
        case NPC_LDW_CULT_ADHERENT:
            return "adherent";
        case NPC_LDW_REANIMATED_ADHERENT:
            return "reanimated adherent";
        case NPC_LDW_DEFORMED_FANATIC:
            return "deformed";
        case NPC_LDW_CULT_FANATIC:
            return "fanatic";
        case NPC_LDW_REANIMATED_FANATIC:
            return "reanimated fanatic";
        default:
            return "other";
    }
}

Unit* DpsPick(Player* bot, Creature* boss, LdwState const& state, Unit* current, char const*& why)
{
    bool const physical = bot->getClass() == CLASS_HUNTER || PlayerbotAI::IsMelee(bot);

    Unit* best = nullptr;
    int bestTier = 0;
    bool capped = false;
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!Usable(bot, add))
            continue;

        int const tier = AddTier(add, physical);
        if (tier < 0)
            continue;

        if (LdwCappedOnAdd(bot, add, add == current))
        {
            capped = true;
            continue;
        }

        bool better = !best || tier < bestTier;
        if (best && tier == bestTier && best != current)
            better = add == current || add->GetHealthPct() < best->GetHealthPct() ||
                     (add->GetHealthPct() == best->GetHealthPct() && add->GetGUID() < best->GetGUID());

        if (better)
        {
            best = add;
            bestTier = tier;
        }
    }

    RaidObs::NoteDerived(bot, "ldw.addcap", capped ? "1" : "0");
    if (best)
    {
        why = AddName(best);
        return best;
    }

    if (Usable(bot, boss))
    {
        why = "boss";
        return boss;
    }

    return nullptr;
}

Unit* TankPick(Player* bot, Creature* boss, LdwState const& state, Unit* current, char const*& why)
{
    std::vector<Player*> const tanks = BotTanks(bot);
    auto const self = std::find(tanks.begin(), tanks.end(), bot);
    if (self == tanks.end())
        return nullptr;

    bool const barrier = boss->HasAura(SPELL_LDW_MANA_BARRIER);
    if (!barrier && boss->GetVictim() == bot)
    {
        why = "boss";
        return boss;
    }

    Unit* loose = nullptr;
    Unit* held = nullptr;
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!Usable(bot, add))
            continue;

        if (add->GetVictim() == bot)
        {
            if (!held || add == current || (held != current && bot->GetExactDist2d(add) < bot->GetExactDist2d(held)))
                held = add;
            continue;
        }

        if (HeldByTank(add))
            continue;

        if (barrier)
        {
            auto const owner = state.entranceTank.find(add->GetGUID());
            size_t const side = add->GetPositionY() < boss->GetPositionY() ? 0 : 1;
            if (owner != state.entranceTank.end() ? owner->second != bot->GetGUID() : tanks[side % tanks.size()] != bot)
                continue;
        }

        if (!loose || bot->GetExactDist2d(add) < bot->GetExactDist2d(loose))
            loose = add;
    }

    if (loose)
    {
        why = "loose";
        return loose;
    }

    if (held)
    {
        why = "held";
        return held;
    }

    if (Usable(bot, boss))
    {
        why = "boss";
        return boss;
    }

    return nullptr;
}

struct TargetMemo
{
    ObjectGuid bot;
    uint32 ms = 0;
    Unit* pick = nullptr;
};

Unit* ResolveTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* boss = LdwBoss(botAI);
    if (!boss || IsDominated(bot))
        return nullptr;

    bool const tank = IsTankPlayer(bot);
    if (!tank && !IsRaidDpsBot(bot))
        return nullptr;

    Player* mdTank = nullptr;
    Unit* const entrance = tank ? nullptr : LdwMisdirectDuty(botAI, mdTank);
    if (entrance && Usable(bot, entrance))
    {
        RaidObs::NoteDerived(bot, "ldw.target", "entrance");
        return entrance;
    }

    char const* why = "none";
    Unit* pick = GetRaidHumanSkull(botAI, &IsLdwFightUnit);
    if (pick)
        why = "skull";
    else if (LdwState const* state = LiveState(botAI))
    {
        Unit* const current = CurrentTarget(botAI);
        pick = tank ? TankPick(bot, boss, *state, current, why) : DpsPick(bot, boss, *state, current, why);
    }

    RaidObs::NoteDerived(bot, "ldw.target", why);
    return pick;
}
}

Unit* LdwTarget(PlayerbotAI* botAI)
{
    thread_local TargetMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.bot != bot->GetGUID() || memo.ms != now)
    {
        memo.bot = bot->GetGUID();
        memo.ms = now;
        memo.pick = ResolveTarget(botAI);
    }

    return memo.pick;
}
}
