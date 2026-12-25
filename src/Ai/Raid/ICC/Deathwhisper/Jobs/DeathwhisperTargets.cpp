/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperTargets.h"

#include <algorithm>
#include <vector>

#include "DeathwhisperBrake.h"
#include "DeathwhisperInterrupts.h"
#include "DeathwhisperKite.h"
#include "DeathwhisperPlatform.h"
#include "DeathwhisperState.h"
#include "DeathwhisperTanks.h"
#include "DeathwhisperWaves.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr int LDW_SHOOTER_LATER = 10;
constexpr int32 LDW_TAUNT_COOLDOWN_MS = 8000;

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
        case NPC_LDW_REANIMATED_ADHERENT:
            return physical ? 0 : -1;
        case NPC_LDW_EMPOWERED_ADHERENT:
            return physical ? 1 : (shrouded ? -1 : 3);
        case NPC_LDW_CULT_ADHERENT:
            return physical ? 2 : (shrouded ? -1 : 4);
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

int MeleeBarrierTier(Unit* add)
{
    switch (add->GetEntry())
    {
        case NPC_LDW_REANIMATED_ADHERENT:
            return 0;
        case NPC_LDW_DEFORMED_FANATIC:
            return 1;
        case NPC_LDW_CULT_FANATIC:
            return 2;
        case NPC_LDW_EMPOWERED_ADHERENT:
            return 3;
        case NPC_LDW_CULT_ADHERENT:
            return 4;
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

bool OnlyRangedCanTake(Unit* add, bool physical)
{
    switch (add->GetEntry())
    {
        case NPC_LDW_REANIMATED_ADHERENT:
            return physical;
        case NPC_LDW_REANIMATED_FANATIC:
        case NPC_LDW_DEFORMED_FANATIC:
            return !physical;
        default:
            return false;
    }
}

bool StillWalkingIn(LdwState const& state, Creature* boss, Unit* add)
{
    auto const seen = state.addsSeen.find(add->GetGUID());
    if (seen == state.addsSeen.end() || getMSTimeDiff(seen->second, getMSTime()) >= LDW_ADD_ARRIVE_MS)
        return false;

    return add->GetExactDist2d(boss) > LDW_ADD_ARRIVED && add->GetExactDist2d(LDW_FROST_TRAP_SPOT) > LDW_ADD_ARRIVED &&
           std::all_of(std::begin(LDW_FRONT_SIDE_STANDS), std::end(LDW_FRONT_SIDE_STANDS),
                       [add](Position const& stand) { return add->GetExactDist2d(stand) > LDW_ADD_ARRIVED; });
}

Unit* DpsPick(Player* bot, Creature* boss, LdwState const& state, Unit* current, char const*& why)
{
    bool const melee = PlayerbotAI::IsMelee(bot);
    bool const physical = melee || bot->getClass() == CLASS_HUNTER;
    bool const barrier = boss->HasAura(SPELL_LDW_MANA_BARRIER);
    bool const push = state.push.Get();
    bool const rush = state.rush.Get();
    bool const onBarrier = !melee && barrier && !push && (IsHeroic(bot) || rush);
    bool const meleeOnWaves = melee && barrier && !push;
    bool const fromPlatform = barrier && !push && LdwOnPlatformDuty(bot);
    bool const shooter = state.waveGroup.count(bot->GetGUID()) != 0;
    bool const redirects = state.open.Get() && LdwRedirectsOntoHerTank(bot, state);
    if (redirects && Usable(bot, boss) && (!melee || bot->IsWithinMeleeRange(boss)))
    {
        why = "boss";
        return boss;
    }

    Unit* best = nullptr;
    int bestTier = 0;
    bool capped = false;
    bool fresh = false;
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!Usable(bot, add))
            continue;

        int tier = meleeOnWaves ? MeleeBarrierTier(add) : AddTier(add, physical);
        if (tier >= 0 && shooter && !LdwIsAdherent(add))
            tier += LDW_SHOOTER_LATER;
        if (tier < 0 || (onBarrier && !OnlyRangedCanTake(add, physical)) ||
            (fromPlatform && !LdwPlatformReaches(bot, state, add)) || (melee && LdwIsDeformed(add)) ||
            (meleeOnWaves && add != current && StillWalkingIn(state, boss, add)) || LdwLeavesWaveAdd(bot, state, add))
            continue;

        if (LdwCappedOnAdd(bot, add, add == current))
        {
            capped = true;
            continue;
        }

        if (LdwFreshFanatic(state, add))
        {
            fresh = true;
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
    RaidObs::NoteDerived(bot, "ldw.fresh", fresh ? "1" : "0");
    if (best)
    {
        why = AddName(best);
        return best;
    }

    if (push)
    {
        why = "push";
        return nullptr;
    }

    if (state.open.Get() && !redirects && IsDutyBot(bot))
    {
        why = "open";
        return nullptr;
    }

    if (Usable(bot, boss))
    {
        why = "boss";
        return boss;
    }

    return nullptr;
}

bool IsFanatic(Unit* add)
{
    switch (add->GetEntry())
    {
        case NPC_LDW_CULT_FANATIC:
        case NPC_LDW_DEFORMED_FANATIC:
        case NPC_LDW_REANIMATED_FANATIC:
            return true;
        default:
            return false;
    }
}

bool LooseBefore(Player* bot, Creature* add, Creature* best)
{
    if (!best)
        return true;

    if (LdwDeformedOnNonTank(add) != LdwDeformedOnNonTank(best))
        return LdwDeformedOnNonTank(add);

    if (IsFanatic(add) != IsFanatic(best))
        return IsFanatic(add);

    return bot->GetExactDist2d(add) < bot->GetExactDist2d(best);
}

bool TakesAdds(Player* tank, Creature* boss, LdwState const& state, std::vector<Player*> const& tanks)
{
    if (!boss->HasAura(SPELL_LDW_MANA_BARRIER) && (boss->GetVictim() == tank || state.pickup.Get() == tank->GetGUID()))
        return false;

    return LdwJobOf(tank, boss, tanks) != LdwTankJob::Boss;
}

Player* DeformedTaunter(Creature* boss, LdwState const& state, Creature* add, std::vector<Player*> const& tanks)
{
    Player* pick = nullptr;
    bool pickKites = false;
    for (Player* tank : tanks)
    {
        PlayerbotAI* tankAI = GET_PLAYERBOT_AI(tank);
        if (!tankAI || tank->GetExactDist2d(add) > LDW_TAUNT_RANGE || !TakesAdds(tank, boss, state, tanks) ||
            !EncounterHelpers::ClassTauntReady(tankAI))
            continue;

        bool const kites = LdwDeformedOn(tankAI) != nullptr;
        if (!pick || (kites != pickKites ? !kites : tank->GetExactDist2d(add) < pick->GetExactDist2d(add)))
        {
            pick = tank;
            pickKites = kites;
        }
    }

    return pick;
}

Unit* TankPick(PlayerbotAI* botAI, Creature* boss, LdwState const& state, Unit* current, char const*& why)
{
    Player* bot = botAI->GetBot();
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

    if (!barrier && state.pickup.Get() == bot->GetGUID() && Usable(bot, boss))
    {
        why = "pickup";
        return boss;
    }

    bool const waveTank = state.addTank == bot->GetGUID();
    bool const hers = LdwJobOf(bot, boss, tanks) == LdwTankJob::Boss || !state.addTank.IsEmpty();
    if (hers && !waveTank && Usable(bot, boss))
    {
        why = "boss";
        return boss;
    }

    Creature* loose = nullptr;
    Creature* grab = nullptr;
    Creature* caster = nullptr;
    Unit* held = nullptr;
    Unit* endangered = nullptr;
    float endangeredShare = 0.0f;
    float currentShare = 0.0f;
    bool const tauntReady = EncounterHelpers::ClassTauntReady(botAI);
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!Usable(bot, add))
            continue;

        if (waveTank && LdwIsAdherent(add) && LdwWaveAdd(state, add))
        {
            if (!HeldByTank(add) && bot->GetExactDist2d(add) <= LDW_TAUNT_RANGE &&
                (!caster || bot->GetExactDist2d(add) < bot->GetExactDist2d(caster)))
                caster = add;
            continue;
        }

        if (add->GetVictim() == bot)
        {
            float const share = LdwPullShare(add, bot);
            if (add == current)
                currentShare = share;
            if (share >= LDW_TANK_RISK && share > endangeredShare)
            {
                endangered = add;
                endangeredShare = share;
            }

            if (!held || add == current || (held != current && bot->GetExactDist2d(add) < bot->GetExactDist2d(held)))
                held = add;
            continue;
        }

        if (LdwTankKeeps(add, boss, tanks))
            continue;

        bool const deformedLoose = LdwDeformedOnNonTank(add);
        if (deformedLoose && !tauntReady)
            continue;

        Player* const taunter = deformedLoose ? DeformedTaunter(boss, state, add, tanks) : nullptr;
        if (taunter && taunter != bot)
            continue;

        if (barrier && !taunter)
        {
            auto const entrance = state.entranceTank.find(add->GetGUID());
            ObjectGuid owner = entrance != state.entranceTank.end() ? entrance->second
                                                                    : LdwFanaticOwner(state, add->GetGUID());
            if (!owner)
                owner = tanks[(add->GetPositionY() < boss->GetPositionY() ? 0 : 1) % tanks.size()]->GetGUID();
            if (owner != bot->GetGUID())
                continue;
        }

        if (LooseBefore(bot, add, loose))
            loose = add;
        if (bot->GetExactDist2d(add) <= LDW_TAUNT_RANGE && LooseBefore(bot, add, grab))
            grab = add;
    }

    if (grab && tauntReady)
    {
        why = "loose";
        return grab;
    }

    if (endangered)
    {
        if (currentShare >= LDW_TANK_RISK && endangeredShare < currentShare + LDW_TANK_RISK_MARGIN)
            endangered = current;

        why = "threat";
        return endangered;
    }

    if (loose)
    {
        why = "loose";
        return loose;
    }

    if (caster && tauntReady && LdwNextWaveMs(state) > LDW_TAUNT_COOLDOWN_MS)
    {
        why = "loose";
        return caster;
    }

    if (held)
    {
        why = "held";
        return held;
    }

    if (state.push.Get())
    {
        why = "push";
        return nullptr;
    }

    if (Usable(bot, boss))
    {
        why = "boss";
        return boss;
    }

    return nullptr;
}

