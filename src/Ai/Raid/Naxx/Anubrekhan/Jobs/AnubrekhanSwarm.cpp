/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubrekhanSwarm.h"

#include "AnubrekhanState.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "Timer.h"

#include <algorithm>
#include <cmath>

namespace NaxxAnubrekhan
{
namespace
{
constexpr uint32 SPELL_ASPECT_OF_THE_PACK = 13159;
constexpr uint32 SPELL_ACID_SPIT_10 = 28969;
constexpr uint32 SPELL_ACID_SPIT_25 = 56098;
constexpr uint32 SPELL_GUARD_FRENZY = 8269;

constexpr uint32 SWARM_PERIOD_MS = 90000;
constexpr uint32 SWARM_OVER_MS = 30000;
constexpr uint32 GATHER_LEAD_MS = 3000;
constexpr uint32 BURST_HOLD_MS = 15000;

constexpr float KITE_POINTS = 32.0f;
constexpr float KITE_RADIUS_10 = 43.0f;
constexpr float KITE_RADIUS = 45.0f;
constexpr float KITE_LEAD = 2.0f;
constexpr float SIDE_MARGIN_DEGREES = 3.0f;
constexpr float WALL_TRAIL_DEGREES = 70.0f;
constexpr float HIT_MARGIN = 2.0f;
constexpr uint8 ACID_SPIT_STACKS = 5;

bool SwarmWithin(AnubrekhanEncounterState const& state, uint32 leadMs)
{
    if (!state.swarmCastMs)
        return false;

    uint32 const since = getMSTimeDiff(state.swarmCastMs, getMSTime());
    return since + leadMs >= SWARM_PERIOD_MS;
}

float TurnOf(Player* tank, float bearing, float lastTurn)
{
    float const side = tank ? std::remainder(Bearing(ROOM_CENTRE, At(tank)) - bearing, 2.0f * RAID_PI) : 0.0f;
    if (std::abs(side) < Radians(SIDE_MARGIN_DEGREES))
        return lastTurn;

    return side > 0.0f ? 1.0f : -1.0f;
}

Player* PackCarrier(AnubrekhanEncounterState const& state, Player* bot)
{
    Player* carrier = ObjectAccessor::GetPlayer(*bot, state.packHunter);
    if (carrier && carrier->IsAlive())
        return carrier;

    return Lowest(LivingRaiders(bot),
                  [](Player* member)
                  {
                      return member->getClass() == CLASS_HUNTER && IsDutyBot(member) &&
                             member->HasSpell(SPELL_ASPECT_OF_THE_PACK);
                  },
                  [](Player* member) { return member->GetGUID(); });
}

uint8 AcidSpitStacks(Player* bot)
{
    Aura const* spit = bot->GetAura(SPELL_ACID_SPIT_10);
    spit = spit ? spit : bot->GetAura(SPELL_ACID_SPIT_25);
    return spit ? spit->GetStackAmount() : 0;
}

bool BossTankPressed(Player* bot)
{
    AnubrekhanEncounterState const& state = AnubrekhanStateOf(bot);
    FightView const& view = ViewOf(bot);
    return view.swarming && !state.tankButtonSpent &&
           (!state.packHunter.Get() || Distance(At(bot), At(view.boss)) <= view.swarmReach - HIT_MARGIN);
}

bool GuardTankPressed(Player* bot)
{
    std::vector<Creature*> const& guards = ViewOf(bot).guards;
    auto const held = [bot](Creature* guard) { return guard->GetVictim() == bot; };
    auto const raging = [held](Creature* guard) { return held(guard) && guard->HasAura(SPELL_GUARD_FRENZY); };
    return std::any_of(guards.begin(), guards.end(), raging) ||
           (AcidSpitStacks(bot) >= ACID_SPIT_STACKS && std::any_of(guards.begin(), guards.end(), held));
}
}

bool SwarmLive(Player* bot) { return ViewOf(bot).casting || ViewOf(bot).swarming; }

bool RaidGathers(Player* bot)
{
    return SwarmLive(bot) || (Fighting(bot) && SwarmWithin(AnubrekhanStateOf(bot), GATHER_LEAD_MS));
}

bool InSwarmReach(Player* bot, Unit* unit)
{
    FightView const& view = ViewOf(bot);
    return SwarmLive(bot) && Distance(At(unit), At(view.boss)) <= view.swarmReach + KITE_LEAD;
}

float GuardWallBearing(Player* bot)
{
    AnubrekhanEncounterState const& state = AnubrekhanStateOf(bot);
    return state.swarmBearing - state.swarmTurn * Radians(WALL_TRAIL_DEGREES);
}

bool Kites(Player* bot) { return SwarmLive(bot) && IsBossTank(bot); }

std::optional<Stand> KiteStand(Player* bot)
{
    FightView const& view = ViewOf(bot);
    if (!Kites(bot) || (!view.casting && !InSwarmReach(bot, bot)))
        return std::nullopt;

    float const step = 2.0f * RAID_PI / KITE_POINTS;
    float const next = std::round(Bearing(ROOM_CENTRE, At(bot)) / step) + AnubrekhanStateOf(bot).swarmTurn;
    float const radius = IsSmallRaid(bot) ? KITE_RADIUS_10 : KITE_RADIUS;
    return Stand{Ahead(ROOM_CENTRE, next * step, radius), STAND_TOLERANCE, true, FLOOR_Z};
}

bool CarriesPack(Player* bot) { return Fighting(bot) && AnubrekhanStateOf(bot).packHunter.Get() == bot->GetGUID(); }

bool PackDue(Player* bot) { return CarriesPack(bot) && !bot->HasAura(SPELL_ASPECT_OF_THE_PACK); }

uint32 TankButton(Player* bot, char const* note)
{
    bool const due = IsBossTank(bot) ? BossTankPressed(bot) : IsGuardTank(bot) && GuardTankPressed(bot);
    return due ? NextTankDefensive(AiOf(bot), bot, note) : 0;
}

bool VetoBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    return AnubrekhanStateOf(bot).burstHeld && EncounterHelpers::IsDpsCooldownAction(bot, action);
}

void UpdateSwarm(AnubrekhanEncounterState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    bool const live = SwarmLive(bot);
    Player* tank = TankAt(view.tanks, 0);
    uint32 const now = getMSTime();
    if (live && (!state.swarmCastMs || getMSTimeDiff(state.swarmCastMs, now) > SWARM_OVER_MS))
    {
        state.swarmCastMs = now;
        state.swarmBearing = Bearing(ROOM_CENTRE, At(view.boss));
        state.swarmTurn = TurnOf(tank, state.swarmBearing, state.swarmTurn);
        state.tankButtonSpent = false;
        state.swarms = state.swarms.Get() + 1;
    }

    state.phase = view.swarming ? SwarmPhase::Swarm : view.casting ? SwarmPhase::Cast : SwarmPhase::Normal;
    Player* carrier = live ? PackCarrier(state, bot) : nullptr;
    state.packHunter = carrier ? carrier->GetGUID() : ObjectGuid::Empty;
    if (live && tank && RunningTankDefensive(tank, false, 0))
        state.tankButtonSpent = true;

    state.burstHeld = live || (SwarmWithin(state, BURST_HOLD_MS) &&
                               view.boss->GetHealthPct() > EncounterHelpers::BOSS_BURN_HEALTH_PCT);
}
}
