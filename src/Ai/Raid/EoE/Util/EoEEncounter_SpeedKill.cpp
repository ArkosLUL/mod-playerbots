/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "EoEEncounter_SpeedKill.h"
#include "EoESpeedKillState.h"

#include "CharmInfo.h"
#include "EncounterHelpers.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "PlayerbotTextMgr.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDifficulty.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "StringFormat.h"
#include "Timer.h"
#include "TinkerUtils.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace EoESpeedKill
{
namespace
{
struct NoticeState
{
    bool seen = false;
    uint8 answer = 0;
    uint32 since = 0;
    bool told = false;
    uint8 toldAnswer = 0;
    bool banishRefused = false;
};

RaidInstanceState<State> speedKillStates;
RaidInstanceState<NoticeState> speedKillNotices;

uint8 MissingRaid(std::size_t knights, std::size_t warlocks)
{
    uint8 missing = knights ? 0 : MISSING_KNIGHT;
    if (warlocks + 1 == SPEED_KILL_MIN_WARLOCKS)
        missing |= MISSING_ONE_WARLOCK;
    else if (warlocks < SPEED_KILL_MIN_WARLOCKS)
        missing |= MISSING_TWO_WARLOCKS;
    return missing;
}

std::string MissingKeys(uint8 missing)
{
    std::string keys;
    auto const add = [&keys, missing](uint8 bit, char const* key)
    {
        if (missing & bit)
            keys += (keys.empty() ? "" : ",") + std::string(key);
    };
    add(MISSING_KNIGHT, "knight");
    add(MISSING_ONE_WARLOCK, "one-warlock");
    add(MISSING_TWO_WARLOCKS, "two-warlocks");
    add(MISSING_BANISH, "banish");
    return keys;
}

bool IsSpeedKillKnight(Player* member)
{
    return member->IsClass(CLASS_DEATH_KNIGHT) && member->HasSpell(SPELL_DEATH_GRIP) &&
           !PlayerbotAI::IsMainTank(member);
}

bool IsSpeedKillWarlock(Player* member) { return member->IsClass(CLASS_WARLOCK) && BanishSpell(member); }

void UpdateRoster(Player* bot, State& state, uint32 now)
{
    if (state.rosterAt && getMSTimeDiff(state.rosterAt, now) < SPEED_KILL_ROSTER_MS)
        return;

    state.rosterAt = now;
    state.knights.clear();
    state.warlocks.clear();
    state.helpers.clear();

    Group* group = bot->GetGroup();
    std::vector<ObjectGuid> tankKnights;
    for (GroupReference* ref = group ? group->GetFirstMember() : nullptr; ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || !member->IsInMap(bot) || !GET_PLAYERBOT_AI(member))
            continue;

        if (IsSpeedKillKnight(member))
            (PlayerbotAI::IsTank(member) ? tankKnights : state.knights).push_back(member->GetGUID());
        else if (IsSpeedKillWarlock(member))
            state.warlocks.push_back(member->GetGUID());
        else if (member->IsClass(CLASS_MAGE) ||
                 (member->IsClass(CLASS_PALADIN) && !PlayerbotAI::IsTank(member)))
            state.helpers.push_back(member->GetGUID());
    }

    if (state.knights.empty())
        state.knights = tankKnights;
}

void FallBack(Player* bot, State& state, uint8 missing, uint32 now)
{
    Unit* boss = GetMalygos(bot);
    state.fellBack = true;
    state.missing = missing;
    state.orders.clear();
    Note(bot, "malygos.sk.back",
         Acore::StringFormat("why={} at={} hp={:.2f}", MissingKeys(missing),
                             state.landedAt ? getMSTimeDiff(state.landedAt, now) : 0,
                             boss ? boss->GetHealthPct() : 0.0f));
}

bool HasRaid(Player* bot, State& state, uint32 now)
{
    if (state.releasedAt)
        return true;

    uint8 missing = MissingRaid(state.knights.size(), state.warlocks.size());
    if (!missing)
        state.shortSince = 0;
    else
    {
        if (!state.shortSince)
            state.shortSince = now;
        if (!state.landedAt)
            return false;
        if (getMSTimeDiff(state.shortSince, now) < SPEED_KILL_SHORTAGE_MS)
            return true;
    }

    if (state.banishRefused)
        missing |= MISSING_BANISH;

    if (missing)
        FallBack(bot, state, missing, now);
    return !missing;
}

void PickScionShooters(Player* bot, State& state)
{
    bool second = false;
    Group* group = bot->GetGroup();
    for (GroupReference* ref = group ? group->GetFirstMember() : nullptr; ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || !member->IsInMap(bot) || !PlayerbotAI::IsRangedDps(member))
            continue;

        if (second)
            state.scionFirst.push_back(member->GetGUID());
        second = !second;
    }
}

