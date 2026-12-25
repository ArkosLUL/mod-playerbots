/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarTargets.h"

#include <algorithm>
#include <array>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "MarrowgarState.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "ThreatManager.h"
#include "Timer.h"

namespace IccMarrowgar
{
namespace
{
constexpr std::array<uint32, 3> SPIKE_ENTRIES = {NPC_SPIKE1, NPC_SPIKE2, NPC_SPIKE3};
constexpr float BRAKE_CAP = 0.9f;
constexpr float BRAKE_RELEASE = 0.8f;

bool IsSpikeEntry(uint32 entry)
{
    return std::find(SPIKE_ENTRIES.begin(), SPIKE_ENTRIES.end(), entry) != SPIKE_ENTRIES.end();
}

bool IsLmUnit(Unit* unit)
{
    Creature* creature = unit ? unit->ToCreature() : nullptr;
    return creature && (creature->GetEntry() == NPC_LORD_MARROWGAR || IsSpikeEntry(creature->GetEntry()));
}

bool IsMeleeDpsBot(Player* player)
{
    return GET_PLAYERBOT_AI(player) && IsRaidDpsBot(player) && !PlayerbotAI::IsRanged(player);
}
}

void ReadSpikes(LmState& state, Player* bot, uint32 now)
{
    if (state.spikesRead && state.spikeMs == now)
        return;

    state.spikesRead = true;
    state.spikeMs = now;
    state.spikes.clear();
    state.spikeFar.clear();
    state.spikeHealer.clear();
    state.rangedDps.clear();

    std::vector<Creature*> spikes;
    std::vector<ObjectGuid> healerSpikes;
    std::vector<Player*> melee;
    Player* mainTank = nullptr;
    ForEachMember(bot,
                  [&](Player* member)
                  {
                      if (!member->IsAlive())
                          return;
                      if (!mainTank && PlayerbotAI::IsMainTank(member))
                          mainTank = member;

                      if (member->HasAura(SPELL_LM_IMPALED))
                      {
                          Unit* base = member->GetVehicleBase();
                          Creature* spike = base ? base->ToCreature() : nullptr;
                          if (spike && spike->IsAlive() && IsSpikeEntry(spike->GetEntry()))
                          {
                              spikes.push_back(spike);
                              if (PlayerbotAI::IsHeal(member))
                                  healerSpikes.push_back(spike->GetGUID());
                          }
                          return;
                      }

                      if (IsMeleeDpsBot(member))
                          melee.push_back(member);
                      else if (GET_PLAYERBOT_AI(member) && IsRaidDpsBot(member))
                          state.rangedDps.push_back(member->GetGUID());
                  });
    std::sort(spikes.begin(), spikes.end(), IccGuidLess());
    std::sort(state.rangedDps.begin(), state.rangedDps.end());

    for (Creature* spike : spikes)
    {
        bool const sliced = mainTank && spike->GetExactDist2d(mainTank) <= LM_SLICE_KEEPOUT;
        bool const reached = std::any_of(melee.begin(), melee.end(), [spike](Player* member)
                                         { return member->GetExactDist2d(spike) <= LM_MELEE_SPIKE_REACH; });
        state.spikes.push_back(spike->GetGUID());
        state.spikeFar.push_back(sliced || !reached);
        state.spikeHealer.push_back(std::find(healerSpikes.begin(), healerSpikes.end(), spike->GetGUID()) !=
                                    healerSpikes.end());
    }
}

void UpdateBrake(LmState& state, Player* bot, Creature* boss)
{
    bool hold = false;
    if (IcecrownHelpers::IsDutyBot(bot) && IsRaidDpsBot(bot))
    {
        ThreatManager& threat = boss->GetThreatMgr();
        Unit* victim = boss->GetVictim();
        Player* held = victim ? victim->ToPlayer() : nullptr;
        float top = 0.0f;
        if (held && held != bot && held->IsAlive() && IcecrownHelpers::IsTankPlayer(held))
            top = threat.GetThreat(held);
        else
            ForEachMember(bot,
                          [&](Player* member)
                          {
                              if (member != bot && member->IsAlive() && IcecrownHelpers::IsTankPlayer(member))
                                  top = std::max(top, threat.GetThreat(member));
                          });

        float const own = threat.GetThreat(bot);
        float const share = state.brake.count(bot->GetGUID()) ? BRAKE_RELEASE : BRAKE_CAP;
        hold = top > 0.0f && own > 0.0f && own >= share * top;
    }

    if (hold)
        state.brake.insert(bot->GetGUID());
    else
        state.brake.erase(bot->GetGUID());
}

bool IsLmBraked(PlayerbotAI* botAI)
{
    LmState const* state = LiveState(botAI);
    return state && state->brake.count(botAI->GetBot()->GetGUID());
}

bool IsLmOpening(PlayerbotAI* botAI)
{
    LmState const* state = LiveState(botAI);
    return state && (state->sliceWindow == 0 ||
                     (state->sliceWindow == 1 && state->sliceArmed && UntilMs(state->sliceOpenMs, getMSTime()) > 0));
}

bool IsLmOffTankTauntHeld(PlayerbotAI* botAI)
{
    LmState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || static_cast<IccLmDuty>(DutyOf(*state, bot->GetGUID())) != IccLmDuty::OffTank)
        return false;

