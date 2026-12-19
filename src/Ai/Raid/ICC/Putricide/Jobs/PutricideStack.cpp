/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideStack.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "Map.h"
#include "PetAI.h"
#include "Player.h"
#include "PutricideDodge.h"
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
constexpr uint32 SPELL_DEMONIC_CIRCLE_SUMMON = 48018;
constexpr size_t SLOT_HEALERS = 2;
constexpr uint32 SPELL_SPIRIT_OF_REDEMPTION = 27827;
constexpr float PRESTACK_REACH = 13.0f;
constexpr float PRESTACK_CLEAR = 4.0f;
constexpr float PRESTACK_PARK = 1.5f;
constexpr float DISC_RING_STEP = 2.0f;
constexpr float DISC_RING_MAX = 8.0f;
constexpr uint8 DISC_BEARINGS = 16;
}

bool IsSlotHealer(PpState const& st, Player* bot) { return st.slotHealers.count(bot->GetGUID()) != 0; }

namespace
{
bool BusyElsewhere(PpState const& st, Player* bot)
{
    return !bot->IsAlive() || bot->HasAura(SPELL_SPIRIT_OF_REDEMPTION) || !IsDutyBot(bot) || IsTankHolder(bot, st) ||
           RiddenAbomination(bot) || KiteCloud(st, bot) || (IsCarrier(st, bot) && !PlagueBounces(st)) ||
           bot->GetGUID() == st.driver.Get() || bot->GetGUID() == st.waiter.Get();
}

bool StackRole(PpState const& st, Player* bot)
{
    if (BusyElsewhere(st, bot) || IsSlotHealer(st, bot))
        return false;

    return PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRanged(bot) || IsTankPlayer(bot);
}

bool ClearForStack(PpState const& st, Position const& at)
{
    for (Puddle const& puddle : st.puddles)
        if (puddle.at.GetExactDist2d(at) < puddle.radius + PUDDLE_GROWTH + PRESTACK_CLEAR)
            return false;

    return std::none_of(st.bombs.begin(), st.bombs.end(), [&at](Bomb const& bomb)
                        { return bomb.at.GetExactDist2d(at) < PP_BLAST_RADIUS + PRESTACK_CLEAR; });
}

bool ReceivesPlague(PpState const& st, Player* bot)
{
    return std::any_of(st.receiver.begin(), st.receiver.end(),
                       [bot](auto const& pass) { return pass.second == bot->GetGUID(); });
}

Position DiscStackPoint(PpState const& st)
{
    if (ClearForStack(st, ICC_PP_DISC_STACK))
        return ICC_PP_DISC_STACK;

    for (float radius = DISC_RING_STEP; radius <= DISC_RING_MAX + 0.01f; radius += DISC_RING_STEP)
        for (uint8 step = 0; step < DISC_BEARINGS; ++step)
        {
            float const angle = 2.0f * PI_F * step / DISC_BEARINGS;
            Position const at(ICC_PP_DISC_STACK.GetPositionX() + radius * std::cos(angle),
                              ICC_PP_DISC_STACK.GetPositionY() + radius * std::sin(angle),
                              ICC_PP_DISC_STACK.GetPositionZ());
            if (ClearForStack(st, at))
                return at;
        }

    return st.spotPos;
}
}

Position PreStackPoint(PpState const& st)
{
    if (st.phase == 2)
        return DiscStackPoint(st);

    bool const reachable = st.spotPos.GetExactDist2d(ICC_PP_TRANSITION_STACK) <= PRESTACK_REACH;
    return reachable && ClearForStack(st, ICC_PP_TRANSITION_STACK) ? ICC_PP_TRANSITION_STACK : st.spotPos;
}

bool PreStacking(PpState const& st, Player* bot)
{
    if (!InHeroicTransition(st) || BusyElsewhere(st, bot) || IsSlotHealer(st, bot) || ReceivesPlague(st, bot) ||
        FreshCloud(st, bot))
        return false;

    return std::all_of(st.oozes.begin(), st.oozes.end(), [](Add const& ooze) { return ooze.victim.IsEmpty(); });
}

bool TransitionStackAt(PpState const& st, Player* bot, Position& at)
{
    if (!InHeroicTransition(st))
        return false;

    for (Add const& ooze : st.oozes)
        if (Player* victim = MemberOf(bot, ooze.victim))
        {
            at = victim->GetPosition();
            return true;
        }

    at = PreStackPoint(st);
    return true;
}

namespace
{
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

Player* StackVictim(PpState const& st, Player* bot)
{
    Player* pick = nullptr;
    for (Add const& ooze : st.oozes)
    {
        Player* victim = MemberOf(bot, ooze.victim);
        if (victim && (!pick || victim->GetExactDist2d(bot) < pick->GetExactDist2d(bot)))
            pick = victim;
    }

    return pick;
}

bool StackDuty(PpState const& st, Player* bot)
{
    Player* victim = StackRole(st, bot) ? StackVictim(st, bot) : nullptr;
    return (victim && victim != bot) || PreStacking(st, bot);
}

void UpdateStay(PpState& st, Player* bot)
{
    ObjectGuid const guid = bot->GetGUID();
    bool const role = StackRole(st, bot);
    if (Player* victim = role ? StackVictim(st, bot) : nullptr)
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
        return ICC_PP_CENTER.GetExactDist2d(x, y) <= ROOM_RADIUS && victim->GetExactDist2d(x, y) <= STEP_OUT_REACH;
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
    if (!Covered(hazards.landing, base, STACK_CLEAR) && !Covered(hazards.ahead, base, STACK_CLEAR))
        return base;

    std::vector<Position> ring;
    for (float radius = STACK_OFFSET; radius <= STACK_REACH + 0.01f; radius += STACK_RING_STEP)
        for (uint8 step = 0; step < STACK_BEARINGS; ++step)
        {
            float const angle = 2.0f * PI_F * step / STACK_BEARINGS;
            Position const at(victim->GetPositionX() + radius * std::cos(angle),
                              victim->GetPositionY() + radius * std::sin(angle), victim->GetPositionZ());
            if (at.GetExactDist2d(ICC_PP_CENTER) <= ROOM_RADIUS)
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
    if (!victim)
    {
        Position const at = PreStackPoint(*st);
        if (bot->GetExactDist2d(at) <= PRESTACK_PARK)
            return false;

        spot = at;
        return true;
    }

    if (IsCarrier(*st, victim) && !PlagueBounces(*st))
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
        if (out > ROOM_RADIUS)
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

    StackHazards const hazards = StackHazardsNow(*st);
    Position const at = OozeStackPoint(bot, victim, hazards);
    Position const here = bot->GetPosition();
    bool const stepsOut = Covered(hazards.landing, here, 0.0f) && !Covered(hazards.landing, at, 0.0f);
    if (bot->GetExactDist2d(at) <= STACK_PARK && !stepsOut)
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
            if (landing.GetExactDist2d(ICC_PP_CENTER) > ROOM_RADIUS || Covered(hazards, landing, 0.0f) ||
                landing.GetExactDist2d(ooze) < away + BLINK_MIN_GAIN)
                continue;

            toward = landing;
            return spellId;
        }

        return 0;
    }

    GameObject* circle = bot->GetGameObject(SPELL_DEMONIC_CIRCLE_SUMMON);
    if (!circle || circle->GetExactDist2d(ooze) < away + CIRCLE_GAIN ||
        Covered(hazards, circle->GetPosition(), 0.0f))
        return 0;

    uint32 const spellId = ReadySpell(botAI, bot, "demonic circle: teleport");
    if (spellId)
        toward = circle->GetPosition();

    return spellId;
}
}
