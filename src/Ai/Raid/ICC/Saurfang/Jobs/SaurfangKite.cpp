/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangKite.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "GameObject.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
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
constexpr float KITE_REACH = 22.0f;
constexpr float KITE_LEAD_S = 0.75f;
constexpr float KITE_RELEASE = 25.0f;
static_assert(KITE_REACH < KITE_RELEASE, "a kite must not start where it is released");
constexpr float KITE_MIN_WALK = 6.0f;
constexpr float KITE_BOSS_CLEARANCE = 6.0f;
constexpr float RUN_SPEED = 7.0f;
constexpr float BEAST_RUN_SPEED = 8.0f;
constexpr float KITE_REPICK_GAIN_S = 0.5f;
constexpr float ESCAPE_REACH = 6.0f;
constexpr float BLINK_RANGE = 20.0f;
constexpr float CIRCLE_RANGE = 40.0f;
constexpr float CIRCLE_CLEAR = 12.0f;
constexpr float TYPHOON_REACH = 25.0f;
constexpr uint32 TYPHOON_TIMEOUT_MS = 4000;
constexpr uint32 SPELL_GLYPH_OF_TYPHOON = 62135;

constexpr char const* BLINK = "blink";
constexpr char const* CIRCLE_TELEPORT = "demonic circle: teleport";
constexpr char const* TYPHOON = "typhoon";

using IcecrownHelpers::CanPayFor;

float Clearance(Position const& from, Position const& to, Position const& point)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const length2 = dx * dx + dy * dy;
    float const along = length2 > 0.0f ? ((point.GetPositionX() - from.GetPositionX()) * dx +
                                          (point.GetPositionY() - from.GetPositionY()) * dy) /
                                             length2
                                       : 0.0f;
    float const t = std::clamp(along, 0.0f, 1.0f);
    return std::hypot(from.GetPositionX() + t * dx - point.GetPositionX(),
                      from.GetPositionY() + t * dy - point.GetPositionY());
}

bool CanBlink(Player* bot) { return bot->getClass() == CLASS_MAGE && ReadyDbsSpell(bot, BLINK); }

float Leap(Player* bot) { return CanBlink(bot) ? BLINK_RANGE : 0.0f; }

float Margin(Player* bot, Unit* beast, Position const& spot, float leap)
{
    float const walk = bot->GetExactDist2d(spot);
    float const run = leap > 0.0f && walk >= leap ? walk - leap : walk;
    return beast->GetExactDist2d(spot) / BEAST_RUN_SPEED - run / RUN_SPEED;
}

uint8 PickKiteSpot(Player* bot, Unit* beast, uint8 current, float leap, float& margin)
{
    uint8 best = 0;
    for (uint8 id = 1; id <= DBS_SLOT_COUNT; ++id)
    {
        Position const& spot = ICC_DBS_SLOTS[id - 1];
        if (id == current || bot->GetExactDist2d(spot) < KITE_MIN_WALK ||
            Clearance(bot->GetPosition(), spot, ICC_DBS_BOSS_SPOT) < KITE_BOSS_CLEARANCE)
            continue;

        float const gain = Margin(bot, beast, spot, leap);
        if (!best || gain > margin)
        {
            best = id;
            margin = gain;
        }
    }

    return best;
}

bool KiteDue(Player* bot, Unit* beast, uint8 current, float gap)
{
    float lead = 0.0f;
    return gap <= KITE_REACH && PickKiteSpot(bot, beast, current, 0.0f, lead) && lead < KITE_LEAD_S;
}

bool KitesBeasts(DbsState const& state, Player* member)
{
    return IsDutyBot(member) && member->IsAlive() && !IsDbsBaitPaladin(member) && HoldsDbsSlot(state, member);
}

bool Pinned(Unit* beast) { return beast->HasUnitState(UNIT_STATE_STUNNED | UNIT_STATE_ROOT); }

