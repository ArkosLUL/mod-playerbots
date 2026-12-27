/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionBurst.h"

#include <algorithm>
#include <array>
#include <cstddef>

#include "EncounterHelpers.h"
#include "HalionCommon.h"
#include "HalionPortals.h"
#include "HalionRoles.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellHistory.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
constexpr uint32 PACE_SAMPLE_MS = 1000;
constexpr uint32 PACE_OVER_MS = 10000;
constexpr uint32 PACE_LEAST_MS = 4000;
constexpr float PACE_SLOWEST = 0.02f;
constexpr float FIRST_CHANGE_PCT = 75.0f;
constexpr float SECOND_CHANGE_PCT = 50.0f;
constexpr float LEAVERS_FROM = 20.0f;
constexpr uint32 LEAVERS_EVERY_MS = 1000;
constexpr uint32 CROSSING_LASTS_MS = 20000;
constexpr float BERSERK_AFTER = 480.0f;
constexpr float TRINKET_COOLDOWN = 120.0f;
constexpr float TINKER_COOLDOWN = 60.0f;
constexpr float TANK_DWELL = static_cast<float>(EncounterHelpers::BURST_TANK_HOLD_MS) / 1000.0f;
constexpr std::array<char const*, 3> BURST_NAMES = {"open", "before", "crossing"};

float Seconds(uint32 from, uint32 to) { return static_cast<float>(getMSTimeDiff(from, to)) / 1000.0f; }

void SamplePace(HalionPace& pace, HalionStage stage, HalionDragon const& dragon, uint32 now)
{
    if (pace.stage != stage || !dragon.active || !dragon.victim)
        pace = HalionPace{};

    pace.stage = stage;
    if (!dragon.active || !dragon.victim)
        return;

    if (pace.seen.empty() || getMSTimeDiff(pace.seen.back().first, now) >= PACE_SAMPLE_MS)
        pace.seen.emplace_back(now, dragon.healthPct);

    auto const fresh = std::find_if(pace.seen.begin(), pace.seen.end(), [now](auto const& sample)
                                    { return getMSTimeDiff(sample.first, now) <= PACE_OVER_MS; });
    pace.seen.erase(pace.seen.begin(), fresh);
    if (pace.seen.empty() || getMSTimeDiff(pace.seen.front().first, now) < PACE_LEAST_MS)
        return;

    pace.known = true;
    pace.perSecond = (pace.seen.front().second - dragon.healthPct) / Seconds(pace.seen.front().first, now);
}

HalionBurst BurstFor(HalionState const& state, Player* bot, HalionMine& mine, uint32 now)
{
    if (!IsDutyBot(bot) || state.burn)
        return HalionBurst::Open;

    auto const side = state.side.find(bot->GetGUID());
    bool const elsewhere = side != state.side.end() && side->second != RealmOf(bot);
    bool const crossing = state.stage == HalionStage::Twilight ||
                          (state.stage == HalionStage::Both && getMSTimeDiff(state.stageMs, now) < CROSSING_LASTS_MS);
    if (elsewhere && crossing)
        return HalionBurst::Crossing;

    if (state.stage == HalionStage::Both || !state.pace.changes || !ChangesRealm(state, bot))
        return HalionBurst::Open;

    RsHalionPlan::Lull const lull{state.pace.changeIn, SecondsAway(state, bot, now)};
    mine.burstDelay = lull.startsIn + lull.lasts + TANK_DWELL;
    return RsHalionPlan::BurstWasted(lull, mine.burst == HalionBurst::Before) ? HalionBurst::Before
                                                                              : HalionBurst::Open;
}

uint32 SpellOf(PlayerbotAI* botAI, std::string const& name)
{
    return botAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
}

float CooldownOf(PlayerbotAI* botAI, std::string const& name)
{
    if (name == "offensive potion")
        return 0.0f;

    if (name == "use trinket")
        return TRINKET_COOLDOWN;

    if (name == "use tinker")
        return TINKER_COOLDOWN;

    return static_cast<float>(EncounterHelpers::SpellCooldownMs(botAI->GetBot(), SpellOf(botAI, name))) / 1000.0f;
}
}

void UpdatePace(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    HalionPace& pace = state.pace;
    bool const inside = state.stage == HalionStage::Twilight;
    HalionDragon const& dragon = inside ? state.twilight : state.physical;
    SamplePace(pace, state.stage, dragon, now);

    pace.left = std::max(BERSERK_AFTER - Seconds(state.startedMs, now), 0.0f);
    pace.changes = pace.known && pace.perSecond > PACE_SLOWEST && state.stage != HalionStage::Both;
    if (!pace.changes)
        return;

    float const goal = inside ? SECOND_CHANGE_PCT : FIRST_CHANGE_PCT;
    pace.left = std::min(pace.left, dragon.healthPct / pace.perSecond);
    pace.changeIn = std::max(dragon.healthPct - goal, 0.0f) / pace.perSecond;
    if (!inside || (pace.changeIn > LEAVERS_FROM && dragon.healthPct > LEAVERS_KNOWN_PCT) ||
        (state.leaversMs && getMSTimeDiff(state.leaversMs, now) < LEAVERS_EVERY_MS))
        return;

    state.leaversMs = now;
    ForecastLeavers(state, bot, members);
}

void UpdateBurst(HalionState& state, Player* bot, uint32 now)
{
    HalionMine& mine = state.mine[bot->GetGUID()];
    mine.burst = BurstFor(state, bot, mine, now);
    if (PlayerbotAI::IsDps(bot))
        NoteDerived(bot, "hal.burst", BURST_NAMES[static_cast<std::size_t>(mine.burst)]);
    if (mine.burst != HalionBurst::Before)
        NoteDerived(bot, "hal.burstlet", "");
}

RaidBurstWindow HalionBurstWindow(PlayerbotAI* botAI)
{
    HalionMine const* mine = LiveState(botAI) ? MineOf(botAI->GetBot()) : nullptr;
    RaidBurstWindow window;
    window.allowAll = !mine || mine->burst == HalionBurst::Open;
    return window;
}

bool IsHalionBurstHeld(Player* player)
{
    HalionMine const* mine = MineOf(player);
    return mine && mine->burst != HalionBurst::Open;
}

bool HalionHoldCostsUse(PlayerbotAI* botAI, Player* held, std::string const& name)
{
    HalionState const* state = LiveState(botAI);
    HalionMine const* mine = state ? MineOf(held) : nullptr;
    if (!mine || mine->burst != HalionBurst::Before ||
        botAI->GetBot()->GetSpellHistory()->HasCooldown(SpellOf(botAI, name)) ||
        !RsHalionPlan::DelayCostsUse(mine->burstDelay, state->pace.left, CooldownOf(botAI, name)))
        return false;

    NoteDerived(botAI->GetBot(), "hal.burstlet", name);
    return true;
}
}
