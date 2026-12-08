/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingInfest.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "Timer.h"

namespace IccLichKing
{
namespace
{
constexpr uint32 INFEST_SPELLS[] = {70541, 73779, 73780, 73781};
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;
constexpr uint32 FIRST_INFEST_MS = 5000;
constexpr uint32 INFEST_EVERY_MS = 22500;
constexpr uint32 INFEST_CAST_MS = 2000;
constexpr uint32 SHIELD_LEAD_MS = 8000;
constexpr uint32 INFEST_LATE_MS = 5000;

Spell* InfestCast(Creature* boss)
{
    Spell* spell = boss->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!spell)
        return nullptr;

    for (uint32 const id : INFEST_SPELLS)
        if (spell->m_spellInfo->Id == id)
            return spell;

    return nullptr;
}

bool ShieldWindow(LkState const& st, uint32 now)
{
    if (st.phase != IccLichKingPhaseId::One || !st.pullMs)
        return false;

    if (st.infestCasting)
        return true;

    uint32 const since = getMSTimeDiff(st.infestMs ? st.infestMs : st.pullMs, now);
    uint32 const land = (st.infestMs ? INFEST_EVERY_MS : FIRST_INFEST_MS) + INFEST_CAST_MS;
    return since + SHIELD_LEAD_MS >= land && since <= land + INFEST_LATE_MS;
}
}

void UpdateInfest(LkState& st, Creature* boss, uint32 now)
{
    Spell* cast = InfestCast(boss);
    st.infestCasting = cast != nullptr;
    if (cast)
        st.infestMs = now - static_cast<uint32>(std::max(0, cast->GetCastTime() - cast->GetCastTimeRemaining()));

    st.infest = static_cast<uint8>(ShieldWindow(st, now));
}

Unit* GetLkInfestShieldTarget(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !st->infest.Get() || bot->getClass() != CLASS_PRIEST || !IsLkDutyBot(bot) || UnableToAct(bot))
        return nullptr;

    uint32 const shield = SpellIdOf(botAI, "power word: shield");
    SpellInfo const* info = KnownReady(bot, shield);
    if (!info)
        return nullptr;

    float const range = info->GetMaxRange(true, bot);
    Player* lowest = nullptr;
    for (Player* member : LkMembersOnMap(bot))
    {
        if (lowest && (member->GetHealth() > lowest->GetHealth() ||
                       (member->GetHealth() == lowest->GetHealth() && lowest->GetGUID() < member->GetGUID())))
            continue;

        if (member->GetVehicle() || member->HasAura(SPELL_WEAKENED_SOUL) ||
            (member != bot && (bot->GetExactDist(member) > range || !bot->IsWithinLOSInMap(member))))
            continue;

        lowest = member;
    }

    if (!lowest || !botAI->CanCastSpell(shield, lowest))
        return nullptr;

    spellId = shield;
    return lowest;
}
}
