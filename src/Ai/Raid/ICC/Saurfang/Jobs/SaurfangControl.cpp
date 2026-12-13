/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSharedHelpers.h"
#include "SaurfangControl.h"

#include <algorithm>
#include <iterator>
#include <vector>

#include "Creature.h"
#include "Map.h"
#include "ObjectAccessor.h"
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
    {CLASS_PALADIN, "hammer of justice"},   {CLASS_ROGUE, "kidney shot"},
    {CLASS_WARRIOR, "concussion blow"},     {CLASS_DRUID, "bash"},
    {CLASS_DEATH_KNIGHT, "chains of ice"},  {CLASS_MAGE, "slow"},
    {CLASS_HUNTER, "concussive shot"},      {CLASS_SHAMAN, "frost shock"},
    {CLASS_WARLOCK, "curse of exhaustion"}, {CLASS_WARRIOR, "hamstring"},
    {CLASS_HUNTER, "wing clip"},
};

constexpr char const* SHADOWFURY = "shadowfury";
constexpr uint32 SHADOWFURY_UNTIL_MS = 4000;
constexpr float SHADOWFURY_REACH = 7.5f;
constexpr size_t SHADOWFURY_MIN_CAUGHT = 2;

constexpr char const* TRICKS = "tricks of the trade";
constexpr uint32 TRICKS_UNTIL_MS = 5000;
constexpr float TRICKS_RANGE = 20.0f;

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

using IcecrownHelpers::CanPayFor;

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
        if (!info || !CanPayFor(member, info) || info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK ||
            (info->NeedsComboPoints() && !member->GetComboPoints(beast)))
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

uint32 ShadowfuryId(Player* member)
{
    PlayerbotAI* memberAI = member->getClass() == CLASS_WARLOCK ? GET_PLAYERBOT_AI(member) : nullptr;
    return memberAI ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", SHADOWFURY)->Get() : 0;
}

bool ShadowfuryReady(Player* member, Unit* center)
{
    uint32 const spellId = ShadowfuryId(member);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && !member->GetSpellHistory()->HasCooldown(spellId) && CanPayFor(member, info) &&
           member->IsWithinCombatRange(center, member->GetSpellMaxRangeForTarget(center, info)) &&
           member->IsWithinLOSInMap(center);
}

size_t ShadowfuryCatch(Unit* center, std::vector<Creature*> const& beasts)
{
    return static_cast<size_t>(std::count_if(beasts.begin(), beasts.end(),
                                             [center](Creature* beast)
                                             {
                                                 return !beast->HasUnitState(UNIT_STATE_STUNNED) &&
                                                        beast->GetExactDist2d(center) <= SHADOWFURY_REACH;
                                             }));
}

Player* StunRogue(std::vector<Player*> const& members)
{
    Player* rogue = nullptr;
    for (Player* member : members)
        if (member->getClass() == CLASS_ROGUE && IsDutyBot(member) && member->IsAlive() &&
            (!rogue || member->GetGUID() < rogue->GetGUID()))
            rogue = member;

    return rogue;
}

