/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipCommon.h"

#include <algorithm>

#include "Group.h"
#include "ICCDefinitions.h"
#include "InstanceScript.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Transport.h"

namespace IccGunship
{
namespace
{
GsbSide const GSB_ALLIANCE{false,
                           NPC_CANNONA,
                           NPC_HIGH_OVERLORD_SAURFANG,
                           NPC_KOR_KRON_BATTLE_MAGE,
                           NPC_KOR_KRON_AXETHROWER,
                           NPC_KOR_KRON_ROCKETEER,
                           NPC_GSB_KOR_KRON_REAVER,
                           NPC_GSB_KOR_KRON_SERGEANT,
                           2042.0f,
                           2025.0f,
                           466.57f,
                           Position(-389.26788f, 2045.9136f, 467.56168f),
                           Position(-383.01166f, 2022.8046f, 467.38193f),
                           Position(26.0f, 24.0f, 36.1f),
                           Position(-17.55738f, -0.090421f, 21.18366f),
                           Position(13.58548f, 0.3867192f, 34.99243f),
                           {Position(-389.26788f, 2045.9136f, 467.56168f),
                            Position(-386.8f, 2046.4f, 467.37f),
                            Position(-391.6f, 2045.1f, 467.42f),
                            Position(-384.4f, 2047.1f, 467.56f),
                            Position(-389.9f, 2048.2f, 467.37f),
                            Position(-387.5f, 2048.9f, 467.41f),
                            Position(-392.3f, 2047.5f, 467.56f),
                            Position(-385.1f, 2049.5f, 467.37f),
                            Position(-394.7f, 2046.9f, 467.37f),
                            Position(-382.7f, 2050.2f, 467.23f)},
                           {Position(-378.0f, 2009.3f, 466.99f),
                            Position(-379.4f, 2008.9f, 467.0f),
                            Position(-376.5f, 2009.8f, 467.07f),
                            Position(-378.5f, 2011.0f, 467.04f),
                            Position(-379.9f, 2010.5f, 467.04f),
                            Position(-377.1f, 2011.4f, 467.12f),
                            Position(-379.0f, 2012.6f, 467.08f),
                            Position(-380.5f, 2012.2f, 467.08f),
                            Position(-379.6f, 2014.3f, 467.13f)},
                           {Position(-382.5f, 2021.3f, 467.33f),
                            Position(-382.05f, 2019.95f, 467.3f),
                            Position(-381.6f, 2018.6f, 467.26f),
                            Position(-381.15f, 2017.25f, 467.18f),
                            Position(-380.7f, 2015.9f, 467.18f),
                            Position(-380.6f, 2022.1f, 467.42f),
                            Position(-379.6f, 2014.3f, 467.13f)}};

GsbSide const GSB_HORDE{true,
                        NPC_CANNONH,
                        NPC_MURADIN_BRONZEBEARD,
                        NPC_SKYBREAKER_SORCERER,
                        NPC_SKYBREAKER_RIFLEMAN,
                        NPC_SKYBREAKER_MORTAR_SOLDIER,
                        NPC_GSB_SKYBREAKER_MARINE,
                        NPC_GSB_SKYBREAKER_SERGEANT,
                        2431.0f,
                        2445.0f,
                        470.79f,
                        Position(-444.74533f, 2420.1208f, 470.78748f),
                        Position(-449.17645f, 2449.2705f, 470.9257f),
                        Position(0.0f, -20.5f, 20.6f),
                        Position(7.461699f, 0.158853f, 35.72989f),
                        Position(-9.479858f, 0.05663967f, 20.77026f),
                        {Position(-444.74533f, 2420.1208f, 470.78748f),
                         Position(-442.6f, 2420.3f, 470.96f),
                         Position(-447.5f, 2419.5f, 470.62f),
                         Position(-440.1f, 2420.7f, 471.13f),
                         Position(-450.0f, 2419.1f, 470.45f),
                         Position(-444.7f, 2417.4f, 470.79f),
                         Position(-442.2f, 2417.8f, 470.96f),
                         Position(-447.1f, 2417.0f, 470.62f),
                         Position(-439.7f, 2418.2f, 471.13f),
                         Position(-449.6f, 2416.6f, 470.45f)},
                        {Position(-448.5f, 2458.6f, 470.9f),
                         Position(-447.0f, 2458.8f, 470.9f),
                         Position(-450.0f, 2458.5f, 470.9f),
                         Position(-448.3f, 2456.9f, 470.9f),
                         Position(-446.8f, 2457.0f, 470.9f),
                         Position(-449.8f, 2456.7f, 470.9f),
                         Position(-448.2f, 2455.1f, 470.9f),
                         Position(-449.6f, 2455.0f, 470.9f),
                         Position(-448.0f, 2453.6f, 470.9f)},
                        {Position(-451.4f, 2453.2f, 470.9f),
                         Position(-452.9f, 2453.1f, 470.9f),
                         Position(-454.4f, 2452.9f, 470.9f),
                         Position(-455.9f, 2452.8f, 470.9f),
                         Position(-452.0f, 2454.7f, 470.9f),
                         Position(-453.5f, 2454.6f, 470.9f),
                         Position(-448.0f, 2453.6f, 470.9f)}};

char const* DeckName(GsbDeck deck)
{
    switch (deck)
    {
        case GsbDeck::Home:
            return "friendly";
        case GsbDeck::Enemy:
            return "enemy";
        case GsbDeck::Gap:
            return "between";
        case GsbDeck::Cannon:
            return "cannon";
        case GsbDeck::Falling:
            return "falling";
        default:
            return "none";
    }
}
}

bool IsHealPlayer(Player* player) { return !IsTankPlayer(player) && PlayerbotAI::IsHeal(player); }

bool IsRangedDpsPlayer(Player* player)
{
    return !IsTankPlayer(player) && !IsHealPlayer(player) && PlayerbotAI::IsRangedDps(player);
}

bool IsSkybreaker(uint32 entry) { return entry == GO_GSB_SKYBREAKER_A || entry == GO_GSB_SKYBREAKER_H; }

Transport* Ship(Player* bot, ObjectGuid const& guid) { return guid ? bot->GetMap()->GetTransport(guid) : nullptr; }

bool GsbShipSpot(Transport* ship, Position const& local, Position& spot)
{
    if (!ship)
        return false;

    float x = local.GetPositionX();
    float y = local.GetPositionY();
    float z = local.GetPositionZ();
    ship->CalculatePassengerPosition(x, y, z);
    spot = Position(x, y, z);
    return true;
}

Creature* AliveCreature(Player* bot, ObjectGuid const& guid)
{
    Creature* creature = guid ? ObjectAccessor::GetCreature(*bot, guid) : nullptr;
    return creature && creature->IsAlive() ? creature : nullptr;
}

bool OthersOnEnemyDeck(Player* bot, GsbSide const& side)
{
    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member != bot && member->IsAlive() && member->IsInWorld() &&
            member->GetMapId() == bot->GetMapId() && GsbDeckOf(side, member) == GsbDeck::Enemy)
            return true;
    }

    return false;
}

