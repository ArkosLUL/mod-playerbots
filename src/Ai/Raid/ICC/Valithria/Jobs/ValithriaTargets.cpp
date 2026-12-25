/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaTargets.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "ObjectDefines.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "SpellAuraEffects.h"
#include "Timer.h"
#include "ValithriaHazards.h"
#include "ValithriaKite.h"
#include "ValithriaSides.h"
#include "ValithriaState.h"
#include "ValithriaTanks.h"

namespace IccValithria
{
namespace
{
constexpr float ADD_RANGE = 50.0f;
constexpr float SUPPRESSER_RANGE = 80.0f;
constexpr float SPLASH_GUARD = 10.0f;
constexpr float TANK_PICK_RANGE = 12.0f;
constexpr float REACH_KEEP = 3.0f;

constexpr float DOOR_X_NORTH = 4241.0f;
constexpr float DOOR_X_SOUTH = 4166.0f;
constexpr float DOOR_Y_WEST = 2557.5f;
constexpr float DOOR_Y_EAST = 2411.5f;
constexpr float DOOR_STAND_NEAR = 30.0f;
constexpr float DOOR_STAND_FAR = 35.0f;
constexpr float DOOR_STAND_STEP = 2.5f;
constexpr float DOOR_STAND_SLACK = 5.0f;
constexpr float DOOR_STAND_REACH_PAD = 3.0f;
constexpr int32 DOOR_STAND_LEAD_MS = 10000;

struct TargetMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, Unit*> picks;
};

using PickRank = std::array<int32, 3>;

constexpr int32 LONG_WORM_TIER = 2;

int32 TierOf(uint32 entry, bool zombiesFirst = false)
{
    switch (entry)
    {
        case NPC_BLAZING_SKELETON:
            return 0;
        case NPC_SUPPRESSER:
            return 1;
        case NPC_RISEN_ARCHMAGE:
            return zombiesFirst ? 4 : 3;
        case NPC_BLISTERING_ZOMBIE:
            return zombiesFirst ? 3 : 4;
        case NPC_GLUTTONOUS_ABOMINATION:
        case NPC_ROT_WORM:
            return 5;
        default:
            return -1;
    }
}

char const* TierName(uint32 entry)
{
    switch (entry)
    {
        case NPC_BLAZING_SKELETON:
            return "skeleton";
        case NPC_RISEN_ARCHMAGE:
            return "archmage";
        case NPC_ROT_WORM:
            return "worm";
        case NPC_SUPPRESSER:
            return "suppresser";
        case NPC_BLISTERING_ZOMBIE:
            return "zombie";
        default:
            return "abomination";
    }
}

bool IsVdAdd(Unit* unit) { return unit && TierOf(unit->GetEntry()) >= 0; }

bool WaitsAtDoor(Player* member)
{
    return IsDutyBot(member) && IsRaidDpsBot(member) && PlayerbotAI::IsRanged(member) &&
           member->getClass() != CLASS_HUNTER;
}

bool SuppresserOnHalf(VdState const& st, Player* bot, int8 side)
{
    std::vector<Creature*> const suppressers = Resolve(bot, st.suppressers);
    return std::any_of(suppressers.begin(), suppressers.end(),
                       [&](Creature* suppresser) { return AddSideOf(st, suppresser->GetGUID()) == side; });
}

bool WaveDue(Player* bot)
{
    Creature* controller = SlotCreature(bot, VD_DATA_LICH_KING_GUID);
    AuraEffect const* timer =
        controller ? controller->GetAuraEffect(SPELL_VD_TIMER_SUPPRESSER, EFFECT_0) : nullptr;
    return timer && timer->GetPeriodicTimer() <= DOOR_STAND_LEAD_MS;
}

bool SeesFrom(Player* bot, Position const& spot, Unit* unit)
{
    return bot->GetMap()->isInLineOfSight(spot.GetPositionX(), spot.GetPositionY(),
                                          spot.GetPositionZ() + bot->GetCollisionHeight(), unit->GetPositionX(),
                                          unit->GetPositionY(), unit->GetPositionZ() + unit->GetCollisionHeight(),
                                          bot->GetPhaseMask(), LINEOFSIGHT_ALL_CHECKS, VMAP::ModelIgnoreFlags::Nothing);
}

Position DoorStand(VdState const& st, Player* bot, Creature* valithria, int8 side)
{
    std::vector<ObjectGuid> waiting;
    for (Player* member : MembersOnMap(bot))
        if (member->IsAlive() && WaitsAtDoor(member) && SideOf(st, member->GetGUID()) == side)
            waiting.push_back(member->GetGUID());

    std::sort(waiting.begin(), waiting.end());
    size_t const slot =
        static_cast<size_t>(std::distance(waiting.begin(), std::find(waiting.begin(), waiting.end(), bot->GetGUID())));
    size_t const doors = bot->GetMap()->Is25ManRaid() ? 2 : 1;
    float const doorX = slot % doors ? DOOR_X_SOUTH : DOOR_X_NORTH;
    float const doorY = side == VD_WEST ? DOOR_Y_WEST : DOOR_Y_EAST;
    float const radius =
        std::min(DOOR_STAND_NEAR + DOOR_STAND_STEP * static_cast<float>(slot / doors), DOOR_STAND_FAR);
    float const angle = valithria->GetAngle(doorX, doorY);
    return Position(valithria->GetPositionX() + radius * std::cos(angle),
                    valithria->GetPositionY() + radius * std::sin(angle), valithria->GetPositionZ());
}

Unit* ResolveTarget(PlayerbotAI* botAI, VdState const& st, Creature* valithria)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if ((!tank && !IsRaidDpsBot(bot)) || Dreaming(bot) || Kiting(st, bot))
        return nullptr;

