/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideStack.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "Map.h"
#include "PetAI.h"
#include "Player.h"
#include "PutricideDodge.h"
#include "PutricidePlague.h"
#include "TemporarySummon.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Timer.h"

using EncounterHelpers::FindNearestPositionClearOfHazards;
using EncounterHelpers::HazardCircle;
using EncounterHelpers::HazardSweepCache;
using EncounterHelpers::SegmentCrossesCircle;

namespace IccPutricide
{
namespace
{
constexpr float STACK_OFFSET = 1.5f;
constexpr float STACK_PARK = 1.5f;
constexpr float STACK_REACH = 4.0f;
constexpr float STACK_RING_STEP = 1.25f;
constexpr uint8 STACK_BEARINGS = 16;
constexpr float STACK_CLEAR = 1.0f;
constexpr float STEP_OUT_REACH = 30.0f;
constexpr float STEP_OUT_RING = 2.0f;
constexpr float PLAGUE_STACK = PP_CARRIER_CLEAR + 1.5f;
constexpr float PLAGUE_STACK_PARK = 1.5f;
constexpr float FEIGN_REACH = 12.0f;
constexpr float BLINK_RANGE = 20.0f;
constexpr float BLINK_MIN_GAIN = 5.0f;
constexpr float BLINK_OOZE_MIN = 15.0f;
constexpr float BLINK_OFFSETS[] = {0.0f,       PI_F / 8.0f,         -PI_F / 8.0f, PI_F / 4.0f,
                                   -PI_F / 4.0f, 3.0f * PI_F / 8.0f, -3.0f * PI_F / 8.0f, PI_F / 2.0f,
                                   -PI_F / 2.0f};
constexpr float CIRCLE_GAIN = 10.0f;
constexpr size_t SHARERS = 12;
constexpr float SHARE_KEEP = 9.0f;
constexpr float SHARE_STOP = 8.0f;
constexpr float ERUPTION_GAP = 5.0f;
constexpr float SEARCH_SECS = 1.0f;
constexpr float CALL_DELAY_SECS = 0.3f;
constexpr size_t SLOT_HEALERS = 2;
constexpr uint32 SPELL_SPIRIT_OF_REDEMPTION = 27827;
}

bool IsSlotHealer(PpState const& st, Player* bot) { return st.slotHealers.count(bot->GetGUID()) != 0; }

namespace
{
bool BusyElsewhere(PpState const& st, Player* bot)
{
    return !bot->IsAlive() || bot->HasAura(SPELL_SPIRIT_OF_REDEMPTION) || !IsDutyBot(bot) || IsTankHolder(bot, st) ||
           RiddenAbomination(bot) || KiteCloud(st, bot) || IsCarrier(st, bot) ||
           bot->GetGUID() == st.driver.Get() || bot->GetGUID() == st.waiter.Get();
}

bool StackRole(PpState const& st, Player* bot)
{
    if (BusyElsewhere(st, bot) || IsSlotHealer(st, bot) || ReceiveFrom(st, bot))
        return false;

    return PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRanged(bot) || IsTankPlayer(bot);
}

Creature* RootingOoze(PpState const& st, Player* bot)
{
    for (Add const& add : st.oozes)
        if (add.victim == bot->GetGUID())
            if (Creature* ooze = bot->GetMap()->GetCreature(add.guid))
                if (ooze->IsAlive())
                    return ooze;

    return nullptr;
}

uint32 ReadySpell(PlayerbotAI* botAI, Player* bot, char const* name)
{
    uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
    return spellId && !bot->GetSpellHistory()->HasCooldown(spellId) && botAI->CanCastSpell(spellId, bot) ? spellId
                                                                                                        : 0;
}
}

void UpdateSlotHealers(PpState& st, std::vector<Player*> const& members)
{
    std::vector<Player*> candidates;
    for (Player* member : members)
        if (PlayerbotAI::IsHeal(member) && !BusyElsewhere(st, member) && !IsVictimOf(st.oozes, member->GetGUID()))
            candidates.push_back(member);

    std::sort(candidates.begin(), candidates.end(), IccGuidLess());
    std::vector<ObjectGuid> dropped;
    for (ObjectGuid const& guid : st.slotHealers)
        if (std::none_of(candidates.begin(), candidates.end(),
                         [guid](Player* member) { return member->GetGUID() == guid; }))
            dropped.push_back(guid);

    for (ObjectGuid const& guid : dropped)
        st.slotHealers.erase(guid);

    for (Player* member : candidates)
        if (st.slotHealers.size() < SLOT_HEALERS)
            st.slotHealers.insert(member->GetGUID());
}

namespace
{
bool Shares(PpState const& st, Player* victim, Creature* ooze, Position const& at, float within)
{
    float const gap = victim->GetExactDist2d(ooze);
    float const lead = gap > 0.1f ? std::min(ERUPTION_GAP, gap) / gap : 0.0f;
    Position const erupts(victim->GetPositionX() + (ooze->GetPositionX() - victim->GetPositionX()) * lead,
                          victim->GetPositionY() + (ooze->GetPositionY() - victim->GetPositionY()) * lead,
                          victim->GetPositionZ());
    float const off = victim->GetExactDist2d(at);
    return off <= within && erupts.GetExactDist2d(at) <= within && (off >= PP_CARRIER_CLEAR || !IsCarrier(st, victim));
}

bool SharesHere(PpState const& st, Player* bot, Player* victim)
{
    float const within = bot->isMoving() ? SHARE_STOP : SHARE_KEEP;
    for (Add const& add : st.oozes)
        if (add.victim == victim->GetGUID())
            if (Creature* ooze = bot->GetMap()->GetCreature(add.guid))
                if (Shares(st, victim, ooze, bot->GetPosition(), within))
                    return true;

    return false;
}

StackCall CallSharers(PpState const& st, std::vector<Player*> const& members, Player* victim, Creature* ooze,
                      StackCall const* before)
{
    StackCall call{victim->GetGUID(), {}};
    size_t sharers = 0;
    std::vector<std::pair<float, Player*>> away;
    float const secs = std::max(0.0f, victim->GetExactDist2d(ooze) - ERUPTION_GAP) /
                           std::max(1.0f, ooze->GetSpeed(MOVE_RUN)) + SEARCH_SECS;
    for (Player* member : members)
    {
        ObjectGuid const guid = member->GetGUID();
        if (member == victim || !member->IsAlive() || RiddenAbomination(member) || IsVictimOf(st.clouds, guid))
            continue;

        bool const free = StackRole(st, member) && !IsVictimOf(st.oozes, guid);
        bool const there = Shares(st, victim, ooze, member->GetPosition(), SHARE_KEEP);
        if (there || (free && before && before->called.count(guid)))
        {
            ++sharers;
            if (free)
                call.called.insert(guid);

            continue;
        }

        float const run = std::max(0.0f, member->GetExactDist2d(victim) - SHARE_STOP);
        if (free && run / std::max(1.0f, member->GetSpeed(MOVE_RUN)) + CALL_DELAY_SECS <= secs)
            away.emplace_back(run, member);
    }

    std::sort(away.begin(), away.end(), [](auto const& a, auto const& b)
              { return std::make_tuple(a.first, a.second->GetGUID()) < std::make_tuple(b.first, b.second->GetGUID()); });
    for (auto const& [run, member] : away)
        if (sharers < SHARERS)
        {
            ++sharers;
            call.called.insert(member->GetGUID());
        }

    return call;
}
}

void UpdateStackCalls(PpState& st, std::vector<Player*> const& members)
{
    std::unordered_map<ObjectGuid, StackCall> calls;
    for (Add const& add : st.oozes)
    {
        auto const victim = std::find_if(members.begin(), members.end(),
                                         [&add](Player* member) { return member->GetGUID() == add.victim; });
        if (add.victim.IsEmpty() || victim == members.end() || !(*victim)->IsAlive())
            continue;

        Creature* ooze = (*victim)->GetMap()->GetCreature(add.guid);
        if (!ooze || !ooze->IsAlive())
            continue;

        auto const held = st.calls.find(add.guid);
        bool const same = held != st.calls.end() && held->second.victim == add.victim;
        calls[add.guid] = CallSharers(st, members, *victim, ooze, same ? &held->second : nullptr);
    }

    st.calls = std::move(calls);
}

Player* StackVictim(PpState const& st, Player* bot)
{
    Player* pick = nullptr;
    for (auto const& [ooze, call] : st.calls)
    {
        Player* victim = call.called.count(bot->GetGUID()) ? MemberOf(bot, call.victim) : nullptr;
        if (victim && (!pick || victim->GetExactDist2d(bot) < pick->GetExactDist2d(bot)))
            pick = victim;
    }

    return pick;
}

bool StackDuty(PpState const& st, Player* bot)
{
    Player* victim = StackRole(st, bot) ? StackVictim(st, bot) : nullptr;
    return victim && victim != bot;
}

void UpdateStay(PpState& st, Player* bot)
{
    ObjectGuid const guid = bot->GetGUID();
    bool const role = StackRole(st, bot);
    Player* victim = !role ? nullptr : IsVictimOf(st.oozes, guid) ? bot : StackVictim(st, bot);
    if (victim)
    {
        for (Add const& ooze : st.oozes)
            if (ooze.victim == victim->GetGUID())
                st.stay[guid] = ooze.guid;

        return;
    }

    auto const held = st.stay.find(guid);
    if (held == st.stay.end())
        return;

    ObjectGuid const ooze = held->second;
    bool const live =
        std::any_of(st.oozes.begin(), st.oozes.end(), [&ooze](Add const& add) { return add.guid == ooze; });
    if (!role || !live)
        st.stay.erase(guid);
}

bool IsStaying(PpState const& st, Player* bot) { return st.stay.count(bot->GetGUID()) != 0; }

namespace
{
struct StackHazards
{
    std::vector<Hazard> landing;
    std::vector<Hazard> struck;
    std::vector<Hazard> ahead;
    std::vector<Hazard> gas;
    std::vector<Hazard> puddles;
};

StackHazards StackHazardsNow(PpState const& st)
{
    uint32 const now = getMSTime();
    StackHazards out;
    std::vector<Hazard> floor;
    FloorHazards(st, now, floor);
    for (Hazard const& hazard : floor)
    {
        bool const goo = std::strcmp(hazard.kind, "goo") == 0;
        if (std::strcmp(hazard.kind, "puddle") == 0)
            out.puddles.push_back(hazard);
        else if (!goo || hazard.urgent)
            out.landing.push_back(hazard);

        if ((goo && hazard.urgent) || std::strcmp(hazard.kind, "blast") == 0)
            out.struck.push_back(hazard);
    }

    for (Bomb const& bomb : st.bombs)
    {
        out.gas.push_back({bomb.at, PP_GAS_RADIUS, "gas", true});
        out.ahead.push_back({bomb.at, PP_BLAST_RADIUS, "blast", false});
    }

    for (Goo const& goo : st.goo)
        if (static_cast<int32>(goo.landsMs - now) > 0)
            out.ahead.push_back({goo.at, PP_GOO_RADIUS, "goo", false});

    return out;
}

bool FlyingGoo(StackHazards const& hazards, Position const& at)
{
    return std::any_of(hazards.ahead.begin(), hazards.ahead.end(), [&at](Hazard const& hazard)
                       { return std::strcmp(hazard.kind, "goo") == 0 && Covered({hazard}, at, STACK_CLEAR); });
}

bool CrossesStruck(Position const& from, Position const& to, StackHazards const& hazards)
{
    return std::any_of(hazards.struck.begin(), hazards.struck.end(), [&](Hazard const& hazard)
                       { return SegmentCrossesCircle(from, to, {hazard.at, hazard.radius + STACK_CLEAR}); });
}

Position LeaveStruck(Player* bot, StackHazards const& hazards, Position const& toward)
{
    std::vector<HazardCircle> avoid;
    for (Hazard const& hazard : hazards.struck)
        avoid.emplace_back(hazard.at, hazard.radius + STACK_CLEAR);

    HazardSweepCache sweep;
    Position const out =
        FindNearestPositionClearOfHazards(bot, avoid, STEP_OUT_REACH, STEP_OUT_RING, PI_F / 8.0f, &toward, {}, &sweep);
    return out != Position() ? out : toward;
}

bool StruckRing(std::vector<Position> const& ring, StackHazards const& hazards)
{
    bool struck = false;
    for (Position const& at : ring)
    {
        bool const hit = Covered(hazards.struck, at, STACK_CLEAR);
        if (!hit && !Covered(hazards.puddles, at, 0.0f))
            return false;

        struck = struck || hit;
    }

    return struck;
}

bool StepOut(Player* bot, Player* victim, StackHazards const& hazards, Position& out)
{
    auto const fits = [victim](float x, float y)
    {
        return OnPpFloor(Position(x, y, ICC_PP_CENTER.GetPositionZ())) &&
               victim->GetExactDist2d(x, y) <= STEP_OUT_REACH;
    };

    auto const circles = [&hazards](bool flying)
    {
        std::vector<HazardCircle> avoid;
        for (Hazard const& hazard : hazards.landing)
            avoid.emplace_back(hazard.at, hazard.radius + STACK_CLEAR);
        for (Hazard const& hazard : hazards.puddles)
            avoid.emplace_back(hazard.at, hazard.radius);
        if (flying)
            for (Hazard const& hazard : hazards.ahead)
                if (std::strcmp(hazard.kind, "goo") == 0)
                    avoid.emplace_back(hazard.at, hazard.radius + STACK_CLEAR);

        return avoid;
    };

    Position const victimAt = victim->GetPosition();
    Position const here = bot->GetPosition();
    HazardSweepCache sweep;
    for (bool const flying : {true, false})
    {
        std::vector<HazardCircle> const avoid = circles(flying);
        bool const clearHere = std::none_of(avoid.begin(), avoid.end(), [&here](HazardCircle const& circle)
                                            { return circle.first.GetExactDist2d(here) < circle.second; });
        if (clearHere && fits(here.GetPositionX(), here.GetPositionY()))
        {
            out = here;
            return true;
        }

        out = FindNearestPositionClearOfHazards(bot, avoid, STEP_OUT_REACH, STEP_OUT_RING, PI_F / 8.0f, &victimAt, fits,
                                                &sweep);
        if (out != Position())
            return true;
    }

    return false;
}

Position OozeStackPoint(Player* bot, Player* victim, StackHazards const& hazards)
{
    float const toTable = victim->GetExactDist2d(ICC_PP_TABLE);
    float const dx = toTable > 0.01f ? (ICC_PP_TABLE.GetPositionX() - victim->GetPositionX()) / toTable : 0.0f;
    float const dy = toTable > 0.01f ? (ICC_PP_TABLE.GetPositionY() - victim->GetPositionY()) / toTable : 1.0f;
    Position const base(victim->GetPositionX() + dx * STACK_OFFSET, victim->GetPositionY() + dy * STACK_OFFSET,
                        victim->GetPositionZ());
    if (!Covered(hazards.landing, base, STACK_CLEAR) && !Covered(hazards.ahead, base, STACK_CLEAR) &&
        !Covered(hazards.puddles, base, 0.0f))
        return base;

    std::vector<Position> ring;
    for (float radius = STACK_OFFSET; radius <= STACK_REACH + 0.01f; radius += STACK_RING_STEP)
        for (uint8 step = 0; step < STACK_BEARINGS; ++step)
        {
            float const angle = 2.0f * PI_F * step / STACK_BEARINGS;
            Position const at(victim->GetPositionX() + radius * std::cos(angle),
                              victim->GetPositionY() + radius * std::sin(angle), victim->GetPositionZ());
            if (OnPpFloor(at))
                ring.push_back(at);
        }

    if (ring.empty())
    {
        Position out;
        bool const fouled = Covered(hazards.struck, base, STACK_CLEAR) || FlyingGoo(hazards, base);
        return fouled && StepOut(bot, victim, hazards, out) ? out : base;
    }

    std::sort(ring.begin(), ring.end(), [&base](Position const& a, Position const& b)
              { return a.GetExactDist2d(base) < b.GetExactDist2d(base); });
    auto const clearOf = [&](std::vector<Hazard> const& avoid, bool ahead) -> Position const*
    {
        for (Position const& at : ring)
            if (!Covered(avoid, at, STACK_CLEAR) && !Covered(hazards.puddles, at, 0.0f) &&
                (!ahead || !Covered(hazards.ahead, at, STACK_CLEAR)))
                return &at;

        return nullptr;
    };

    if (Position const* clear = clearOf(hazards.landing, true))
        return *clear;

    if (!Covered(hazards.landing, base, STACK_CLEAR))
        return base;

    if (Position const* clear = clearOf(hazards.landing, false))
        return *clear;

    Position out;
    if (StruckRing(ring, hazards) && StepOut(bot, victim, hazards, out))
        return out;

    if (Position const* clear = clearOf(hazards.gas, false))
        return *clear;

    return base;
}
}

bool GetPpStackWalk(PlayerbotAI* botAI, Position& spot)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !StackDuty(*st, bot))
        return false;

    Player* victim = StackVictim(*st, bot);
    StackHazards const hazards = StackHazardsNow(*st);
    Position const here = bot->GetPosition();
    bool const shares = SharesHere(*st, bot, victim) && !Covered(hazards.landing, here, 0.0f);
    if (shares && !Covered(hazards.puddles, here, 0.0f))
    {
        spot = here;
        return bot->isMoving();
    }

    if (IsCarrier(*st, victim))
    {
        Creature* ooze = nullptr;
        for (Add const& add : st->oozes)
            if (add.victim == victim->GetGUID())
                ooze = bot->GetMap()->GetCreature(add.guid);

        Position side = ooze && ooze->GetExactDist2d(victim) > 1.0f ? ooze->GetPosition() : bot->GetPosition();
        if (side.GetExactDist2d(victim) < 0.5f)
            side = ICC_PP_CENTER;

        float dx = side.GetPositionX() - victim->GetPositionX();
        float dy = side.GetPositionY() - victim->GetPositionY();
        float const length = std::sqrt(dx * dx + dy * dy);
        dx = length > 0.01f ? dx / length : 1.0f;
        dy = length > 0.01f ? dy / length : 0.0f;
        float x = victim->GetPositionX() + dx * PLAGUE_STACK;
        float y = victim->GetPositionY() + dy * PLAGUE_STACK;
        float const out = std::sqrt((x - ICC_PP_CENTER.GetPositionX()) * (x - ICC_PP_CENTER.GetPositionX()) +
                                    (y - ICC_PP_CENTER.GetPositionY()) * (y - ICC_PP_CENTER.GetPositionY()));
        if (!OnPpFloor(Position(x, y, ICC_PP_CENTER.GetPositionZ())))
        {
            x = ICC_PP_CENTER.GetPositionX() + (x - ICC_PP_CENTER.GetPositionX()) * ROOM_RADIUS / out;
            y = ICC_PP_CENTER.GetPositionY() + (y - ICC_PP_CENTER.GetPositionY()) * ROOM_RADIUS / out;
        }

        Position const at(x, y, victim->GetPositionZ());
        if (bot->GetExactDist2d(at) <= PLAGUE_STACK_PARK)
            return false;

        spot = at;
        return true;
    }

    Position const at = OozeStackPoint(bot, victim, hazards);
    bool const stepsOut = Covered(hazards.landing, here, 0.0f) && !Covered(hazards.landing, at, 0.0f);
    bool const wetToo = shares && (Covered(hazards.landing, at, 0.0f) || Covered(hazards.puddles, at, 0.0f));
    if (wetToo || (bot->GetExactDist2d(at) <= STACK_PARK && !stepsOut))
        return false;

    spot = at;
    if (!Covered(hazards.struck, at, 0.0f))
    {
        if (Covered(hazards.struck, here, STACK_CLEAR))
            spot = LeaveStruck(bot, hazards, at);
        else if (CrossesStruck(here, at, hazards))
            spot = here;
    }

    return true;
}