uint32 FuryStacks(Creature* captain)
{
    Aura* aura = captain->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_BATTLE_FURY2, captain));
    return aura ? aura->GetStackAmount() : 0;
}

int32 FuryPerStack(Creature* captain)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_BATTLE_FURY2, captain));
    return info ? std::max(1, info->Effects[EFFECT_0].CalcValue()) : 10;
}

uint8 FuryWindow(Creature* captain)
{
    int32 const bonus = static_cast<int32>(FuryStacks(captain)) * FuryPerStack(captain);
    if (bonus >= GSB_FURY_SECOND_WINDOW_BONUS)
        return 2;

    return bonus >= GSB_FURY_FIRST_WINDOW_BONUS ? 1 : 0;
}

bool IsGsbHostile(Unit* unit)
{
    Creature* creature = unit ? unit->ToCreature() : nullptr;
    if (!creature)
        return false;

    for (GsbSide const* side : {&GSB_ALLIANCE, &GSB_HORDE})
    {
        uint32 const entry = creature->GetEntry();
        if (entry == side->captain || entry == side->mage || entry == side->gunner || entry == side->mortar ||
            entry == side->marine || entry == side->sergeant)
            return true;
    }

    return false;
}

uint8 Rank(Unit* unit)
{
    if (unit->HasAura(SPELL_GSB_BERSERK))
        return 4;
    if (unit->HasAura(SPELL_GSB_ELITE))
        return 3;
    if (unit->HasAura(SPELL_GSB_VETERAN))
        return 2;
    return unit->HasAura(SPELL_GSB_EXPERIENCED) ? 1 : 0;
}

GsbSide const* GsbSideOf(Player* bot)
{
    if (!bot || bot->GetMapId() != ICC_MAP_ID)
        return nullptr;

    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance)
        return nullptr;

    return instance->GetData(GSB_DATA_TEAMID_IN_INSTANCE) == TEAM_HORDE ? &GSB_HORDE : &GSB_ALLIANCE;
}

bool GsbLive(PlayerbotAI* botAI) { return IccGunshipDefinition().Live(botAI); }

GsbDeck GsbDeckAt(GsbSide const& side, Position const& pos)
{
    float const z = pos.GetPositionZ();
    if (z >= GSB_AIRBORNE_Z)
        return GsbDeck::Gap;

    if (z < side.deckZ - GSB_FALL_DROP)
        return GsbDeck::Falling;

    float const split = (side.homeBoundY + side.enemyBoundY) / 2.0f;
    float const y = pos.GetPositionY();
    return (side.horde ? y <= split : y >= split) ? GsbDeck::Home : GsbDeck::Enemy;
}

GsbDeck GsbDeckOf(GsbSide const& side, Unit* unit)
{
    if (!unit)
        return GsbDeck::None;

    if (unit->IsPlayer() && unit->GetVehicle())
        return GsbDeck::Cannon;

    return GsbDeckAt(side, unit->GetPosition());
}

GsbDeck GsbBotDeck(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    GsbSide const* side = GsbSideOf(bot);
    GsbDeck const deck = side ? GsbDeckOf(*side, bot) : GsbDeck::None;
    RaidObs::NoteDerived(bot, "gsb.deck", DeckName(deck));
    return deck;
}

bool GsbOverGap(Player* bot, GsbSide const& side)
{
    if (bot->GetTransport() || bot->GetVehicle() || GsbDeckOf(side, bot) == GsbDeck::Falling)
        return false;

    float const y = bot->GetPositionY();
    return y > std::min(side.homeBoundY, side.enemyBoundY) && y < std::max(side.homeBoundY, side.enemyBoundY);
}
}
