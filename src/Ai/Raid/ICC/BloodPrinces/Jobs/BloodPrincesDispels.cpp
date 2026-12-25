/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesDispels.h"

#include <algorithm>
#include <unordered_set>
#include <vector>

#include "BloodPrincesBombs.h"
#include "BloodPrincesFlames.h"
#include "BloodPrincesPlaces.h"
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
constexpr float MASS_DISPEL_RANGE = 30.0f;
constexpr float MASS_DISPEL_RADIUS = 15.0f;
constexpr uint32 MASS_DISPEL_MAX = 10;
constexpr uint32 MASS_DISPEL_CARRIERS = 3;
constexpr char const* MASS_DISPEL = "mass dispel";

using IcecrownHelpers::CanPayFor;

bool SpellReady(Player* member, char const* name)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || !IsDutyBot(member) || !member->IsAlive() || member->HasUnitState(UNIT_STATE_LOST_CONTROL) ||
        member->HasUnitFlag(UNIT_FLAG_SILENCED))
        return false;

    uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId) &&
           CanPayFor(member, info) && info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK;
}

char const* ReadyDispel(Player* member, Player* carrier)
{
    char const* name = member->getClass() == CLASS_PRIEST    ? "dispel magic"
                       : member->getClass() == CLASS_PALADIN ? "cleanse"
                                                             : nullptr;
    return name && member->GetExactDist(carrier) <= DISPEL_RANGE && SpellReady(member, name) &&
                   member->IsWithinLOSInMap(carrier)
               ? name
               : nullptr;
}

bool MassDispelFree(BpcState const& st, Player* member)
{
    ObjectGuid const guid = member->GetGUID();
    return member->getClass() == CLASS_PRIEST && !st.hymn.count(guid) && !st.soak.count(guid) &&
           PlaceWalkOf(st, member) != PlaceWalk::Scatter && !BallChasing(st, member) && !ShotFor(st, member) &&
           SpellReady(member, MASS_DISPEL);
}

bool MassDispelReaches(Player* priest, Player* centre)
{
    return priest->GetExactDist(centre) <= MASS_DISPEL_RANGE && priest->IsWithinLOSInMap(centre);
}

uint32 Covered(Player* centre, std::vector<Player*> const& carriers)
{
    auto const inside = [centre](Player* carrier) { return carrier->GetExactDist2d(centre) <= MASS_DISPEL_RADIUS; };
    return std::min(MASS_DISPEL_MAX, static_cast<uint32>(std::count_if(carriers.begin(), carriers.end(), inside)));
}

void AssignMassDispel(BpcState& st, std::vector<Player*> const& members, std::vector<Player*> const& carriers)
{
    Player* priest = nullptr;
    Player* centre = nullptr;
    for (auto const& [held, heldCentre] : st.massDispel)
    {
        Player* other = ObjectAccessor::FindPlayer(held);
        Player* on = other ? ObjectAccessor::FindPlayer(heldCentre) : nullptr;
        if (on && std::find(carriers.begin(), carriers.end(), on) != carriers.end() && IccSameInstance(other, on) &&
            MassDispelFree(st, other) && MassDispelReaches(other, on) && Covered(on, carriers) >= MASS_DISPEL_CARRIERS)
        {
            priest = other;
            centre = on;
        }
    }

    if (!priest && carriers.size() >= MASS_DISPEL_CARRIERS)
    {
        uint32 bestCount = MASS_DISPEL_CARRIERS - 1;
        float bestDistance = 0.0f;
        for (Player* member : members)
        {
            if (!MassDispelFree(st, member))
                continue;

            for (Player* carrier : carriers)
            {
                uint32 const count = Covered(carrier, carriers);
                float const distance = member->GetExactDist(carrier);
                if ((count > bestCount || (count == bestCount && distance < bestDistance)) &&
                    MassDispelReaches(member, carrier))
                {
                    priest = member;
                    centre = carrier;
                    bestCount = count;
                    bestDistance = distance;
                }
            }
        }
    }

    std::vector<ObjectGuid> dropped;
    for (auto const& entry : st.massDispel)
        if (!priest || entry.first != priest->GetGUID())
            dropped.push_back(entry.first);

    for (ObjectGuid const& guid : dropped)
        st.massDispel.erase(guid);

    if (priest)
        st.massDispel[priest->GetGUID()] = centre->GetGUID();
}
}

void UpdateDispel(BpcState& st, Player* bot, std::vector<Player*> const& members)
{
    uint32 const sparks = sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_GLITTERING_SPARKS, bot);
    std::vector<Player*> carriers;
    for (Player* member : members)
        if (member->HasAura(sparks))
            carriers.push_back(member);

    AssignMassDispel(st, members, carriers);
    Player* massPriest = nullptr;
    Player* massCentre = nullptr;
    if (!st.massDispel.empty())
    {
        massPriest = ObjectAccessor::FindPlayer(st.massDispel.begin()->first);
        massCentre = ObjectAccessor::FindPlayer(st.massDispel.begin()->second);
    }

    std::unordered_set<ObjectGuid> single;
    for (Player* carrier : carriers)
        if (!massCentre || carrier->GetExactDist2d(massCentre) > MASS_DISPEL_RADIUS)
            single.insert(carrier->GetGUID());

    std::vector<ObjectGuid> cleared;
    for (auto const& entry : st.dispel)
        if (!single.count(entry.first))
            cleared.push_back(entry.first);

    for (ObjectGuid const& guid : cleared)
        st.dispel.erase(guid);

    auto const ready = [massPriest](Player* member, Player* carrier)
    { return member != massPriest && ReadyDispel(member, carrier); };
    for (Player* carrier : carriers)
    {
        if (!single.count(carrier->GetGUID()))
            continue;

        auto const held = st.dispel.find(carrier->GetGUID());
        if (held != st.dispel.end())
            if (Player* current = ObjectAccessor::FindPlayer(held->second))
                if (IccSameInstance(carrier, current) && ready(current, carrier))
                    continue;

        Player* best = nullptr;
        for (Player* member : members)
            if (ready(member, carrier) &&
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
    auto const mass = st->massDispel.find(bot->GetGUID());
    if (mass != st->massDispel.end())
    {
        Player* centre = ObjectAccessor::FindPlayer(mass->second);
        if (centre && IccSameInstance(bot, centre) && centre->HasAura(sparks) && SpellReady(bot, MASS_DISPEL) &&
            MassDispelReaches(bot, centre))
        {
            spell = MASS_DISPEL;
            return centre;
        }
    }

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

bool IsBpcMassDispel(char const* spell) { return spell == MASS_DISPEL; }
}