void UpdateClock(Player* bot, State& state, Unit* boss, uint32 now)
{
    bool const pacified = boss->HasUnitFlag(UNIT_FLAG_PACIFIED);
    bool const untouchable = boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    float const health = boss->GetHealthPct();

    if (!state.landedAt)
    {
        if (!pacified && !untouchable)
        {
            state.landedAt = now;
            state.nextVortexAt = now + MALYGOS_FIRST_VORTEX_MS;
        }
        return;
    }

    if (untouchable)
    {
        state.over = true;
        if (state.burnAt)
        {
            state.addsAt = now;
            PickScionShooters(bot, state);
        }
        Note(bot, "malygos.sk.adds",
             Acore::StringFormat("hp={:.2f} health={} pools={} released={}", health, boss->GetHealth(),
                                 CountPools(bot, state.burnAt ? state.burnSpot : GetPlaces(bot).pool, 0),
                                 state.releasedAt ? 1 : 0));
        return;
    }

    if (state.vortex && !pacified)
    {
        state.vortex = false;
        ++state.landings;
        state.nextVortexAt = now + MALYGOS_VORTEX_INTERVAL_MS;
    }
    else if (!state.vortex && !state.halfAt && pacified && health >= MALYGOS_PHASE_2_HEALTH_PCT)
    {
        state.vortex = true;
        state.nextVortexAt = now;
        state.waitedVortex = state.holdAt && getMSTimeDiff(state.holdAt, now) >= SPEED_KILL_WAITED_VORTEX_MS;
    }

    if (!state.holdAt && health <= SPEED_KILL_STOP_HEALTH_PCT)
        state.holdAt = now;
    if (state.holdAt && health <= SPEED_KILL_TANK_STOP_HEALTH_PCT)
        state.tankHeld = true;

    if (!state.halfAt && !state.vortex && health < MALYGOS_PHASE_2_HEALTH_PCT)
    {
        state.halfAt = now;
        Note(bot, "malygos.sk.half",
             Acore::StringFormat("hp={:.2f} pools={} burning={}", health,
                                 CountPools(bot, state.burnAt ? state.burnSpot : GetPlaces(bot).pool, 0),
                                 state.burnAt ? 1 : 0));
    }
}

char const* StepName(State const& state)
{
    if (!state.landedAt)
        return "landing";
    if (state.halfAt && state.burnAt)
        return "hover";
    if (state.burnAt)
        return "burn";
    if (state.releasedAt)
        return "release";
    if (state.vortex)
        return "vortex";
    return state.holdAt ? "hold" : "collect";
}

void Refresh(Player* bot, State& state, uint32 now)
{
    Unit* boss = GetMalygos(bot);
    if (!boss || !boss->IsInCombat())
    {
        if (state.engaged)
        {
            state = State();
            state.refreshedAt = now;
        }
        return;
    }

    state.engaged = true;
    state.runs = false;
    if (state.over || state.fellBack)
        return;

    UpdateClock(bot, state, boss, now);
    if (state.over)
        return;

    UpdateRoster(bot, state, now);
    if (!HasRaid(bot, state, now))
        return;

    state.runs = true;
    if (state.landedAt)
        PlanSparks(bot, state, boss, now);

    char const* step = StepName(state);
    if (state.step != step)
    {
        state.step = step;
        Note(bot, "malygos.sk.step", Acore::StringFormat("{} hp={:.2f}", step, boss->GetHealthPct()));
    }
}

bool SpeedKillChosen(Player* bot)
{
    return sPlayerbotAIConfig.MalygosSpeedKill && bot->GetMapId() == EOE_MAP_ID && bot->GetInstanceId() &&
           IsRaid25Man(bot);
}

State* RunningState(Player* bot) { return MalygosSpeedKillRuns(bot) ? &StateOf(bot) : nullptr; }

State* BurnedState(Player* bot)
{
    if (!SpeedKillChosen(bot) || MalygosSpeedKillRuns(bot))
        return nullptr;

    State* state = FindState(bot);
    return state && state->addsAt ? state : nullptr;
}

State* AddsState(Player* bot)
{
    State* state = BurnedState(bot);
    return state && getMSTimeDiff(state->addsAt, getMSTime()) < SPEED_KILL_ADDS_OPEN_MS ? state : nullptr;
}

bool IsAddInReach(Player* bot, std::vector<Unit*> const& adds, float reach)
{
    return std::any_of(adds.begin(), adds.end(),
                       [bot, reach](Unit* add) { return bot->IsWithinCombatRange(add, reach); });
}

Unit* NearestOf(Player* bot, std::vector<Unit*> const& adds)
{
    auto const nearest = std::min_element(adds.begin(), adds.end(), [bot](Unit* a, Unit* b)
    {
        return bot->GetExactDist(a) < bot->GetExactDist(b);
    });
    return nearest == adds.end() ? nullptr : *nearest;
}

