/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingReturns.h"
#include "GameObject.h"
#include "ICCSharedHelpers.h"
#include "LichKingDefile.h"
#include "LichKingStack.h"
#include "LichKingValkyrs.h"
#include "LichKingWalks.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <string>
#include <unordered_set>
#include <vector>

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
struct DropMarker
{
    float x;
    float y;
};

constexpr DropMarker DROP_MARKERS[] = {{466.25f, -2071.3f},   {470.72f, -2183.84f},  {486.092f, -2061.76f},
                                       {500.323f, -2188.93f}, {515.104f, -2058.46f}, {530.698f, -2182.86f},
                                       {542.776f, -2071.84f}, {554.196f, -2166.77f}, {567.837f, -2144.41f},
                                       {568.533f, -2106.96f}};
constexpr float DROP_Z = 845.878f;
constexpr float CARRY_YD_PER_MS = 5.6f / 1000.0f;
constexpr int32 READY_SPARE_MS = 1000;
constexpr float CIRCLE_CAST_REACH = 39.0f;
constexpr int32 CIRCLE_SPARE_MS = 3000;
constexpr int32 CIRCLE_OLD_MS = 60000;
constexpr float CIRCLE_PLACED = 3.0f;
constexpr int32 CIRCLE_LAY_MS = 2500;
constexpr int32 CIRCLE_WALKING_MS = 1000;
constexpr int32 CIRCLE_FIRST_MS = 1000;
constexpr uint32 FIRST_GRAB_MS = 24000;
constexpr Polar CIRCLE_SPOTS[] = {{281.0f, 30.0f}, {281.0f, 30.0f}, {125.0f, 30.0f}};

Position DropPointOf(Position const& valkyr)
{
    DropMarker const* best = std::min_element(std::begin(DROP_MARKERS), std::end(DROP_MARKERS),
                                              [&valkyr](DropMarker const& a, DropMarker const& b) {
                                                  return valkyr.GetExactDist2d(a.x, a.y) <
                                                         valkyr.GetExactDist2d(b.x, b.y);
                                              });
    return Position(best->x, best->y, DROP_Z);
}

SpellEffectInfo const* EffectOf(SpellInfo const* info, SpellEffects effect)
{
    for (SpellEffectInfo const& entry : info->Effects)
        if (entry.Effect == effect)
            return &entry;

    return nullptr;
}

bool BlinkLanding(Player* member, SpellInfo const* info, Position const& from, Position& to)
{
    SpellEffectInfo const* leap = EffectOf(info, SPELL_EFFECT_LEAP);
    if (!leap)
        return false;

    to = AtRadius(from, from.GetExactDist2d(LK_CENTER) - leap->CalcRadius(member));
    return true;
}

bool LeapLanding(Player* member, SpellInfo const* info, Position const& from, Position& to, float& seconds)
{
    SpellEffectInfo const* leap = EffectOf(info, SPELL_EFFECT_LEAP_BACK);
    if (!leap)
        return false;

    float const gravity = static_cast<float>(Movement::gravity);
    float const out = static_cast<float>(leap->MiscValue) / 10.0f;
    float const up = static_cast<float>(leap->CalcValue(member)) / 10.0f;
    float const height = std::max(from.GetPositionZ() - FLOOR_Z, 0.0f);
    seconds = (up + std::sqrt(up * up + 2.0f * gravity * height)) / gravity;
    to = AtRadius(from, from.GetExactDist2d(LK_CENTER) - out * seconds);
    return out > 0.0f && seconds > 0.0f;
}

bool CircleReaches(Player* member, Position const& from)
{
    GameObject* circle = member->GetGameObject(SPELL_DEMONIC_CIRCLE_SUMMON);
    return circle && circle->GetExactDist(from) <= CIRCLE_CAST_REACH;
}