void SetKite(DbsState& state, Player* kiter, uint8 id)
{
    state.kite.Set(kiter->GetGUID(), id);
    PlayerbotAI* kiterAI = GET_PLAYERBOT_AI(kiter);
    if (kiterAI && kiter->IsMovementPreventedByCasting())
        kiterAI->RequestSpellInterrupt();
}

bool TyphoonAims(Player* caster, Unit* beast)
{
    Unit* victim = beast->GetVictim();
    if (!victim || caster->GetExactDist2d(beast) > TYPHOON_REACH)
        return false;

    if (caster->HasAura(SPELL_GLYPH_OF_TYPHOON))
        return true;

    float const pushX = beast->GetPositionX() - caster->GetPositionX();
    float const pushY = beast->GetPositionY() - caster->GetPositionY();
    float const runX = victim->GetPositionX() - beast->GetPositionX();
    float const runY = victim->GetPositionY() - beast->GetPositionY();
    return pushX * runX + pushY * runY < 0.0f;
}

bool TyphoonReady(Player* member, Unit* beast)
{
    if (member->getClass() != CLASS_DRUID || !TyphoonAims(member, beast) || !member->IsWithinLOSInMap(beast))
        return false;

    uint32 const spellId = ReadyDbsSpell(member, TYPHOON);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && CanPayFor(member, info) && info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK;
}

Creature* KiteChaser(DbsState const& state, Player* bot)
{
    auto const chased = state.kiteBeast.find(bot->GetGUID());
    if (chased == state.kiteBeast.end() || !state.kite.count(bot->GetGUID()))
        return nullptr;

    Creature* beast = bot->GetMap()->GetCreature(chased->second);
    return beast && beast->IsAlive() && beast->GetVictim() == bot ? beast : nullptr;
}
}

void UpdateKites(DbsState& state, std::vector<Player*> const& members, std::vector<Creature*> const& beasts)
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
    for (auto const& [guid, id] : state.kite.Raw())
    {
        Player* member = memberOf(guid);
        auto const chased = state.kiteBeast.find(guid);
        Creature* beast = chased == state.kiteBeast.end() ? nullptr : beastOf(chased->second);
        if (!member || !KitesBeasts(state, member) || !beast || beast->GetVictim() != member ||
            member->GetExactDist2d(beast) > KITE_RELEASE)
            released.push_back(guid);
    }
    for (ObjectGuid const& guid : released)
    {
        state.kite.erase(guid);
        state.kiteBeast.erase(guid);
    }

    for (Creature* beast : beasts)
    {
        Player* victim = LooseVictim(beast);
        if (!victim || !KitesBeasts(state, victim))
            continue;

        ObjectGuid const guid = victim->GetGUID();
        float const gap = victim->GetExactDist2d(beast);
        auto const held = state.kite.find(guid);
        if (held == state.kite.end())
        {
            float margin = 0.0f;
            uint8 const id =
                gap <= KITE_REACH && !Pinned(beast) ? PickKiteSpot(victim, beast, 0, Leap(victim), margin) : 0;
            if (id && KiteDue(victim, beast, 0, gap))
            {
                SetKite(state, victim, id);
                state.kiteBeast[guid] = beast->GetGUID();
            }
            continue;
        }

        if (state.kiteBeast[guid] != beast->GetGUID())
            continue;

        uint8 const current = held->second;
        Position const& spot = ICC_DBS_SLOTS[current - 1];
        bool const arrived = victim->GetExactDist2d(spot) <= DBS_STAND_UNPARK;
        float const leap = Leap(victim);
        float const margin = Margin(victim, beast, spot, leap);
        if (!arrived && margin >= 0.0f)
            continue;

        float nextMargin = 0.0f;
        uint8 const next = PickKiteSpot(victim, beast, current, leap, nextMargin);
        if (next && (arrived ? KiteDue(victim, beast, current, gap) : nextMargin > margin + KITE_REPICK_GAIN_S))
            SetKite(state, victim, next);
    }
}