MalygosAddsHold FollowAdds(Player* bot, bool following)
{
    std::vector<Unit*> lords;
    std::vector<Unit*> scions;
    GetEoECreatures(bot, NPC_NEXUS_LORD, lords);
    GetEoECreatures(bot, NPC_SCION_OF_ETERNITY, scions);

    float const reach = sPlayerbotAIConfig.SpellDistance - (following ? SPEED_KILL_ADDS_REACH_MARGIN : 0.0f);
    Unit* add = scions.empty() ? NearestOf(bot, lords) : NearestOf(bot, scions);
    if (!add || IsAddInReach(bot, scions, reach) || IsAddInReach(bot, lords, reach))
        return {MalygosAddsStep::Stand};

    float const dx = add->GetPositionX() - MALYGOS_CENTER_POSITION.first;
    float const dy = add->GetPositionY() - MALYGOS_CENTER_POSITION.second;
    float const share = SPEED_KILL_ADDS_RING / std::max(SPEED_KILL_ADDS_RING, std::hypot(dx, dy));
    return {MalygosAddsStep::Follow, MALYGOS_CENTER_POSITION.first + dx * share,
            MALYGOS_CENTER_POSITION.second + dy * share};
}

bool IsSpared(State const& state, SparkTrack const& track)
{
    return track.held || !(state.releasedAt || track.doomed || track.stray);
}

std::vector<MalygosBurstCooldown> ClassCooldowns(uint8 cls)
{
    switch (cls)
    {
        case CLASS_WARRIOR:
            return {{"death wish"}, {"recklessness"}};
        case CLASS_PALADIN:
            return {{"avenging wrath"}};
        case CLASS_HUNTER:
            return {{"rapid fire"}, {"bestial wrath", true}, {"kill command", true}, {"readiness"}};
        case CLASS_ROGUE:
            return {{"blade flurry"}, {"adrenaline rush"}, {"cold blood"}};
        case CLASS_PRIEST:
            return {{"power infusion"}};
        case CLASS_DEATH_KNIGHT:
            return {{"hysteria"}, {"unbreakable armor"}, {"empower rune weapon"}, {"dancing rune weapon", true},
                    {"summon gargoyle", true}};
        case CLASS_SHAMAN:
            return {{"elemental mastery"}};
        case CLASS_MAGE:
            // Presence of Mind first, it can't be cast while Arcane Power is up
            return {{"presence of mind"}, {"arcane power"}, {"icy veins"}, {"combustion"}, {"mirror image", true}};
        case CLASS_WARLOCK:
            return {{"metamorphosis"}};
        case CLASS_DRUID:
            return {{"berserk"}, {"starfall", true}};
        default:
            return {};
    }
}

std::vector<std::vector<MalygosBurstCooldown>> BuildCooldowns()
{
    std::vector<std::vector<MalygosBurstCooldown>> table;
    for (uint8 cls = CLASS_NONE; cls < MAX_CLASSES; ++cls)
    {
        std::vector<MalygosBurstCooldown> cooldowns = ClassCooldowns(cls);
        cooldowns.insert(cooldowns.end(), {{"berserking"}, {"blood fury"}, {"use trinket"}, {"use tinker"},
                                           {"offensive potion"}});
        table.push_back(cooldowns);
    }
    return table;
}

uint32 OnUseCooldownMs(Player* bot, ItemTemplate const* proto)
{
    uint32 longest = 0;
    for (uint8 i = 0; i < MAX_ITEM_PROTO_SPELLS; ++i)
    {
        auto const& spell = proto->Spells[i];
        if (spell.SpellId <= 0 || spell.SpellTrigger != ITEM_SPELLTRIGGER_ON_USE)
            continue;

        int32 ms = std::max(spell.SpellCooldown, spell.SpellCategoryCooldown);
        if (ms < 0)
            ms = EncounterHelpers::SpellCooldownMs(bot, static_cast<uint32>(spell.SpellId));
        longest = std::max(longest, static_cast<uint32>(std::max(0, ms)));
    }
    return longest;
}

