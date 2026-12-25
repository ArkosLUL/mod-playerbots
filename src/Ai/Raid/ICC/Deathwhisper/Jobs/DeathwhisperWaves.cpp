/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperWaves.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "DeathwhisperBrake.h"
#include "DeathwhisperCommon.h"
#include "DeathwhisperTargets.h"
#include "EncounterHelpers.h"
#include "RaidCombatHelpers.h"
#include "RaidDifficulty.h"
#include "Timer.h"

namespace IccDeathwhisper
{
namespace
{
constexpr uint32 LDW_WAVES_UPDATE_MS = 200;
constexpr size_t LDW_SHOOTERS = 3;
constexpr float LDW_ADHERENT_STOP = 35.0f;
constexpr float LDW_ADHERENT_NEAR = 42.0f;
constexpr uint32 LDW_ADHERENT_WALK_MS = 5000;
constexpr float LDW_SHOOTER_REACH = 29.0f;
constexpr float LDW_SHOOTER_CLEARANCE = 12.0f;
constexpr size_t LDW_HELP_LOOSE = 2;

constexpr float LDW_ANCHOR_RADIUS = 12.0f;
constexpr float LDW_ANCHOR_DRIFT = 2.0f;
constexpr float LDW_GATHER_YARDS = 2.0f;
constexpr float LDW_GATHER_ARRIVED = LDW_DOOR_ARRIVED + LDW_ANCHOR_DRIFT;
constexpr float LDW_GATHERED = 8.0f;
constexpr float LDW_PACK_YARDS = 11.5f;
constexpr float LDW_PACK_LOST = 14.0f;
static_assert(LDW_GATHERED < LDW_PACK_LOST, "a pack must not break up where it is called gathered");

constexpr uint32 LDW_GRIP_AFTER_MS = 1500;
constexpr float LDW_GRIP_MIN = 8.0f;
constexpr float LDW_GRIP_RANGE = 30.0f;
constexpr float LDW_AREA_TAUNT_REACH = 9.0f;

using IcecrownHelpers::PlayerOf;

uint32 SeenForMs(LdwState const& state, Unit* add)
{
    auto const seen = state.addsSeen.find(add->GetGUID());
    return seen != state.addsSeen.end() ? getMSTimeDiff(seen->second, getMSTime()) : 0;
}

std::vector<Creature*> LiveAdds(Player* bot, LdwState const& state)
{
    std::vector<Creature*> adds;
    for (ObjectGuid const& guid : state.adds)
    {
        Creature* add = ObjectAccessor::GetCreature(*bot, guid);
        if (add && add->IsAlive())
            adds.push_back(add);
    }

    return adds;
}

Player* AddTank(Player* bot, Creature* boss, LdwState const& state)
{
    if (!IsHeroic(bot) || !IsRaid25Man(bot) || boss->HasAura(SPELL_LDW_MANA_BARRIER))
        return nullptr;

    std::vector<Player*> const tanks = BotTanks(bot);
    Player* pick = nullptr;
    for (Player* tank : tanks)
    {
        if (boss->GetVictim() == tank || state.pickup.Get() == tank->GetGUID())
            continue;

        if (!pick || LdwJobOf(tank, boss, tanks) == LdwTankJob::Adds)
            pick = tank;
    }

    return pick;
}

bool CanShoot(Player* member)
{
    return member && member->IsAlive() && IsDutyBot(member) && IsRaidDpsBot(member) && !PlayerbotAI::IsMelee(member) &&
           !IsDominated(member);
}

bool ShooterTakes(Player* shooter, Creature* add)
{
    bool const physical = shooter->getClass() == CLASS_HUNTER;
    if (add->HasAura(SPELL_LDW_SHROUD_OF_THE_OCCULT))
        return physical;

    switch (add->GetEntry())
    {
        case NPC_LDW_REANIMATED_ADHERENT:
            return physical;
        case NPC_LDW_REANIMATED_FANATIC:
            return !physical;
        default:
            return true;
    }
}

Position AdherentStop(Creature* adherent)
{
    float const away = adherent->GetExactDist2d(LDW_ROOM_CENTER);
    if (away <= LDW_ADHERENT_STOP)
        return adherent->GetPosition();

    float const share = LDW_ADHERENT_STOP / away;
    return Position(LDW_ROOM_CENTER.GetPositionX() +
                        (adherent->GetPositionX() - LDW_ROOM_CENTER.GetPositionX()) * share,
                    LDW_ROOM_CENTER.GetPositionY() +
                        (adherent->GetPositionY() - LDW_ROOM_CENTER.GetPositionY()) * share,
                    adherent->GetPositionZ());
}

bool WalksPastHer(Player* member, Creature* boss, std::vector<Position> const& stops)
{
    auto const nearest = std::min_element(stops.begin(), stops.end(), [member](Position const& a, Position const& b)
                                          { return member->GetExactDist2d(a) < member->GetExactDist2d(b); });
    if (nearest == stops.end())
        return false;

    float const away = member->GetExactDist2d(*nearest);
    float const share = away > LDW_SHOOTER_REACH ? (away - LDW_SHOOTER_REACH) / away : 0.0f;
    Position const from = member->GetPosition();
    Position const to(from.GetPositionX() + (nearest->GetPositionX() - from.GetPositionX()) * share,
                      from.GetPositionY() + (nearest->GetPositionY() - from.GetPositionY()) * share,
                      from.GetPositionZ());
    return EncounterHelpers::SegmentCrossesCircle(from, to, {boss->GetPosition(), LDW_SHOOTER_CLEARANCE});
}

void DropShooters(LdwState& state, Player* bot, bool all)
{
    std::vector<ObjectGuid> const shooters(state.waveGroup.begin(), state.waveGroup.end());
    for (ObjectGuid const& guid : shooters)
        if (all || !CanShoot(PlayerOf(bot, guid)))
            state.waveGroup.erase(guid);
}

void PickShooters(Player* bot, Creature* boss, LdwState& state, std::vector<Creature*> const& wave)
{
    DropShooters(state, bot, state.groupWave != state.waves);
    state.groupWave = state.waves;
    if (state.waveGroup.size() >= LDW_SHOOTERS)
        return;

    std::vector<Position> stops;
    for (Creature* add : wave)
        if (LdwIsAdherent(add))
            stops.push_back(AdherentStop(add));

    std::vector<std::pair<std::pair<bool, float>, Player*>> ranked;
    for (Player* member : MembersOnMap(bot))
        if (CanShoot(member) && !state.waveGroup.count(member->GetGUID()))
            ranked.push_back({{WalksPastHer(member, boss, stops), -LdwHerStopShare(member, boss)}, member});

    std::sort(ranked.begin(), ranked.end(),
              [](auto const& a, auto const& b)
              { return a.first != b.first ? a.first < b.first : a.second->GetGUID() < b.second->GetGUID(); });
    for (size_t i = 0; i < ranked.size() && state.waveGroup.size() < LDW_SHOOTERS; ++i)
        state.waveGroup.insert(ranked[i].second->GetGUID());
}

void SetStand(LdwState& state, Position const& spot, std::string const& name)
{
    if (state.addTankStand != name || state.addTankSpot.GetExactDist2d(spot) > LDW_ANCHOR_DRIFT)
        state.addTankSpot = spot;
    state.addTankStand = name;
}

void UpdateStand(Player* bot, Player* tank, Creature* boss, LdwState& state)
{
    std::vector<Player*> const tanks = BotTanks(bot);
    std::vector<Creature*> held;
    bool coming = false;
    bool astray = false;
    bool inReach = false;
    for (Creature* add : LiveAdds(bot, state))
    {
        bool const wave = LdwWaveAdd(state, add);
        if (add->GetVictim() == tank)
        {
            if (!LdwIsAdherent(add))
                held.push_back(add);
            continue;
        }

        if (LdwTankKeeps(add, boss, tanks) || (wave && LdwIsAdherent(add)))
            continue;

        if (wave && LdwFreshFanatic(state, add))
            coming = true;
        else if (!wave || tank->GetExactDist2d(add) > LDW_TAUNT_RANGE)
            astray = true;
        else
            inReach = true;
    }

    if (astray || (inReach && held.empty()))
    {
        state.packed = false;
        state.addTankStand.clear();
        return;
    }

    size_t const next = state.waves & 1;
    size_t const side = coming || !held.empty() ? next ^ 1 : next;
    if (held.empty())
    {
        state.packed = false;
        SetStand(state, LDW_DOOR_STANDS[side], side ? "high" : "low");
        return;
    }

    Unit* victim = boss->GetVictim();
    bool const settled = victim && victim->IsPlayer() && IsTankPlayer(victim->ToPlayer()) &&
                         boss->GetExactDist2d(LDW_ROOM_CENTER) <= LDW_ANCHOR_RADIUS;
    Position const anchor = settled ? boss->GetPosition() : LDW_ROOM_CENTER;
    auto beside = [&anchor, side](float yards)
    {
        return Position(anchor.GetPositionX(), anchor.GetPositionY() + (side ? yards : -yards),
                        LDW_ROOM_CENTER.GetPositionZ());
    };

    float farthest = 0.0f;
    for (Creature* add : held)
        farthest = std::max(farthest, add->GetExactDist2d(anchor));

    state.packed = state.packed.Get() ? farthest <= LDW_PACK_LOST
                                      : !coming && farthest <= LDW_GATHERED &&
                                            tank->GetExactDist2d(beside(LDW_GATHER_YARDS)) <= LDW_GATHER_ARRIVED;
    SetStand(state, beside(state.packed.Get() ? LDW_PACK_YARDS : LDW_GATHER_YARDS),
             state.packed.Get() ? "pack" : "gather");
}

bool CanReach(PlayerbotAI* botAI, Unit* add, char const* spell)
{
    Player* bot = botAI->GetBot();
    float const away = bot->GetExactDist2d(add);
    return away >= LDW_GRIP_MIN && away <= LDW_GRIP_RANGE && bot->IsWithinLOSInMap(add) &&
           botAI->CanCastSpell(spell, add);
}

Unit* AddTankTaunt(PlayerbotAI* botAI, Creature* boss, char const*& spell)
{
    Player* bot = botAI->GetBot();
    if (EncounterHelpers::ClassTauntReady(botAI))
        return nullptr;

    Unit* pick = LdwTarget(botAI);
    if (!pick || pick->GetEntry() != NPC_LDW_CULT_FANATIC || !pick->GetVictim() || pick->GetVictim() == bot ||
        LdwTankKeeps(pick, boss, BotTanks(bot)))
        return nullptr;

    switch (bot->getClass())
    {
        case CLASS_DEATH_KNIGHT:
            spell = "death grip";
            return CanReach(botAI, pick, spell) ? pick : nullptr;
        case CLASS_PALADIN:
            spell = "righteous defense";
            return pick->GetVictim()->IsPlayer() && botAI->CanCastSpell(spell, pick->GetVictim()) ? pick->GetVictim()
                                                                                                  : nullptr;
        case CLASS_DRUID:
        case CLASS_WARRIOR:
            spell = bot->getClass() == CLASS_DRUID ? "challenging roar" : "challenging shout";
            return bot->GetExactDist2d(pick) <= LDW_AREA_TAUNT_REACH && EncounterHelpers::ReadyAreaShout(bot) ? bot
                                                                                                              : nullptr;
        default:
            return nullptr;
    }
}

Unit* HerTankGrip(PlayerbotAI* botAI, Creature* boss, LdwState const& state, char const*& spell)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_DEATH_KNIGHT || LdwJobOf(bot, boss, BotTanks(bot)) != LdwTankJob::Boss)
        return nullptr;

