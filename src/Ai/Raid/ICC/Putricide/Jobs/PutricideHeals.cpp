/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideHeals.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "PutricideState.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace IccPutricide
{
namespace
{
constexpr uint8 HEALS_ENOUGH = 2;
constexpr uint32 REJUV_ENERGY = 92;
constexpr float REJUV_RANGE = 40.0f;

struct HealFirst
{
    Player* target;
    bool kiter;
};

bool CloudSlowed(Player* bot, Add const& cloud)
{
    Creature* unit = bot->GetMap()->GetCreature(cloud.guid);
    return unit && unit->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_REGURGITATED_OOZE, unit));
}

uint8 KiterHealsEnough(std::vector<Player*> const& members, Player* kiter)
{
    uint8 healers = 0;
    for (Player* member : members)
        if (member != kiter && IcecrownHelpers::IsHealer(member))
            ++healers;

    return std::min(HEALS_ENOUGH, static_cast<uint8>(healers / 2));
}

bool DirectHealOn(Player* caster, Player* target)
{
    Spell const* spell = caster->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!spell || spell->getState() != SPELL_STATE_PREPARING ||
        spell->m_targets.GetUnitTargetGUID() != target->GetGUID())
        return false;

    SpellInfo const* info = spell->GetSpellInfo();
    return info && info->HasEffect(SPELL_EFFECT_HEAL);
}

uint8 HealsIncoming(std::vector<Player*> const& members, Player* bot, Player* target)
{
    uint8 heals = 0;
    for (Player* member : members)
        if (member != bot && DirectHealOn(member, target))
            ++heals;

    return heals;
}

std::vector<HealFirst> HealFirstCandidates(PpState const& st, Player* bot)
{
    std::vector<HealFirst> candidates;
    for (auto const& [guid, stacks] : st.mutated)
        if (Player* holder = MemberOf(bot, guid))
            if (holder->GetHealthPct() < sPlayerbotAIConfig.MediumHealth)
                candidates.push_back({holder, false});

    for (Add const& cloud : st.clouds)
        if (Player* kiter = MemberOf(bot, cloud.victim))
            if (!kiter->IsFullHealth() && CloudSlowed(bot, cloud))
                candidates.push_back({kiter, true});

    return candidates;
}

bool MayRejuv(PpState const& st, Player* member)
{
    return member->IsAlive() && IsDutyBot(member) && member->getClass() == CLASS_DRUID && PlayerbotAI::IsHeal(member) &&
           !RiddenAbomination(member) && member->GetGUID() != st.driver.Get() && !KiteCloud(st, member) &&
           !IsVictimOf(st.oozes, member->GetGUID());
}
}

void UpdateRejuver(PpState& st, std::vector<Player*> const& members)
{
    Player* pick = nullptr;
    if (st.phase < 3 && !st.abomination.IsEmpty())
        for (Player* member : members)
            if (MayRejuv(st, member) && (!pick || IccGuidLess()(member, pick)))
                pick = member;

    st.rejuver = pick ? pick->GetGUID() : ObjectGuid::Empty;
}

Unit* GetPpRejuvTarget(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || st->phase >= 3 || st->rejuver.Get() != bot->GetGUID() || st->abomEnergy >= REJUV_ENERGY ||
        !MayRejuv(*st, bot))
        return nullptr;

    Creature* abo = bot->GetMap()->GetCreature(st->abomination);
    if (!abo || !abo->IsAlive() || abo->GetCharmerGUID().IsEmpty() || !bot->IsWithinDistInMap(abo, REJUV_RANGE) ||
        !bot->IsWithinLOSInMap(abo) || botAI->HasAura("rejuvenation", abo, false, true))
        return nullptr;

    return abo;
}

Player* GetPpHealFirst(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || (st->mutated.empty() && st->clouds.empty()) || !bot->IsAlive() || !IsDutyBot(bot) ||
        !IcecrownHelpers::IsHealer(bot) || RiddenAbomination(bot) || KiteCloud(*st, bot))
        return nullptr;

    std::vector<Player*> members;
    Player* best = nullptr;
    for (HealFirst const& candidate : HealFirstCandidates(*st, bot))
    {
        Player* target = candidate.target;
        if ((best && target->GetHealthPct() >= best->GetHealthPct()) ||
            bot->GetExactDist2d(target) > sPlayerbotAIConfig.HealDistance || !bot->IsWithinLOSInMap(target))
            continue;

        if (members.empty())
            members = MembersOnMap(bot);

        uint8 const enough = candidate.kiter ? KiterHealsEnough(members, target) : HEALS_ENOUGH;
        if (HealsIncoming(members, bot, target) < enough)
            best = target;
    }

    return best;
}
}