Creature* IdleSpotRisen(Player* bot, LdwState const& state, Creature* spot, Unit* current)
{
    if (!IsHeroic(bot) || spot->GetEntry() == NPC_LDW_REANIMATED_ADHERENT || LdwCastingKickable(spot))
        return nullptr;

    Creature* pick = nullptr;
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (!add || add->GetEntry() != NPC_LDW_REANIMATED_ADHERENT || !Usable(bot, add))
            continue;

        bool better = !pick || add == current;
        if (pick && pick != current && add != current)
            better = add->GetHealthPct() < pick->GetHealthPct() ||
                     (add->GetHealthPct() == pick->GetHealthPct() && add->GetGUID() < pick->GetGUID());

        if (better)
            pick = add;
    }

    return pick;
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
    Unit* const misdirected = tank ? nullptr : LdwMisdirectDuty(botAI, mdTank);
    if (misdirected && Usable(bot, misdirected))
    {
        bool const entrance = misdirected->ToCreature() &&
                              misdirected->ToCreature()->GetHomePosition().GetExactDist2d(LDW_ENTRANCE_SPAWN) <=
                                  LDW_SPAWN_MATCH;
        RaidObs::NoteDerived(bot, "ldw.target", entrance ? "entrance" : "misdirect");
        return misdirected;
    }

    Creature* shrouded = !tank && PlayerbotAI::IsMelee(bot) ? LdwShroudKickDuty(botAI) : nullptr;
    if (shrouded && Usable(bot, shrouded))
    {
        RaidObs::NoteDerived(bot, "ldw.target", "shroud");
        return shrouded;
    }

    Creature* spot = !tank && PlayerbotAI::IsMelee(bot) ? LdwSpotAdherent(botAI) : nullptr;
    if (spot && Usable(bot, spot))
    {
        LdwState const* state = LiveState(botAI);
        Creature* risen = state ? IdleSpotRisen(bot, *state, spot, CurrentTarget(botAI)) : nullptr;
        RaidObs::NoteDerived(bot, "ldw.target", risen ? "risen" : "spot");
        return risen ? risen : spot;
    }

    char const* why = "none";
    Unit* pick = GetRaidHumanSkull(botAI, &IsLdwFightUnit);
    if (pick)
        why = "skull";
    else if (LdwState const* state = LiveState(botAI))
    {
        Unit* const current = CurrentTarget(botAI);
        pick = tank ? TankPick(botAI, boss, *state, current, why) : DpsPick(bot, boss, *state, current, why);
    }

    RaidObs::NoteDerived(bot, "ldw.target", why);
    return pick;
}
}

bool LdwSwingCapped(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Unit* swing = bot->GetVictim();
    if (!swing || !IsDutyBot(bot) || !IsRaidDpsBot(bot) || !PlayerbotAI::IsMelee(bot) || !LdwBoss(botAI))
        return false;

    if (LdwCappedOnAdd(bot, swing, true))
        return true;

    LdwState const* state = swing->GetEntry() == NPC_LDW_CULT_FANATIC ? LiveState(botAI) : nullptr;
    return state && LdwFreshFanatic(*state, swing);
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
