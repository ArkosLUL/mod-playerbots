/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronAreaTaunt.h"

#include <algorithm>
#include <list>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SharedDefines.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ThreatManager.h"
#include "Timer.h"
#include "YoggSaronArmy.h"
#include "YoggSaronArmyTurn.h"
#include "YoggSaronBeacon.h"
#include "YoggSaronCommon.h"
#include "YoggSaronPile.h"
#include "YoggSaronRoar.h"
#include "YoggSaronShoutTurn.h"
#include "YoggSaronState.h"
#include "YoggSaronTankSaves.h"

namespace UldYoggSaron
{
namespace
{
using YoggSaronShoutTurn::Moment;
using YoggSaronShoutTurn::Pile;
using YoggSaronShoutTurn::Step;

constexpr char const* HAND_OF_PROTECTION = "hand of protection";
constexpr uint32 HAND_OF_PROTECTION_RANKS[] = {1022, 5599, 10278};
constexpr uint32 SPELL_CHALLENGING_SHOUT = 1161;
constexpr uint32 SPELL_CHALLENGING_ROAR = 5209;
constexpr uint32 SPELL_FORBEARANCE = 25771;
constexpr uint32 SPELL_DRUID_ENRAGE = 5229;
constexpr uint32 SCAN_MS = 250;
constexpr uint32 COVER_GIVE_UP_MS = 4000;
constexpr uint32 COVER_EXPECTED_MS = 2000;
constexpr uint32 PASSED_MS = 5000;
constexpr float LOOSE_REACH_YD = 20.0f;
constexpr float STAGE_FAR_YD = 15.0f;

bool OnPlatform(Player* player)
{
    return player && player->IsAlive() && YoggSaronRoomOf(player) == YOGG_SARON_ROOM_ARENA;
}

unsigned ProtectedMs(Player* player)
{
    int32 left = 0;
    for (uint32 const rank : HAND_OF_PROTECTION_RANKS)
        if (Aura const* aura = player->GetAura(rank))
            left = std::max(left, aura->GetDuration());

    return static_cast<unsigned>(left);
}

unsigned RunningMs(YoggSaronEncounterState::AreaTaunt const& area, Player* holder, uint32 now)
{
    uint32 const passed = getMSTimeDiff(area.shoutMs, now);
    return OnPlatform(holder) && passed < YoggSaronShoutTurn::RUN_MS ? YoggSaronShoutTurn::RUN_MS - passed : 0;
}

unsigned WeightOf(Unit* guardian)
{
    uint32 const entry = guardian->GetEntry();
    if (!guardian->IsAlive() || (entry != NPC_IMMORTAL_GUARDIAN && entry != NPC_MARKED_IMMORTAL_GUARDIAN) ||
        guardian->HasAura(SPELL_WEAKENED))
        return 0;

    return static_cast<unsigned>(YoggSaronPile::Weight(static_cast<int>(guardian->GetAuraCount(SPELL_EMPOWERED))));
}

uint32 ShoutSpellId(Player* member)
{
    switch (member->getClass())
    {
        case CLASS_WARRIOR:
            return SPELL_CHALLENGING_SHOUT;
        case CLASS_DRUID:
            return SPELL_CHALLENGING_ROAR;
        default:
            return 0;
    }
}

bool CanPayShout(Player* member)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(ShoutSpellId(member));
    return info && (member->getClass() != CLASS_DRUID || YoggSaronInBearForm(member)) &&
           info->CalcPowerCost(member, info->GetSchoolMask()) <= static_cast<int32>(member->GetPower(POWER_RAGE));
}

bool CanShout(Player* member)
{
    if (!IsYoggSaronBot(member) || PlayerbotAI::IsTank(member) || PlayerbotAI::IsHeal(member))
        return false;

    uint32 const spellId = ShoutSpellId(member);
    if (!spellId || !member->HasSpell(spellId) || member->GetSpellHistory()->HasCooldown(spellId) ||
        YoggSaronHelpless(member) || YoggSaronBeaconBusy(member))
        return false;

    if (member->HasAura(SPELL_FORBEARANCE) && !ProtectedMs(member))
        return false;

    if (member->getClass() != CLASS_DRUID || CanPayShout(member))
        return true;

    return YoggSaronBearReady(member) && member->HasSpell(SPELL_DRUID_ENRAGE) &&
           !member->GetSpellHistory()->HasCooldown(SPELL_DRUID_ENRAGE);
}

bool CanProtect(Player* member, Player* taunter)
{
    if (!IsYoggSaronBot(member) || member == taunter || member->getClass() != CLASS_PALADIN || YoggSaronHelpless(member))
        return false;

    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    uint32 const spellId =
        memberAI ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", HAND_OF_PROTECTION)->Get() : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;

    return info && member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId) &&
           info->CalcPowerCost(member, info->GetSchoolMask()) <= static_cast<int32>(member->GetPower(POWER_MANA));
}

