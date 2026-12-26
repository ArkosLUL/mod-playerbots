/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HeiganDance.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "HeiganClock.h"
#include "NaxxHold.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellInfo.h"
#include <algorithm>
#include <array>

namespace NaxxHeigan
{
namespace
{
constexpr std::array<Point, 4> PLACES = {{{2794.9f, -3668.1f}, {2775.5f, -3674.4f}, {2762.3f, -3684.6f},
                                          {2756.0f, -3704.0f}}};
constexpr float ARENA_Z = 273.67f;
constexpr float SPREAD = 3.0f;
constexpr float TANK_SPREAD = 2.0f;
constexpr float IN_YARDS = 2.5f;
constexpr float IN_SPREAD = 0.5f;

constexpr Point LEDGE = {2794.3f, -3706.7f};
constexpr Point LEDGE_EDGE = {2792.6f, -3704.2f};
constexpr float LEDGE_Z = 276.5f;
constexpr float LEDGE_SPREAD = 2.0f;
constexpr float LEDGE_EDGE_SPREAD = 0.5f;

constexpr float CLOUD_YARDS = 22.0f;
constexpr uint32 PULL_MS = 8000;

constexpr uint32 SPELL_ASPECT_OF_THE_PACK = 13159;

bool IsBossTank(Player* bot) { return bot == BossTank(bot); }

bool OnLedgeNow(Beat const& beat) { return beat.Fast() == LastErupted(beat); }

Stand Ledge(Player* bot)
{
    bool const shortSpells = bot->getClass() == CLASS_SHAMAN && !PlayerbotAI::IsHeal(bot);
    return shortSpells ? Stand{LEDGE_EDGE, LEDGE_EDGE_SPREAD, false, LEDGE_Z}
                       : Stand{LEDGE, LEDGE_SPREAD, false, LEDGE_Z};
}

Stand Inwards(Point place, Point to)
{
    return {Ahead(place, Bearing(place, to), IN_YARDS), IN_SPREAD, false, ARENA_Z};
}

bool ReachesFromInside(Player* bot, Point place)
{
    Creature* boss = ViewOf(bot).boss;
    float const reach = bot->GetMeleeRange(boss);
    return !boss->isMoving() && Distance(At(bot), At(boss)) > reach && Distance(place, At(boss)) <= reach + IN_YARDS;
}

std::optional<Stand> FindPlace(Player* bot)
{
    Beat const beat = BeatOf(bot);
    bool const tank = IsBossTank(bot);
    if (!beat.synced)
        return tank || beat.Fast() ? std::nullopt : std::optional(Ledge(bot));
    if (tank && !HeiganStateOf(bot).tankHeldMs && FightMs(bot) < PULL_MS)
        return std::nullopt;
    if (StandsOff(bot) && OnLedgeNow(beat))
        return Ledge(bot);

    Point const place = PLACES[SafePlace(beat)];
    if (StandsOff(bot))
        return Inwards(place, LEDGE);
    if (!tank && ReachesFromInside(bot, place))
        return Inwards(place, At(ViewOf(bot).boss));

    return Stand{place, tank ? TANK_SPREAD : SPREAD, false, ARENA_Z};
}

std::optional<Stand> Place(Player* bot)
{
    return Fighting(bot) ? Once(ViewOf(bot).place, [bot] { return FindPlace(bot); }) : std::nullopt;
}

float YardsOff(Player* bot, Stand const& place)
{
    return std::max(0.0f, bot->GetDistance2d(place.at.x, place.at.y) - place.tolerance);
}

bool OffPlace(Player* bot)
{
    std::optional<Stand> const place = Place(bot);
    return place && YardsOff(bot, *place) > 0.0f;
}

bool Late(Player* bot)
{
    Beat const beat = BeatOf(bot);
    std::optional<Stand> const place = Place(bot);
    if (!beat.synced || !place || (StandsOff(bot) && OnLedgeNow(beat)))
        return false;

    auto const takesLonger = [bot](float yards, uint32 leftMs)
    { return yards > 0.0f && yards / bot->GetSpeed(MOVE_RUN) * IN_MILLISECONDS > leftMs; };
    bool const cloudComes = !OnLedgeNow(beat);
    return takesLonger(YardsOff(bot, *place), EruptsInMs(beat)) ||
           (cloudComes && takesLonger(CLOUD_YARDS - Distance(At(bot), LEDGE), CloudInMs(beat)));
}

char const* ClassSprint(Player* bot)
{
    char const* sprint = bot->getClass() == CLASS_ROGUE            ? "sprint"
                         : bot->GetShapeshiftForm() == FORM_CAT ? "dash"
                                                                : nullptr;
    return sprint && AiOf(bot)->CanCastSpell(sprint, bot) ? sprint : nullptr;
}

uint32 BusyMs(Player* bot, SpellInfo const* info)
{
    return info->IsChanneled() ? static_cast<uint32>(std::max(0, info->GetDuration())) : info->CalcCastTime(bot);
}

bool HumanPacks(Player* member)
{
    return member->getClass() == CLASS_HUNTER && !IsDutyBot(member) &&
           member->HasAura(SPELL_ASPECT_OF_THE_PACK, member->GetGUID());
}

Player* PackHunter(Player* bot)
{
    std::vector<Player*> const raid = LivingRaiders(bot);
    if (std::any_of(raid.begin(), raid.end(), &HumanPacks))
        return nullptr;

    return Lowest(raid,
                  [](Player* member)
                  {
                      return member->getClass() == CLASS_HUNTER && IsDutyBot(member) &&
                             member->HasSpell(SPELL_ASPECT_OF_THE_PACK);
                  },
                  [](Player* member) { return member->GetGUID(); });
}
}

bool HasPlace(Player* bot) { return Place(bot).has_value(); }

bool MeleeOffPlace(Player* bot) { return !StandsOff(bot) && OffPlace(bot); }

bool RangedOffPlace(Player* bot) { return StandsOff(bot) && OffPlace(bot); }

bool Dance(RaidWalkAction& walk, Player* bot)
{
    std::optional<Stand> const place = Place(bot);
    if (!place || !OffPlace(bot))
        return false;

    walk.BreakPinningCast();
    return walk.MoveInside(bot->GetMapId(), place->at.x, place->at.y, *place->z, place->tolerance,
                           MovementPriority::MOVEMENT_COMBAT);
}

bool HurryDue(Player* bot)
{
    return Late(bot) && (EncounterHelpers::NitroBoostsReady(bot) || ClassSprint(bot));
}

bool Hurry(Player* bot)
{
    bool const nitro = EncounterHelpers::NitroBoostsReady(bot);
    char const* sprint = nitro ? nullptr : ClassSprint(bot);
    bool const pressed = nitro ? EncounterHelpers::UseNitroBoosts(bot) : sprint && AiOf(bot)->CastSpell(sprint, bot);
    if (pressed)
        NoteDerived(bot, "heigan.hurry", nitro ? "nitro boosts" : sprint);

    return pressed;
}

bool VetoUnfinished(Player* bot, Action* action, RaidSplashCache& splash)
{
    if (!HasPlace(bot))
        return false;

    SpellInfo const* info = SpellOf(bot, action, splash);
    uint32 const busyMs = info ? BusyMs(bot, info) : 0;
    if (!busyMs)
        return false;

    Beat const beat = BeatOf(bot);
    uint32 const leftMs = StandsOff(bot) && OnLedgeNow(beat) ? LedgeLeaveInMs(beat) : StepInMs(beat);
    return OffPlace(bot) || busyMs > leftMs;
}

void UpdatePack(HeiganEncounterState& state, Player* bot, uint32 now)
{
    Player* hunter = PackTime(BeatAt(state, now)) ? PackHunter(bot) : nullptr;
    state.packHunter = hunter ? hunter->GetGUID() : ObjectGuid::Empty;
}

bool CarriesPack(Player* bot) { return Fighting(bot) && HeiganStateOf(bot).packHunter.Get() == bot->GetGUID(); }

bool PackDue(Player* bot) { return CarriesPack(bot) && !bot->HasAura(SPELL_ASPECT_OF_THE_PACK, bot->GetGUID()); }

bool PackOver(Player* bot)
{
    return Fighting(bot) && !PackTime(BeatOf(bot)) && bot->HasAura(SPELL_ASPECT_OF_THE_PACK, bot->GetGUID());
}

bool DropPack(Player* bot)
{
    bot->RemoveOwnedAura(SPELL_ASPECT_OF_THE_PACK, ObjectGuid::Empty, 0, AURA_REMOVE_BY_CANCEL);
    return true;
}

void NoteJob(Player* bot)
{
    if (!RaidObs::Active())
        return;

    char const* job = "dances";
    if (IsBossTank(bot))
        job = HasPlace(bot) ? "boss tank" : "boss tank, free";
    else if (!HasPlace(bot))
        job = "free";
    else if (StandsOff(bot) && OnLedgeNow(BeatOf(bot)))
        job = "ledge";

    NoteDerived(bot, "heigan.job", job);
}
}