uint32 CooldownMs(PlayerbotAI* botAI, std::string const& action)
{
    constexpr uint32 NEVER_SHORT = std::numeric_limits<uint32>::max();
    Player* bot = botAI->GetBot();
    if (action == "offensive potion")
        return NEVER_SHORT;

    if (action == "use trinket")
    {
        uint32 longest = 0;
        for (uint8 const slot : {EQUIPMENT_SLOT_TRINKET1, EQUIPMENT_SLOT_TRINKET2})
        {
            if (Item* item = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                longest = std::max(longest, OnUseCooldownMs(bot, item->GetTemplate()));
        }
        return longest;
    }

    if (action == "use tinker")
    {
        uint32 longest = 0;
        for (uint8 const slot : {EQUIPMENT_SLOT_HANDS, EQUIPMENT_SLOT_WAIST, EQUIPMENT_SLOT_FEET, EQUIPMENT_SLOT_HEAD,
                                 EQUIPMENT_SLOT_BACK})
        {
            Item* item = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
            if (uint32 const spellId = item ? ai::tinker::GetUsableTinkerSpell(item) : 0)
                longest = std::max(longest, ai::tinker::GetTinkerCooldownMs(spellId));
        }
        return longest;
    }

    uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", action)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info)
        return 0;
    return info->IsCooldownStartedOnEvent()
               ? NEVER_SHORT
               : static_cast<uint32>(std::max(0, EncounterHelpers::SpellCooldownMs(bot, spellId)));
}

uint8 MissingOnRoster(Player* bot)
{
    std::size_t knights = 0;
    std::size_t warlocks = 0;
    Group* group = bot->GetGroup();
    for (GroupReference* ref = group ? group->GetFirstMember() : nullptr; ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !GET_PLAYERBOT_AI(member))
            continue;

        bool const here = member->IsInMap(bot);
        if (here ? IsSpeedKillKnight(member)
                 : member->IsClass(CLASS_DEATH_KNIGHT) && !PlayerbotAI::IsMainTank(member))
            ++knights;
        else if (here ? IsSpeedKillWarlock(member) : member->IsClass(CLASS_WARLOCK))
            ++warlocks;
    }
    return MissingRaid(knights, warlocks);
}

bool StunsSparks(uint32 spellId)
{
    uint32 const first = sSpellMgr->GetFirstSpellInChain(spellId);
    return first == SPELL_FELGUARD_INTERCEPT_RANK_1 || first == SPELL_GHOUL_GNAW || first == SPELL_HUNTER_PET_CHARGE ||
           first == SPELL_HUNTER_PET_SWOOP;
}

void AllowPetStuns(Player* bot, bool allow)
{
    if (IsSelfBot(bot))
        return;

    bool found = false;
    for (Unit* controlled : bot->m_Controlled)
    {
        CharmInfo* charmInfo = controlled->GetCharmInfo();
        if (Pet* pet = controlled->ToPet())
        {
            for (auto const& [spellId, spell] : pet->m_spells)
            {
                SpellInfo const* info =
                    spell.state != PETSPELL_REMOVED && StunsSparks(spellId) ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
                if (!info)
                    continue;

                pet->ToggleAutocast(info, allow);
                if (charmInfo)
                    charmInfo->SetSpellAutocast(info, allow);
                found = true;
            }
        }
        else if (charmInfo && controlled->HasUnitTypeMask(UNIT_MASK_CONTROLLABLE_GUARDIAN))
        {
            for (uint8 i = 0; i < MAX_SPELL_CHARM; ++i)
            {
                uint32 const spellId = charmInfo->GetCharmSpell(i)->GetAction();
                SpellInfo const* info = StunsSparks(spellId) ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
                if (!info)
                    continue;

                charmInfo->ToggleCreatureAutocast(info, allow);
                charmInfo->SetSpellAutocast(info, allow);
                found = true;
            }
        }
    }

    if (found)
        RaidObs::NoteDerived(bot, "malygos.sk.pets", allow ? "free" : "held");
}

std::string Text(char const* key, char const* text, std::map<std::string, std::string> const& values = {})
{
    return PlayerbotTextMgr::instance().GetBotTextOrDefault(key, text, values);
}

std::string DescribeMissing(uint8 missing)
{
    std::string list;
    auto const add = [&list, missing](uint8 bit, char const* key, char const* text)
    {
        if (missing & bit)
            list += (list.empty() ? "" : ", ") + Text(key, text);
    };
    add(MISSING_KNIGHT, "eoe_speed_kill_need_knight", "a living Death Knight bot that isn't the main tank");
    add(MISSING_ONE_WARLOCK, "eoe_speed_kill_need_warlock", "one more living Warlock bot");
    add(MISSING_TWO_WARLOCKS, "eoe_speed_kill_need_warlocks", "two living Warlock bots");
    add(MISSING_BANISH, "eoe_speed_kill_need_banish", "a server where Banish works on Power Sparks");
    return list;
}

void TellRealPlayers(PlayerbotAI* botAI, uint32 now)
{
    Player* bot = botAI->GetBot();
    if (!EncounterHelpers::IsMechanicTrackerBot(bot, EOE_MAP_ID) || !GetMalygos(bot))
        return;

    State const& state = StateOf(bot);
    if (state.engaged && !state.fellBack)
        return;

    NoticeState& notice = speedKillNotices.For(bot->GetInstanceId());
    if (state.engaged && (state.missing & MISSING_BANISH))
        notice.banishRefused = true;
    uint8 const answer = state.engaged ? state.missing
                                       : MissingOnRoster(bot) | (notice.banishRefused ? MISSING_BANISH : 0);
    if (!notice.seen || notice.answer != answer)
    {
        notice.seen = true;
        notice.answer = answer;
        notice.since = now;
    }

    if (notice.told ? notice.toldAnswer == answer : !answer)
        return;
    if (!state.engaged && getMSTimeDiff(notice.since, now) < SPEED_KILL_NOTICE_STABLE_MS)
        return;
    if (botAI->GetRealPlayersInGroup().empty())
        return;

    std::string message;
    if (!answer)
        message = Text("eoe_speed_kill_ready", "Malygos speed kill: we have everyone we need now, so we'll do it.");
    else if (state.engaged)
        message = Text("eoe_speed_kill_fallback",
                       "Malygos speed kill is off for this pull, we play the normal Phase 1. Missing: %missing.",
                       {{"%missing", DescribeMissing(answer)}});
    else
        message = Text("eoe_speed_kill_missing",
                       "Malygos speed kill is on, but we can't do it and will play the normal Phase 1. "
                       "Missing: %missing.",
                       {{"%missing", DescribeMissing(answer)}});

    if (!botAI->SayToRaid(message))
        return;

    notice.told = true;
    notice.toldAnswer = answer;
    Note(bot, "malygos.sk.told", answer ? MissingKeys(answer) : "ready");
}
}