bool InProtectReach(Player* paladin, Player* taunter)
{
    return paladin->IsWithinDistInMap(taunter, ULDUAR_YOGG_SARON_HAND_OF_PROTECTION_RANGE) &&
           paladin->IsWithinLOSInMap(taunter);
}

bool StageFar(Player* member)
{
    return member->GetExactDist2d(ULDUAR_YOGG_SARON_AREA_TAUNT_SPOT) > STAGE_FAR_YD;
}

// the bot's cast check refuses bear form and Enrage under Hand of Protection, a druid needs both first
bool ReadyForCover(Player* taunter)
{
    return !StageFar(taunter) && CanPayShout(taunter);
}

Player* PickTaunter(std::vector<Player*> const& members, YoggSaronEncounterState::AreaTaunt const& area)
{
    auto const rank = [&area](Player* member)
    {
        return std::make_tuple(StageFar(member), area.taunter != member->GetGUID(),
                               member->getClass() != CLASS_WARRIOR, PlayerbotAI::IsRanged(member),
                               member->GetGUID());
    };

    Player* pick = nullptr;
    for (Player* member : members)
        if (member->GetGUID() != area.holder && CanShout(member) && (!pick || rank(member) < rank(pick)))
            pick = member;

    return pick;
}

Player* PickProtector(std::vector<Player*> const& members, Player* taunter, YoggSaronEncounterState const& state,
                      uint32 now)
{
    auto const passed = [&state, now](Player* member)
    {
        auto const it = state.areaCoverPassed.find(member->GetGUID());
        return it != state.areaCoverPassed.end() && getMSTimeDiff(it->second, now) < PASSED_MS;
    };

    auto const rank = [&state, taunter](Player* member)
    {
        return std::make_tuple(!InProtectReach(member, taunter), PlayerbotAI::IsTank(member),
                               state.areaTaunt.protector != member->GetGUID(), YoggSaronBeaconBusy(member),
                               PlayerbotAI::IsHeal(member), member->GetGUID());
    };

    Player* pick = nullptr;
    for (Player* member : members)
        if (CanProtect(member, taunter) && !passed(member) && (!pick || rank(member) < rank(pick)))
            pick = member;

    return pick;
}

struct Piles
{
    std::unordered_map<ObjectGuid, unsigned> onTank;
    unsigned loose = 0;
};

Piles ReadPiles(std::vector<Player*> const& members, YoggSaronEncounterState const& state)
{
    Piles piles;
    for (Player* member : members)
    {
        for (Unit* attacker : member->getAttackers())
        {
            if (attacker->GetVictim() != member || state.beaconDrags.count(attacker->GetGUID()))
                continue;

            unsigned const weight = WeightOf(attacker);
            if (!weight)
                continue;

            Player* owner = PlayerbotAI::IsTank(member)     ? member
                            : YoggSaronAreaTaunted(attacker) ? YoggSaronAreaTauntOwner(attacker)
                                                             : nullptr;
            if (owner)
                piles.onTank[owner->GetGUID()] += weight;
            else if (attacker->GetExactDist2d(ULDUAR_YOGG_SARON_AREA_TAUNT_SPOT) <= LOOSE_REACH_YD)
                piles.loose += weight;
        }
    }

    return piles;
}

