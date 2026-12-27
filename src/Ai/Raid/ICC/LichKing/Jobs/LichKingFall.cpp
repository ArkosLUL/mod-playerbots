/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingFall.h"

#include <iterator>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "ICCSharedHelpers.h"
#include "LichKingCommon.h"
#include "LichKingReturns.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidInstanceState.h"
#include "ThreatManager.h"
#include "Timer.h"

namespace IccLichKing
{
namespace
{
constexpr uint32 CARRY_SCAN_MS = 200;
constexpr float LANDED_YD = 1.0f;
constexpr float RIM_BOTTOM_Z = FLOOR_Z - 40.0f;
constexpr float RIM_SLIDE_YD = 2.0f;

struct Fall
{
    float fromZ = 0.0f;
    bool dead = false;
    uint32 spell = 0;
    uint32 cast = 0;
    bool refused = false;
};

struct FallState
{
    bool scanned = false;
    uint32 scanMs = 0;
    std::unordered_set<ObjectGuid> carried;
    std::unordered_map<ObjectGuid, Fall> falls;
};

RaidInstanceState<FallState> fallStates;

FallState const* FallStateOf(Player* player)
{
    return player && player->GetMapId() == ICC_MAP_ID && player->GetInstanceId()
               ? fallStates.Find(player->GetInstanceId())
               : nullptr;
}

bool Dropped(Player* player)
{
    FallState const* st = FallStateOf(player);
    return st && st->falls.count(player->GetGUID());
}

bool OnValkyr(Player* member)
{
    Unit* base = member->GetVehicleBase();
    return base && base->GetEntry() == NPC_LK_VALKYR;
}

void NoteCarried(FallState& st, Player* bot, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < CARRY_SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    for (Player* member : LkMembersOnMap(bot))
        if (IsLkDutyBot(member) && OnValkyr(member) && st.carried.insert(member->GetGUID()).second)
        {
            NoteDerived(member, "lk.drop", "carried");
            NoteDerived(member, "lk.back", "none");
        }
}

void NoteDrops(FallState& st, Player* bot)
{
    for (auto itr = st.carried.begin(); itr != st.carried.end();)
    {
        Player* member = ObjectAccessor::GetPlayer(*bot, *itr);
        bool const here = IccSameInstance(bot, member);
        if (here && OnValkyr(member))
        {
            ++itr;
            continue;
        }

        if (here && OnPlatform(member))
        {
            bool const floor = IsLkFloorUnder(member);
            bool const body = !member->IsAlive();
            NoteDerived(member, "lk.drop", body ? "body" : floor ? "floor" : "fall");
            if (!floor)
                st.falls[member->GetGUID()] = {member->GetPositionZ(), body, body ? 0 : ReturnSpellOf(member)};

            if (!floor && !body)
            {
                member->InterruptNonMeleeSpells(true);
                member->AttackStop();
                member->GetMotionMaster()->Clear();
                member->GetThreatMgr().ResetAllMyThreatOnOthers();
            }
        }

        itr = st.carried.erase(itr);
    }
}

void Land(Player* member, float fromZ)
{
    MovementInfo landing = member->m_movementInfo;
    landing.pos.Relocate(member->GetPosition());
    member->SetFallInformation(0, fromZ);
    member->HandleFall(landing);
    member->SetFallInformation(0, member->GetPositionZ());
}

void SlideOffRim(Player* member)
{
    Position const off = AtRadius(member->GetPosition(), member->GetExactDist2d(LK_CENTER) + RIM_SLIDE_YD);
    member->UpdatePosition(off.GetPositionX(), off.GetPositionY(), member->GetPositionZ(), member->GetOrientation());
}

bool KeepFalling(Player* member, Fall const& fall)
{
    Movement::MoveSpline const& spline = *member->movespline;
    if (spline.Initialized() && !spline.Finalized() && spline.isFalling())
        return true;

    float const z = member->GetPositionZ();
    float const ground =
        member->GetMapHeight(member->GetPositionX(), member->GetPositionY(), z, true, MAX_FALL_DISTANCE);
    if (ground <= INVALID_HEIGHT)
        return false;

    if (z - ground <= LANDED_YD)
    {
        if (z > RIM_BOTTOM_Z)
        {
            SlideOffRim(member);
            return true;
        }

        Land(member, fall.fromZ);
        return !member->IsAlive();
    }

    member->GetMotionMaster()->MoveFall();
    // MoveFall leaves this flag on a bot for good, there is no client to clear it
    member->RemoveUnitMovementFlag(MOVEMENTFLAG_FALLING);
    return true;
}

void TryReturn(Player* member, Fall& fall)
{
    char const* why = "";
    if (CastReturn(member, fall.spell, why))
    {
        fall.cast = fall.spell;
        fall.spell = 0;
        NoteDerived(member, "lk.back", std::string("cast ") + ReturnName(fall.cast));
        return;
    }

    if (!fall.refused)
        NoteDerived(member, "lk.back", std::string("failed ") + why);

    fall.refused = true;
}

bool KeepReturning(Player* member, Fall& fall)
{
    if (member->IsBeingTeleported())
        return true;

    Movement::MoveSpline const& spline = *member->movespline;
    if (spline.Initialized() && !spline.Finalized())
        return true;

    float const z = member->GetPositionZ();
    if (z < FLOOR_Z - LANDED_YD || !IsLkFloorUnder(member))
    {
        fall.cast = 0;
        NoteDerived(member, "lk.back", "failed short");
        return KeepFalling(member, fall);
    }

    if (z > FLOOR_Z + LANDED_YD)
    {
        member->GetMotionMaster()->MoveFall();
        member->RemoveUnitMovementFlag(MOVEMENTFLAG_FALLING);
        return true;
    }

    member->SetFallInformation(0, z);
    NoteDerived(member, "lk.back", ReturnName(fall.cast));
    return false;
}

bool KeepFall(Player* member, Fall& fall)
{
    if (fall.spell)
        TryReturn(member, fall);

    return fall.cast ? KeepReturning(member, fall) : KeepFalling(member, fall);
}

void UpdateFalls(FallState& st, Player* bot)
{
    for (auto itr = st.falls.begin(); itr != st.falls.end();)
    {
        Player* member = ObjectAccessor::GetPlayer(*bot, itr->first);
        Fall& fall = itr->second;
        bool keep =
            IccSameInstance(bot, member) && OnPlatform(member) && (fall.cast || !member->IsBeingTeleported());
        if (keep && !member->IsAlive())
            fall.dead = true;
        else if (keep)
            keep = !fall.dead && KeepFall(member, fall);

        itr = keep ? std::next(itr) : st.falls.erase(itr);
    }
}
}

void TickLkFalls(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsInWorld() || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    FallState& st = fallStates.For(bot->GetInstanceId());
    NoteCarried(st, bot, getMSTime());
    NoteDrops(st, bot);
    UpdateFalls(st, bot);
}

bool IsAnyLkFall(Player* bot)
{
    FallState const* st = FallStateOf(bot);
    return st && !st->falls.empty();
}

bool IsLkFalling(Player* player) { return Dropped(player) && player->IsAlive(); }

bool IsLkFallBody(Player* bot, Player* dead)
{
    return IccSameInstance(bot, dead) && Dropped(dead) && !dead->IsAlive() && OnPlatform(dead);
}
}