    if (Unit* skull = GetRaidHumanSkull(botAI, &IsVdAdd))
    {
        NoteDerived(bot, "vd.target", "skull");
        return skull;
    }

    if (tank)
    {
        Creature* abomination = OwnedAbomination(st, bot);
        if (abomination && abomination->IsInCombat())
        {
            NoteDerived(bot, "vd.target", "owned");
            return abomination;
        }
    }

    bool const melee = !PlayerbotAI::IsRanged(bot);
    bool const zombiesFirst = !melee && IcecrownHelpers::IsHeroic(bot);
    int8 const side = SideOf(st, bot->GetGUID());
    uint32 const now = getMSTime();
    Unit* current = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    Position const stand = SideStand(valithria, side);
    auto const reach = [&](Creature* add)
    {
        bool const meets =
            !tank && side && add->GetEntry() == NPC_SUPPRESSER && AddSideOf(st, add->GetGUID()) == side;
        return meets ? SUPPRESSER_RANGE : ADD_RANGE;
    };
    auto const usable = [&](Creature* add)
    {
        uint32 const entry = add->GetEntry();
        if (valithria->GetExactDist2d(add) > reach(add) || !bot->IsValidAttackTarget(add))
            return false;
        if (entry == NPC_BLISTERING_ZOMBIE)
            return !melee && add->GetHealth() > 1;
        if (entry == NPC_GLUTTONOUS_ABOMINATION)
        {
            auto const watch = st.watch.find(add->GetGUID());
            return !tank && watch != st.watch.end() && watch->second.engaged;
        }
        return !tank || !side || stand.GetExactDist2d(add) <= TANK_PICK_RANGE;
    };

    auto const group = [&](Creature* add)
    {
        int8 const addSide = AddSideOf(st, add->GetGUID());
        int32 const across = side && addSide && addSide != side;
        int32 const tier =
            WormBitesLong(st, add->GetGUID(), now) ? LONG_WORM_TIER : TierOf(add->GetEntry(), zombiesFirst);
        if (tank)
            return PickRank{tier, across, 0};
        if (melee)
            return PickRank{across, tier, 0};

        float const range = botAI->GetRange("spell") + CONTACT_DISTANCE + (add == current ? REACH_KEEP : 0.0f);
        int32 const outOfReach =
            add->GetEntry() != NPC_BLAZING_SKELETON && !bot->IsWithinCombatRange(add, range);
        return PickRank{outOfReach, tier, across};
    };
    auto const rank = [&](Creature* add) { return std::make_tuple(group(add), valithria->GetExactDist2d(add)); };

    Creature* best = nullptr;
    for (Creature* add : Resolve(bot, st.adds))
        if (usable(add) && (!best || rank(add) < rank(best)))
            best = add;

    Creature* held = current ? current->ToCreature() : nullptr;
    if (best && held && held != best && held->IsAlive() && IsVdAdd(held) && group(held) == group(best) &&
        std::find(st.adds.begin(), st.adds.end(), held->GetGUID()) != st.adds.end() && usable(held))
        best = held;

    NoteDerived(bot, "vd.target", best ? TierName(best->GetEntry()) : "none");
    return best;
}
}

Unit* GetVdTarget(PlayerbotAI* botAI)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    if (!st)
        return nullptr;

    thread_local TargetMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.ms = now;
        memo.picks.clear();
    }

    auto const cached = memo.picks.find(bot->GetGUID());
    if (cached != memo.picks.end())
        return cached->second;

    Unit* pick = ResolveTarget(botAI, *st, valithria);
    memo.picks[bot->GetGUID()] = pick;
    return pick;
}

Unit* GetVdHiddenSuppresser(PlayerbotAI* botAI)
{
    Unit* pick = GetVdTarget(botAI);
    Player* bot = botAI->GetBot();
    if (!pick || pick->GetEntry() != NPC_SUPPRESSER || IsTankPlayer(bot) ||
        botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get() == pick)
        return nullptr;

    return bot->IsWithinLOSInMap(pick) ? nullptr : pick;
}

bool GetVdRangedStand(PlayerbotAI* botAI, Position& spot)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    if (!st || !WaitsAtDoor(bot))
        return false;

    int8 const side = SideOf(*st, bot->GetGUID());
    bool walk = false;
    if (side && !Dreaming(bot) && !Chased(*st, bot) && WaveDue(bot) && !SuppresserOnHalf(*st, bot, side))
    {
        spot = DoorStand(*st, bot, valithria, side);
        if (bot->GetExactDist2d(spot) > DOOR_STAND_SLACK && !SpotInHazard(*st, bot, spot))
        {
            Unit* pick = GetVdTarget(botAI);
            walk = !pick || (spot.GetExactDist2d(pick) <= botAI->GetRange("spell") - DOOR_STAND_REACH_PAD &&
                             SeesFrom(bot, spot, pick));
        }
    }

    NoteDerived(bot, "vd.stand", walk ? "door" : "none");
    return walk;
}

bool IsVdSplashHeld(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || IsTankPlayer(bot))
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    for (Creature* zombie : Resolve(bot, st->zombies))
    {
        if (zombie->GetVictim() == bot || zombie->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            continue;

        if (zombie->GetExactDist2d(bot) < SPLASH_GUARD || (target && zombie->GetExactDist2d(target) < SPLASH_GUARD))
            return true;
    }

    return false;
}
}
