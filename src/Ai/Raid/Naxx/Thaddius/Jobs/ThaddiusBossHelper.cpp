/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusBossHelper.h"

#include <cmath>
#include <iterator>
#include <mutex>
#include <unordered_map>
#include <utility>

#include "AreaDefines.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "Timer.h"

namespace
{
bool NaxxHasStrategyAnyState(Player* player, char const* name)
{
    if (!player || !name)
        return false;

    if (PlayerbotAI* botAI = GET_PLAYERBOT_AI(player))
        return botAI->HasStrategy(name, BOT_STATE_NON_COMBAT) || botAI->HasStrategy(name, BOT_STATE_COMBAT);

    return false;
}
}  // namespace

bool ThaddiusBossHelper::UpdateBossAI()
{
    // Phase-1 logic relies on stable pet pointers (Feugen/Stalagg).
    // Keep them updated even if the boss ("thaddius") is not yet a valid target.

    _unit = ObjectAccessor::GetUnit(*bot, _unitGuid);
    if (!bot->IsInCombat())
    {
        Reset();
    }
    if (_unitGuid && (!_unit || !_unit->IsAlive()))
    {
        Reset();
    }
    if (!_unit)
    {
        _unit = AI_VALUE2(Unit*, "find target", "thaddius");
        _unitGuid = _unit ? _unit->GetGUID() : ObjectGuid::Empty;
    }

    // Try to resolve pets by name first (normal case).
    feugen = AI_VALUE2(Unit*, "find target", "feugen");
    stalagg = AI_VALUE2(Unit*, "find target", "stalagg");

    // Fallback: resolve pets from RTI icons (works even when "find target" is not yet available at pull).
    auto ResolveFromIcon = [&](uint8 icon)
    {
        Unit* u = GetMarkedUnitRaw(icon);
        if (!u)
            return;

        if (Creature const* c = u->ToCreature())
        {
            if (!feugen && c->GetEntry() == NPC_FEUGEN)
                feugen = u;
            if (!stalagg && c->GetEntry() == NPC_STALAGG)
                stalagg = u;
        }

        // Safety fallback (should not be needed in retail data, but keeps it resilient).
        if (!feugen && botAI->EqualLowercaseName(u->GetName(), "feugen"))
            feugen = u;
        if (!stalagg && botAI->EqualLowercaseName(u->GetName(), "stalagg"))
            stalagg = u;
    };

    ResolveFromIcon(RAID_ICON_SKULL);
    ResolveFromIcon(RAID_ICON_CROSS);
    ResolveFromIcon(RAID_ICON_SQUARE);

    // A bot waiting at its pre-pull staging spot is out of aggro range with no threat and, in
    // an unmarked raid, no icon either - so neither path above resolves and it never joins
    // phase 1. Fall back to an entry lookup, but only accept an add that is already fighting:
    // resolving idle adds here would flip IsPhasePet() for ThaddiusGenericMultiplier and kill
    // follow-master for anyone walking past the room.
    if (!stalagg)
    {
        if (Unit* found = EncounterHelpers::GetFirstAliveUnitByEntry(botAI, NPC_STALAGG); found && found->IsInCombat())
            stalagg = found;
    }
    if (!feugen)
    {
        if (Unit* found = EncounterHelpers::GetFirstAliveUnitByEntry(botAI, NPC_FEUGEN); found && found->IsInCombat())
            feugen = found;
    }

    // Consider the helper "available" as soon as we have the boss OR at least one pet.
    return _unit != nullptr || feugen != nullptr || stalagg != nullptr;
}

bool ThaddiusBossHelper::ResolvePetsPrepull()
{
    stalagg = ResolvePrepullPet(_prepullStalaggGuid, NPC_STALAGG);
    feugen = ResolvePrepullPet(_prepullFeugenGuid, NPC_FEUGEN);

    return !EncounterHelpers::IsDownOrFeigning(stalagg) && !EncounterHelpers::IsDownOrFeigning(feugen);
}