State& StateOf(Player* bot) { return speedKillStates.For(bot->GetInstanceId()); }

State* FindState(Player* bot) { return speedKillStates.Find(bot->GetInstanceId()); }

Places GetPlaces(Player* bot)
{
    std::pair<float, float> const& tank = GetMalygosP1Layout(bot).tank;
    float const landing = std::atan2(tank.second - MALYGOS_CENTER_POSITION.second,
                                     tank.first - MALYGOS_CENTER_POSITION.first);

    Places places;
    places.bearing = landing + static_cast<float>(M_PI + M_PI_4);
    places.tank = MalygosP1Spot(places.bearing, SPEED_KILL_TANK_OFFSET);
    places.pool = MalygosP1Spot(places.bearing, SPEED_KILL_POOL_OFFSET);
    places.knight = MalygosP1Spot(places.bearing, SPEED_KILL_KNIGHT_OFFSET);
    places.healer = MalygosP1Spot(places.bearing, SPEED_KILL_HEALER_OFFSET);
    places.hunter = MalygosP1Spot(places.bearing, SPEED_KILL_HUNTER_OFFSET);
    places.flank = MalygosP1Spot(places.bearing, 0.0f, SPEED_KILL_FLANK_LATERAL);
    return places;
}

int32 Until(uint32 at, uint32 now) { return static_cast<int32>(at - now); }

bool IsListed(std::vector<ObjectGuid> const& guids, Player* bot)
{
    return std::find(guids.begin(), guids.end(), bot->GetGUID()) != guids.end();
}

Player* ActingMember(Player* bot, ObjectGuid const& guid)
{
    Player* member = guid.IsEmpty() ? nullptr : ObjectAccessor::GetPlayer(*bot, guid);
    return member && member->IsAlive() && !member->GetVehicle() && !IsMalygosBreathCarrier(member) ? member : nullptr;
}

void NoteSpentCooldowns(Player* bot)
{
    Group* group = RaidObs::Active() ? bot->GetGroup() : nullptr;
    for (GroupReference* ref = group ? group->GetFirstMember() : nullptr; ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        PlayerbotAI* memberAI = member && member->IsAlive() && member->IsInMap(bot) ? GET_PLAYERBOT_AI(member) : nullptr;
        if (!memberAI || !IsRaidDpsBot(member))
            continue;

        for (MalygosBurstCooldown const& cooldown : MalygosBurstCooldowns(member))
        {
            uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", cooldown.name)->Get();
            uint32 const leftMs = spellId ? member->GetSpellHistory()->GetRemainingCooldown(spellId) : 0;
            if (leftMs > SPEED_KILL_BURN_MAX_MS)
                Note(member, "malygos.sk.spent", Acore::StringFormat("left={} cd={}", leftMs, cooldown.name));
        }
    }
}

void Note(Player* bot, char const* key, std::string const& text)
{
    if (RaidObs::Active())
        RaidObs::Note(bot, key, text);
}
}

using namespace EoESpeedKill;

bool MalygosSpeedKillRuns(Player* bot)
{
    if (!SpeedKillChosen(bot))
        return false;

    State& state = StateOf(bot);
    uint32 const now = getMSTime();
    if (!state.refreshedAt || getMSTimeDiff(state.refreshedAt, now) >= SPEED_KILL_PLAN_MS)
    {
        state.refreshedAt = now;
        Refresh(bot, state, now);
    }
    return state.runs;
}

bool MalygosSpeedKillReleased(Player* bot)
{
    State const* state = RunningState(bot);
    return state && state->releasedAt;
}

bool MalygosSpeedKillOpens(Player* bot)
{
    State const* state = RunningState(bot);
    return state && state->landedAt && getMSTimeDiff(state->landedAt, getMSTime()) < SPEED_KILL_OPENING_MS;
}

bool IsLeftBanishedByMalygosSpeedKill(Unit* spark)
{
    return sPlayerbotAIConfig.MalygosSpeedKill && IsHeldByBanish(spark);
}

