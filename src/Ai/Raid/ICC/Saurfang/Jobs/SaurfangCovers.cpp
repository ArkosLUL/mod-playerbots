/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangCovers.h"

#include <algorithm>
#include <iterator>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SaurfangState.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccSaurfang
{
namespace
{
constexpr uint32 SPELL_DBS_DEVOTION_AURA = 465;
constexpr uint32 COVER_FRENZY_POWER = 50;
constexpr uint32 COVER_CLAIM_MS = 3000;
constexpr float COVER_SACRIFICE_MIN_PCT = 50.0f;

struct CoverStep
{
    RaidCover cover;
    uint32 runMs;
    bool frenzyOnly;
};

constexpr CoverStep ROTATION[] = {
    {RaidCover::DivineSacrifice, 6000, false},
    {RaidCover::AuraMastery, 6000, false},
    {RaidCover::DivineHymn, 8000, true},
};

size_t StepOf(RaidCover cover)
{
    for (size_t i = 0; i < std::size(ROTATION); ++i)
        if (ROTATION[i].cover == cover)
            return i;

    return std::size(ROTATION);
}

uint32 CoverId(Player* member, RaidCover cover)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    return memberAI ? RaidCoverSpellId(memberAI, cover) : 0;
}

bool CoverReady(Player* member, RaidCover cover)
{
    if (!IsDutyBot(member) || !member->IsAlive())
        return false;

    switch (cover)
    {
        case RaidCover::DivineSacrifice:
            if (member->getClass() != CLASS_PALADIN || !RaidHasDivineGuardian(member) ||
                member->GetHealthPct() < COVER_SACRIFICE_MIN_PCT)
                return false;
            break;
        case RaidCover::AuraMastery:
            if (member->getClass() != CLASS_PALADIN ||
                !member->GetAuraOfRankedSpell(SPELL_DBS_DEVOTION_AURA, member->GetGUID()))
                return false;
            break;
        case RaidCover::DivineHymn:
            if (member->getClass() != CLASS_PRIEST || !PlayerbotAI::IsHeal(member))
                return false;
            break;
        default:
            return false;
    }

    uint32 const spellId = CoverId(member, cover);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && !member->GetSpellHistory()->HasCooldown(spellId) && IcecrownHelpers::CanPayFor(member, info) &&
           info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK;
}

bool InCoverWindow(Creature* boss)
{
    uint32 const power = boss->GetPower(POWER_ENERGY);
    return boss->HasAura(SPELL_DBS_FRENZY) ? power > COVER_FRENZY_POWER : power >= DBS_BLOOD_POWER_PEAK;
}
}

void UpdateCovers(DbsState& state, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    auto const memberOf = [&members](ObjectGuid guid) -> Player*
    {
        auto const found =
            std::find_if(members.begin(), members.end(), [guid](Player* p) { return p->GetGUID() == guid; });
        return found == members.end() ? nullptr : *found;
    };

    bool const window = InCoverWindow(boss);
    std::vector<ObjectGuid> released;
    for (auto const& [holder, cover] : state.cover.Raw())
    {
        Player* member = memberOf(holder);
        uint32 const spellId = member ? CoverId(member, cover) : 0;
        size_t const step = StepOf(cover);
        if (spellId && step < std::size(ROTATION) && member->GetSpellHistory()->HasCooldown(spellId))
        {
            state.coverRunning = true;
            state.coverEndsMs = now + ROTATION[step].runMs;
            state.coverLast = cover;
            released.push_back(holder);
            continue;
        }

        auto const since = state.coverSince.find(holder);
        bool const stale =
            since == state.coverSince.end() || getMSTimeDiff(since->second, now) > COVER_CLAIM_MS;
        if (stale)
            state.coverLast = cover;

        if (stale || !window || !member || !member->IsAlive())
            released.push_back(holder);
    }
    for (ObjectGuid const& holder : released)
    {
        state.cover.erase(holder);
        state.coverSince.erase(holder);
    }

    if (state.coverRunning && static_cast<int32>(state.coverEndsMs - now) > 0)
        return;

    state.coverRunning = false;
    if (!window || !state.cover.empty())
        return;

    bool const frenzy = boss->HasAura(SPELL_DBS_FRENZY);
    size_t const last = StepOf(state.coverLast);
    size_t const first = last < std::size(ROTATION) ? last + 1 : 0;
    for (size_t k = 0; k < std::size(ROTATION); ++k)
    {
        CoverStep const& step = ROTATION[(first + k) % std::size(ROTATION)];
        if (step.frenzyOnly && !frenzy)
            continue;

        Player* best = nullptr;
        for (Player* member : members)
            if (CoverReady(member, step.cover) && (!best || member->GetGUID() < best->GetGUID()))
                best = member;

        if (best)
        {
            state.cover.Set(best->GetGUID(), step.cover);
            state.coverSince[best->GetGUID()] = now;
            return;
        }
    }
}

RaidCover GetDbsCover(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    if (!state || !bot->IsAlive())
        return RaidCover::None;

    auto const duty = state->cover.find(bot->GetGUID());
    if (duty == state->cover.end())
        return RaidCover::None;

    uint32 const spellId = RaidCoverSpellId(botAI, duty->second);
    return spellId && !bot->GetSpellHistory()->HasCooldown(spellId) ? duty->second : RaidCover::None;
}
}