bool ThaddiusBossHelper::IsInThaddiusRoom(WorldObject const* who)
{
    return who && who->GetMapId() == MAP_NAXXRAMAS && who->GetPositionZ() > ROOM_FLOOR_Z &&
           who->GetExactDist2d(ROOM_ANCHOR_X, ROOM_ANCHOR_Y) <= ROOM_RADIUS;
}

bool ThaddiusBossHelper::IsPrepullStagingActive()
{
    if (bot->GetMapId() != MAP_NAXXRAMAS || bot->IsInCombat())
        return false;

    if (!IsInThaddiusRoom(bot))
        return false;

    // Hold the split only while whoever leads the raid is in here too, so it releases by
    // itself the moment the room is left.
    Player* leader = botAI->GetMaster();
    if (!leader)
    {
        if (Group* group = bot->GetGroup())
            leader = ObjectAccessor::FindPlayer(group->GetLeaderGUID());
    }
    if (!IsInThaddiusRoom(leader))
        return false;

    if (!ResolvePetsPrepull())
        return false;

    return !stalagg->IsInCombat() && !feugen->IsInCombat();
}

bool ThaddiusBossHelper::IsPrepullStagingSafe(PrepullStaging const& pos) const
{
    if (!pos.IsSet())
        return false;

    float dStalagg = std::hypot(pos.x - stalaggSpawn.first, pos.y - stalaggSpawn.second);
    float dFeugen = std::hypot(pos.x - feugenSpawn.first, pos.y - feugenSpawn.second);
    if (dStalagg < PREPULL_AGGRO_SAFE_DIST || dFeugen < PREPULL_AGGRO_SAFE_DIST)
        return false;

    return std::fabs(bot->GetMapHeight(pos.x, pos.y, pos.z) - pos.z) < 2.0f;
}

bool ThaddiusBossHelper::IsPrepullStagingUsable()
{
    if (!IsPrepullStagingActive())
        return false;

    Unit* pet = GetPetForSide(IsAssignedToPrimarySide(bot));
    if (!pet)
        return false;

    return IsPrepullStagingSafe(PrepullGetStagingPos(pet));
}

bool ThaddiusBossHelper::IsPhaseTransition()
{
    if (IsPhasePet())
    {
        return false;
    }
    return _unit && _unit->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
}

bool ThaddiusBossHelper::IsOnFeugenSide(Unit const* unit) const
{
    if (!unit)
        return false;

    float dFeugen = unit->GetDistance2d(tankPosFeugen.first, tankPosFeugen.second);
    float dStalagg = unit->GetDistance2d(tankPosStalagg.first, tankPosStalagg.second);
    return dFeugen < dStalagg;
}

Unit* ThaddiusBossHelper::GetNearestPet()
{
    Unit* unit = nullptr;
    if (!EncounterHelpers::IsDownOrFeigning(feugen))
    {
        unit = feugen;
    }
    if (!EncounterHelpers::IsDownOrFeigning(stalagg) && (!feugen || bot->GetDistance(stalagg) < bot->GetDistance(feugen)))
    {
        unit = stalagg;
    }
    return unit;
}

Unit* ThaddiusBossHelper::GetMarkedUnitRaw(uint8 iconIndex)
{
    Group* group = bot->GetGroup();
    if (!group)
        return nullptr;

    ObjectGuid guid = group->GetTargetIcon(iconIndex);
    if (guid.IsEmpty())
        return nullptr;

    Unit* unit = botAI->GetUnit(guid);
    if (!unit || !unit->IsAlive())
        return nullptr;

    return unit;
}

bool ThaddiusBossHelper::IsPet(Unit const* unit) const
{
    if (!unit)
        return false;
    if (Creature const* c = unit->ToCreature())
    {
        uint32 entry = c->GetEntry();
        return entry == NPC_FEUGEN || entry == NPC_STALAGG;
    }
    return false;
}

Unit* ThaddiusBossHelper::GetMarkedPet(uint8 iconIndex)
{
    Unit* unit = GetMarkedUnitRaw(iconIndex);
    return IsPet(unit) && !EncounterHelpers::IsDownOrFeigning(unit) ? unit : nullptr;
}

