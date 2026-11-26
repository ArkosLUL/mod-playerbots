/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaDrakesStands.h"

#include <cmath>
#include <string>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "SindragosaDrakesCommon.h"
#include "SindragosaDrakesHazards.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccSindragosa
{
namespace
{
constexpr float DRAKE_ANCHOR = 8.0f;
constexpr float ALT_STEPS[] = {5.0f, 10.0f};
constexpr uint8 ALT_HEADINGS = 8;
constexpr float ROAR_KEEP = 37.0f;
constexpr float ALT_CAST_REACH = 40.0f;
constexpr float ALT_HEAL_REACH = 38.0f;
constexpr float FLOOR_TOLERANCE = 1.5f;
constexpr float SIGHT_EYE = 2.0f;
constexpr uint32 ALT_RETRY_MS = 1000;

bool Landed(Creature* drake) { return DrakeIndex(drake) != RIMEFANG || !RimefangUp(drake); }

Position const& LandSpot(uint8 index) { return index == RIMEFANG ? ICC_SG_RIMEFANG_LAND : ICC_SG_SPINESTALKER_LAND; }

Position const& StandSpot(uint8 index, StandRole role)
{
    bool const rimefang = index == RIMEFANG;
    switch (role)
    {
        case StandRole::Tank:
            return rimefang ? ICC_SG_RIMEFANG_TANK : ICC_SG_SPINESTALKER_TANK;
        case StandRole::Melee:
            return rimefang ? ICC_SG_RIMEFANG_MELEE : ICC_SG_SPINESTALKER_MELEE;
        default:
            return rimefang ? ICC_SG_RIMEFANG_RANGED : ICC_SG_SPINESTALKER_RANGED;
    }
}

char const* RoleName(StandRole role)
{
    switch (role)
    {
        case StandRole::Tank:
            return "tank";
        case StandRole::Melee:
            return "melee";
        default:
            return "ranged";
    }
}

bool StaticSight(Player* bot, Position const& from, Position const& to)
{
    return bot->GetMap()->isInLineOfSight(from.GetPositionX(), from.GetPositionY(), from.GetPositionZ() + SIGHT_EYE,
                                          to.GetPositionX(), to.GetPositionY(), to.GetPositionZ() + SIGHT_EYE,
                                          bot->GetPhaseMask(), LINEOFSIGHT_CHECK_VMAP,
                                          VMAP::ModelIgnoreFlags::Nothing);
}

bool AltStand(DrakeState const& st, Player* bot, uint8 index, Position const& stand, Position& out)
{
    Position const& tank = StandSpot(index, StandRole::Tank);
    bool const healer = PlayerbotAI::IsHeal(bot);
    for (float step : ALT_STEPS)
        for (uint8 heading = 0; heading < ALT_HEADINGS; ++heading)
        {
            float const angle = static_cast<float>(heading) * 2.0f * static_cast<float>(M_PI) / ALT_HEADINGS;
            Position const wanted(stand.GetPositionX() + step * std::cos(angle),
                                  stand.GetPositionY() + step * std::sin(angle), stand.GetPositionZ());
            if (Fouled(st, wanted) || wanted.GetExactDist2d(LandSpot(index)) > ALT_CAST_REACH ||
                (healer && wanted.GetExactDist2d(tank) > ALT_HEAL_REACH) ||
                (index == SPINESTALKER && wanted.GetExactDist2d(ICC_SG_SPINESTALKER_LAND) < ROAR_KEEP))
                continue;

            Position const floor = ValidateStaticFloorPoint(bot, wanted);
            if (floor.GetExactDist2d(wanted) > FLOOR_TOLERANCE || !StaticSight(bot, floor, tank))
                continue;

            out = floor;
            return true;
        }

    return false;
}

Stand const* HeldStand(PlayerbotAI* botAI)
{
    DrakeState const* st = LiveDrakes(botAI);
    if (!st)
        return nullptr;

    auto const itr = st->stands.find(botAI->GetBot()->GetGUID());
    return itr != st->stands.end() && itr->second.role != StandRole::None ? &itr->second : nullptr;
}
}

void AssignHealers(DrakeState& st, Player* bot, std::vector<Player*> const& members)
{
    st.healerDrake.clear();
    if (!FightingDrake(bot, RIMEFANG) || !FightingDrake(bot, SPINESTALKER))
        return;

    std::vector<Player*> healers;
    for (Player* member : members)
        if (IsDutyBot(member) && PlayerbotAI::IsHeal(member) && !IsTankPlayer(member))
            healers.push_back(member);

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    for (size_t index = 0; index < healers.size(); ++index)
        st.healerDrake[healers[index]->GetGUID()] = static_cast<uint8>(index % DRAKE_COUNT);
}

void UpdateStand(DrakeState& st, PlayerbotAI* botAI, uint32 now)
{
    Player* bot = botAI->GetBot();
    Stand& stand = st.stands[bot->GetGUID()];
    int index = -1;
    StandRole role = StandRole::None;
    auto const split = st.healerDrake.find(bot->GetGUID());
    if (IsDutyBot(bot))
    {
        if (uint8 const owned = OwnedIndex(st, bot))
        {
            index = owned - 1;
            role = StandRole::Tank;
        }
        else if (split != st.healerDrake.end())
        {
            index = split->second;
            role = StandRole::Ranged;
        }
        else if (Creature* focus = FocusDrake(botAI))
        {
            index = DrakeIndex(focus);
            role = !IsTankPlayer(bot) && (PlayerbotAI::IsHeal(bot) || PlayerbotAI::IsRanged(bot)) ? StandRole::Ranged
                                                                                                 : StandRole::Melee;
        }
    }

    uint8 const slot = static_cast<uint8>(index + 1);
    Creature* drake = index >= 0 ? FightingDrake(bot, static_cast<uint8>(index)) : nullptr;
    Position spot;
    bool alt = false;
    if (drake)
    {
        spot = StandSpot(static_cast<uint8>(index), role);
        bool const anchored =
            role == StandRole::Tank || drake->GetExactDist2d(LandSpot(static_cast<uint8>(index))) <= DRAKE_ANCHOR;
        if (!Landed(drake) || !anchored)
            drake = nullptr;
        else if (Fouled(st, spot))
        {
            bool const same = stand.role == role && stand.drake == slot;
            if (same && stand.alt && !Fouled(st, stand.spot))
            {
                spot = stand.spot;
                alt = true;
            }
            else if (role == StandRole::Ranged &&
                     (!stand.altTriedMs || getMSTimeDiff(stand.altTriedMs, now) >= ALT_RETRY_MS))
            {
                stand.altTriedMs = now;
                Position const own = spot;
                alt = AltStand(st, bot, static_cast<uint8>(index), own, spot);
                if (!alt)
                    drake = nullptr;
            }
            else
                drake = nullptr;
        }
    }

    if (!drake)
    {
        stand.role = StandRole::None;
        stand.alt = false;
        NoteDerived(bot, "sg.drake.stand", "none");
        return;
    }

    if (stand.role != role || stand.drake != slot || stand.spot.GetExactDist2d(spot) > 0.5f)
    {
        stand.role = role;
        stand.drake = slot;
        stand.spot = spot;
        stand.parked = false;
    }

    stand.alt = alt;
    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= SG_DRAKE_STAND_UNPARK : distance <= SG_DRAKE_STAND_PARK;
    if (RaidObs::Active())
        NoteDerived(bot, "sg.drake.stand", std::string(RoleName(role)) + " " + DRAKE_NAMES[index] + (alt ? " alt" : ""));
}

bool IsSgDrakeHoldingStand(PlayerbotAI* botAI) { return HeldStand(botAI) != nullptr; }

bool GetSgDrakeStandWalk(PlayerbotAI* botAI, Position& spot)
{
    Stand const* stand = HeldStand(botAI);
    if (!stand || stand->parked)
        return false;

    spot = stand->spot;
    return true;
}

bool IsSgDrakeMovementOwned(PlayerbotAI* botAI)
{
    DrakeState const* st = LiveDrakes(botAI);
    return st && (HeldStand(botAI) || StandingIn(*st, botAI->GetBot()) != IcyKind::None);
}
}
