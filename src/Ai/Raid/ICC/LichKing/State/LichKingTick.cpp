/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingState.h"

#include <algorithm>
#include <list>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "LichKingClock.h"
#include "LichKingControl.h"
#include "LichKingDefile.h"
#include "LichKingDispels.h"
#include "LichKingFrostmourne.h"
#include "LichKingHealers.h"
#include "LichKingHelp.h"
#include "LichKingInfest.h"
#include "LichKingPlague.h"
#include "LichKingRound.h"
#include "LichKingSight.h"
#include "LichKingSpirits.h"
#include "LichKingStack.h"
#include "LichKingStands.h"
#include "LichKingStateWrite.h"
#include "LichKingTanks.h"
#include "LichKingTargets.h"
#include "LichKingValkyrs.h"
#include "LichKingVile.h"
#include "LichKingWalks.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float SCAN_RANGE = 140.0f;
constexpr uint32 SCAN_MS = 200;
constexpr uint32 DUTY_MS = 250;
constexpr float FLOOR_SNAP_Z = 838.0f;
constexpr float FM_FLOOR_SNAP_Z = 1046.0f;
constexpr float FLOOR_SNAP_RANGE = 44.0f;
constexpr float FM_FLOOR_SNAP_RANGE = 38.0f;
constexpr int32 EMPOWERED_BLOOD_FROM = 60;
constexpr int32 EMPOWERED_BLOOD_TO = 40;
constexpr float PLATFORM_SCAN = 150.0f;
constexpr float FM_SCAN = 90.0f;
constexpr float FM_ROOM = 40.0f;
constexpr float DEFILE_RADIUS_PER_SCALE = 10.0f;
constexpr float SIPHON_Z = 850.0f;
constexpr float SIPHON_RANGE = 20.0f;
constexpr float HEROIC_DROP_PCT = 50.0f;
constexpr float HELD_SLACK = 8.0f;
constexpr uint32 SPIRIT_SETTLE_MS = 3000;
constexpr uint32 SHAMBLING_SETTLE_MS = 3000;
constexpr float SHARD_PICK = 8.0f;