bool ThaddiusBossHelper::GetPetIconPair(uint8& primaryIcon, uint8& secondaryIcon)
{
    if (GetMarkedPet(RAID_ICON_SKULL) && GetMarkedPet(RAID_ICON_CROSS))
    {
        primaryIcon = RAID_ICON_SKULL;
        secondaryIcon = RAID_ICON_CROSS;
        return true;
    }

    if (GetMarkedPet(RAID_ICON_CROSS) && GetMarkedPet(RAID_ICON_SQUARE))
    {
        primaryIcon = RAID_ICON_CROSS;
        secondaryIcon = RAID_ICON_SQUARE;
        return true;
    }

    if (GetMarkedPet(RAID_ICON_SKULL) && GetMarkedPet(RAID_ICON_SQUARE))
    {
        primaryIcon = RAID_ICON_SKULL;
        secondaryIcon = RAID_ICON_SQUARE;
        return true;
    }

    return false;
}

bool ThaddiusBossHelper::HasPetIconPair()
{
    uint8 primaryIcon = RAID_ICON_SKULL;
    uint8 secondaryIcon = RAID_ICON_CROSS;
    return GetPetIconPair(primaryIcon, secondaryIcon);
}

bool ThaddiusBossHelper::IsMainTankEngagedOnPets() const
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive())
            continue;
        if (!PlayerbotAI::IsTank(member) || !PlayerbotAI::IsMainTank(member))
            continue;

        Unit* victim = member->GetVictim();
        if (IsPet(victim))
            return true;
    }
    return false;
}

bool ThaddiusBossHelper::IsOffTankEngagedOnPets() const
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive())
            continue;
        if (!PlayerbotAI::IsTank(member) || PlayerbotAI::IsMainTank(member))
            continue;

        Unit* victim = member->GetVictim();
        if (IsPet(victim))
            return true;
    }
    return false;
}

bool ThaddiusBossHelper::IsAssignedToPrimarySide(Player* player)
{
    if (player != bot)
        return ResolveSideFor(player);

    uint32 now = getMSTime();
    if (_sideCacheValid && _sideCacheTime == now)
        return _sideCacheValue;

    _sideCacheValue = ResolveSideFor(player);
    _sideCacheTime = now;
    _sideCacheValid = true;
    return _sideCacheValue;
}

bool ThaddiusBossHelper::ResolveSideFor(Player* player)
{
    bool computed = ComputeAssignedToPrimarySide(player);
    if (!player || PlayerbotAI::IsTank(player))
        return computed;

    return LatchedPrimarySide(player, computed);
}

bool ThaddiusBossHelper::LatchedPrimarySide(Player* player, bool computed)
{
    struct SideLatch
    {
        bool primary = false;
        uint32 lastUsedMs = 0;
    };

    // Same reasoning as HeiganBossHelper::PhaseStateFor - instances update on parallel map
    // threads, so the container needs guarding even though each entry is only ever touched by
    // the thread owning that player's map.
    static std::mutex mutex;
    static std::unordered_map<ObjectGuid, SideLatch> latches;

    uint32 now = getMSTime();
    std::lock_guard<std::mutex> guard(mutex);

    // Nothing ever erases on its own, so drop what has gone stale once the map gets big.
    if (latches.size() > 200)
    {
        for (auto it = latches.begin(); it != latches.end();)
            it = (getMSTimeDiff(it->second.lastUsedMs, now) > SideLatchStaleMs) ? latches.erase(it) : std::next(it);
    }

    SideLatch& latch = latches[player->GetGUID()];
    if (!latch.lastUsedMs || getMSTimeDiff(latch.lastUsedMs, now) > SideLatchStaleMs)
        latch.primary = computed;

    latch.lastUsedMs = now;
    return latch.primary;
}

