/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaTargets.h"

#include <algorithm>
#include <string>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "ICCSeams.h"
#include "SindragosaState.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Spell.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr float TOMB_FLOOR_PCT_25 = 20.0f;
constexpr float TOMB_FLOOR_PCT_10 = 40.0f;
constexpr float TOMB_WEAR_MARGIN_PCT = 25.0f;
constexpr float AIR_TOMB_FLOOR_PCT_25 = 10.0f;
constexpr float AIR_TOMB_FLOOR_PCT_10 = 15.0f;
constexpr float AIR_TOMB_WEAR_MARGIN_PCT = 15.0f;
constexpr float KEPT_TOMB_MARGIN_PCT = 5.0f;
constexpr float TOMB_COVER_MARGIN_PCT = 20.0f;
constexpr float AIR_REACH = 30.0f;

float TombFloorPct(Map const* map, bool air)
{
    bool const big = map && map->Is25ManRaid();
    if (air)
        return big ? AIR_TOMB_FLOOR_PCT_25 : AIR_TOMB_FLOOR_PCT_10;

    return big ? TOMB_FLOOR_PCT_25 : TOMB_FLOOR_PCT_10;
}
}

float KeptTombFloorPct(Map const* map) { return TombFloorPct(map, true) + KEPT_TOMB_MARGIN_PCT; }

float HeldTombFloorPct(SgState const& st, Map const* map, TombInfo const& tomb)
{
    if (tomb.air)
        return st.keptTombs.count(tomb.guid) ? KeptTombFloorPct(map) : TombFloorPct(map, true);

    return TombFloorPct(map, false) + (st.tombCover.count(tomb.guid) ? TOMB_COVER_MARGIN_PCT : 0.0f);
}