void Scan(LkState& st, Creature* boss, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    st.scanned = true;
    st.scanMs = now;
    std::unordered_set<ObjectGuid> wasEnraging;
    for (AddInfo const& add : st.adds)
        if (add.enraging)
            wasEnraging.insert(add.guid);

    st.adds.clear();
    st.spirits.clear();
    st.spheres.clear();
    std::vector<TrapInfo> const oldTraps = std::move(st.traps);
    st.traps.clear();

    auto const found = [&](uint32 entry)
    {
        std::list<Creature*> list;
        boss->GetCreatureListWithEntryInGrid(list, entry, SCAN_RANGE);
        std::vector<Creature*> units;
        for (Creature* unit : list)
            if (unit->IsAlive() && unit->GetExactDist2d(LK_CENTER) <= GATE_RANGE)
                units.push_back(unit);

        std::sort(units.begin(), units.end(), IccGuidLess());
        return units;
    };

    std::unordered_map<ObjectGuid, uint32> seen;
    std::unordered_set<ObjectGuid> held;
    std::unordered_map<ObjectGuid, uint32> tanked;
    for (uint32 const entry : {NPC_LK_DRUDGE_GHOUL, NPC_LK_SHAMBLING_HORROR})
        for (Creature* add : found(entry))
        {
            AddInfo info;
            info.guid = add->GetGUID();
            info.entry = entry;
            info.pos = add->GetPosition();
            info.healthPct = add->GetHealthPct();
            info.emerged = !add->HasReactState(REACT_PASSIVE);
            auto const known = st.addSeen.find(info.guid);
            info.seenMs = known != st.addSeen.end() ? known->second : now;
            seen[info.guid] = info.seenMs;
            if (known == st.addSeen.end() && entry == NPC_LK_SHAMBLING_HORROR)
            {
                ++st.shamblings;
                if (!info.emerged)
                    st.shamblingMs = now;
            }
            info.inCombat = add->IsInCombat();
            info.plagued = HasPlague(add);
            auto const firstTank = st.addTanked.find(info.guid);
            uint32 tankedMs = firstTank != st.addTanked.end() ? firstTank->second : 0;
            if (Unit* victim = add->GetVictim())
            {
                info.victim = victim->GetGUID();
                bool const onTank = IsLkTankPlayer(victim->ToPlayer());
                info.held = onTank && (add->IsWithinMeleeRange(victim) ||
                                       (st.heldAdds.count(info.guid) && add->GetExactDist2d(victim) <= HELD_SLACK));
                if (info.held)
                    held.insert(info.guid);

                if (onTank && !tankedMs)
                    tankedMs = now;
            }
            if (tankedMs)
            {
                tanked[info.guid] = tankedMs;
                info.settled = getMSTimeDiff(tankedMs, now) >= SHAMBLING_SETTLE_MS;
            }
            uint32 const enrage = sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SHAMBLING_ENRAGE, add);
            info.enraged = add->HasAura(enrage);
            if (Spell* cast = add->FindCurrentSpellBySpellId(enrage))
            {
                info.enraging = true;
                info.enrageLeftMs = cast->GetCastTimeRemaining();
                if (!wasEnraging.count(info.guid))
                    st.dutiesRan = false;
            }
            info.frenzied = add->HasAura(SPELL_LK_SHAMBLING_FRENZY);
            st.adds.push_back(info);
        }
    st.addSeen.swap(seen);
    st.heldAdds.swap(held);
    st.addTanked.swap(tanked);

    std::unordered_map<ObjectGuid, SpiritHold> holds;
    for (Creature* spirit : found(NPC_LK_RAGING_SPIRIT))
    {
        SpiritInfo info;
        info.guid = spirit->GetGUID();
        info.pos = spirit->GetPosition();
        info.healthPct = spirit->GetHealthPct();
        info.rooted = spirit->HasUnitState(UNIT_STATE_ROOT);
        info.passive = spirit->HasReactState(REACT_PASSIVE);
        info.inCombat = spirit->IsInCombat();
        if (Unit* victim = spirit->GetVictim())
        {
            info.victim = victim->GetGUID();
            auto const known = st.spiritHolds.find(info.guid);
            bool const same = known != st.spiritHolds.end() && known->second.tank == info.victim;
            if (IsLkTankPlayer(victim->ToPlayer()) &&
                (spirit->IsWithinMeleeRange(victim) || (same && spirit->GetExactDist2d(victim) <= HELD_SLACK)))
            {
                SpiritHold const hold{info.victim, same ? known->second.sinceMs : now};
                holds[info.guid] = hold;
                info.settled = getMSTimeDiff(hold.sinceMs, now) >= SPIRIT_SETTLE_MS;
            }
        }
        st.spirits.push_back(info);
    }
    st.spiritHolds.swap(holds);

    for (Creature* sphere : found(NPC_LK_ICE_SPHERE))
    {
        SphereInfo info;
        info.guid = sphere->GetGUID();
        info.pos = sphere->GetPosition();
        info.inCombat = sphere->IsInCombat();
        if (Unit* victim = sphere->GetVictim())
        {
            info.victim = victim->GetGUID();
            info.toVictim = sphere->GetExactDist2d(victim);
        }
        st.spheres.push_back(info);
    }

    for (Creature* trap : found(NPC_LK_SHADOW_TRAP))
    {
        auto const known = std::find_if(oldTraps.begin(), oldTraps.end(),
                                        [&](TrapInfo const& old) { return old.guid == trap->GetGUID(); });
        st.traps.push_back({trap->GetGUID(), trap->GetPosition(), known != oldTraps.end() ? known->seenMs : now});
    }
}

IccLichKingPhaseId RaidPhaseOf(Creature* boss, std::vector<Player*> const& members, bool pastThree, uint8 winters)
{
    bool harvested = false;
    for (Player* member : members)
        harvested = harvested || Harvested(member);

    return PhaseOf(boss, harvested, pastThree, winters);
}

void ApplyHeroicBuffs(LkState const& st, Player* bot, Creature* boss, std::vector<Player*> const& members)
{
    if (!sPlayerbotAIConfig.EnableICCBuffs || !st.heroic || !boss->IsInCombat())
        return;

    bool const empowered = boss->HealthBelowPct(EMPOWERED_BLOOD_FROM) && boss->HealthAbovePct(EMPOWERED_BLOOD_TO);
    for (Player* member : members)
    {
        IccApplyHeroicBuffToMember(bot, member, true, true, "lk.heroicbuff");
        if (empowered && !member->HasAura(SPELL_EMPOWERED_BLOOD))
        {
            member->AddAura(SPELL_EMPOWERED_BLOOD, member);
            IccNoteCheat(bot, "lk.empoweredblood", member);
        }
    }
}

