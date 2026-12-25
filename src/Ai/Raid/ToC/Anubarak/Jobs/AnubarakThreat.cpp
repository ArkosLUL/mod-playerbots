/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakThreat.h"

#include <algorithm>
#include <unordered_map>
#include <utility>
#include <vector>

#include "AnubarakBurrowers.h"
#include "Creature.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidRedirectThreat.h"
#include "Timer.h"
#include "ToCData.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr uint32 ANUBARAK_REDIRECT_PULL_MS = 10000;
constexpr float ANUBARAK_TRICKS_RANGE = 20.0f;

struct Redirect
{
    Player* tank = nullptr;
    Unit* dump = nullptr;
};

bool OverThreatCap(Player* bot, Unit* foe, bool& capped, float cap, float release)
{
    Unit* tank = foe->GetVictim();
    return tank && tank != bot && IsAnubarakTankPlayer(tank->ToPlayer()) &&
           LatchThreatCap(bot, foe, tank, capped, cap, release);
}

bool OverBurrowerCap(Player* bot, Unit* burrower, std::map<ObjectGuid, bool> AnubarakMine::* caps, float cap,
                     float release)
{
    if (!IsToCDpsBot(bot) || !IsNpc(burrower, ToCNpcs::NPC_NERUBIAN_BURROWER))
        return false;

    AnubarakMine* mine = StateOf(bot) ? Mine(bot) : nullptr;
    return mine && OverThreatCap(bot, burrower, (mine->*caps)[burrower->GetGUID()], cap, release);
}

bool AreaCapped(Player* bot, Unit* burrower)
{
    return PlayerbotAI::IsMelee(bot) && OverBurrowerCap(bot, burrower, &AnubarakMine::burrowerAreaCaps,
                                                        ANUBARAK_MELEE_AREA_CAP, ANUBARAK_MELEE_AREA_RELEASE);
}

template <class Capped>
bool AnyUpBurrower(Player* bot, Capped const& capped)
{
    AnubarakState const* state = StateOf(bot);
    AliveCreatures const burrowers = state ? UpBurrowers(bot, *state) : AliveCreatures();
    return std::any_of(burrowers.begin(), burrowers.end(), capped);
}

RedirectRoster const& Redirectors(Player* bot)
{
    thread_local ToCGroupMemo<RedirectRoster> redirectMemo;
    return redirectMemo.Get(bot,
                            [bot](RedirectRoster& found)
                            {
                                for (Player* member : BotsOf(bot))
                                {
                                    if (member->getClass() == CLASS_HUNTER)
                                        found.hunters.push_back(member->GetGUID());
                                    else if (member->getClass() == CLASS_ROGUE && found.firstRogue.IsEmpty())
                                        found.firstRogue = member->GetGUID();
                                }
                            });
}

std::vector<Redirect> LooseBurrowers(Player* bot, AnubarakState const& state)
{
    std::vector<Redirect> loose;
    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    for (Creature* burrower : UpBurrowers(bot, state))
    {
        int8 const side = SideIn(owners, burrower);
        Player* tank = side >= 0 ? UsableSideTank(bot, state, side) : nullptr;
        if (tank && AiOf(tank) && burrower->GetVictim() != tank)
            loose.push_back({tank, burrower});
    }

    std::sort(loose.begin(), loose.end(),
              [](Redirect const& a, Redirect const& b) { return a.dump->GetGUID() < b.dump->GetGUID(); });
    return loose;
}

Redirect GetAnubarakRedirect(Player* bot)
{
    uint8 const cls = bot->getClass();
    AnubarakState const* state = cls == CLASS_HUNTER || cls == CLASS_ROGUE ? StateOf(bot) : nullptr;
    if (!state || !bot->IsAlive() || bot->HasAura(SPELL_MARK))
        return {};

    RedirectRoster const& roster = Redirectors(bot);
    ObjectGuid const firstHunter = roster.hunters.empty() ? ObjectGuid::Empty : roster.hunters.front();
    bool const pull = getMSTimeDiff(state->pullMs, getMSTime()) < ANUBARAK_REDIRECT_PULL_MS;
    if (pull && (bot->GetGUID() == firstHunter || bot->GetGUID() == roster.firstRogue))
    {
        Player* tank = LivingPlayer(bot, state->mainTank);
        return tank && tank != bot ? Redirect{tank, GetAnubarak(bot)} : Redirect();
    }

    std::vector<Redirect> const loose = LooseBurrowers(bot, *state);
    if (cls == CLASS_ROGUE)
    {
        Unit* current = CurrentTargetOf(bot);
        for (Redirect const& redirect : loose)
            if (redirect.dump == current && bot->IsWithinDistInMap(redirect.tank, ANUBARAK_TRICKS_RANGE))
                return redirect;

        return {};
    }

    size_t index = 0;
    for (ObjectGuid const& hunter : roster.hunters)
    {
        if (hunter == bot->GetGUID())
            break;

        if (!(pull && hunter == firstHunter))
            ++index;
    }

    return index < loose.size() ? loose[index] : Redirect();
}
}