void Judge(Moment& moment, Pile const& pile)
{
    moment.soon = moment.soon || YoggSaronShoutTurn::Soon(pile);
    moment.deadly = moment.deadly || YoggSaronShoutTurn::Deadly(pile);
}

void NoteDuty(Player* taunter, Player* protector, Step step)
{
    if (!RaidObs::Active())
        return;

    RaidObs::NoteDerived(taunter, "yogg.areaduty",
                         std::string(YoggSaronShoutTurn::NameOf(step)) + " " +
                             (protector ? RaidObs::DescribeAssignment(protector->GetGUID()) : "nobody"));
}

void EndRun(Player* holder)
{
    if (!holder)
        return;

    if (IsYoggSaronBot(holder))
        for (uint32 const rank : HAND_OF_PROTECTION_RANKS)
            holder->RemoveAurasDueToSpell(rank);

    if (RaidObs::Active())
        RaidObs::Note(holder, "yogg.areataunt", "end");

    NoteDuty(holder, nullptr, Step::None);
}

YoggSaronEncounterState const* StateWithRun(Player* player)
{
    YoggSaronEncounterState const* state = player ? YoggSaronStateOf(player) : nullptr;
    if (!state || !state->areaTaunt.holder)
        return nullptr;

    return RunningMs(state->areaTaunt, ObjectAccessor::GetPlayer(*player, state->areaTaunt.holder), getMSTime())
               ? state
               : nullptr;
}
}

void YoggSaronTickAreaTaunt(YoggSaronEncounterState& state, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    uint32 const now = getMSTime();
    if (!group || !OnPlatform(bot) || (state.areaScanMs && getMSTimeDiff(state.areaScanMs, now) < SCAN_MS))
        return;

    state.areaScanMs = now;
    YoggSaronEncounterState::AreaTaunt& area = state.areaTaunt;
    if (YoggSaronBeforePhase3(botAI))
    {
        area = YoggSaronEncounterState::AreaTaunt();
        state.areaCoverPassed.clear();
        state.army = YoggSaronEncounterState::Army();
    }

    if (!YoggSaronInPhase3(botAI))
        return;

    Moment moment;
    if (area.holder)
    {
        Player* holder = ObjectAccessor::GetPlayer(*bot, area.holder);
        moment.runningMs = RunningMs(area, holder, now);
        if (!moment.runningMs)
        {
            EndRun(holder);
            area.holder.Clear();
            area.shoutMs = 0;
        }
    }

    std::vector<Player*> members;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        if (Player* member = ref->GetSource(); OnPlatform(member) && member->GetMap() == bot->GetMap())
            members.push_back(member);

    Piles const piles = ReadPiles(members, state);
    Creature* yogg = YoggSaronNearestCreature(botAI, NPC_YOGG_SARON);
    bool const underLine = yogg && yogg->IsAlive() && yogg->GetHealthPct() < ULDUAR_YOGG_SARON_SAVE_LINE_PCT;
    for (Player* member : members)
        if (auto const pile = piles.onTank.find(member->GetGUID()); pile != piles.onTank.end())
            Judge(moment, {member->GetHealthPct(), pile->second, YoggSaronTankCoverMs(member), underLine});

    Judge(moment, {0.0f, piles.loose, 0, underLine});

    Player* const before = area.taunter ? ObjectAccessor::GetPlayer(*bot, area.taunter) : nullptr;
    if (area.step == Step::Cover && before && !ProtectedMs(before) &&
        getMSTimeDiff(area.coverMs, now) >= COVER_GIVE_UP_MS)
    {
        state.areaCoverPassed[area.protector] = now;
        area.coverMs = now;
    }

    Player* const taunter = moment.soon || moment.runningMs || (before && ProtectedMs(before))
                                ? PickTaunter(members, area)
                                : nullptr;
    moment.protectedMs = taunter ? ProtectedMs(taunter) : 0;
    Player* const protector =
        taunter && !moment.protectedMs ? PickProtector(members, taunter, state, now) : nullptr;

    Step step = taunter && (protector || moment.protectedMs) ? StepOf(moment) : Step::None;
    if (step >= Step::Cover &&
        (state.markWindow || (!moment.protectedMs && (YoggSaronRoarCasting(botAI) || StageFar(taunter) ||
                                                      !InProtectReach(protector, taunter)))))
        step = Step::Stage;

    if (step == Step::Cover)
    {
        bool const begins = area.step != Step::Cover;
        if (begins)
            YoggSaronCancelAbilityLock(taunter);

        if (begins || !ReadyForCover(taunter))
            area.coverMs = now;
    }

    if (before && before != taunter)
        NoteDuty(before, nullptr, Step::None);

    area.taunter = taunter ? taunter->GetGUID() : ObjectGuid::Empty;
    if (!moment.protectedMs)
        area.protector = protector ? protector->GetGUID() : ObjectGuid::Empty;

    area.step = step;
    if (taunter)
        NoteDuty(taunter, protector ? protector : ObjectAccessor::GetPlayer(*bot, area.protector), step);

    YoggSaronArmyTurn::Moment army;
    army.yoggPct = yogg && yogg->IsAlive() ? yogg->GetHealthPct() : 100.0f;
    army.deadly = moment.deadly;
    army.areaTaunt = step >= Step::Cover || moment.runningMs;
    army.markWindow = state.markWindow;
    YoggSaronElectArmy(state, members, army);
}