void RefreshDuties(LkState& st, Player* bot, Creature* boss, uint32 now)
{
    if (st.dutiesRan && getMSTimeDiff(st.dutyMs, now) < DUTY_MS)
        return;

    st.dutiesRan = true;
    st.dutyMs = now;
    std::vector<Player*> const members = LkMembersOnMap(bot);
    Difficulty const difficulty = GetRaidMapDifficulty(bot);
    st.heroic = IsHeroic(bot);
    st.tenNormal = difficulty == RAID_DIFFICULTY_10MAN_NORMAL;
    IccLichKingPhaseId const was = st.phase;
    st.phase = RaidPhaseOf(boss, members, st.reachedThree, st.winters);
    if (was == IccLichKingPhaseId::Frostmourne && st.phase != IccLichKingPhaseId::Frostmourne)
        st.returnMs = now;
    st.reachedThree = st.reachedThree || st.phase == IccLichKingPhaseId::Three;
    if (st.phase == IccLichKingPhaseId::Winter1)
        st.winters |= WINTER_FIRST;
    else if (st.phase == IccLichKingPhaseId::Winter2)
        st.winters |= WINTER_FIRST | WINTER_SECOND;
    st.ringStandable = RingStandable(bot);

    UpdateQuake(st, boss, now);
    UpdateReaper(st, boss, members, now);
    UpdateRound(st, bot, boss, members, now);
    UpdatePace(st, boss->GetHealthPct(), now);
    UpdateInfest(st, boss, members, now);
    AssignInfestCover(st, members, now);
    AssignTanks(st, bot, members, boss);
    UpdateHelp(st, boss, now);
    AssignHealers(st, members);
    AssignSpirits(st, bot);
    AssignTaunts(st, bot, boss, now);
    AssignPickup(st, bot, boss, now);
    AssignReaperExternal(st, bot, members, boss);
    AssignCures(st, members);
    AssignAddHunters(st, boss, members);
    AssignTranquilize(st, members);
    AssignStuns(st, bot, members, now);
    AssignSilence(st, members);
    AssignWinterSlots(st, members);
    ApplyHeroicBuffs(st, bot, boss, members);
}

void NoteBot(LkState const& st, LkBotState const& bs, Player* bot)
{
    if (!RaidObs::Active())
        return;

    NoteDerived(bot, "lk.stand", st.quake ? "quake" : bs.stand != StandKind::None ? bs.standNote : "none");
    if (st.heroic)
    {
        std::string trap = "none";
        if (bs.trap)
            trap = Tag(bs.trapStep ? "step" : "dodge", bs.trapGuid);
        else if (bs.reach)
            trap = Tag(bs.reachValid ? "reach" : "hold", bs.reachTrap);

        NoteDerived(bot, "lk.trap", trap);
    }

    NoteDerived(bot, "lk.plague", PlagueNote(bs));
    if (IsRaidDpsBot(bot) && PlayerbotAI::IsMelee(bot))
        NoteDerived(bot, "lk.boundary",
                    !bs.boundary        ? std::string("none")
                    : bs.boundaryBlind ? std::string("sight")
                    : bs.boundaryFront ? std::string("front")
                                       : Tag(bs.boundaryCone ? "cone" : "step", bs.boundaryAdd));

    uint8 const cls = bot->getClass();
    if (IsLkTankPlayer(bot) || cls == CLASS_DEATH_KNIGHT || cls == CLASS_PALADIN)
    {
        auto const itr = st.taunts.find(bot->GetGUID());
        NoteDerived(bot, "lk.taunt",
                    itr != st.taunts.end() ? Tag(itr->second.rule, itr->second.unit) : std::string("none"));
    }

    if (IsLkTankPlayer(bot) || cls == CLASS_DEATH_KNIGHT)
    {
        auto const itr = st.pickups.find(bot->GetGUID());
        std::string pickup = "none";
        if (itr != st.pickups.end())
            pickup = itr->second.walk          ? std::string("walk ") + itr->second.rule
                     : itr->second.unit.IsEmpty() ? std::string(itr->second.rule)
                                                  : Tag(itr->second.rule, itr->second.unit);

        NoteDerived(bot, "lk.pickup", pickup);
    }

    if (cls == CLASS_PRIEST || cls == CLASS_PALADIN || cls == CLASS_SHAMAN)
    {
        auto const itr = st.cures.find(bot->GetGUID());
        char const* rule = nullptr;
        if (itr != st.cures.end())
            switch (itr->second.rule)
            {
                case CureRule::Delivered:
                    rule = "delivered";
                    break;
                case CureRule::AddTank:
                    rule = "addtank";
                    break;
                case CureRule::Isolated:
                    rule = "isolated";
                    break;
                case CureRule::Emergency:
                    rule = "emergency";
                    break;
                default:
                    break;
            }

        std::string cure = rule ? Tag(rule, itr->second.carrier) : std::string("none");
        if (!rule && TotemSwapFor(st, bot))
            cure = "totem";

        NoteDerived(bot, "lk.cure", cure);
    }

    if (cls == CLASS_PRIEST || cls == CLASS_PALADIN)
    {
        auto const itr = st.silence.find(bot->GetGUID());
        NoteDerived(bot, "lk.silence",
                    itr != st.silence.end() ? std::to_string(itr->second.GetCounter()) : std::string("none"));
    }

    if (cls == CLASS_HUNTER)
    {
        auto const itr = st.tranq.find(bot->GetGUID());
        NoteDerived(bot, "lk.enrage",
                    itr != st.tranq.end() ? std::to_string(itr->second.GetCounter()) : std::string("none"));
    }
}

