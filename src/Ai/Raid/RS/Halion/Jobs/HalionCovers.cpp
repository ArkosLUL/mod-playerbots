/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionCovers.h"

#include <algorithm>
#include <utility>

#include "HalionAuras.h"
#include "HalionCarriers.h"
#include "HalionCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Volley;

constexpr float COVER_LEAD = 1.0f;
constexpr float COVER_LATEST = 4.0f;
constexpr float LOW_RAID_PCT = 50.0f;
constexpr float SACRIFICE_MIN_PCT = 50.0f;
constexpr uint32 DEAL_LASTS_MS = 14000;
constexpr uint32 DEAL_APART_MS = 15000;
constexpr float CHANNEL_FROM = 1.0f;
constexpr float CHANNEL_CALM = 8.0f;
constexpr float CHANNEL_KEEP = 4.0f;
constexpr float CHANNEL_STANDS = 3.0f;

float HealthOf(std::vector<Player*> const& members)
{
    float sum = 0.0f;
    for (Player* member : members)
        sum += member->GetHealthPct();

    return members.empty() ? 100.0f : sum / static_cast<float>(members.size());
}

bool CarrierInside(HalionState const& state)
{
    return std::any_of(state.carriers.begin(), state.carriers.end(),
                       [](auto const& entry) { return entry.second.realm == HalionRealm::Twilight; });
}

bool CoverReady(HalionState const& state, Player* member, RaidCover cover)
{
    PlayerbotAI* ai = IsDutyBot(member) ? GET_PLAYERBOT_AI(member) : nullptr;
    uint32 const spellId = RaidCoverSpellId(ai, cover);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || CarrierOf(state, member) || member->GetSpellHistory()->HasCooldown(spellId) ||
        info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
        return false;

    if (info->PowerType == POWER_MANA &&
        static_cast<int32>(member->GetPower(POWER_MANA)) < info->CalcPowerCost(member, info->GetSchoolMask()))
        return false;

    if (cover == RaidCover::AuraMastery)
        return RunsHalionAura(member, HalionRealm::Twilight);

    return cover != RaidCover::DivineSacrifice ||
           (RaidHasDivineGuardian(member) && member->GetHealthPct() >= SACRIFICE_MIN_PCT);
}

Player* PickCoverer(HalionState const& state, std::vector<Player*> const& members, RaidCover cover)
{
    auto const rank = [cover](Player* member)
    { return std::make_pair(IsRaidCoverChannel(cover) && !IsHealer(member), member->GetGUID()); };

    Player* best = nullptr;
    for (Player* member : members)
        if (CoverReady(state, member, cover) && (!best || rank(member) < rank(best)))
            best = member;

    return best;
}

void DropCovers(HalionState& state, Player* bot, uint32 now)
{
    std::vector<ObjectGuid> done;
    bool const over = !state.twilight.active || getMSTimeDiff(state.coverMs, now) >= DEAL_LASTS_MS;
    for (auto const& [guid, cover] : state.cover)
    {
        Player* holder = PlayerOf(bot, guid);
        if (over || !holder || RealmOf(holder) != HalionRealm::Twilight)
            done.push_back(guid);
    }

    for (ObjectGuid const& guid : done)
        state.cover.erase(guid);
}
}

void UpdateCovers(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    DropCovers(state, bot, now);
    if (!state.twilight.active || !state.cover.empty() ||
        (state.coverMs && getMSTimeDiff(state.coverMs, now) < DEAL_APART_MS))
        return;

    std::vector<Player*> const inside = LivingIn(members, HalionRealm::Twilight);
    Volley const volley = VolleyOf(state, now);
    bool const volleyDue = volley.startsIn <= COVER_LEAD && volley.endsIn > COVER_LATEST;
    bool const low = HealthOf(inside) < LOW_RAID_PCT;
    if (!low && !(volleyDue && (SizeOf(bot).big || CarrierInside(state))))
        return;

    for (RaidCover const cover :
         {RaidCover::AuraMastery, RaidCover::DivineSacrifice, RaidCover::DivineHymn, RaidCover::Tranquility})
        if (Player* best = PickCoverer(state, inside, cover))
        {
            state.cover.Set(best->GetGUID(), static_cast<uint32>(cover));
            state.coverMs = now;
            state.coverLow = low;
            return;
        }
}

RaidCover GetHalionRaidCover(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || CarrierOf(*state, bot))
        return RaidCover::None;

    auto const itr = state->cover.find(bot->GetGUID());
    if (itr == state->cover.end())
        return RaidCover::None;

    RaidCover const cover = static_cast<RaidCover>(itr->second);
    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    Spell const* channel = bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    if (!spellId || bot->GetSpellHistory()->HasCooldown(spellId) ||
        (channel && channel->GetSpellInfo()->Id == spellId))
        return RaidCover::None;

    if (!IsRaidCoverChannel(cover))
        return cover;

    uint32 const now = getMSTime();
    Volley const volley = VolleyOf(*state, now);
    bool const ending = volley.endsIn <= CHANNEL_FROM || volley.startsIn > CHANNEL_CALM;
    float const stands =
        RsHalionPlan::GapLasts(CutterNow(*state, now), volley, At(bot), CHANNEL_KEEP, CHANNEL_STANDS);
    return (ending || state->coverLow) && stands >= CHANNEL_STANDS ? cover : RaidCover::None;
}

bool IsHalionCoverHeld(PlayerbotAI* botAI)
{
    return LiveState(botAI) && RealmOf(botAI->GetBot()) == HalionRealm::Twilight;
}
}