bool ThaddiusBossHelper::ComputeAssignedToPrimarySide(Player* player)
{
    if (!player)
        return true;

    Group* group = bot->GetGroup();

    if (PlayerbotAI::IsTank(player))
    {
        if (NaxxHasStrategyAnyState(player, "tank face"))
            return true;

        if (NaxxHasStrategyAnyState(player, "tank assist") && !NaxxHasStrategyAnyState(player, "tank face"))
            return false;

        if (PlayerbotAI::IsMainTank(player))
            return true;

        // Split remaining tanks evenly: first non-main tank -> secondary, then alternate.
        uint32 index = 0;
        if (group)
        {
            for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
            {
                Player* member = ref->GetSource();
                if (!member || !member->IsAlive())
                    continue;
                if (!PlayerbotAI::IsTank(member) || PlayerbotAI::IsMainTank(member))
                    continue;
                if (member == player)
                    return (index % 2) == 1;
                ++index;
            }
        }

        // Lone/unmatched tank (no group, or own entry transiently skipped): use the
        // same stable parity fallback the heal/DPS branches use instead of pinning
        // to one pet.
        int32 slotIndex = botAI->GetGroupSlotIndex(player);
        if (slotIndex >= 0)
            return (slotIndex % 2) == 1;
        return (player->GetGUID().GetCounter() % 2) == 1;
    }

    // Even 50/50 split per role by group-order index parity, independent of raid size.
    // Healers walk 0,1,2,3 -> primary,secondary,primary,secondary, so both adds are guaranteed
    // a healer as long as the raid brings two. One healer cannot cover both: the two staging
    // spots are ~82 yd apart.
    if (PlayerbotAI::IsHeal(player))
    {
        uint32 index = 0;
        if (group)
        {
            for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
            {
                Player* member = ref->GetSource();
                if (!member || !member->IsAlive())
                    continue;

                if (PlayerbotAI::IsTank(member) || !PlayerbotAI::IsHeal(member))
                    continue;

                if (member == player)
                    return (index % 2) == 0;

                ++index;
            }
        }
    }

    uint32 index = 0;
    if (group)
    {
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (!member || !member->IsAlive())
                continue;

            if (PlayerbotAI::IsTank(member) || PlayerbotAI::IsHeal(member))
                continue;

            if (member == player)
                return (index % 2) == 0;

            ++index;
        }
    }

    int32 slotIndex = botAI->GetGroupSlotIndex(player);
    if (slotIndex >= 0)
        return (slotIndex % 2) == 0;

    return (player->GetGUID().GetCounter() % 2) == 0;
}

Unit* ThaddiusBossHelper::GetPetForSide(bool primary, bool allowSiblingFallback)
{
    uint8 primaryIcon = RAID_ICON_SKULL;
    uint8 secondaryIcon = RAID_ICON_CROSS;
    if (GetPetIconPair(primaryIcon, secondaryIcon))
    {
        if (Unit* marked = GetMarkedPet(primary ? primaryIcon : secondaryIcon))
            return marked;
    }

    Unit* preferred = primary ? stalagg : feugen;
    Unit* sibling   = primary ? feugen : stalagg;
    if (!EncounterHelpers::IsDownOrFeigning(preferred))
        return preferred;
    if (allowSiblingFallback && !EncounterHelpers::IsDownOrFeigning(sibling))
        return sibling;
    return nullptr;
}

bool ThaddiusBossHelper::PetSyncSuppress(Unit* target)
{
    if (!target || !feugen || !stalagg)
        return false;
    if (target != feugen && target != stalagg)
        return false;
    // Once one pet is down the window is over: it sits at 1 HP feigning and would drag the
    // sibling's damage to a halt.
    if (EncounterHelpers::IsDownOrFeigning(feugen) || EncounterHelpers::IsDownOrFeigning(stalagg))
        return false;

    float targetPct = target->GetHealthPct();
    Unit* other = (target == feugen) ? stalagg : feugen;
    float otherPct = other->GetHealthPct();

    // Only manage the sync near death: while both pets are healthy, burn freely.
    if (targetPct > SYNC_WINDOW_PCT && otherPct > SYNC_WINDOW_PCT)
        return false;

    // Both within the floor band -> free-burn both to death simultaneously.
    if (targetPct <= SYNC_FLOOR_RELEASE_PCT && otherPct <= SYNC_FLOOR_RELEASE_PCT)
        return false;

    // Hard floor: don't push this pet to 0 while the sibling is still above the band.
    if (targetPct <= SYNC_HARD_FLOOR_PCT)
        return true;

    // Balance hold: this pet is already the lower one -> let the sibling catch up.
    if (targetPct < otherPct - SYNC_BALANCE_MARGIN)
        return true;

    return false;
}