void FloorSnap(PlayerbotAI* botAI, Player* bot)
{
    if (!bot->IsAlive() || bot->GetVehicle() || bot->IsBeingTeleported())
        return;

    float const z = bot->GetPositionZ();
    float floorZ = FLOOR_Z;
    bool sunk = bot->GetExactDist2d(LK_CENTER) <= FLOOR_SNAP_RANGE && z < FLOOR_SNAP_Z;
    if (!sunk && bot->GetExactDist2d(LK_FROSTMOURNE) <= FM_FLOOR_SNAP_RANGE && z < FM_FLOOR_SNAP_Z)
    {
        sunk = true;
        floorZ = FM_FLOOR_Z;
    }

    if (!sunk || !IccRaidCheat(botAI, "lk.floorsnap"))
        return;

    bot->NearTeleportTo(bot->GetPositionX(), bot->GetPositionY(), floorZ, bot->GetOrientation());
}

void ScanPlatform(LateState& st, Player* bot, uint32 now)
{
    if (st.platformScanned && getMSTimeDiff(st.platformScanMs, now) < SCAN_MS)
        return;

    st.platformScanned = true;
    st.platformScanMs = now;
    st.valkyrs.clear();
    st.puddles.clear();
    st.viles.clear();

    bool const heroic = IsHeroic(bot);
    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, NPC_LK_VALKYR, PLATFORM_SCAN);
    for (Creature* unit : found)
    {
        if (!unit->IsAlive() || unit->GetExactDist2d(LK_CENTER) > PLATFORM_REACH)
            continue;

        bool const carrying = unit->HasAura(SPELL_HARVEST_SOUL_VALKYR);
        ValkyrInfo info;
        info.guid = unit->GetGUID();
        info.pos = unit->GetPosition();
        info.healthPct = unit->GetHealthPct();
        info.carrier = carrying && (!heroic || unit->GetHealthPct() > HEROIC_DROP_PCT);
        info.siphoner = heroic && !carrying && !unit->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE) &&
                        unit->GetPositionZ() > SIPHON_Z && unit->GetExactDist2d(LK_CENTER) <= SIPHON_RANGE;
        st.valkyrs.push_back(info);
    }

    found.clear();
    bot->GetCreatureListWithEntryInGrid(found, DEFILE_NPC_ID, PLATFORM_SCAN);
    for (Creature* unit : found)
        if (unit->IsAlive() && unit->GetExactDist2d(LK_CENTER) <= PLATFORM_REACH)
            st.puddles.push_back(
                {unit->GetGUID(), unit->GetPosition(), DEFILE_RADIUS_PER_SCALE * unit->GetObjectScale()});

    found.clear();
    bot->GetCreatureListWithEntryInGrid(found, NPC_LK_VILE_SPIRIT, PLATFORM_SCAN);
    for (Creature* unit : found)
    {
        if (!unit->IsAlive() || unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ||
            unit->GetExactDist2d(LK_CENTER) > PLATFORM_REACH)
            continue;

        st.viles.push_back({unit->GetGUID(), unit->GetPosition(), !unit->HasReactState(REACT_PASSIVE)});
    }
}