namespace
{
float TombWearPct(SgState const& st, Map const* map, TombInfo const& tomb)
{
    return HeldTombFloorPct(st, map, tomb) + (tomb.air ? AIR_TOMB_WEAR_MARGIN_PCT : TOMB_WEAR_MARGIN_PCT);
}

bool TakesRearTomb(SgState const& st, Player* bot)
{
    return !st.rearTombs.empty() && IsRaidDpsBot(bot) && !PlayerbotAI::IsRanged(bot);
}

bool AirBreakable(SgState const& st, TombInfo const& tomb)
{
    if (st.blastHold || st.coverTombs.count(tomb.guid))
        return false;

    return tomb.asphyxiating || (tomb.air && !st.keptTombs.empty() && !st.keptTombs.count(tomb.guid));
}

bool TombHeld(SgState const& st, TombInfo const& tomb)
{
    if (tomb.skulled)
        return false;

    if (tomb.air)
        return st.phase == IccSindragosaPhaseId::Air && !st.released && !AirBreakable(st, tomb);

    return !tomb.danger && st.phase == IccSindragosaPhaseId::Last &&
           (tomb.guid == st.newestTomb || st.tombCover.count(tomb.guid));
}

bool IsSkullUnit(Unit* unit)
{
    return unit && (unit->GetEntry() == NPC_SG_SINDRAGOSA || unit->GetEntry() == NPC_SG_ICE_TOMB);
}

Unit* TombUnit(Player* bot, TombInfo const& tomb)
{
    Creature* unit = ObjectAccessor::GetCreature(*bot, tomb.guid);
    return unit && unit->IsAlive() && bot->IsValidAttackTarget(unit) ? unit : nullptr;
}

Unit* PickTomb(SgState const& st, Player* bot, bool (*wanted)(SgState const&, TombInfo const&), bool sight = false)
{
    std::vector<TombInfo const*> ranked;
    for (TombInfo const& tomb : st.tombs)
        if (wanted(st, tomb))
            ranked.push_back(&tomb);

    auto const key = [](TombInfo const* tomb)
    { return std::make_tuple(tomb->danger ? 0 : 1, tomb->tier, tomb->healthPct); };
    std::sort(ranked.begin(), ranked.end(), [&](TombInfo const* a, TombInfo const* b) { return key(a) < key(b); });
    for (TombInfo const* tomb : ranked)
        if (Unit* unit = TombUnit(bot, *tomb))
            if (!sight || bot->IsWithinLOSInMap(unit))
                return unit;

    return nullptr;
}

bool AnyTomb(SgState const&, TombInfo const&) { return true; }

bool Breakable(SgState const& st, TombInfo const& tomb)
{
    return tomb.danger || tomb.air || (tomb.guid != st.newestTomb && !st.tombCover.count(tomb.guid));
}

Unit* NewestToWear(SgState const& st, Player* bot)
{
    TombInfo const* tomb = st.phase == IccSindragosaPhaseId::Last ? FindTomb(st, st.newestTomb) : nullptr;
    if (!tomb || !TombHeld(st, *tomb) || tomb->healthPct <= HeldTombFloorPct(st, bot->GetMap(), *tomb))
        return nullptr;

    return TombUnit(bot, *tomb);
}

Unit* GroundTombPick(SgState const& st, Player* bot, bool hiding, std::string& rule)
{
    rule = "break";
    Unit* unit = PickTomb(st, bot, &Breakable);
    if (!unit)
    {
        rule = "tomb";
        unit = NewestToWear(st, bot);
    }

    return unit && (!hiding || bot->IsWithinLOSInMap(unit)) ? unit : nullptr;
}

bool WearsLastTomb(SgState const& st, SgBotState const* bs, Player* bot)
{
    return bs && st.phase == IccSindragosaPhaseId::Last && IsRaidDpsBot(bot) && !PlayerbotAI::IsRanged(bot) &&
           (bs->buffetTomb ? bs->buffetTomb == st.newestTomb : bs->chilled);
}

Unit* LastTombPick(SgState const& st, SgBotState const* bs, Player* bot)
{
    if (!WearsLastTomb(st, bs, bot))
        return nullptr;

    Unit* unit = NewestToWear(st, bot);
    return unit && (!bs->buffetTomb || bot->IsWithinLOSInMap(unit)) ? unit : nullptr;
}

Unit* RearTombPick(SgState const& st, Player* bot)
{
    if (!TakesRearTomb(st, bot))
        return nullptr;

    std::vector<TombInfo const*> ranked;
    for (TombInfo const& tomb : st.tombs)
        if (st.rearTombs.count(tomb.guid))
            ranked.push_back(&tomb);

    auto const key = [bot](TombInfo const* tomb)
    { return std::make_tuple(tomb->danger ? 0 : 1, tomb->tier, bot->GetExactDist2d(tomb->pos)); };
    std::sort(ranked.begin(), ranked.end(), [&](TombInfo const* a, TombInfo const* b) { return key(a) < key(b); });
    for (TombInfo const* tomb : ranked)
        if (Unit* unit = TombUnit(bot, *tomb))
            return unit;

    return nullptr;
}

Unit* AirTombPick(PlayerbotAI* botAI, SgState const& st, SgBotState const* bs, std::string& rule)
{
    Player* bot = botAI->GetBot();
    bool const ranged = IsRaidDpsBot(bot) && PlayerbotAI::IsRanged(bot);
    if (st.released)
    {
        rule = "release";
        return PickTomb(st, bot, &AnyTomb);
    }

    if (ranged)
        if (Unit* unit = PickTomb(st, bot, &AirBreakable, true))
        {
            rule = "break";
            return unit;
        }

    Map const* map = bot->GetMap();
    if (bs && bs->coverTomb)
        if (TombInfo const* tomb = FindTomb(st, bs->coverTomb))
            if (TombHeld(st, *tomb) && tomb->healthPct > HeldTombFloorPct(st, map, *tomb))
                if (Unit* unit = TombUnit(bot, *tomb))
                {
                    rule = "hide";
                    return unit;
                }

    if (!ranged)
        return nullptr;

    std::vector<TombInfo const*> held;
    for (TombInfo const& tomb : st.tombs)
        if (TombHeld(st, tomb) && tomb.healthPct > HeldTombFloorPct(st, map, tomb))
            held.push_back(&tomb);

    std::sort(held.begin(), held.end(),
              [](TombInfo const* a, TombInfo const* b) { return a->healthPct > b->healthPct; });
    rule = "tomb";
    for (TombInfo const* tomb : held)
        if (Unit* unit = TombUnit(bot, *tomb))
            return unit;

    return nullptr;
}

bool InAirReach(Player* bot, Creature* boss)
{
    return IsRaidDpsBot(bot) && PlayerbotAI::IsRanged(bot) && !boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE) &&
           bot->GetDistance(boss) <= AIR_REACH && bot->IsValidAttackTarget(boss) && bot->IsWithinLOSInMap(boss);
}