    Player* addTank = PlayerOf(bot, state.addTank);
    PlayerbotAI* addTankAI = addTank ? GET_PLAYERBOT_AI(addTank) : nullptr;
    if (!addTankAI)
        return nullptr;

    bool const taunts = EncounterHelpers::ClassTauntReady(addTankAI);
    spell = "death grip";
    for (Creature* add : LiveAdds(bot, state))
        if (add->GetEntry() == NPC_LDW_CULT_FANATIC && add->GetVictim() && !HeldByTank(add) &&
            SeenForMs(state, add) >= LDW_GRIP_AFTER_MS &&
            (!taunts || addTank->GetExactDist2d(add) > LDW_TAUNT_RANGE) && CanReach(botAI, add, spell))
            return add;

    return nullptr;
}
}

bool LdwIsAdherent(Unit* add)
{
    uint32 const entry = add->GetEntry();
    return entry == NPC_LDW_CULT_ADHERENT || entry == NPC_LDW_EMPOWERED_ADHERENT || entry == NPC_LDW_REANIMATED_ADHERENT;
}

bool LdwWaveAdd(LdwState const& state, Unit* add)
{
    auto const seen = state.addsSeen.find(add->GetGUID());
    return state.addTank && state.breakMs && seen != state.addsSeen.end() &&
           static_cast<int32>(seen->second - state.breakMs) > 0;
}

