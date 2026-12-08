/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenHeals.h"

#include <algorithm>
#include <vector>

#include "AiFactory.h"
#include "BloodQueenFear.h"
#include "BloodQueenState.h"
#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"

namespace IccBloodQueen
{
namespace
{
constexpr float PROBE_YARDS_PER_PCT = 10.0f;
constexpr uint32 SPELL_BQL_BEACON_OF_LIGHT = 53563;
constexpr int32 BEACON_REFRESH_MS = 5000;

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

int8 MirrorHealerRank(Player* member)
{
    if (!IsDutyBot(member) || !IcecrownHelpers::IsHealer(member))
        return -1;

    switch (member->getClass())
    {
        case CLASS_PALADIN:
            return 0;
        case CLASS_PRIEST:
            return AiFactory::GetPlayerSpecTab(member) == PRIEST_TAB_HOLY ? 1 : -1;
        case CLASS_SHAMAN:
            return 2;
        case CLASS_DRUID:
            return 3;
        default:
            return -1;
    }
}

Player* MirrorTank(BqlState const& st, Player* bot)
{
    for (auto const& [guid, role] : st.tank)
    {
        if (static_cast<TankRole>(role) != TankRole::Mirror)
            continue;

        Player* mirror = ObjectAccessor::GetPlayer(*bot, guid);
        if (mirror && mirror->IsAlive() && IccSameInstance(bot, mirror))
            return mirror;
    }

    return nullptr;
}

bool InHealReach(Player* bot, Player* member)
{
    return bot->GetExactDist2d(member) <= sPlayerbotAIConfig.HealDistance && bot->IsWithinLOSInMap(member);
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

void AssignMirrorHealer(BqlState& st, std::vector<Player*> const& members)
{
    Player* pick = nullptr;
    int8 pickRank = 0;
    for (Player* member : members)
    {
        int8 const rank = MirrorHealerRank(member);
        if (rank < 0)
            continue;

        if (st.mirrorHealer.count(member->GetGUID()))
            return;

        if (!pick || rank < pickRank || (rank == pickRank && member->GetGUID() < pick->GetGUID()))
        {
            pick = member;
            pickRank = rank;
        }
    }

    std::vector<ObjectGuid> const gone(st.mirrorHealer.begin(), st.mirrorHealer.end());
    for (ObjectGuid const& guid : gone)
        st.mirrorHealer.erase(guid);

    if (pick)
        st.mirrorHealer.insert(pick->GetGUID());
}

bool IsBqlMirrorHealer(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    return st && st->mirrorHealer.count(botAI->GetBot()->GetGUID());
}

Player* GetBqlMirrorHealWork(PlayerbotAI* botAI, bool urgent, bool& beacon)
{
    beacon = false;
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    if (!st || !st->mirrorHealer.count(bot->GetGUID()) || OnSideDuty(bot) || IsMindControlled(bot) ||
        (bot->getClass() == CLASS_SHAMAN && IsBqlTremorPending(botAI)))
        return nullptr;

    Player* mirror = PhaseOf(queen) == IccBqlPhase::Ground &&
                             bot->GetPowerPct(POWER_MANA) >= sPlayerbotAIConfig.LowMana
                         ? MirrorTank(*st, bot)
                         : nullptr;
    if (mirror && (mirror == bot || mirror->IsCharmed() || !InHealReach(bot, mirror)))
        mirror = nullptr;

    if (mirror && mirror->GetHealthPct() < sPlayerbotAIConfig.MediumHealth)
        return mirror;

    if (urgent)
        return nullptr;

    Player* main = bot->getClass() == CLASS_PALADIN ? MainTank(*st, bot) : nullptr;
    if (main && main != bot && InHealReach(bot, main))
    {
        Aura const* held = main->GetAura(SPELL_BQL_BEACON_OF_LIGHT, bot->GetGUID());
        if ((!held || held->GetDuration() < BEACON_REFRESH_MS) && botAI->CanCastSpell("beacon of light", main))
        {
            beacon = true;
            return main;
        }
    }

    return mirror && mirror->GetHealthPct() < sPlayerbotAIConfig.AlmostFullHealth ? mirror : nullptr;
}

bool CastBqlMirrorHeal(PlayerbotAI* botAI, Player* mirror, bool urgent)
{
    if (CastRaidThroughputHeal(botAI, mirror))
        return true;

    Player* bot = botAI->GetBot();
    if (!urgent || !bot->isMoving())
        return false;

    bot->StopMoving();
    return CastRaidThroughputHeal(botAI, mirror);
}
}