bool IsPpStacking(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    return st && StackDuty(*st, botAI->GetBot());
}

Creature* GetPpPetShare(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || RiddenAbomination(bot) ||
        (bot->getClass() != CLASS_HUNTER && bot->getClass() != CLASS_WARLOCK))
        return nullptr;

    Guardian* pet = bot->GetGuardianPet();
    if (!pet || !pet->IsAlive() || pet->GetReactState() == REACT_PASSIVE || pet->GetEntry() == ENTRY_IMP)
        return nullptr;

    Creature* pick = nullptr;
    for (Add const& add : st->oozes)
    {
        Creature* ooze = add.victim.IsEmpty() ? nullptr : bot->GetMap()->GetCreature(add.guid);
        if (!ooze || !ooze->IsAlive() || !bot->IsValidAttackTarget(ooze))
            continue;

        if (!pick || pet->GetExactDist2d(ooze) < pet->GetExactDist2d(pick))
            pick = ooze;
    }

    return pick;
}

uint32 GetPpFeignSpell(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || bot->getClass() != CLASS_HUNTER || !IsDutyBot(bot) || !bot->IsAlive())
        return 0;

    for (Add const& add : st->oozes)
    {
        if (add.victim != bot->GetGUID())
            continue;

        Creature* ooze = bot->GetMap()->GetCreature(add.guid);
        if (!ooze || !ooze->IsAlive() || bot->GetExactDist2d(ooze) > FEIGN_REACH)
            return 0;

        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", "feign death")->Get();
        return spellId && botAI->CanCastSpell(spellId, bot) ? spellId : 0;
    }

    return 0;
}