bool YoggSaronAreaTauntRunning(PlayerbotAI* botAI) { return StateWithRun(botAI->GetBot()) != nullptr; }

bool YoggSaronAreaTaunted(Unit* guardian)
{
    YoggSaronEncounterState const* state = guardian ? YoggSaronStateOf(guardian) : nullptr;
    if (!state || !state->areaTaunt.holder)
        return false;

    ObjectGuid const holder = state->areaTaunt.holder;
    return guardian->HasAura(SPELL_CHALLENGING_SHOUT, holder) || guardian->HasAura(SPELL_CHALLENGING_ROAR, holder);
}

bool YoggSaronAreaTauntHolder(Player* player)
{
    YoggSaronEncounterState const* state = StateWithRun(player);
    return state && state->areaTaunt.holder == player->GetGUID();
}

uint32 YoggSaronAreaTauntedCount(Player* holder)
{
    std::list<Creature*> guardians;
    holder->GetCreatureListWithEntryInGrid(guardians, {NPC_IMMORTAL_GUARDIAN, NPC_MARKED_IMMORTAL_GUARDIAN},
                                           LOOSE_REACH_YD);
    return static_cast<uint32>(std::count_if(guardians.begin(), guardians.end(), YoggSaronAreaTaunted));
}

Player* YoggSaronAreaTauntOwner(Unit* guardian)
{
    Player* owner = nullptr;
    float most = 0.0f;
    for (ThreatReference const* ref : guardian->GetThreatMgr().GetUnsortedThreatList())
    {
        Player* player = ref->GetVictim() ? ref->GetVictim()->ToPlayer() : nullptr;
        if (!OnPlatform(player) || !PlayerbotAI::IsTank(player) || (owner && ref->GetThreat() <= most))
            continue;

        owner = player;
        most = ref->GetThreat();
    }

    return owner;
}

bool YoggSaronTankLeavesAreaTaunt(Player* bot, Unit* target)
{
    return target && target->IsAlive() && PlayerbotAI::IsTank(bot) && !YoggSaronBeaconDragging(bot) &&
           YoggSaronAreaTaunted(target);
}