Unit* ResolveTarget(PlayerbotAI* botAI, SgState const& st, Creature* boss)
{
    Player* bot = botAI->GetBot();
    if (!IsTankPlayer(bot) && !IsRaidDpsBot(bot))
        return nullptr;

    SgBotState const* bs = BotOf(st, bot);
    if (IsTombed(bot) || (bs && bs->unchainedHeld))
    {
        NoteDerived(bot, "sg.target", IsTombed(bot) ? "tombed" : "held");
        return nullptr;
    }

    if (IsRaidOpenerHeld(botAI, ICC_OPENER, boss))
    {
        NoteDerived(bot, "sg.target", "opener");
        return nullptr;
    }

    bool const hiding = bs && bs->buffetTomb;
    bool const flank = OnFlank(st, bot);
    bool const braked = st.brake.count(bot->GetGUID()) != 0;
    bool const restrained = flank || braked || (bs && bs->chilled);
    if (!hiding)
        if (Unit* skull = GetRaidHumanSkull(botAI, &IsSkullUnit))
            if (!restrained || skull != boss)
            {
                if (RaidObs::Active())
                    NoteDerived(bot, "sg.target", Tag("skull", skull));

                return skull;
            }

    std::string rule;
    if (st.phase == IccSindragosaPhaseId::Air)
    {
        Unit* tomb = AirTombPick(botAI, st, bs, rule);
        if (!tomb && !restrained && InAirReach(bot, boss))
        {
            NoteDerived(bot, "sg.target", "flying");
            return boss;
        }

        if (RaidObs::Active())
            NoteDerived(bot, "sg.target", tomb ? Tag(rule.c_str(), tomb) : std::string("air"));

        return tomb;
    }

    if (IsRaidDpsBot(bot) && PlayerbotAI::IsRanged(bot))
        if (Unit* unit = GroundTombPick(st, bot, hiding, rule))
        {
            if (RaidObs::Active())
                NoteDerived(bot, "sg.target", Tag(rule.c_str(), unit));

            return unit;
        }

    if (Unit* unit = LastTombPick(st, bs, bot))
    {
        if (RaidObs::Active())
            NoteDerived(bot, "sg.target", Tag("wear", unit));

        return unit;
    }

    if (!hiding)
        if (Unit* unit = RearTombPick(st, bot))
        {
            if (RaidObs::Active())
                NoteDerived(bot, "sg.target", Tag("rear", unit));

            return unit;
        }

    if (hiding)
    {
        NoteDerived(bot, "sg.target", "hide");
        return nullptr;
    }

    if (restrained)
    {
        NoteDerived(bot, "sg.target", flank ? "flank" : braked ? "brake" : "chilled");
        return nullptr;
    }

    if (boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE) || !bot->IsValidAttackTarget(boss))
    {
        NoteDerived(bot, "sg.target", "none");
        return nullptr;
    }

    NoteDerived(bot, "sg.target", "boss");
    return boss;
}
}

Unit* GetSgTarget(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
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

    Unit* pick = ResolveTarget(botAI, *st, boss);
    memo.picks[bot->GetGUID()] = pick;
    return pick;
}

bool IsSgRearTombPick(SgState const& st, Player* bot)
{
    PlayerbotAI* botAI = TakesRearTomb(st, bot) ? GET_PLAYERBOT_AI(bot) : nullptr;
    Unit* pick = botAI ? GetSgTarget(botAI) : nullptr;
    return pick && st.rearTombs.count(pick->GetGUID());
}

bool IsSgLastTombPick(SgState const& st, Player* bot)
{
    PlayerbotAI* botAI = WearsLastTomb(st, BotOf(st, bot), bot) ? GET_PLAYERBOT_AI(bot) : nullptr;
    Unit* pick = botAI ? GetSgTarget(botAI) : nullptr;
    return pick && pick->GetGUID() == st.newestTomb;
}

bool IsSgTargetHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return (IsTankPlayer(bot) || IsRaidDpsBot(bot)) && IsSgLive(botAI) && !GetSgTarget(botAI);
}

bool IsSgRestrained(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    SgBotState const* bs = BotOf(*st, bot);
    return st->brake.count(bot->GetGUID()) || OnFlank(*st, bot) || (bs && bs->chilled);
}