bool MalygosSpeedKillHoldsPetStuns(Player* bot)
{
    State const* state = RunningState(bot);
    return state && !state->burnAt && !IsSelfBot(bot);
}

bool MalygosSpeedKillNoticeOpen(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return SpeedKillChosen(bot) &&
           bot->GetExactDist2d(MALYGOS_CENTER_POSITION.first, MALYGOS_CENTER_POSITION.second) <=
               SPEED_KILL_NOTICE_RADIUS;
}

void TickMalygosSpeedKill(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!SpeedKillChosen(bot))
        return;

    uint32 const now = getMSTime();
    State* state = RunningState(bot);
    TellRealPlayers(botAI, now);
    AllowPetStuns(bot, !MalygosSpeedKillHoldsPetStuns(bot));
    if (!state)
        return;

    KeepPulsing(botAI, *state, now);

    Unit* boss = GetMalygos(bot);
    if (MalygosSpeedKillHoldsFire(bot))
    {
        for (Unit* controlled : bot->m_Controlled)
        {
            if (controlled->GetVictim() == boss)
            {
                EncounterHelpers::CallBackPets(bot);
                break;
            }
        }
    }
    else if (state->burnAt && boss && PlayerbotAI::IsDps(bot) && bot->GetGuardianPet())
        EncounterHelpers::CommandPetAttack(botAI, boss);
}

void EndMalygosSpeedKill(Player* bot)
{
    if (!bot->GetInstanceId())
        return;

    if (State* state = FindState(bot))
        *state = State();
    if (SpeedKillChosen(bot))
        AllowPetStuns(bot, true);
}

MalygosP1Hold ResolveMalygosSpeedKillHold(PlayerbotAI* botAI, bool intro)
{
    Player* bot = botAI->GetBot();
    State const& state = StateOf(bot);
    Places const places = GetPlaces(bot);
    MalygosAggro const& aggro = GetMalygosAggro(botAI);
    Unit* boss = GetMalygos(bot);
    bool const burning = state.burnAt != 0;

    MalygosP1Hold hold;
    auto const place = [&hold](Spot const& spot, MalygosP1Job job, float tolerance)
    {
        hold.x = spot.first;
        hold.y = spot.second;
        hold.job = job;
        hold.tolerance = tolerance;
    };

    Spot pool = burning ? state.burnSpot : places.pool;
    auto const order = state.orders.find(bot->GetGUID());
    bool const forward = order != state.orders.end() && order->second.forward;
    if (aggro.mainTank)
        place(places.tank, MalygosP1Job::Tank, SPEED_KILL_TANK_TOLERANCE);
    else if (!intro && IsMalygosBreathCarrier(bot))
        place(places.flank, MalygosP1Job::Breath, MALYGOS_FLANK_TOLERANCE);
    else if (!intro && aggro.victim && !burning)
        place(places.flank, MalygosP1Job::Aggro, MALYGOS_FLANK_TOLERANCE);
    else if (IsListed(state.knights, bot) && !burning)
        place(forward ? order->second.stand : places.knight, forward ? MalygosP1Job::Forward : MalygosP1Job::Grip,
              SPEED_KILL_KNIGHT_TOLERANCE);
    else if (PlayerbotAI::IsTank(bot) && !IsListed(state.knights, bot))
        place(places.flank, MalygosP1Job::Flank, MALYGOS_FLANK_TOLERANCE);
    else if (PlayerbotAI::IsHeal(bot))
        place(places.healer, MalygosP1Job::Stack, SPEED_KILL_HEALER_TOLERANCE);
    else if (!state.halfAt && bot->IsClass(CLASS_HUNTER) && PlayerbotAI::IsRangedDps(bot))
        place(places.hunter, MalygosP1Job::Hunter, SPEED_KILL_HEALER_TOLERANCE);
    else if (forward)
        place(order->second.stand, MalygosP1Job::Forward, SPEED_KILL_KNIGHT_TOLERANCE);
    else
    {
        float const bossDist = boss ? boss->GetExactDist2d(pool.first, pool.second) : 0.0f;
        bool const swings = !intro && !PlayerbotAI::IsRanged(bot) && (burning ? !state.halfAt : !state.holdAt);
        if (swings && bossDist > SPEED_KILL_MELEE_DISTANCE)
        {
            float const furthest = burning ? SPEED_KILL_MELEE_BURN_SLIDE : SPEED_KILL_MELEE_SLIDE;
            float const slide = std::min(bossDist - SPEED_KILL_MELEE_DISTANCE, furthest) / bossDist;
            pool.first += (boss->GetPositionX() - pool.first) * slide;
            pool.second += (boss->GetPositionY() - pool.second) * slide;
        }
        place(pool, MalygosP1Job::Pool, SPEED_KILL_POOL_TOLERANCE);
    }
    return hold;
}

bool MalygosSpeedKillBurned(Player* bot) { return BurnedState(bot) != nullptr; }

