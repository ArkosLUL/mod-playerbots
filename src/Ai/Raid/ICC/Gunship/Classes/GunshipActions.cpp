/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipActions.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "EquipAction.h"
#include "GunshipCannons.h"
#include "GunshipDefensives.h"
#include "GunshipHazards.h"
#include "GunshipJumps.h"
#include "GunshipStands.h"
#include "GunshipState.h"
#include "ICCSharedHelpers.h"
#include "LastMovementValue.h"
#include "Playerbots.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "Vehicle.h"

using namespace IccGunship;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
constexpr uint32 ZAFOD_GOSSIP_MENU_ID = 10885;
constexpr uint32 ZAFOD_GOSSIP_OPTION = 0;
}

Position const* IccGunshipWalkAction::WalkInFlight()
{
    if (!walking || !bot->isMoving() || !BookedOnWalkSpot())
        return nullptr;

    return &walkSpot;
}

bool IccGunshipWalkAction::WalkTo(Position const& spot, MovementPriority priority)
{
    if (bot->IsMovementPreventedByCasting())
        return false;

    uint32 const now = getMSTime();
    if (walking && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS && BookedOnWalkSpot())
        AI_VALUE(LastMovement&, "last movement").clear();

    walkSpot = spot;
    walking = true;
    walkIssuedMs = now;
    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, priority);
}

bool IccGunshipWalkAction::WalkClear(Position const& spot, MovementPriority priority)
{
    Position const* inFlight = WalkInFlight();
    Position leg;
    if (!GsbWalkLeg(botAI, spot, inFlight, leg))
    {
        if (inFlight)
        {
            bot->GetMotionMaster()->Clear();
            bot->StopMoving();
            AI_VALUE(LastMovement&, "last movement").clear();
        }

        DropWalk();
        return false;
    }

    if (inFlight && inFlight->GetExactDist2d(leg) <= WALK_SPOT_TOLERANCE)
        return true;

    return WalkTo(leg, priority);
}

bool IccGunshipWalkAction::BookedOnWalkSpot()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - walkSpot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - walkSpot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

bool IccGunshipDodgeAction::Execute(Event /*event*/)
{
    if (!GsbDodging(botAI) || !botAI->CanMove())
        return false;

    GsbSide const* side = GsbSideOf(bot);
    if (!side)
        return false;

    std::vector<EncounterHelpers::HazardCircle> const hazards = GsbHazards(botAI, true);
    std::vector<EncounterHelpers::HazardCircle> const landing = GsbHazards(botAI, false);
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (!bot->isMoving() && last.msTime && getMSTimeDiff(last.msTime, getMSTime()) > WALK_STALL_MS)
        last.clear();

    if (bot->isMoving() && last.msTime && last.priority == MovementPriority::MOVEMENT_FORCED &&
        ClearOf(landing, last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY(), GSB_DODGE_TRIGGER_MARGIN))
        return true;

    Position prefer = bot->GetPosition();
    Position stand;
    GsbState const* state = StateOf(bot);
    Creature* cannon = state && DutyIn(*state, bot) == GsbDuty::Cannon ? GsbOwnCannon(*state, bot) : nullptr;
    if (cannon)
        prefer = cannon->GetPosition();
    else if (GsbStandOf(botAI, stand) != GsbStandKind::None)
        prefer = stand;

    GsbDeck const deck = GsbDeckOf(*side, bot);
    Position spot;
    if (!SweepDeck(bot, deck, hazards, GSB_DODGE_CLEAR_MARGIN, prefer, spot) &&
        !SweepDeck(bot, deck, hazards, GSB_DODGE_TRIGGER_MARGIN + 0.5f, prefer, spot) &&
        !SweepDeck(bot, deck, landing, GSB_DODGE_TRIGGER_MARGIN + 0.5f, prefer, spot))
        return false;

    if (bot->GetMap()->IsHeroic() && bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);

    last.clear();
    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_FORCED, true);
}

bool IccGunshipRocketJumpAction::Execute(Event /*event*/)
{
    Position spot;
    GsbJump const plan = GsbJumpPlan(botAI, spot);
    if (plan == GsbJump::Walk)
        return WalkClear(spot, MovementPriority::MOVEMENT_COMBAT);

    DropWalk();
    if (plan == GsbJump::Glide)
    {
        // Not MoveTo: without a ship under the bot its path ends on the ground far below the deck
        AI_VALUE(LastMovement&, "last movement").clear();
        return JumpTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(),
                      MovementPriority::MOVEMENT_FORCED);
    }

    if (plan != GsbJump::Fire)
        return false;

    Item* pack = bot->GetItemByEntry(ITEM_GOBLIN_ROCKET_PACK);
    if (!pack || bot->GetSpellHistory()->HasCooldown(SPELL_ROCKET_PACK_USE) || bot->CanUseItem(pack) != EQUIP_ERR_OK ||
        bot->IsNonMeleeSpellCast(true, false, true))
        return false;

    if (bot->isMoving())
    {
        bot->GetMotionMaster()->Clear();
        bot->StopMoving();
        return true;
    }

    return Fire(pack, spot);
}

