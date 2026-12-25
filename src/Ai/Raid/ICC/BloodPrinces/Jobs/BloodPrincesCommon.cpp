/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesCommon.h"

#include "BloodPrinces.h"
#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "RaidResistAura.h"

namespace IccBloodPrinces
{
namespace
{
constexpr float RANGED_TAKE = 28.0f;
constexpr float RANGED_KEEP = 31.0f;
constexpr float HUNTER_TAKE = 32.0f;
constexpr float HUNTER_KEEP = 35.0f;
constexpr float FLOOR_SLACK = 2.5f;

uint32 InvocationOf(uint8 bit)
{
    return bit == BPC_PRINCE_VALANAR    ? SPELL_BPC_INVOCATION_VALANAR
           : bit == BPC_PRINCE_KELESETH ? SPELL_BPC_INVOCATION_KELESETH
                                        : SPELL_BPC_INVOCATION_TALDARAM;
}
}

uint8 PrinceBit(Unit* prince)
{
    switch (prince ? prince->GetEntry() : 0)
    {
        case NPC_BPC_VALANAR:
            return BPC_PRINCE_VALANAR;
        case NPC_BPC_KELESETH:
            return BPC_PRINCE_KELESETH;
        case NPC_BPC_TALDARAM:
            return BPC_PRINCE_TALDARAM;
        default:
            return 0;
    }
}

Creature* PrinceUnit(Player* bot, uint8 bit)
{
    InstanceScript* instance = bot->GetMapId() == ICC_MAP_ID ? bot->GetInstanceScript() : nullptr;
    if (!instance)
        return nullptr;

    uint32 const data = bit == BPC_PRINCE_VALANAR    ? BPC_DATA_VALANAR_GUID
                        : bit == BPC_PRINCE_KELESETH ? BPC_DATA_KELESETH_GUID
                                                     : BPC_DATA_TALDARAM_GUID;
    return ObjectAccessor::GetCreature(*bot, instance->GetGuidData(data));
}

Creature* LivePrince(Player* bot, uint8 bit)
{
    Creature* prince = PrinceUnit(bot, bit);
    return prince && prince->IsAlive() && prince->IsInCombat() ? prince : nullptr;
}

Creature* EmpoweredPrince(Player* bot)
{
    for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_KELESETH, BPC_PRINCE_TALDARAM})
        if (Creature* prince = LivePrince(bot, bit))
            if (prince->HasAura(InvocationOf(bit)))
                return prince;

    return nullptr;
}

Position const& NodeSpot(uint8 id) { return ICC_BPC_NODES[id - 1]; }

bool OnRoomFloor(Player* bot, float x, float y, Position& spot)
{
    float const low = ICC_BPC_ROOM_CENTER.GetPositionZ() - FLOOR_SLACK;
    float const high = ICC_BPC_VALANAR_SPOT.GetPositionZ() + FLOOR_SLACK;
    float const z = bot->GetMapHeight(x, y, high);
    if (z < low || z > high)
        return false;

    spot.Relocate(x, y, z);
    return true;
}

float RangedReach(Player* member, bool keep)
{
    bool const hunter = member->getClass() == CLASS_HUNTER;
    return keep ? (hunter ? HUNTER_KEEP : RANGED_KEEP) : (hunter ? HUNTER_TAKE : RANGED_TAKE);
}

bool IsBpcLive(PlayerbotAI* botAI) { return GetBpcValanar(botAI) != nullptr; }

bool InBpcRoom(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->IsInWorld() && bot->GetMapId() == ICC_MAP_ID &&
           bot->GetExactDist2d(ICC_BPC_ROOM_CENTER) <= BPC_ROOM_RANGE;
}

Creature* GetBpcValanar(PlayerbotAI* botAI)
{
    return InBpcRoom(botAI) ? LivePrince(botAI->GetBot(), BPC_PRINCE_VALANAR) : nullptr;
}

Creature* GetBpcIdleValanar(PlayerbotAI* botAI)
{
    Player* bot = InBpcRoom(botAI) ? botAI->GetBot() : nullptr;
    Creature* valanar = bot && bot->IsAlive() ? PrinceUnit(bot, BPC_PRINCE_VALANAR) : nullptr;
    return valanar && valanar->IsAlive() && !valanar->IsInCombat() && !valanar->IsInEvadeMode() ? valanar : nullptr;
}

Creature* GetBpcEmpoweredPrince(PlayerbotAI* botAI)
{
    if (!IsBpcLive(botAI))
        return nullptr;

    Player* bot = botAI->GetBot();
    Creature* empowered = EmpoweredPrince(bot);
    char const* phase = "none";
    switch (PrinceBit(empowered))
    {
        case BPC_PRINCE_VALANAR:
            phase = "valanar";
            break;
        case BPC_PRINCE_KELESETH:
            phase = "keleseth";
            break;
        case BPC_PRINCE_TALDARAM:
            phase = "taldaram";
            break;
        default:
            break;
    }

    NoteDerived(bot, "bpc.phase", phase);
    return empowered;
}

RaidBurstWindow IccBloodPrincesBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    Creature* empowered = IsBpcLive(botAI) ? EmpoweredPrince(botAI->GetBot()) : nullptr;
    window.allowLust = empowered && empowered->GetEntry() == NPC_BPC_KELESETH;
    return window;
}

std::vector<uint32> const& GetBpcOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_BPC_VALANAR};
    return bosses;
}

uint8 IccBloodPrincesResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/)
{
    return RAID_RESIST_SHADOW | RAID_RESIST_FIRE;
}

bool IccBloodPrincesFireWantsMastery(PlayerbotAI* /*botAI*/) { return true; }
}