int32 CircleLeftMs(Player* member)
{
    Aura const* circle = member->GetAura(SPELL_DEMONIC_CIRCLE_SUMMON);
    return circle && member->GetGameObject(SPELL_DEMONIC_CIRCLE_SUMMON) ? circle->GetDuration() : 0;
}

char const* WhyCalled(Player* member, Position const& valkyr, bool alone)
{
    uint32 const spellId = ReturnSpellOf(member);
    SpellInfo const* info = member->HasSpell(spellId) ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info)
        return "spell";

    Position const drop = DropPointOf(valkyr);
    int32 const leftMs = static_cast<int32>(valkyr.GetExactDist2d(drop) / CARRY_YD_PER_MS);
    int32 const readyMs = static_cast<int32>(member->GetSpellHistory()->GetRemainingCooldown(info));
    if (readyMs && readyMs + (alone ? 0 : READY_SPARE_MS) > leftMs)
        return "cooldown";

    if (!CanPayFor(member, info))
        return "cost";

    if (info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
        return "form";

    if (spellId == SPELL_DEMONIC_CIRCLE_TELEPORT)
    {
        if (CircleLeftMs(member) <= leftMs + CIRCLE_SPARE_MS)
            return "circle";

        return CircleReaches(member, drop) ? nullptr : "reach";
    }

    Position landing;
    float seconds = 0.0f;
    bool const known = spellId == SPELL_LK_BLINK ? BlinkLanding(member, info, drop, landing)
                                                 : LeapLanding(member, info, drop, landing, seconds);
    return known && FloorSeen(member, landing) ? nullptr : "floor";
}

ValkyrInfo const* RideOf(LateState const& st, Player* member)
{
    Unit const* ride = member->GetVehicleBase();
    if (!ride)
        return nullptr;

    auto const itr = std::find_if(st.valkyrs.begin(), st.valkyrs.end(), [ride](ValkyrInfo const& info)
                                  { return info.carrier && info.guid == ride->GetGUID(); });
    return itr != st.valkyrs.end() ? &*itr : nullptr;
}
}

uint32 ReturnSpellOf(Player* member)
{
    if (!IsLkDutyBot(member) || !IsRaidDpsBot(member))
        return 0;

    switch (member->getClass())
    {
        case CLASS_WARLOCK:
            return SPELL_DEMONIC_CIRCLE_TELEPORT;
        case CLASS_HUNTER:
            return SPELL_LK_DISENGAGE;
        case CLASS_MAGE:
            return SPELL_LK_BLINK;
        default:
            return 0;
    }
}

char const* ReturnName(uint32 spellId)
{
    switch (spellId)
    {
        case SPELL_DEMONIC_CIRCLE_TELEPORT:
            return "teleport";
        case SPELL_LK_DISENGAGE:
            return "disengage";
        case SPELL_LK_BLINK:
            return "blink";
        default:
            return "none";
    }
}

bool CastReturn(Player* member, uint32 spellId, char const*& why)
{
    SpellInfo const* info = KnownReady(member, spellId);
    if (!info)
    {
        why = "not ready";
        return false;
    }

    Position const from = member->GetPosition();
    if (spellId == SPELL_DEMONIC_CIRCLE_TELEPORT ? !CircleReaches(member, from) : from.GetPositionZ() <= FLOOR_Z)
    {
        why = spellId == SPELL_DEMONIC_CIRCLE_TELEPORT ? "out of reach" : "too late";
        return false;
    }

    Position landing;
    float seconds = 0.0f;
    bool const leap = spellId == SPELL_LK_DISENGAGE;
    bool const blink = spellId == SPELL_LK_BLINK;
    if (leap && !LeapLanding(member, info, from, landing, seconds))
    {
        why = "refused";
        return false;
    }

    member->SetStandState(UNIT_STAND_STATE_STAND);
    member->SetOrientation(blink ? from.GetAbsoluteAngle(LK_CENTER) : LK_CENTER.GetAbsoluteAngle(from));
    if (blink)
        member->AddUnitMovementFlag(MOVEMENTFLAG_FALLING);

    bool const cast = GET_PLAYERBOT_AI(member)->CastSpell(spellId, member);
    if (blink)
        member->RemoveUnitMovementFlag(MOVEMENTFLAG_FALLING);

    if (!cast)
    {
        why = "refused";
        return false;
    }

    if (leap)
    {
        member->GetMotionMaster()->Clear();
        member->GetMotionMaster()->MoveJump(landing.GetPositionX(), landing.GetPositionY(), landing.GetPositionZ(),
                                            from.GetExactDist(landing) / seconds,
                                            static_cast<float>(Movement::gravity) * seconds / 2.0f);
    }

    return true;
}