uint32 GetPpVictimBlink(PlayerbotAI* botAI, Position& toward)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || RiddenAbomination(bot) ||
        (bot->getClass() != CLASS_MAGE && bot->getClass() != CLASS_WARLOCK))
        return 0;

    Creature* ooze = RootingOoze(*st, bot);
    float const away = ooze ? bot->GetExactDist2d(ooze) : 0.0f;
    if (!ooze || away < BLINK_OOZE_MIN)
        return 0;

    std::vector<Hazard> const& hazards = HazardsFor(botAI, *st);
    if (bot->getClass() == CLASS_MAGE)
    {
        uint32 const spellId = ReadySpell(botAI, bot, "blink");
        if (!spellId)
            return 0;

        float const angle = ooze->GetAngle(bot);
        for (float const offset : BLINK_OFFSETS)
        {
            Position const landing(bot->GetPositionX() + BLINK_RANGE * std::cos(angle + offset),
                                   bot->GetPositionY() + BLINK_RANGE * std::sin(angle + offset), bot->GetPositionZ());
            if (!OnPpFloor(landing) || Covered(hazards, landing, 0.0f) ||
                landing.GetExactDist2d(ooze) < away + BLINK_MIN_GAIN)
                continue;

            toward = landing;
            return spellId;
        }

        return 0;
    }

    GameObject* circle = bot->GetGameObject(SPELL_PP_DEMONIC_CIRCLE);
    if (!circle || circle->GetExactDist2d(ooze) < away + CIRCLE_GAIN ||
        Covered(hazards, circle->GetPosition(), 0.0f))
        return 0;

    uint32 const spellId = ReadySpell(botAI, bot, "demonic circle: teleport");
    if (spellId)
        toward = circle->GetPosition();

    return spellId;
}
}