void ScanFrostmourne(LateState& st, Player* bot, uint32 now)
{
    if (st.fmScanned && getMSTimeDiff(st.fmScanMs, now) < SCAN_MS)
        return;

    st.fmScanned = true;
    st.fmScanMs = now;
    st.bombs.clear();
    st.wicked.clear();
    st.warden.Clear();
    st.terenas.Clear();

    auto const inside = [](Creature* unit)
    { return unit->IsAlive() && unit->GetExactDist2d(LK_FROSTMOURNE) <= FM_ROOM; };

    std::list<Creature*> found;
    bot->GetCreatureListWithEntryInGrid(found, NPC_SPIRIT_BOMB, FM_SCAN);
    for (Creature* unit : found)
        if (inside(unit))
            st.bombs.push_back({unit->GetGUID(), unit->GetPosition(), true});

    found.clear();
    bot->GetCreatureListWithEntryInGrid(found, NPC_LK_WICKED_SPIRIT, FM_SCAN);
    for (Creature* unit : found)
        if (inside(unit) && !unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            st.wicked.push_back({unit->GetGUID(), unit->GetPosition(), unit->HasReactState(REACT_AGGRESSIVE)});

    Creature* warden = nullptr;
    found.clear();
    bot->GetCreatureListWithEntryInGrid(found, NPC_LK_SPIRIT_WARDEN, FM_SCAN);
    for (Creature* unit : found)
        if (inside(unit))
            warden = unit;

    if (warden)
        st.warden = warden->GetGUID();

    bool const ripping = warden && warden->FindCurrentSpellBySpellId(LATE_SPELL_SOUL_RIP);
    st.ripScans = ripping ? static_cast<uint8>(std::min<uint32>(st.ripScans + 1u, 255u)) : 0;

    found.clear();
    bot->GetCreatureListWithEntryInGrid(found, NPC_TERENAS_MENETHIL, FM_SCAN);
    for (Creature* unit : found)
        if (inside(unit))
            st.terenas = unit->GetGUID();
}

void RefreshPlatformDuties(LateState& st, PlayerbotAI* botAI, Creature* boss, IccLichKingPhaseId phase, uint32 now)
{
    if (st.platformDutiesRan && getMSTimeDiff(st.platformDutyMs, now) < DUTY_MS)
        return;

    st.platformDutiesRan = true;
    st.platformDutyMs = now;

    Player* bot = botAI->GetBot();
    std::vector<Player*> const members = LkMembersOnMap(bot);
    Player* holder = GetLkHolder(botAI);
    Player* freeTank = GetLkFreeTank(botAI);
    st.holder = holder ? holder->GetGUID() : ObjectGuid::Empty;
    st.freeTank = freeTank && freeTank != holder ? freeTank->GetGUID() : ObjectGuid::Empty;

    if (phase == IccLichKingPhaseId::Two || phase == IccLichKingPhaseId::Three)
    {
        st.leader.Clear();
        st.leaderLatched = false;
        st.dodging = false;
    }

    if (phase == IccLichKingPhaseId::Three && !st.side.Get())
        st.side = SIDE_EAST;

    UpdateStack(st, bot, boss, members, phase);
    UpdateValkyrs(st, bot, boss, members, phase, now);
    UpdateVileWave(st, bot, members, phase, now);
}

void RefreshFrostmourneDuties(LateState& st, PlayerbotAI* botAI, uint32 now)
{
    if (st.fmDutiesRan && getMSTimeDiff(st.fmDutyMs, now) < DUTY_MS)
        return;

    st.fmDutiesRan = true;
    st.fmDutyMs = now;

    Player* bot = botAI->GetBot();
    Player* tank = nullptr;
    Player* any = nullptr;
    if (IsHeroic(bot))
        for (Player* member : LkMembersOnMap(bot))
        {
            if (!IsLkDutyBot(member) || !member->IsAlive() || !InFrostmourne(member))
                continue;

            if (!any || member->GetGUID() < any->GetGUID())
                any = member;

            if (IsLkTankPlayer(member) && (!tank || member->GetGUID() < tank->GetGUID()))
                tank = member;
        }

    Player* leader = tank ? tank : any;
    ObjectGuid const guid = leader ? leader->GetGUID() : ObjectGuid::Empty;
    if (guid != st.leader)
    {
        st.leader = guid;
        st.leaderLatched = false;
        st.dodging = false;
    }
}
}

void TickLkEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId() || !InRoom(bot))
        return;

    Creature* boss = BossUnit(bot);
    LkState* found = lkStates.Find(bot->GetInstanceId());
    bool const live = boss && boss->IsAlive() && IsLive(boss);
    if (!boss || !boss->IsAlive() || (!live && (!IsIntro(boss) || (found && found->pullMs))))
    {
        if (found)
            lkStates.Reset(bot->GetInstanceId());
        return;
    }

    if (lkRtiChecked.For(bot->GetInstanceId()).insert(bot->GetGUID()).second)
    {
        Value<std::string>* rti = botAI->GetAiObjectContext()->GetValue<std::string>("rti");
        if (rti->Get() == "cross" || rti->Get() == "star")
            rti->Set("skull");
    }

    LkState& st = lkStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (live && !st.pullMs)
    {
        st.pullMs = now;
        if (!boss->HealthAbovePct(70))
            st.winters |= WINTER_FIRST;
        if (!boss->HealthAbovePct(40))
            st.winters |= WINTER_SECOND;
    }

    Scan(st, boss, now);
    RefreshDuties(st, bot, boss, now);
    if (live)
        IccLichKingPhase(bot, boss);

    if (!IsLkDutyBot(bot))
        return;

    CallHumanTank(st, bot, boss, now);
    LkBotState& bs = st.bots[bot->GetGUID()];
    UpdateBrake(st, bs, bot, boss);
    Unit* pick = nullptr;
    bool const shambling = std::any_of(st.adds.begin(), st.adds.end(), [](AddInfo const& add)
                                       { return add.entry == NPC_LK_SHAMBLING_HORROR; });
    if (live && st.phase == IccLichKingPhaseId::One &&
        (shambling || !st.traps.empty() || ShardNear(bot->GetPosition(), SHARD_PICK)) && IsRaidDpsBot(bot) &&
        PlayerbotAI::IsMelee(bot))
        pick = GetLkTarget(botAI);

    UpdateWalks(st, bs, bot, boss, pick, now);
    NoteBot(st, bs, bot);

    if (live)
        FloorSnap(botAI, bot);
}

void TickLkLate(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* boss = GetLkBoss(botAI);
    if (!boss || !IsLive(boss))
        return;

    uint32 const instanceId = bot->GetInstanceId();
    LateState* found = lateStates.Find(instanceId);
    IccLichKingPhaseId const phase = IccLichKingPhase(bot, boss);
    bool const inFm = InFrostmourne(bot);
    bool const mine = inFm || phase == IccLichKingPhaseId::Two || phase == IccLichKingPhaseId::Three ||
                      phase == IccLichKingPhaseId::Frostmourne;
    if (!mine)
    {
        if (found)
            Leave(*found, bot);

        return;
    }

    LateState& st = lateStates.For(instanceId);
    uint32 const now = getMSTime();
    if (inFm)
    {
        ScanFrostmourne(st, bot, now);
        RefreshFrostmourneDuties(st, botAI, now);
    }
    else
    {
        ScanPlatform(st, bot, now);
        DetectDefileCast(st, bot, now);
    }

    UpdateDefileDue(st, bot, phase, now);
    DetectVileCast(st, boss, phase, now);
    if (!inFm)
    {
        RefreshPlatformDuties(st, botAI, boss, phase, now);
        UpdateSpread(st, bot, phase);
    }

    if (!IsLkDutyBot(bot))
        return;

    UpdateBot(st, st.bots[bot->GetGUID()], botAI, boss, phase, inFm, now);
}

void ResetLkEncounter(PlayerbotAI* botAI)
{
    uint32 const instanceId = botAI->GetBot()->GetInstanceId();
    lkStates.Reset(instanceId);
    lateStates.Reset(instanceId);
}
}
