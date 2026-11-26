/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangControl.h"

#include <algorithm>
#include <iterator>
#include <vector>

#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SaurfangState.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccSaurfang
{
namespace
{
constexpr uint32 CONTROL_TIMEOUT_MS = 4000;
constexpr int32 CONTROL_HELD_MS = 1000;
constexpr float MELEE_SPELL_RANGE = 5.0f;

struct ControlSpell
{
    uint8 cls;
    char const* name;
};

constexpr ControlSpell CONTROL_SPELLS[] = {
    {CLASS_PALADIN, "hammer of justice"}, {CLASS_WARRIOR, "concussion blow"},
    {CLASS_DRUID, "bash"},                {CLASS_DEATH_KNIGHT, "chains of ice"},
    {CLASS_MAGE, "slow"},                 {CLASS_HUNTER, "concussive shot"},
    {CLASS_SHAMAN, "frost shock"},        {CLASS_WARLOCK, "curse of exhaustion"},
    {CLASS_WARRIOR, "hamstring"},         {CLASS_HUNTER, "wing clip"},
};

constexpr uint64 HOLD_MECHANICS = (1ull << MECHANIC_STUN) | (1ull << MECHANIC_ROOT) | (1ull << MECHANIC_SNARE) |
                                  (1ull << MECHANIC_DAZE) | (1ull << MECHANIC_KNOCKOUT) | (1ull << MECHANIC_FREEZE);

int32 HeldForMs(Unit* beast)
{
    int32 longest = 0;
    for (auto const& [id, application] : beast->GetAppliedAuras())
    {
        Aura const* aura = application->GetBase();
        if (aura->GetSpellInfo()->GetAllEffectsMechanicMask() & HOLD_MECHANICS)
            longest = std::max(longest, aura->GetDuration());
    }

    return longest;
}

bool CanPayFor(Player* bot, SpellInfo const* info)
{
    if (info->PowerType >= static_cast<uint32>(MAX_POWERS))
        return true;

    return static_cast<int32>(bot->GetPower(Powers(info->PowerType))) >=
           info->CalcPowerCost(bot, info->GetSchoolMask());
}

char const* ReadyControlSpell(Player* member, Unit* beast, size_t& rank)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI)
        return nullptr;

    for (size_t i = 0; i < std::size(CONTROL_SPELLS); ++i)
    {
        if (CONTROL_SPELLS[i].cls != member->getClass())
            continue;

        uint32 const spellId =
            memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", CONTROL_SPELLS[i].name)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !CanPayFor(member, info) || info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
            continue;

        float const maxRange = member->GetSpellMaxRangeForTarget(beast, info);
        float const minRange = member->GetSpellMinRangeForTarget(beast, info);
        bool const inReach = maxRange <= MELEE_SPELL_RANGE ? member->IsWithinMeleeRange(beast)
                                                           : member->IsWithinCombatRange(beast, maxRange);
        if (!inReach || (minRange > 0.0f && member->IsWithinCombatRange(beast, minRange)) ||
            !member->IsWithinLOSInMap(beast) || !memberAI->CanCastSpell(spellId, beast))
            continue;

        rank = i;
        return CONTROL_SPELLS[i].name;
    }

    return nullptr;
}
}

void UpdateControl(DbsState& state, Creature* boss, std::vector<Player*> const& members,
                   std::vector<Creature*> const& beasts, uint32 now)
{
    auto const memberOf = [&members](ObjectGuid guid) -> Player*
    {
        auto const found =
            std::find_if(members.begin(), members.end(), [guid](Player* p) { return p->GetGUID() == guid; });
        return found == members.end() ? nullptr : *found;
    };
    auto const beastOf = [&beasts](ObjectGuid guid) -> Creature*
    {
        auto const found =
            std::find_if(beasts.begin(), beasts.end(), [guid](Creature* c) { return c->GetGUID() == guid; });
        return found == beasts.end() ? nullptr : *found;
    };

    std::vector<ObjectGuid> released;
    for (auto const& [caster, beastGuid] : state.control.Raw())
    {
        Creature* beast = beastOf(beastGuid);
        auto const since = state.controlSince.find(caster);
        bool const stale = since == state.controlSince.end() || getMSTimeDiff(since->second, now) > CONTROL_TIMEOUT_MS;
        if (!memberOf(caster) || !beast || !LooseVictim(beast) || HeldForMs(beast) > CONTROL_HELD_MS || stale)
            released.push_back(caster);
    }
    for (ObjectGuid const& caster : released)
    {
        state.control.erase(caster);
        state.controlSince.erase(caster);
    }

    struct Want
    {
        Creature* beast;
        float gap;
    };
    std::vector<Want> wants;
    for (Creature* beast : beasts)
    {
        Player* victim = LooseVictim(beast);
        if (victim && HeldForMs(beast) <= CONTROL_HELD_MS)
            wants.push_back({beast, beast->GetExactDist2d(victim)});
    }
    std::sort(wants.begin(), wants.end(),
              [](Want const& a, Want const& b)
              { return a.gap != b.gap ? a.gap < b.gap : a.beast->GetGUID() < b.beast->GetGUID(); });

    for (Want const& want : wants)
    {
        bool covered = false;
        for (auto const& [caster, beastGuid] : state.control.Raw())
            covered = covered || beastGuid == want.beast->GetGUID();
        if (covered)
            continue;

        Player* best = nullptr;
        size_t bestRank = 0;
        float bestDistance = 0.0f;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || member == boss->GetVictim() || state.control.count(member->GetGUID()))
                continue;

            size_t rank = 0;
            if (!ReadyControlSpell(member, want.beast, rank))
                continue;

            float const distance = member->GetExactDist2d(want.beast);
            if (!best || rank < bestRank || (rank == bestRank && distance < bestDistance))
            {
                best = member;
                bestRank = rank;
                bestDistance = distance;
            }
        }

        if (best)
        {
            state.control.Set(best->GetGUID(), want.beast->GetGUID());
            state.controlSince[best->GetGUID()] = now;
        }
    }
}

Unit* GetDbsControlDuty(PlayerbotAI* botAI, char const*& spell)
{
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->control.find(bot->GetGUID());
    if (duty == state->control.end())
        return nullptr;

    Creature* beast = bot->GetMap()->GetCreature(duty->second);
    if (!beast || !beast->IsAlive() || !LooseVictim(beast))
        return nullptr;

    size_t rank = 0;
    spell = ReadyControlSpell(bot, beast, rank);
    return spell ? beast : nullptr;
}
}
