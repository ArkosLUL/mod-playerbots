/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideHeals.h"

#include <vector>

#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "PutricideState.h"
#include "Spell.h"
#include "SpellInfo.h"

namespace IccPutricide
{
namespace
{
constexpr uint8 HEALS_ENOUGH = 2;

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

std::vector<Player*> HealFirstCandidates(PpState const& st, Player* bot)
{
    std::vector<Player*> candidates;
    for (auto const& [guid, stacks] : st.mutated)
        if (Player* holder = MemberOf(bot, guid))
            if (holder->GetHealthPct() < sPlayerbotAIConfig.MediumHealth)
                candidates.push_back(holder);

    for (Add const& cloud : st.clouds)
        if (Player* kiter = MemberOf(bot, cloud.victim))
            if (!kiter->IsFullHealth())
                candidates.push_back(kiter);

    return candidates;
}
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
    for (Player* target : HealFirstCandidates(*st, bot))
    {
        if ((best && target->GetHealthPct() >= best->GetHealthPct()) ||
            bot->GetExactDist2d(target) > sPlayerbotAIConfig.HealDistance || !bot->IsWithinLOSInMap(target))
            continue;

        if (members.empty())
            members = MembersOnMap(bot);

        if (HealsIncoming(members, bot, target) < HEALS_ENOUGH)
            best = target;
    }

    return best;
}
}