MalygosAddsHold ResolveMalygosSpeedKillAddsHold(Player* bot, bool following)
{
    State const* state = AddsState(bot);
    if (!state)
        return {};

    if (PlayerbotAI::IsHeal(bot))
    {
        if (IsSafelySheltered(bot) || AnyOpenBubble(bot))
            return {};

        Spot const healer = GetPlaces(bot).healer;
        RaidObs::NoteDerived(bot, "malygos.sk.out", "healer");
        return {MalygosAddsStep::Hold, healer.first, healer.second};
    }

    if (!PlayerbotAI::IsRangedDps(bot))
        return {};

    if (!MalygosSpeedKillStaysUnsheltered(bot) && AnyOpenBubble(bot))
    {
        RaidObs::NoteDerived(bot, "malygos.sk.out", "low");
        return {};
    }

    float const away = bot->GetExactDist2d(state->burnSpot.first, state->burnSpot.second);
    uint32 const walkMs = away > SPEED_KILL_ADDS_TOLERANCE
                              ? static_cast<uint32>(away / SPEED_KILL_RUN_SPEED * IN_MILLISECONDS)
                              : 0;
    MalygosAddsHold hold{MalygosAddsStep::Hold, state->burnSpot.first, state->burnSpot.second};
    bool const pools = CountPools(bot, state->burnSpot, walkMs + SPEED_KILL_ADDS_POOL_LEFT_MS) != 0;
    if (!pools)
        hold = FollowAdds(bot, following);

    RaidObs::NoteDerived(bot, "malygos.sk.out",
                         pools ? "pools" : hold.step == MalygosAddsStep::Follow ? "follow" : "stand");
    return hold;
}

bool MalygosSpeedKillStaysUnsheltered(Player* bot)
{
    State* state = AddsState(bot);
    if (!state || bot->GetVehicle() || !PlayerbotAI::IsRangedDps(bot))
        return false;

    float const limit = state->sheltered.count(bot->GetGUID()) ? SPEED_KILL_UNSHELTER_HEALTH_PCT
                                                               : SPEED_KILL_SHELTER_HEALTH_PCT;
    if (bot->GetHealthPct() < limit)
    {
        state->sheltered.insert(bot->GetGUID());
        return false;
    }

    state->sheltered.erase(bot->GetGUID());
    return true;
}

bool MalygosSpeedKillAllowsBubble(Player* bot, Unit* bubble)
{
    State const* state = PlayerbotAI::IsHeal(bot) ? AddsState(bot) : nullptr;
    return !state ||
           bubble->GetExactDist2d(state->burnSpot.first, state->burnSpot.second) <= SPEED_KILL_HEALER_BUBBLE_REACH;
}

bool MalygosSpeedKillTakesScionFirst(Player* bot)
{
    State const* state = AddsState(bot);
    return state && IsListed(state->scionFirst, bot);
}

