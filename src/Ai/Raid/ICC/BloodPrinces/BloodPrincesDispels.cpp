/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesDispels.h"

#include <unordered_set>
#include <vector>

#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace IccBloodPrinces
{
namespace
{
constexpr float DISPEL_RANGE = 30.0f;

bool CanPayFor(Player* member, SpellInfo const* info)
{
    if (info->PowerType >= static_cast<uint32>(MAX_POWERS))
        return true;

    return static_cast<int32>(member->GetPower(Powers(info->PowerType))) >=
           info->CalcPowerCost(member, info->GetSchoolMask());
}

char const* ReadyDispel(Player* member, Player* carrier)
{
    char const* name = member->getClass() == CLASS_PRIEST    ? "dispel magic"
                       : member->getClass() == CLASS_PALADIN ? "cleanse"
                                                             : nullptr;
    PlayerbotAI* memberAI = name ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!memberAI || !IsDutyBot(member) || !member->IsAlive() || member->HasUnitState(UNIT_STATE_LOST_CONTROL) ||
        member->HasUnitFlag(UNIT_FLAG_SILENCED) || member->GetExactDist(carrier) > DISPEL_RANGE)
        return nullptr;

    uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && member->HasSpell(spellId) && !member->HasSpellCooldown(spellId) && CanPayFor(member, info) &&
                   info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK &&
                   member->IsWithinLOSInMap(carrier)
               ? name
               : nullptr;
}
}

void UpdateDispel(BpcState& st, Player* bot, std::vector<Player*> const& members)
{
    uint32 const sparks = sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_GLITTERING_SPARKS, bot);
    std::unordered_set<ObjectGuid> carriers;
    for (Player* member : members)
        if (member->HasAura(sparks))
            carriers.insert(member->GetGUID());

    std::vector<ObjectGuid> cleared;
    for (auto const& entry : st.dispel)
        if (!carriers.count(entry.first))
            cleared.push_back(entry.first);

    for (ObjectGuid const& guid : cleared)
        st.dispel.erase(guid);

    for (Player* carrier : members)
    {
        if (!carriers.count(carrier->GetGUID()))
            continue;

        auto const held = st.dispel.find(carrier->GetGUID());
        if (held != st.dispel.end())
            if (Player* current = ObjectAccessor::FindPlayer(held->second))
                if (IccSameInstance(carrier, current) && ReadyDispel(current, carrier))
                    continue;

        Player* best = nullptr;
        for (Player* member : members)
            if (ReadyDispel(member, carrier) &&
                (!best || member->GetExactDist(carrier) < best->GetExactDist(carrier) ||
                 (member->GetExactDist(carrier) == best->GetExactDist(carrier) && member->GetGUID() < best->GetGUID())))
                best = member;

        if (best)
            st.dispel[carrier->GetGUID()] = best->GetGUID();
        else
            st.dispel.erase(carrier->GetGUID());
    }
}

Player* GetBpcDispelTarget(PlayerbotAI* botAI, char const*& spell)
{
    BpcState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    Player* bot = botAI->GetBot();
    uint32 const sparks = sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_GLITTERING_SPARKS, bot);
    for (auto const& [carrierGuid, dispeller] : st->dispel)
    {
        if (dispeller != bot->GetGUID())
            continue;

        Player* carrier = ObjectAccessor::FindPlayer(carrierGuid);
        if (!carrier || !IccSameInstance(bot, carrier) || !carrier->HasAura(sparks))
            continue;

        spell = ReadyDispel(bot, carrier);
        if (spell)
            return carrier;
    }

    return nullptr;
}
}