Player* FreeTank(Creature* boss, std::vector<Player*> const& members, Player* rogue)
{
    Unit* holder = boss->GetVictim();
    Player* best = nullptr;
    for (Player* member : members)
        if (member != holder && member->IsAlive() && IsTankPlayer(member) &&
            rogue->GetExactDist2d(member) <= TRICKS_RANGE &&
            (!best || rogue->GetExactDist2d(member) < rogue->GetExactDist2d(best)))
            best = member;

    return best;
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

void UpdateStun(DbsState& state, std::vector<Player*> const& members, std::vector<Creature*> const& beasts)
{
    Player* stunner = StunRogue(members);
    state.stunRogue = stunner ? stunner->GetGUID() : ObjectGuid::Empty;

    std::vector<ObjectGuid> released;
    for (auto const& [rogue, beastGuid] : state.stun.Raw())
    {
        bool const member = std::any_of(members.begin(), members.end(),
                                        [&rogue](Player* p) { return p->GetGUID() == rogue && p->IsAlive(); });
        bool const alive = std::any_of(beasts.begin(), beasts.end(),
                                       [&beastGuid](Creature* beast) { return beast->GetGUID() == beastGuid; });
        if (!member || !alive)
            released.push_back(rogue);
    }
    for (ObjectGuid const& rogue : released)
        state.stun.erase(rogue);

    if (!stunner || !state.stun.empty() || beasts.empty())
        return;

    Creature* pick = nullptr;
    for (Creature* beast : beasts)
        if ((beasts.size() < 2 || !state.meleeBeast.count(beast->GetGUID())) &&
            (!pick || stunner->GetExactDist2d(beast) < stunner->GetExactDist2d(pick)))
            pick = beast;

    if (pick)
        state.stun.Set(stunner->GetGUID(), pick->GetGUID());
}

void UpdateTricks(DbsState& state, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    auto const memberOf = [&members](ObjectGuid guid) -> Player*
    {
        auto const found =
            std::find_if(members.begin(), members.end(), [guid](Player* p) { return p->GetGUID() == guid; });
        return found == members.end() ? nullptr : *found;
    };

    for (auto const& [caster, target] : state.tricks.Raw())
    {
        Player* member = memberOf(caster);
        if (member && member->IsAlive() && !ReadyDbsSpell(member, TRICKS))
            state.tricksWave = state.wave;
    }

    uint32 const age = state.wave ? getMSTimeDiff(state.waveStartMs, now) : 0;
    bool const open = state.wave && state.tricksWave != state.wave && age <= TRICKS_UNTIL_MS;
    Player* rogue = open ? memberOf(state.stunRogue) : nullptr;
    Player* tank = rogue && rogue->IsAlive() && ReadyDbsSpell(rogue, TRICKS) ? FreeTank(boss, members, rogue) : nullptr;

    std::vector<ObjectGuid> released;
    for (auto const& [caster, target] : state.tricks.Raw())
        if (!tank || caster != rogue->GetGUID())
            released.push_back(caster);
    for (ObjectGuid const& caster : released)
        state.tricks.erase(caster);

    if (tank)
        state.tricks.Set(rogue->GetGUID(), tank->GetGUID());
}

Player* GetDbsTricksTank(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    Creature* boss = state ? GetDbsBoss(botAI) : nullptr;
    if (!boss || !ReadyDbsSpell(bot, TRICKS))
        return nullptr;

    auto const duty = state->tricks.find(bot->GetGUID());
    if (duty == state->tricks.end())
        return nullptr;

    Player* tank = ObjectAccessor::GetPlayer(*bot, duty->second);
    return tank && tank->IsAlive() && tank != boss->GetVictim() && bot->GetExactDist2d(tank) <= TRICKS_RANGE &&
                   botAI->CanCastSpell(TRICKS, tank)
               ? tank
               : nullptr;
}

bool IsDbsStunRogue(PlayerbotAI* botAI)
{
    DbsState const* state = LiveState(botAI);
    return state && state->stunRogue == botAI->GetBot()->GetGUID();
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

void UpdateShadowfury(DbsState& state, Creature* boss, std::vector<Player*> const& members,
                      std::vector<Creature*> const& beasts, uint32 now)
{
    auto const memberOf = [&members](ObjectGuid guid) -> Player*
    {
        auto const found =
            std::find_if(members.begin(), members.end(), [guid](Player* p) { return p->GetGUID() == guid; });
        return found == members.end() ? nullptr : *found;
    };

    for (auto const& [caster, center] : state.shadowfury.Raw())
    {
        Player* member = memberOf(caster);
        uint32 const spellId = member ? ShadowfuryId(member) : 0;
        if (spellId && member->GetSpellHistory()->HasCooldown(spellId))
            state.shadowfuryWave = state.wave;
    }

    uint32 const age = state.wave ? getMSTimeDiff(state.waveStartMs, now) : 0;
    bool const open = state.wave && state.shadowfuryWave != state.wave && age <= SHADOWFURY_UNTIL_MS;
    std::vector<ObjectGuid> released;
    for (auto const& [caster, center] : state.shadowfury.Raw())
    {
        Player* member = memberOf(caster);
        bool const alive = center == boss->GetGUID() ||
                           std::any_of(beasts.begin(), beasts.end(),
                                       [&center](Creature* beast) { return beast->GetGUID() == center; });
        if (!open || !member || !member->IsAlive() || !alive)
            released.push_back(caster);
    }
    for (ObjectGuid const& caster : released)
        state.shadowfury.erase(caster);

    if (!open || !state.shadowfury.empty() || beasts.empty())
        return;

    Unit* center = boss;
    size_t caught = ShadowfuryCatch(boss, beasts);
    for (Creature* beast : beasts)
    {
        size_t const count = ShadowfuryCatch(beast, beasts);
        if (count > caught)
        {
            center = beast;
            caught = count;
        }
    }
    if (caught < std::min(SHADOWFURY_MIN_CAUGHT, beasts.size()))
        return;

    Player* best = nullptr;
    for (Player* member : members)
        if (IsDutyBot(member) && member->IsAlive() && ShadowfuryReady(member, center) &&
            (!best || member->GetGUID() < best->GetGUID()))
            best = member;

    if (!best)
        return;

    state.shadowfury.Set(best->GetGUID(), center->GetGUID());
    if (PlayerbotAI* bestAI = GET_PLAYERBOT_AI(best))
        bestAI->RequestSpellInterrupt();
}

Unit* GetDbsShadowfuryDuty(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    Creature* boss = state ? GetDbsBoss(botAI) : nullptr;
    if (!boss)
        return nullptr;

    auto const duty = state->shadowfury.find(bot->GetGUID());
    if (duty == state->shadowfury.end())
        return nullptr;

    Unit* center = duty->second == boss->GetGUID() ? boss : bot->GetMap()->GetCreature(duty->second);
    uint32 const spellId = ShadowfuryId(bot);
    return center && center->IsAlive() && spellId && !bot->GetSpellHistory()->HasCooldown(spellId) ? center
                                                                                                   : nullptr;
}
}