bool MalygosSpeedKillFinishes(Player* bot)
{
    State* state = BurnedState(bot);
    Unit* boss = state ? GetMalygos(bot) : nullptr;
    if (!boss)
        return false;

    if (!state->finishes)
    {
        if (boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
            return false;
        state->finishes = boss->GetHealthPct() <= SPEED_KILL_FINISH_HEALTH_PCT;
    }
    return *state->finishes;
}

bool MalygosSpeedKillStandsStill(Player* bot)
{
    State const* state = RunningState(bot);
    if (!state)
        return false;

    auto const order = state->orders.find(bot->GetGUID());
    if (order == state->orders.end() || order->second.job != Job::Banish ||
        Until(order->second.at, getMSTime()) > static_cast<int32>(SPEED_KILL_STAND_LEAD_MS))
        return false;

    Unit* spark = ObjectAccessor::GetUnit(*bot, order->second.spark);
    return spark && EncounterHelpers::IsInSpellReach(bot, spark, BanishSpell(bot));
}

bool IsMalygosSpeedKillSparkSpared(Player* bot, Unit* spark)
{
    State const* state = RunningState(bot);
    if (!state || !spark)
        return false;

    auto const found = state->sparks.find(spark->GetGUID());
    if (found == state->sparks.end())
        return !state->releasedAt && spark->GetEntry() == NPC_POWER_SPARK;

    return IsSpared(*state, found->second);
}

Unit* GetMalygosSpeedKillSpark(PlayerbotAI* botAI, Unit* currentTarget)
{
    Player* bot = botAI->GetBot();
    State const* state = RunningState(bot);
    if (!state || (state->burnAt && (state->halfAt || getMSTimeDiff(state->burnAt, getMSTime()) <
                                                           SPEED_KILL_BURN_LONG_MS)))
        return nullptr;

    bool const ranged = PlayerbotAI::IsRanged(bot);
    std::vector<Unit*> sparks;
    for (auto const& [guid, track] : state->sparks)
    {
        bool const open = !track.dead && !track.gone && !IsSpared(*state, track);
        Unit* spark = open ? ObjectAccessor::GetUnit(*bot, guid) : nullptr;
        if (!spark || !IsLivePowerSpark(spark))
            continue;

        bool const inReach =
            ranged ? bot->IsWithinCombatRange(spark, sPlayerbotAIConfig.SpellDistance)
                   : bot->IsWithinMeleeRange(spark, currentTarget == spark ? POWER_SPARK_MELEE_STICKY : 0.0f);
        if (!inReach)
            continue;
        if (spark == currentTarget)
            return spark;
        sparks.push_back(spark);
    }

    return sparks.empty() ? nullptr : sparks[bot->GetGUID().GetCounter() % sparks.size()];
}

bool MalygosSpeedKillHoldsFire(Player* bot)
{
    State const* state = RunningState(bot);
    return state && state->holdAt && !state->burnAt && (state->tankHeld || !PlayerbotAI::IsMainTank(bot));
}

bool MalygosSpeedKillShieldsSparks(Player* bot)
{
    State const* state = RunningState(bot);
    if (!state || state->releasedAt)
        return false;

    return std::any_of(state->sparks.begin(), state->sparks.end(), [](auto const& entry)
    {
        SparkTrack const& track = entry.second;
        return !track.dead && !track.gone && !track.held && !track.doomed && !track.stray &&
               track.spotDist <= SPEED_KILL_SPLASH_REACH;
    });
}

bool IsNearMalygosSpeedKillPool(Player* bot, Unit* unit, float reach)
{
    Spot const pool = GetPlaces(bot).pool;
    return unit && unit->GetExactDist2d(pool.first, pool.second) <= reach;
}

bool MalygosSpeedKillKeepsForDuty(Player* bot, SpellInfo const* info)
{
    State const* state = info ? RunningState(bot) : nullptr;
    if (!state)
        return false;

    auto const found = state->orders.find(bot->GetGUID());
    bool const ordered = found != state->orders.end();
    int32 const left = ordered ? std::max(0, Until(found->second.at, getMSTime())) : 0;
    uint32 const busyMs = std::max(info->CalcCastTime(bot), info->StartRecoveryTime);
    if (ordered && busyMs && left < static_cast<int32>(busyMs + SPEED_KILL_CAST_MARGIN_MS))
        return true;

    if (!bot->IsClass(CLASS_DEATH_KNIGHT) || info->PowerType != POWER_RUNE || !info->RuneCostID)
        return false;

    bool const collects = state->landedAt && !state->releasedAt && IsListed(state->knights, bot);
    if (!collects && (!ordered || left >= static_cast<int32>(SPEED_KILL_RUNE_LEAD_MS)))
        return false;

    SpellRuneCostEntry const* cost = sSpellRuneCostStore.LookupEntry(info->RuneCostID);
    if (!cost || !cost->RuneCost[RUNE_FROST])
        return false;

    uint8 ready = 0;
    for (uint8 i = 0; i < MAX_RUNES; ++i)
    {
        RuneType const rune = bot->GetCurrentRune(i);
        if ((rune == RUNE_FROST || rune == RUNE_DEATH) && !bot->GetRuneCooldown(i))
            ++ready;
    }
    return ready <= cost->RuneCost[RUNE_FROST];
}

std::vector<MalygosBurstCooldown> const& MalygosBurstCooldowns(Player* bot)
{
    static std::vector<std::vector<MalygosBurstCooldown>> const table = BuildCooldowns();
    return table[bot->getClass()];
}

bool MalygosSpeedKillHoldsCooldown(PlayerbotAI* botAI, std::string const& action)
{
    Player* bot = botAI->GetBot();
    State const* state = RunningState(bot);
    if (!state || state->burnAt || (state->releasedAt && !PlayerbotAI::IsRanged(bot)))
        return false;

    if (state->landedAt && getMSTimeDiff(state->landedAt, getMSTime()) >= SPEED_KILL_SHORT_COOLDOWN_UNTIL_MS)
        return true;
    return CooldownMs(botAI, action) > SPEED_KILL_SHORT_COOLDOWN_MS;
}

bool MalygosSpeedKillBurstOpen(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    State const* state = RunningState(bot);
    if (!state || !state->releasedAt || !bot->IsAlive() || bot->GetVehicle() || !IsRaidDpsBot(bot))
        return false;

    return state->burnAt || !PlayerbotAI::IsRanged(bot);
}

char const* GetMalygosSpeedKillLust(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->IsClass(CLASS_SHAMAN) || !bot->IsAlive() || bot->GetVehicle() || bot->HasAura(SPELL_LUST_SATED) ||
        bot->HasAura(SPELL_LUST_EXHAUSTION) || !MalygosSpeedKillReleased(bot))
        return nullptr;

    for (char const* lust : {"heroism", "bloodlust"})
    {
        if (botAI->CanCastSpell(lust, bot))
            return lust;
    }
    return nullptr;
}