uint8 GetSgHoldDue(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    SgBotState const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!bs || !bot->IsAlive())
        return 0;

    Unit* victim = bot->GetVictim();
    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    Spell* autoRepeat = bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);
    Unit* shot = autoRepeat ? autoRepeat->m_targets.GetUnitTarget() : nullptr;

    auto const offTomb = [](Unit* unit) { return unit && unit->GetEntry() != NPC_SG_ICE_TOMB; };
    uint8 due = 0;
    if (bs->buffetTomb && (offTomb(victim) || offTomb(target) || (autoRepeat && !shot) || offTomb(shot)))
        due |= SG_HOLD_ALL;

    bool const restrained = st->brake.count(bot->GetGUID()) || OnFlank(*st, bot) || bs->chilled;
    if (restrained && (victim == boss || target == boss || shot == boss))
        due |= SG_HOLD_HER;

    if (bs->unchainedHeld && bot->IsNonMeleeSpellCast(false, false, true))
        due |= SG_HOLD_CAST;

    Guardian* pet = bot->GetGuardianPet();
    auto const atFloor = [&](Unit* unit) { return IsSgHeldTombAtFloor(botAI, unit); };
    if (atFloor(victim) || atFloor(target) || atFloor(shot) || (pet && atFloor(pet->GetVictim())))
        due |= SG_HOLD_TOMB;

    return due;
}

bool IsSgHeldTombAtFloor(PlayerbotAI* botAI, Unit* unit)
{
    if (!unit || unit->GetEntry() != NPC_SG_ICE_TOMB)
        return false;

    SgState const* st = LiveStateOf(botAI);
    TombInfo const* tomb = st ? FindTomb(*st, unit->GetGUID()) : nullptr;
    return tomb && TombHeld(*st, *tomb) && unit->GetHealthPct() <= HeldTombFloorPct(*st, unit->GetMap(), *tomb);
}

bool IsSgBurstTomb(PlayerbotAI* botAI, Unit* unit)
{
    if (!unit || unit->GetEntry() != NPC_SG_ICE_TOMB)
        return false;

    SgState const* st = LiveStateOf(botAI);
    TombInfo const* tomb = st ? FindTomb(*st, unit->GetGUID()) : nullptr;
    return tomb && tomb->air &&
           (!TombHeld(*st, *tomb) || unit->GetHealthPct() > TombWearPct(*st, unit->GetMap(), *tomb));
}

bool IsSgOnHeldTomb(PlayerbotAI* botAI)
{
    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    if (!target || target->GetEntry() != NPC_SG_ICE_TOMB)
        return false;

    SgState const* st = LiveStateOf(botAI);
    TombInfo const* tomb = st ? FindTomb(*st, target->GetGUID()) : nullptr;
    return tomb && TombHeld(*st, *tomb);
}

void GetSgHeldTombs(PlayerbotAI* botAI, std::vector<SgHeldTomb>& out)
{
    out.clear();
    SgState const* st = LiveStateOf(botAI);
    if (!st)
        return;

    Map const* map = botAI->GetBot()->GetMap();
    for (TombInfo const& tomb : st->tombs)
        if (TombHeld(*st, tomb))
            out.push_back({tomb.guid, tomb.pos, HeldTombFloorPct(*st, map, tomb),
                           tomb.healthPct <= TombWearPct(*st, map, tomb)});
}

void CutFlooredTombCasts(SgState const& st, std::vector<Player*> const& members)
{
    if (st.tombs.empty())
        return;

    for (Player* member : members)
    {
        PlayerbotAI* ai = IsDutyBot(member) ? GET_PLAYERBOT_AI(member) : nullptr;
        if (!ai)
            continue;

        Spell* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (!spell || spell->getState() != SPELL_STATE_PREPARING)
            spell = member->GetCurrentSpell(CURRENT_CHANNELED_SPELL);

        ObjectGuid const targetGuid = spell ? spell->m_targets.GetUnitTargetGUID() : ObjectGuid::Empty;
        TombInfo const* tomb = targetGuid ? FindTomb(st, targetGuid) : nullptr;
        if (!tomb || !TombHeld(st, *tomb))
            continue;

        Creature* target = ObjectAccessor::GetCreature(*member, targetGuid);
        if (target && target->GetHealthPct() <= HeldTombFloorPct(st, target->GetMap(), *tomb))
            ai->RequestSpellInterrupt();
    }
}
}