Unit* ThaddiusBossHelper::GetAssignedPetForBot()
{
    bool hasPair = HasPetIconPair();

    if (PlayerbotAI::IsTank(bot))
    {
        if (hasPair && (!bot->IsInCombat() || (!IsMainTankEngagedOnPets() && !IsOffTankEngagedOnPets())))
        {
            if (Unit* pet = GetPetForSide(IsAssignedToPrimarySide(bot)))
                return pet;
        }

        Unit* feugenAlive = !EncounterHelpers::IsDownOrFeigning(feugen) ? feugen : nullptr;
        Unit* stalaggAlive = !EncounterHelpers::IsDownOrFeigning(stalagg) ? stalagg : nullptr;

        if (feugenAlive || stalaggAlive)
        {
            float dFeugen = bot->GetDistance2d(tankPosFeugen.first, tankPosFeugen.second);
            float dStalagg = bot->GetDistance2d(tankPosStalagg.first, tankPosStalagg.second);
            if (hasPair && (dFeugen > 45.0f && dStalagg > 45.0f))
            {
                if (Unit* pet = GetPetForSide(IsAssignedToPrimarySide(bot)))
                    return pet;
            }
            bool onFeugenSide = IsOnFeugenSide(bot);
            Unit* sidePet = onFeugenSide ? feugenAlive : stalaggAlive;
            Unit* otherPet = onFeugenSide ? stalaggAlive : feugenAlive;
            if (sidePet)
                return sidePet;
            if (otherPet)
                return otherPet;
        }

        return GetNearestPet();
     }

    // Non-tanks hold their side for the whole phase. Both the sibling fallback and the
    // nearest-pet one would send half the raid sprinting across the room the moment their own
    // add drops into its feign, which is exactly when nobody should be moving. Returning null
    // just means there is nothing to do on this side any more.
    return GetPetForSide(IsAssignedToPrimarySide(bot), false);
}

std::pair<float, float> ThaddiusBossHelper::PetPhaseGetPosForTank(Unit* pet)
{
    if (pet == feugen)
        return tankPosFeugen;
    return tankPosStalagg;
}

std::pair<float, float> ThaddiusBossHelper::PetPhaseGetPosForRanged(Unit* pet)
{
    if (pet == feugen)
        return rangedPosFeugen;
    return rangedPosStalagg;
}

void ThaddiusBossHelper::Reset()
{
    _unit = nullptr;
    _unitGuid.Clear();
    feugen = nullptr;
    stalagg = nullptr;
    _sideCacheValid = false;
}

Unit* ThaddiusBossHelper::ResolvePrepullPet(ObjectGuid& cached, uint32 entry)
{
    if (!cached.IsEmpty())
    {
        if (Unit* unit = botAI->GetUnit(cached))
        {
            if (unit->IsAlive())
                return unit;
        }
        cached.Clear();
    }

    Unit* found = EncounterHelpers::GetFirstAliveUnitByEntry(botAI, entry);
    if (!found)
    {
        // Marks resolve at any range, unlike the grid search.
        for (uint8 icon : {RAID_ICON_SKULL, RAID_ICON_CROSS, RAID_ICON_SQUARE})
        {
            Unit* marked = GetMarkedUnitRaw(icon);
            Creature const* c = marked ? marked->ToCreature() : nullptr;
            if (c && c->GetEntry() == entry)
            {
                found = marked;
                break;
            }
        }
    }

    if (found)
        cached = found->GetGUID();

    return found;
}
