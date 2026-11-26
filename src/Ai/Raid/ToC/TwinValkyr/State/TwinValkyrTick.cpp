/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrState.h"

#include <algorithm>
#include <vector>

#include "BossAuraTriggers.h"
#include "Creature.h"
#include "Group.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ToCEncounterGate.h"
#include "ToCSharedHelpers.h"
#include "TwinValkyrDoor.h"
#include "TwinValkyrStateWrite.h"
#include "TwinValkyrTanks.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCTwinValkyr
{
namespace
{
constexpr uint32 TWIN_ORB_SPENT_DISPLAY_ID = 11686;
constexpr float TWIN_ARENA_SCAN_RADIUS = 100.0f;
constexpr float TWIN_FETCH_CLOSING = 1.0f;
constexpr uint8 TWIN_LUST_SPECIALS = 3;
constexpr uint32 TWIN_NORMAL_LUST_MS = 20000;
constexpr uint32 SPELL_AURA_MASTERY = 31821;

std::vector<uint32> const TWIN_ARENA_ENTRIES = {NPC_CONCENTRATED_LIGHT, NPC_CONCENTRATED_DARK,
                                                static_cast<uint32>(ToCNpcs::NPC_LIGHT_ESSENCE),
                                                static_cast<uint32>(ToCNpcs::NPC_DARK_ESSENCE)};

Creature* AliveTwin(Map* map, InstanceScript* instance, uint32 type)
{
    ObjectGuid const guid = instance->GetGuidData(type);
    if (guid.IsEmpty())
        return nullptr;

    Creature* twin = map->GetCreature(guid);
    return twin && twin->IsAlive() ? twin : nullptr;
}

ObjectGuid GuidOf(Creature* creature) { return creature ? creature->GetGUID() : ObjectGuid::Empty; }

void ScanArena(Creature* twin, TwinValkyrState& state)
{
    state.orbs.clear();
    state.portals.clear();

    static ToCEntrySet const arenaSet(TWIN_ARENA_ENTRIES);
    std::vector<Creature*> creatures;
    GetCreatureListWithEntriesInGrid(twin, creatures, arenaSet, TWIN_ARENA_SCAN_RADIUS);
    for (Creature* creature : creatures)
    {
        if (!creature->IsAlive())
            continue;

        uint32 const entry = creature->GetEntry();
        if (entry == static_cast<uint32>(ToCNpcs::NPC_LIGHT_ESSENCE) ||
            entry == static_cast<uint32>(ToCNpcs::NPC_DARK_ESSENCE))
        {
            TwinColour const colour =
                entry == static_cast<uint32>(ToCNpcs::NPC_LIGHT_ESSENCE) ? TwinColour::Light : TwinColour::Dark;
            state.portals.push_back({creature->GetGUID(), colour, creature->GetPosition()});
            continue;
        }

        if (creature->GetDisplayId() == TWIN_ORB_SPENT_DISPLAY_ID)
            continue;

        TwinOrb orb;
        orb.guid = creature->GetGUID();
        orb.colour = entry == NPC_CONCENTRATED_LIGHT ? TwinColour::Light : TwinColour::Dark;
        orb.position = creature->GetPosition();

        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        orb.destination = creature->GetMotionMaster()->GetDestination(x, y, z) ? Position(x, y, z) : orb.position;
        orb.speed = creature->movespline->Finalized() ? 0.0f : creature->movespline->Velocity();

        state.orbs.push_back(orb);
    }
}

bool FireMasteryReady(Group* group, Map* map)
{
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsInWorld() && member->IsAlive() && member->FindMap() == map &&
            member->getClass() == CLASS_PALADIN && GET_PLAYERBOT_AI(member) &&
            member->GetAuraOfRankedSpell(SPELL_FIRE_RESISTANCE_AURA_RANK_1, member->GetGUID()) &&
            member->HasSpell(SPELL_AURA_MASTERY) && !member->HasSpellCooldown(SPELL_AURA_MASTERY))
            return true;
    }

    return false;
}

void TrackApproach(TwinApproach& approach, Creature* twin, Position const& door, uint32 now)
{
    if (!twin)
    {
        approach = TwinApproach();
        return;
    }

    float const distance = twin->GetExactDist2d(door);
    if (!approach.valid || distance < approach.mark - TWIN_FETCH_CLOSING)
    {
        approach.valid = true;
        approach.mark = distance;
        approach.sinceMs = now;
        return;
    }

    approach.mark = std::max(approach.mark, distance);
}

bool AtDoor(TwinValkyrState const& state, Creature* twin)
{
    Unit* victim = twin ? twin->GetVictim() : nullptr;
    if (!victim || std::find(state.tanks.begin(), state.tanks.end(), victim->GetGUID()) == state.tanks.end())
        return false;

    return twin->GetExactDist2d(DoorOf(TwinColourOf(twin), state.tanks.size())) <= TWIN_DOOR_MELEE_REACH;
}

