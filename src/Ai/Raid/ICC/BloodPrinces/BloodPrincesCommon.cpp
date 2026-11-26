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
constexpr float LIVE_RANGE = 80.0f;
constexpr float RANGED_TAKE = 28.0f;
constexpr float RANGED_KEEP = 31.0f;
constexpr float HUNTER_TAKE = 32.0f;
constexpr float HUNTER_KEEP = 35.0f;

uint32 InvocationOf(uint8 bit)
{
    return bit == BPC_PRINCE_VALANAR    ? SPELL_BPC_INVOCATION_VALANAR
           : bit == BPC_PRINCE_KELESETH ? SPELL_BPC_INVOCATION_KELESETH
                                        : SPELL_BPC_INVOCATION_TALDARAM;
}
}

bool IsTankPlayer(Player* player) { return PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true); }

bool IsDutyBot(Player* player) { return GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

void NoteDerived(Player* bot, char const* key, std::string const& value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

void NoteDerived(Player* bot, char const* key, char const* value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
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

std::vector<Player*> MembersOnMap(Player* bot)
{
    std::vector<Player*> members;
    Group* group = bot->GetGroup();
    if (!group)
    {
        members.push_back(bot);
        return members;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && IccSameInstance(bot, member))
            members.push_back(member);
    }

    return members;
}

std::vector<Creature*> Resolve(Player* bot, std::vector<ObjectGuid> const& guids)
{
    std::vector<Creature*> units;
    for (ObjectGuid const& guid : guids)
        if (Creature* unit = bot->GetMap()->GetCreature(guid))
            if (unit->IsAlive())
                units.push_back(unit);

    return units;
}

Position const& NodeSpot(uint8 id) { return ICC_BPC_NODES[id - 1]; }

float RangedReach(Player* member, bool keep)
{
    bool const hunter = member->getClass() == CLASS_HUNTER;
    return keep ? (hunter ? HUNTER_KEEP : RANGED_KEEP) : (hunter ? HUNTER_TAKE : RANGED_TAKE);
}

bool IsBpcLive(PlayerbotAI* botAI) { return GetBpcValanar(botAI) != nullptr; }

Creature* GetBpcValanar(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || bot->GetExactDist2d(ICC_BPC_ROOM_CENTER) > LIVE_RANGE)
        return nullptr;

    return LivePrince(bot, BPC_PRINCE_VALANAR);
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
}