void LdwUpdateWaves(Player* bot, Creature* boss, LdwState& state)
{
    uint32 const now = getMSTime();
    if (state.wavesUpdatedMs && getMSTimeDiff(state.wavesUpdatedMs, now) < LDW_WAVES_UPDATE_MS)
        return;
    state.wavesUpdatedMs = now;

    Player* tank = AddTank(bot, boss, state);
    state.addTank = tank ? tank->GetGUID() : ObjectGuid::Empty;
    if (!tank)
    {
        DropShooters(state, bot, true);
        state.waveHelp = false;
        state.packed = false;
        state.addTankStand.clear();
        return;
    }

    std::vector<Creature*> wave = LiveAdds(bot, state);
    wave.erase(std::remove_if(wave.begin(), wave.end(),
                              [&state](Creature* add) { return !LdwWaveAdd(state, add); }),
               wave.end());
    if (wave.empty())
        DropShooters(state, bot, true);
    else
        PickShooters(bot, boss, state, wave);

    size_t const loose = static_cast<size_t>(
        std::count_if(wave.begin(), wave.end(),
                      [&state](Creature* add)
                      { return LdwHitsHard(add) && !HeldByTank(add) && !LdwFreshFanatic(state, add); }));
    state.waveHelp = loose >= LDW_HELP_LOOSE;
    UpdateStand(bot, tank, boss, state);
}