bool YoggSaronAreaTauntStarting(Player* tank)
{
    YoggSaronEncounterState const* state = YoggSaronStateOf(tank);
    if (!state || state->areaTaunt.step < Step::Cover)
        return false;

    Player* taunter = ObjectAccessor::GetPlayer(*tank, state->areaTaunt.taunter);
    if (!taunter)
        return false;

    return ProtectedMs(taunter) || (ReadyForCover(taunter) &&
                                    getMSTimeDiff(state->areaTaunt.coverMs, getMSTime()) < COVER_EXPECTED_MS);
}

bool YoggSaronAreaTauntElected(Player* bot)
{
    YoggSaronEncounterState const* state = YoggSaronStateOf(bot);
    return state && state->areaTaunt.step != Step::None && state->areaTaunt.taunter == bot->GetGUID();
}

bool YoggSaronAreaTauntReserves(Player* paladin)
{
    YoggSaronEncounterState const* state = YoggSaronStateOf(paladin);
    return state && state->areaTaunt.step != Step::None && state->areaTaunt.protector == paladin->GetGUID();
}

bool YoggSaronAreaTauntFormHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_DRUID)
        return false;

    YoggSaronEncounterState const* state = YoggSaronStateOf(bot);
    return state && ((state->areaTaunt.step >= Step::Cover && state->areaTaunt.taunter == bot->GetGUID()) ||
                     YoggSaronAreaTauntHolder(bot));
}

bool YoggSaronAreaTauntStageOff(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return YoggSaronAreaTauntElected(bot) && botAI->CanMove() &&
           bot->GetExactDist2d(ULDUAR_YOGG_SARON_AREA_TAUNT_SPOT) > ULDUAR_YOGG_SARON_AREA_TAUNT_SPOT_RADIUS;
}

Player* YoggSaronAreaCoverTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    YoggSaronEncounterState const* state = bot->getClass() == CLASS_PALADIN ? YoggSaronStateOf(bot) : nullptr;
    if (!state || state->areaTaunt.step != Step::Cover || state->areaTaunt.protector != bot->GetGUID())
        return nullptr;

    Player* taunter = ObjectAccessor::GetPlayer(*bot, state->areaTaunt.taunter);
    if (!OnPlatform(taunter) || ProtectedMs(taunter) || !ReadyForCover(taunter) ||
        !botAI->CanCastSpell(HAND_OF_PROTECTION, taunter))
        return nullptr;

    return taunter;
}

char const* YoggSaronAreaShoutSpell(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    YoggSaronEncounterState const* state = YoggSaronStateOf(bot);
    if (!state || state->areaTaunt.step < Step::Cover || state->areaTaunt.taunter != bot->GetGUID())
        return nullptr;

    if (CanPayShout(bot))
    {
        if (state->areaTaunt.step != Step::Shout || ProtectedMs(bot) < YoggSaronShoutTurn::RUN_MS ||
            YoggSaronHelpless(bot))
            return nullptr;

        // don't ask CanCastSpell here, players are immune to taunts so it always refuses the shout
        return bot->getClass() == CLASS_DRUID ? "challenging roar" : "challenging shout";
    }

    if (bot->getClass() != CLASS_DRUID)
        return nullptr;

    std::vector<char const*> const spells = YoggSaronInBearForm(bot)
                                                ? std::vector<char const*>{"enrage"}
                                                : std::vector<char const*>{"dire bear form", "bear form"};
    for (char const* spell : spells)
        if (botAI->CanCastSpell(spell, bot))
            return spell;

    return nullptr;
}

void YoggSaronEndAreaTauntBefore(Player* taunter)
{
    YoggSaronEncounterState const* state = YoggSaronStateOf(taunter);
    if (state && state->areaTaunt.holder)
        EndRun(ObjectAccessor::GetPlayer(*taunter, state->areaTaunt.holder));
}
}