bool LatchThreatCap(Player* bot, Unit* foe, Unit* victim, bool& capped, float cap, float release)
{
    float const own = foe->GetThreatMgr().GetThreat(bot);
    float const held = foe->GetThreatMgr().GetThreat(victim);
    capped = capped ? own >= release * held : own > 0.0f && own >= cap * held;
    return capped;
}

void UpdateThreatCap(Player* bot, AnubarakState* state)
{
    if (!IsToCDpsBot(bot) || !IsAnubarakSurfaced(state->phaseValue))
        return;

    ThreatCapLatch& latch = state->mine[bot->GetGUID()].threatCap;
    if (!latch.memo.Begin(getMSTime()))
        return;

    Creature* boss = GetAnubarak(bot);
    latch.value = boss && OverThreatCap(bot, boss, latch.capped, ANUBARAK_THREAT_CAP, ANUBARAK_THREAT_RELEASE);
}

bool AnubarakThreatCapped(Player* bot)
{
    AnubarakState const* state = IsToCDpsBot(bot) ? StateOf(bot) : nullptr;
    AnubarakMine const* mine = state && IsAnubarakSurfaced(state->phaseValue) ? MineOf(bot) : nullptr;
    return mine && mine->threatCap.value;
}

bool AnubarakBurrowerThreatCapped(Player* bot, Unit* burrower)
{
    return OverBurrowerCap(bot, burrower, &AnubarakMine::burrowerCaps, ANUBARAK_THREAT_CAP, ANUBARAK_THREAT_RELEASE);
}

bool AnubarakBurrowerThreatCappedNear(Player* bot, Position const& at, float range)
{
    return AnyUpBurrower(
        bot, [&](Creature* burrower)
        { return Dist2d(burrower->GetPosition(), at) <= range && AnubarakBurrowerThreatCapped(bot, burrower); });
}

bool AnubarakBurrowerAreaCappedNear(Player* bot, Position const& at, float range)
{
    return AnyUpBurrower(bot,
                         [&](Creature* burrower)
                         {
                             return Dist2d(burrower->GetPosition(), at) <= range + burrower->GetCombatReach() &&
                                    AreaCapped(bot, burrower);
                         });
}

char const* GetAnubarakCleaveBuffToDrop(Player* bot)
{
    if (!IsToCDpsBot(bot) || !PlayerbotAI::IsMelee(bot) || !AnubarakEngaged(bot))
        return nullptr;

    for (char const* buff : {"blade flurry", "sweeping strikes"})
        if (AiOf(bot)->HasAura(buff, bot) &&
            AnubarakBurrowerAreaCappedNear(bot, bot->GetPosition(), NOMINAL_MELEE_RANGE + bot->GetCombatReach()))
            return buff;

    return nullptr;
}

bool DropAnubarakCleaveBuff(Player* bot)
{
    char const* buff = GetAnubarakCleaveBuffToDrop(bot);
    if (buff)
        AiOf(bot)->RemoveAura(buff);

    return buff != nullptr;
}

bool AnubarakRedirectDue(Player* bot)
{
    Redirect const redirect = AnubarakEngaged(bot) ? GetAnubarakRedirect(bot) : Redirect();
    if (!redirect.tank)
        return false;

    if (bot->getClass() == CLASS_ROGUE)
        return AiOf(bot)->CanCastSpell("tricks of the trade", redirect.tank);

    return AiOf(bot)->CanCastSpell("misdirection", redirect.tank) ||
           (redirect.dump && bot->HasAura(SPELL_MISDIRECTION_PROC));
}

Player* AnubarakRedirectTank(Player* bot) { return GetAnubarakRedirect(bot).tank; }

Unit* AnubarakRedirectDump(Player* bot) { return GetAnubarakRedirect(bot).dump; }
}