    Player* mainTank = GetMainTank(bot);
    return mainTank && mainTank != bot;
}

bool IsLmTricksOffTank(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_ROGUE || !IcecrownHelpers::IsDutyBot(bot) || !IsLmLive(botAI))
        return false;

    Unit* pick = botAI->GetAiObjectContext()->GetValue<Unit*>("tricks of the trade target")->Get();
    Player* player = pick ? pick->ToPlayer() : nullptr;
    return !player || !IcecrownHelpers::IsTankPlayer(player);
}

char const* GetLmBrakeCleaveBuff(PlayerbotAI* botAI)
{
    static char const* const buffs[] = {"blade flurry", "sweeping strikes"};
    if (!IsLmBraked(botAI))
        return nullptr;

    for (char const* buff : buffs)
        if (botAI->HasAura(buff, botAI->GetBot()))
            return buff;

    return nullptr;
}

namespace
{
void NoteSpike(Player* bot, char const* rule)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "lm.spike", rule);
}
}

Unit* GetLmTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->HasAura(SPELL_LM_IMPALED))
        return nullptr;

    bool const dps = IsRaidDpsBot(bot);
    if (!dps && !IcecrownHelpers::IsTankPlayer(bot))
        return nullptr;

    Creature* boss = GetLmBoss(botAI);
    LmState const* state = boss ? LiveState(botAI) : nullptr;
    if (!state)
        return nullptr;

    if (!dps)
    {
        auto const duty = static_cast<IccLmDuty>(DutyOf(*state, bot->GetGUID()));
        return duty == IccLmDuty::MainTank || duty == IccLmDuty::OffTank ? boss : nullptr;
    }

    bool const braked = state->brake.count(bot->GetGUID()) != 0;
    auto const onBoss = [bot, boss, braked]() -> Unit*
    {
        NoteSpike(bot, braked ? "brake" : "boss");
        return braked ? nullptr : boss;
    };

    if (Unit* skull = GetRaidHumanSkull(botAI, &IsLmUnit))
        if (!braked || skull != boss)
        {
            NoteSpike(bot, "skull");
            return skull;
        }

    Map* map = bot->GetMap();
    bool const storm = !state->spikes.empty() && ReadPhase(boss) != IccLmPhase::Normal;
    float const stormReach = PlayerbotAI::IsRanged(bot) ? LM_RANGED_SPIKE_REACH : LM_MELEE_SPIKE_REACH;
    std::vector<Creature*> spikes;
    std::vector<Creature*> farSpikes;
    std::vector<Creature*> healerSpikes;
    for (size_t i = 0; i < state->spikes.size(); ++i)
    {
        Creature* spike = map->GetCreature(state->spikes[i]);
        if (!spike || !spike->IsAlive() || (storm && bot->GetExactDist2d(spike) > stormReach))
            continue;

        spikes.push_back(spike);
        if (state->spikeFar[i])
            farSpikes.push_back(spike);
        if (state->spikeHealer[i])
            healerSpikes.push_back(spike);
    }

    if (spikes.empty())
        return onBoss();

    if (!PlayerbotAI::IsRanged(bot))
    {
        Player* mainTank = GetMainTank(bot);
        Creature* pick = nullptr;
        bool pickHealer = false;
        for (Creature* spike : spikes)
        {
            if (bot->GetExactDist2d(spike) > LM_MELEE_SPIKE_REACH ||
                (storm && spike->GetExactDist2d(ICC_LM_BOSS_SPOT) > LM_STORM_INSIDE) ||
                (mainTank && spike->GetExactDist2d(mainTank) <= LM_SLICE_KEEPOUT))
                continue;

            bool const healer = std::find(healerSpikes.begin(), healerSpikes.end(), spike) != healerSpikes.end();
            if (!pick || (healer && !pickHealer) ||
                (healer == pickHealer && bot->GetExactDist2d(spike) < bot->GetExactDist2d(pick)))
            {
                pick = spike;
                pickHealer = healer;
            }
        }

        if (!pick)
            return onBoss();

        NoteSpike(bot, pickHealer ? "healer" : "melee");
        return pick;
    }

    std::vector<Creature*> const& pool = !healerSpikes.empty() ? healerSpikes
                                         : farSpikes.empty()   ? spikes
                                                               : farSpikes;
    int32 const index = IndexOf(state->rangedDps, bot->GetGUID());
    if (index < 0)
        return onBoss();

    std::vector<size_t> const sizes = IccBalancedGroupSizes(state->rangedDps.size(), pool.size());
    size_t const bucket = IccAssignedBucketIndex(static_cast<size_t>(index), sizes);
    NoteSpike(bot, !healerSpikes.empty() ? "healer" : farSpikes.empty() ? "spread" : "far");
    return pool[std::min(bucket, pool.size() - 1)];
}
}