bool LdwLeavesWaveAdd(Player* bot, LdwState const& state, Creature* add)
{
    if (!LdwWaveAdd(state, add))
        return false;

    bool const covered = std::any_of(state.waveGroup.begin(), state.waveGroup.end(),
                                     [bot, add](ObjectGuid guid)
                                     {
                                         Player* shooter = PlayerOf(bot, guid);
                                         return shooter && ShooterTakes(shooter, add);
                                     });
    if (!covered)
        return false;

    if (state.waveGroup.count(bot->GetGUID()))
        return LdwIsAdherent(add) && add->GetExactDist2d(LDW_ROOM_CENTER) > LDW_ADHERENT_NEAR &&
               SeenForMs(state, add) < LDW_ADHERENT_WALK_MS;

    return !state.waveHelp.Get() || !LdwHitsHard(add) || HeldByTank(add);
}

int32 LdwNextWaveMs(LdwState const& state)
{
    return static_cast<int32>(state.waveMs + LDW_WAVE_MS_HEROIC - getMSTime());
}

bool LdwTwoFanaticsDue(LdwState const& state, int32 withinMs)
{
    return state.addTank && !(state.waves & 1) && LdwNextWaveMs(state) <= withinMs;
}

Unit* LdwSecondTaunt(PlayerbotAI* botAI, char const*& spell)
{
    Player* bot = botAI->GetBot();
    if (!IsDutyBot(bot) || !IsTankPlayer(bot) || IsDominated(bot))
        return nullptr;

    LdwState const* state = LiveState(botAI);
    Creature* boss = state && state->addTank ? LdwBoss(botAI) : nullptr;
    if (!boss)
        return nullptr;

    if (state->addTank == bot->GetGUID())
        return AddTankTaunt(botAI, boss, spell);

    return boss->GetVictim() == bot ? HerTankGrip(botAI, boss, *state, spell) : nullptr;
}
}