std::unordered_set<ObjectGuid> LeftAlone(LateState const& st, std::vector<Player*> const& members,
                                         IccLichKingPhaseId phase)
{
    std::unordered_set<ObjectGuid> alone;
    for (Player* member : members)
    {
        uint32 const spellId = ReturnSpellOf(member);
        if (!spellId)
            continue;

        ValkyrInfo const* ride = phase == IccLichKingPhaseId::Two ? RideOf(st, member) : nullptr;
        if (!ride)
        {
            NoteDerived(member, "lk.alone", "none");
            continue;
        }

        char const* why = WhyCalled(member, ride->pos, st.alone.count(ride->guid) != 0);
        if (!why)
            alone.insert(ride->guid);

        NoteDerived(member, "lk.alone", why ? std::string("called ") + why : std::string(ReturnName(spellId)));
    }

    return alone;
}

bool CircleWanted(LateState const& st, Player* bot, Position& spot)
{
    if (ReturnSpellOf(bot) != SPELL_DEMONIC_CIRCLE_TELEPORT || !bot->HasSpell(SPELL_DEMONIC_CIRCLE_TELEPORT) ||
        !KnownReady(bot, SPELL_DEMONIC_CIRCLE_SUMMON) || CampOnEdge(st))
        return false;

    spot = PolarSpot(CIRCLE_SPOTS[CampOf(st)]);
    if (!PlatformAccepts(bot, spot) || PuddleFouls(st, spot))
        return false;

    GameObject* circle = bot->GetGameObject(SPELL_DEMONIC_CIRCLE_SUMMON);
    return !circle || circle->GetExactDist2d(spot) > CIRCLE_PLACED || CircleLeftMs(bot) < CIRCLE_OLD_MS;
}

bool CircleDue(LateState const& st, LateBot const& bs, Player* bot, Position const& seat, uint32 now, Position& spot)
{
    int32 const grabMs = static_cast<int32>(st.quakeMs + FIRST_GRAB_MS - now);
    bool const first = grabMs > 0 && !bot->GetGameObject(SPELL_DEMONIC_CIRCLE_SUMMON);
    if (bs.phase != IccLichKingPhaseId::Two || st.push || bs.edge || bs.edgeBackMs || !st.valkyrDueMs ||
        (!first && ValkyrGrabDue(st, now)) || (st.defileActive && st.defileTarget == bot->GetGUID()) ||
        std::any_of(st.valkyrs.begin(), st.valkyrs.end(), [&st, first](ValkyrInfo const& info)
                    { return info.carrier || (!first && info.coming && !st.carriedMs.count(info.guid)); }) ||
        !CircleWanted(st, bot, spot))
        return false;

    if (first)
        return grabMs >= static_cast<int32>(RunMs(bot, bot->GetExactDist2d(spot))) + (bs.circle ? 0 : CIRCLE_FIRST_MS);

    float const way = bot->GetExactDist2d(spot) + spot.GetExactDist2d(seat);
    return static_cast<int32>(st.valkyrDueMs - now) >=
           static_cast<int32>(RunMs(bot, way)) + (bs.circle ? CIRCLE_WALKING_MS : CIRCLE_LAY_MS);
}
}
