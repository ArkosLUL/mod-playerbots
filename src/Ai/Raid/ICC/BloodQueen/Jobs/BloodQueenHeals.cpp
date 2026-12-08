/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenHeals.h"

#include <algorithm>
#include <vector>

#include "BloodQueenFear.h"
#include "BloodQueenState.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellInfo.h"

namespace IccBloodQueen
{
namespace
{
constexpr float PROBE_YARDS_PER_PCT = 10.0f;

char const* const SPREAD_HEALS[] = {"circle of healing", "wild growth", "holy shock", "riptide", "penance",
                                    "prayer of mending", "chain heal", "holy light", "nourish", "greater heal",
                                    "flash heal", "healing wave", "lesser healing wave", "flash of light",
                                    "regrowth", "healing touch"};

bool DirectHealOn(Player* caster, Player* target)
{
    Spell const* spell = caster->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!spell || spell->getState() != SPELL_STATE_PREPARING ||
        spell->m_targets.GetUnitTargetGUID() != target->GetGUID())
        return false;

    SpellInfo const* info = spell->GetSpellInfo();
    return info && info->HasEffect(SPELL_EFFECT_HEAL);
}

bool HealIncoming(std::vector<Player*> const& members, Player* bot, Player* target)
{
    return std::any_of(members.begin(), members.end(),
                       [bot, target](Player* member) { return member != bot && DirectHealOn(member, target); });
}

bool KeepsSecondHeal(BqlState const& st, Player* member)
{
    return IsTankPlayer(member) || RoleOf(st, member) != TankRole::None ||
           member->GetHealthPct() < sPlayerbotAIConfig.CriticalHealth;
}

Player* NextToHeal(BqlState const& st, Player* bot, Player* covered, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    float bestProbe = 0.0f;
    for (Player* member : members)
    {
        float const health = member->GetHealthPct();
        float const distance = bot->GetExactDist2d(member);
        if (member == covered || member->IsCharmed() || health >= sPlayerbotAIConfig.MediumHealth ||
            distance > sPlayerbotAIConfig.HealDistance)
            continue;

        float const probe = health + distance / PROBE_YARDS_PER_PCT;
        if (best && probe >= bestProbe)
            continue;

        if ((!KeepsSecondHeal(st, member) && HealIncoming(members, bot, member)) || !bot->IsWithinLOSInMap(member))
            continue;

        best = member;
        bestProbe = probe;
    }

    return best;
}

Player* SpreadTarget(PlayerbotAI* botAI, Player* bot)
{
    if (!IsDutyBot(bot) || !IcecrownHelpers::IsHealer(bot) || OnSideDuty(bot) || IsMindControlled(bot) ||
        (bot->getClass() == CLASS_SHAMAN && IsBqlTremorPending(botAI)))
        return nullptr;

    BqlState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    Unit* pick = botAI->GetAiObjectContext()->GetValue<Unit*>("party member to heal")->Get();
    Player* covered = pick ? pick->ToPlayer() : nullptr;
    if (!covered || KeepsSecondHeal(*st, covered))
        return nullptr;

    std::vector<Player*> const members = MembersOnMap(bot);
    return HealIncoming(members, bot, covered) ? NextToHeal(*st, bot, covered, members) : nullptr;
}
}

Player* GetBqlHealSpreadTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Player* target = SpreadTarget(botAI, bot);
    if (IsDutyBot(bot) && IcecrownHelpers::IsHealer(bot))
        NoteDerived(bot, "bql.healskip", target ? IcecrownHelpers::DescribeGuid(target) : "0");

    return target;
}

bool CastBqlSpreadHeal(PlayerbotAI* botAI, Player* target)
{
    for (char const* heal : SPREAD_HEALS)
        if (botAI->CanCastSpell(heal, target) && botAI->CastSpell(heal, target))
            return true;

    return false;
}
}
