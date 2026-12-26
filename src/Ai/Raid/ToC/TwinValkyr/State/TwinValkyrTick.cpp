/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrState.h"

#include <algorithm>

#include "InstanceScript.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ToCEncounterGate.h"
#include "TwinValkyrCamp.h"
#include "TwinValkyrCasts.h"
#include "TwinValkyrLust.h"
#include "TwinValkyrSoak.h"
#include "TwinValkyrStateWrite.h"
#include "TwinValkyrTanks.h"
#include "TwinValkyrVortex.h"

namespace ToCTwinValkyr
{
namespace
{
constexpr float ARENA_SCAN_RADIUS = 100.0f;
constexpr float FETCH_CLOSING = 1.0f;
constexpr float AT_SPOT = 12.0f;
constexpr uint8 LUST_SPECIALS = 3;
constexpr uint32 NORMAL_LUST_MS = 20000;

constexpr uint8 LIGHT_VORTEX_SPECIAL = 0x1;
constexpr uint8 LIGHT_PACT_SPECIAL = 0x4;
constexpr uint8 ALL_SPECIALS = 0xF;

uint8 SpecialOf(uint8 light, TwinColour colour)
{
    return colour == TwinColour::None ? 0 : static_cast<uint8>(light << (Slot(colour) - 1));
}

void ScanArena(Creature* twin, TwinFight& fight)
{
    fight.orbs.clear();
    fight.portals.clear();
    if (!twin)
        return;

    static ToCEntrySet const arenaSet({KITS[1].orb, KITS[2].orb, KITS[1].portal, KITS[2].portal});
    std::vector<Creature*> creatures;
    GetCreatureListWithEntriesInGrid(twin, creatures, arenaSet, ARENA_SCAN_RADIUS);
    for (Creature* creature : creatures)
    {
        if (!creature->IsAlive())
            continue;

        uint32 const entry = creature->GetEntry();
        TwinColour const portal = FirstColour([entry](TwinColour colour) { return KitOf(colour).portal == entry; });
        if (portal != TwinColour::None)
        {
            fight.portals.push_back({creature->GetGUID(), portal, creature->GetPosition()});
            continue;
        }

        TwinOrb orb;
        orb.id = creature->GetGUID().GetRawValue();
        orb.colour = entry == KITS[1].orb ? TwinColour::Light : TwinColour::Dark;
        orb.at = At(creature);
        float z = 0.0f;
        if (!creature->GetMotionMaster()->GetDestination(orb.to.x, orb.to.y, z))
            orb.to = orb.at;

        orb.speed = creature->movespline->Finalized() ? 0.0f : creature->movespline->Velocity();
        fight.orbs.push_back(orb);
    }
}

void TrackApproach(TwinApproach& approach, Creature* twin, Position const& spot, uint32 now)
{
    if (!twin)
    {
        approach = TwinApproach();
        return;
    }

    float const distance = twin->GetExactDist2d(spot);
    if (!approach.valid || distance < approach.mark - FETCH_CLOSING)
        approach = {true, distance, now};
    else
        approach.mark = std::max(approach.mark, distance);
}

bool AtSpot(TwinFight const& fight, Creature* twin)
{
    Unit* victim = twin ? twin->GetVictim() : nullptr;
    return victim && std::ranges::find(fight.tanks, victim->GetGUID()) != fight.tanks.end() &&
           fight.pull.camp != TwinCamp::Staging &&
           twin->GetExactDist2d(TankSpot(fight, TwinColourOf(twin))) <= AT_SPOT;
}

void StartSpecial(TwinFight& fight, uint8 special, bool heroic, Player* bot)
{
    TwinPull& pull = fight.pull;
    if ((pull.cycle & special) || pull.cycle == ALL_SPECIALS)
        pull.cycle = 0;

    pull.cycle |= special;
    pull.specials = std::min<uint8>(pull.specials + 1, LUST_SPECIALS);
    if (fight.vortex != TwinColour::None)
    {
        pull.raid = fight.vortex;
        return;
    }

    if (special != SpecialOf(LIGHT_PACT_SPECIAL, pull.raid))
        return;

    if ((pull.cycle & SpecialOf(LIGHT_VORTEX_SPECIAL, pull.raid)) || (heroic && !LustAtHand(bot)))
        pull.raid = OtherColour(pull.raid);
    else
        pull.bruteShield = true;
}

bool LustWindowReached(TwinFight const& fight, ByColour<Creature*> const& twins, bool heroic, uint32 now)
{
    if (heroic)
        return fight.pull.bruteShield || fight.pull.specials >= LUST_SPECIALS;

    return getMSTimeDiff(fight.pull.startMs, now) >= NORMAL_LUST_MS ||
           std::ranges::all_of(COLOURS, [&](TwinColour colour) { return AtSpot(fight, twins[Slot(colour)]); });
}

void UpdatePull(TwinFight& fight, ByColour<Creature*> const& twins, Player* bot, uint32 now)
{
    TwinPull& pull = fight.pull;
    if (std::ranges::none_of(twins, [](Creature* twin) { return twin && twin->IsInCombat(); }))
    {
        pull = TwinPull();
        return;
    }

    if (!pull.engaged)
    {
        pull.engaged = true;
        pull.startMs = now;
    }

    bool const heroic = bot->GetMap()->IsHeroic();
    uint8 const special =
        fight.vortex != TwinColour::None
            ? SpecialOf(LIGHT_VORTEX_SPECIAL, fight.vortex)
            : SpecialOf(LIGHT_PACT_SPECIAL, fight.pact != TwinColour::None ? fight.pact : fight.shield);
    if (special && special != pull.special)
        StartSpecial(fight, special, heroic, bot);

    pull.special = special;
    if (!special)
        pull.camp = CampFor(pull.raid);

    for (TwinColour colour : COLOURS)
        TrackApproach(pull.approach[Slot(colour)], twins[Slot(colour)], TankSpot(fight, colour), now);

    if (!pull.lustOpen && LustWindowReached(fight, twins, heroic, now))
    {
        pull.lustOpen = true;
        pull.lustOpenMs = now;
    }
}

void ListAllies(TwinFight& fight, Player* bot)
{
    fight.allies.clear();
    if (!fight.pull.engaged && fight.orbs.empty())
        return;

    for (Player* member : LivingRaiders(bot))
        fight.allies.push_back({member->GetGUID(), At(member), member->GetSpeed(MOVE_RUN), EssenceOf(member)});
}
}

void TickTwinValkyr(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsInWorld() || bot->GetMapId() != TRIAL_OF_THE_CRUSADER_MAP_ID || !bot->GetInstanceId())
        return;

    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance)
        return;

    ForgetView(bot);
    TwinValkyrState& state = twinStates.For(bot->GetInstanceId());
    TwinFight& fight = state.fight;
    uint32 const now = getMSTime();
    if (fight.valid && fight.stampMs == now)
        return;

    fight.stampMs = now;
    fight.valid = true;

    ByColour<Creature*> const twins = {nullptr, LivingCreature(bot, instance->GetGuidData(TOC_DATA_FJOLA)),
                                       LivingCreature(bot, instance->GetGuidData(TOC_DATA_EYDIS))};
    auto const runs = [&](uint32 TwinKit::*spell)
    { return FirstColour([&](TwinColour colour) { return RunningSpell(twins[Slot(colour)], KitOf(colour).*spell); }); };
    for (TwinColour colour : COLOURS)
        fight.twins[Slot(colour)] = twins[Slot(colour)] ? twins[Slot(colour)]->GetGUID() : ObjectGuid::Empty;

    fight.vortex = runs(&TwinKit::vortex);
    fight.pact = runs(&TwinKit::pact);
    fight.shield = FirstColour([&](TwinColour colour)
                               { return ToCAura(twins[Slot(colour)], KitOf(colour).shield) != nullptr; });
    state.shield = fight.shield;

    Creature* const living = twins[1] ? twins[1] : twins[2];
    ScanArena(living, fight);
    fight.tanks = ResolveTanks(bot);
    UpdatePull(fight, twins, bot, now);
    state.raid = fight.pull.raid;
    state.camp = fight.pull.camp;
    ListAllies(fight, bot);
    if (living)
    {
        DealStands(fight, bot, now);
    }
    else
    {
        fight.dealt = false;
        fight.stands.clear();
        fight.soakers.clear();
    }

    PlanSoaks(state);
    UpdateOrbCover(state);
}
}