bool LustWindowReached(TwinValkyrState const& state, Creature* fjola, Creature* eydis, bool eydisShield,
                       bool heroic, uint32 now)
{
    if (heroic)
        return eydisShield || (state.pull.specials >= TWIN_LUST_SPECIALS && !state.pull.eydisPact);

    return getMSTimeDiff(state.pull.startMs, now) >= TWIN_NORMAL_LUST_MS ||
           (AtDoor(state, fjola) && AtDoor(state, eydis));
}

void UpdatePull(TwinValkyrState& state, Creature* fjola, Creature* eydis, bool eydisShield, bool eydisPact,
                Map* map, Group* group, uint32 now)
{
    TwinPull& pull = state.pull;
    if (!(fjola && fjola->IsInCombat()) && !(eydis && eydis->IsInCombat()))
    {
        pull = TwinPull();
        return;
    }

    if (!pull.engaged)
    {
        pull.engaged = true;
        pull.startMs = now;
    }

    bool const special = state.vortex != TwinColour::None || !state.pactTwin.IsEmpty() ||
                         !state.shieldedTwin.IsEmpty();
    if (special && !pull.special && pull.specials < TWIN_LUST_SPECIALS)
        ++pull.specials;

    pull.special = special;
    pull.eydisPact = pull.eydisPact || eydisShield || eydisPact;

    if (state.vortex != TwinColour::None && pull.lastVortex == TwinColour::None)
        pull.raidHold = state.vortex == TwinColour::Light && !map->IsHeroic() && FireMasteryReady(group, map);

    pull.lastVortex = state.vortex;
    pull.lightVortexSeen = pull.lightVortexSeen || state.vortex == TwinColour::Light;

    TrackApproach(pull.approach[0], fjola, DoorOf(TwinColour::Light, state.tanks.size()), now);
    TrackApproach(pull.approach[1], eydis, DoorOf(TwinColour::Dark, state.tanks.size()), now);

    if (!pull.lustOpen && LustWindowReached(state, fjola, eydis, eydisShield, map->IsHeroic(), now))
    {
        pull.lustOpen = true;
        pull.lustOpenMs = now;
    }
}
}

void TickTwinValkyr(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    Map* map = bot ? bot->FindMap() : nullptr;
    if (!map || map->GetId() != TRIAL_OF_THE_CRUSADER_MAP_ID || !bot->GetInstanceId())
        return;

    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance)
        return;

    TwinValkyrState& state = twinStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (state.memoValid && state.memoMs == now)
        return;

    state.memoMs = now;
    state.memoValid = true;

    Creature* fjola = AliveTwin(map, instance, TOC_DATA_FJOLA);
    Creature* eydis = AliveTwin(map, instance, TOC_DATA_EYDIS);
    state.fjola = GuidOf(fjola);
    state.eydis = GuidOf(eydis);

    bool const lightVortex =
        fjola && fjola->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LIGHT_VORTEX, fjola));
    bool const darkVortex =
        eydis && eydis->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_DARK_VORTEX, eydis));
    state.vortex = lightVortex ? TwinColour::Light : darkVortex ? TwinColour::Dark : TwinColour::None;

    bool const lightPact =
        fjola && fjola->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_LIGHT_TWIN_PACT, fjola));
    bool const darkPact =
        eydis && eydis->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_DARK_TWIN_PACT, eydis));
    state.pactTwin = lightPact ? GuidOf(fjola) : darkPact ? GuidOf(eydis) : ObjectGuid::Empty;

    bool const lightShield = fjola && fjola->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_LIGHT_SHIELD, fjola));
    bool const darkShield = eydis && eydis->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_DARK_SHIELD, eydis));
    state.shieldedTwin = lightShield ? GuidOf(fjola) : darkShield ? GuidOf(eydis) : ObjectGuid::Empty;
    state.shield = lightShield ? TwinColour::Light : darkShield ? TwinColour::Dark : TwinColour::None;

    if (fjola || eydis)
    {
        ScanArena(fjola ? fjola : eydis, state);
    }
    else
    {
        state.orbs.clear();
        state.portals.clear();
    }

    Group* group = bot->GetGroup();
    state.tankGroup = group ? group->GetGUID() : ObjectGuid::Empty;
    state.tanks = group ? ResolveTwinTanks(group) : std::vector<ObjectGuid>();

    UpdatePull(state, fjola, eydis, darkShield, darkPact, map, group, now);
    if (fjola || eydis)
    {
        DealDoorStands(state, bot, now);
    }
    else
    {
        state.doorDealValid = false;
        state.doorStands.clear();
    }
}
}