void UpdateTyphoons(DbsState& state, std::vector<Player*> const& members, std::vector<Creature*> const& beasts,
                    uint32 now)
{
    auto const memberOf = [&members](ObjectGuid guid) -> Player*
    {
        auto const found =
            std::find_if(members.begin(), members.end(), [guid](Player* p) { return p->GetGUID() == guid; });
        return found == members.end() ? nullptr : *found;
    };
    auto const chasedBy = [&state](ObjectGuid beast)
    {
        return std::any_of(state.kiteBeast.begin(), state.kiteBeast.end(),
                           [&state, beast](auto const& entry)
                           { return entry.second == beast && state.kite.count(entry.first); });
    };

    std::vector<ObjectGuid> released;
    for (auto const& [caster, beastGuid] : state.typhoon.Raw())
    {
        Player* member = memberOf(caster);
        auto const since = state.typhoonSince.find(caster);
        bool const stale = since == state.typhoonSince.end() || getMSTimeDiff(since->second, now) > TYPHOON_TIMEOUT_MS;
        bool const alive = std::any_of(beasts.begin(), beasts.end(),
                                       [&beastGuid](Creature* beast) { return beast->GetGUID() == beastGuid; });
        if (!member || !member->IsAlive() || !alive || !chasedBy(beastGuid) || !ReadyDbsSpell(member, TYPHOON) ||
            stale)
            released.push_back(caster);
    }
    for (ObjectGuid const& caster : released)
    {
        state.typhoon.erase(caster);
        state.typhoonSince.erase(caster);
    }

    for (Creature* beast : beasts)
    {
        bool covered = false;
        for (auto const& [caster, beastGuid] : state.typhoon.Raw())
            covered = covered || beastGuid == beast->GetGUID();
        if (covered || !chasedBy(beast->GetGUID()))
            continue;

        Player* best = nullptr;
        for (Player* member : members)
            if (IsDutyBot(member) && member->IsAlive() && !state.typhoon.count(member->GetGUID()) &&
                TyphoonReady(member, beast) &&
                (!best || member->GetExactDist2d(beast) < best->GetExactDist2d(beast)))
                best = member;

        if (best)
        {
            state.typhoon.Set(best->GetGUID(), beast->GetGUID());
            state.typhoonSince[best->GetGUID()] = now;
        }
    }
}

Unit* GetDbsKiteChaser(PlayerbotAI* botAI)
{
    DbsState const* state = LiveState(botAI);
    return state ? KiteChaser(*state, botAI->GetBot()) : nullptr;
}

char const* GetDbsKiteEscape(PlayerbotAI* botAI, Position& toward)
{
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    Creature* beast = state ? KiteChaser(*state, bot) : nullptr;
    if (!beast || bot->GetExactDist2d(beast) > ESCAPE_REACH)
        return nullptr;

    Position const& spot = ICC_DBS_SLOTS[state->kite.find(bot->GetGUID())->second - 1];
    if (CanBlink(bot) && bot->GetExactDist2d(spot) >= BLINK_RANGE &&
        Clearance(bot->GetPosition(), spot, ICC_DBS_BOSS_SPOT) >= KITE_BOSS_CLEARANCE)
    {
        toward = spot;
        return BLINK;
    }

    GameObject* circle = bot->getClass() == CLASS_WARLOCK ? bot->GetGameObject(SPELL_DBS_DEMONIC_CIRCLE) : nullptr;
    if (circle && bot->GetExactDist2d(circle) <= CIRCLE_RANGE && beast->GetExactDist2d(circle) >= CIRCLE_CLEAR &&
        ReadyDbsSpell(bot, CIRCLE_TELEPORT))
    {
        toward = circle->GetPosition();
        return CIRCLE_TELEPORT;
    }

    return nullptr;
}

Unit* GetDbsTyphoonDuty(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    if (!state)
        return nullptr;

    auto const duty = state->typhoon.find(bot->GetGUID());
    if (duty == state->typhoon.end())
        return nullptr;

    Creature* beast = bot->GetMap()->GetCreature(duty->second);
    return beast && beast->IsAlive() && TyphoonReady(bot, beast) ? beast : nullptr;
}
}