bool IccGunshipRocketJumpAction::Fire(Item* pack, Position const& destination)
{
    uint8 const bagIndex = pack->GetBagSlot();
    uint8 const slot = pack->GetSlot();
    uint8 const castCount = 1;
    uint32 const spellId = SPELL_ROCKET_PACK_USE;
    ObjectGuid const itemGuid = pack->GetGUID();
    uint32 const glyphIndex = 0;
    uint8 const castFlags = 0;

    WorldPacket packet(CMSG_USE_ITEM);
    packet << bagIndex << slot << castCount << spellId << itemGuid << glyphIndex << castFlags;
    packet << uint32(TARGET_FLAG_DEST_LOCATION);
    packet.appendPackGUID(0);
    packet << destination.GetPositionX() << destination.GetPositionY() << destination.GetPositionZ();
    bot->GetSession()->HandleUseItemOpcode(packet);
    return true;
}

bool IccGunshipTauntAction::Execute(Event /*event*/)
{
    Unit* target = GsbTauntTarget(botAI);
    if (!target || !IccCastClassTaunt(bot, botAI, target))
        return false;

    AttackDirect(target);
    return true;
}

bool IccGunshipTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GsbTankDefensive(botAI);
    if (!spellId || !botAI->CastSpell(spellId, bot))
        return false;

    NoteGsbTankDefensive(botAI);
    return true;
}

bool IccGunshipEnterCannonAction::Execute(Event /*event*/)
{
    GsbState const* state = StateOf(bot);
    if (!state || bot->GetVehicle() || !GsbWantsCannon(botAI))
        return false;

    Creature* cannon = GsbOwnCannon(*state, bot);
    if (!cannon)
        return false;

    if (bot->GetDistance(cannon) > INTERACTION_DISTANCE)
    {
        Position const spot = GsbBesideCannon(bot, cannon);
        if (!GsbSeatFirst(botAI))
            return WalkClear(spot, MovementPriority::MOVEMENT_COMBAT);

        if (Position const* inFlight = WalkInFlight())
            if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
                return true;

        return WalkTo(spot, MovementPriority::MOVEMENT_FORCED);
    }

    DropWalk();
    botAI->RemoveShapeshift();
    bot->GetMotionMaster()->Clear();
    bot->StopMoving();
    cannon->HandleSpellClick(bot);
    if (!bot->IsOnVehicle(cannon))
        return false;

    WorldPacket emptyPacket;
    bot->GetSession()->HandleCancelMountAuraOpcode(emptyPacket);
    return true;
}

bool IccCannonFireAction::Execute(Event /*event*/)
{
    Unit* cannon = bot->GetVehicleBase();
    if (!cannon || !bot->GetVehicle())
        return false;

    Unit* target = GsbCannonTarget(botAI, cannon);
    if (!target)
        return false;

    if (cannon->GetPower(POWER_ENERGY) >= GSB_INCINERATE_HEAT)
        return TryCast("incinerating blast", target, cannon);

    return TryCast("cannon blast", target, cannon);
}

bool IccCannonFireAction::TryCast(char const* spell, Unit* target, Unit* cannon)
{
    uint32 const spellId = AI_VALUE2(uint32, "vehicle spell id", spell);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || !botAI->CanCastVehicleSpell(spellId, target))
        return false;

    uint32 const heat = cannon->GetPower(POWER_ENERGY);
    if (!botAI->CastVehicleSpell(spellId, target) || cannon->GetPower(POWER_ENERGY) == heat)
        return false;

    cannon->GetSpellHistory()->AddCooldown(spellId, 0, Milliseconds(std::max(info->RecoveryTime, info->CategoryRecoveryTime)));
    return true;
}

bool IccGunshipStandAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GsbStandWalk(botAI, spot))
    {
        DropWalk();
        return false;
    }

    return WalkClear(spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccGunshipRocketPackSetupAction::Execute(Event /*event*/)
{
    Item* pack = bot->GetItemByEntry(ITEM_GOBLIN_ROCKET_PACK);
    if (!pack)
        return AcquireRocketPack();

    return !pack->IsEquipped() && EquipRocketPack();
}

bool IccGunshipRocketPackSetupAction::AcquireRocketPack()
{
    Creature* zafod = bot->FindNearestCreature(NPC_ZAFOD_BOOMBOX, GSB_ZAFOD_RANGE);
    if (!zafod)
        return false;

    if (bot->GetDistance(zafod) > INTERACTION_DISTANCE)
        return MoveTo(bot->GetMapId(), zafod->GetPositionX(), zafod->GetPositionY(), zafod->GetPositionZ(), false,
                      false, false, false, MovementPriority::MOVEMENT_NORMAL);

    bot->GetMotionMaster()->Clear();
    bot->StopMoving();
    bot->SetFacingToObject(zafod);

    WorldPacket gossipHello(CMSG_GOSSIP_HELLO);
    gossipHello << zafod->GetGUID();
    bot->GetSession()->HandleGossipHelloOpcode(gossipHello);

    WorldPacket gossipSelect(CMSG_GOSSIP_SELECT_OPTION);
    gossipSelect << zafod->GetGUID();
    gossipSelect << uint32(ZAFOD_GOSSIP_MENU_ID) << uint32(ZAFOD_GOSSIP_OPTION);
    bot->GetSession()->HandleGossipSelectOptionOpcode(gossipSelect);
    return true;
}

bool IccGunshipRocketPackSetupAction::EquipRocketPack()
{
    EquipAction* equip = dynamic_cast<EquipAction*>(botAI->GetAiObjectContext()->GetAction("equip"));
    if (!equip)
        return false;

    ItemIds ids;
    ids.insert(ITEM_GOBLIN_ROCKET_PACK);
    equip->EquipItems(ids, true);
    return true;
}
