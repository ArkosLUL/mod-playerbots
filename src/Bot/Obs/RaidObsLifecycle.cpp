/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RaidObsSession.h"

#include "Creature.h"
#include "InstanceScript.h"
#include "Log.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "Playerbots.h"
#include "Timer.h"

#include <chrono>
#include <cstring>
#include <filesystem>
#include <utility>

namespace RaidObs
{
namespace
{
// Map id -> boss-state id -> trace name. Filled while scripts load and only read after that.
std::unordered_map<uint32, std::unordered_map<uint32, std::string>> g_bossNames;

// The core sets a boss IN_PROGRESS inside the creature's JustEngagedWith, before the engage hook runs,
// so an engage that opens the trace finds its boss id still queued for the next map update.
char const* QueuedInProgressBossName(Map* map)
{
    if (g_bossNames.find(map->GetId()) == g_bossNames.end())
        return nullptr;

    InstanceMap* instance = map->ToInstanceMap();
    InstanceScript* script = instance ? instance->GetInstanceScript() : nullptr;
    if (!script)
        return nullptr;

    std::vector<uint32> queued;
    {
        std::lock_guard<std::mutex> guard(g_registryMutex);
        auto it = g_pendingBossState.find(map->GetInstanceId());
        if (it != g_pendingBossState.end())
            queued = it->second;
    }

    for (uint32 bossId : queued)
        if (script->GetBossState(bossId) == IN_PROGRESS)
            if (char const* name = RegisteredBossName(map->GetId(), bossId))
                return name;

    return nullptr;
}
}  // namespace

void NameBossStates(uint32 mapId, std::vector<std::pair<uint32, std::string>> names)
{
    std::unordered_map<uint32, std::string>& table = g_bossNames[mapId];
    for (auto& [bossId, name] : names)
        table[bossId] = std::move(name);
}

char const* RegisteredBossName(uint32 mapId, uint32 bossId)
{
    auto map = g_bossNames.find(mapId);
    if (map == g_bossNames.end())
        return nullptr;

    auto row = map->second.find(bossId);
    return row == map->second.end() ? nullptr : row->second.c_str();
}

// --- opening and closing a trace ----------------------------------------------

std::string ResolveBossName(Map* map, Unit* source)
{
    if (!source)
        return map ? map->GetMapName() : "pull";

    // The DBC encounter list is keyed by the credit creature's entry, not by the boss index the
    // instance script reports, so the engaging creature is what can be matched against it.
    if (Creature* creature = source->ToCreature())
    {
        DungeonEncounterList const* encounters =
            sObjectMgr->GetDungeonEncounterList(map->GetId(), map->GetDifficulty());
        if (encounters)
            for (DungeonEncounter const* encounter : *encounters)
                if (encounter->creditEntry == creature->GetEntry() && encounter->dbcEntry)
                    return encounter->dbcEntry->encounterName[0];
    }

    return source->GetName();
}

// The instance script reports a boss index, not a creature, and the DBC encounter list is keyed by
// creature entry - so a trace opened off a state change has to find the boss the raid is swinging at
// before it can name itself anything better than the map.
Unit* FindEngagedBoss(Map* map)
{
    if (!map)
        return nullptr;

    Map::PlayerList const& players = map->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (!player || !player->IsInWorld())
            continue;

        for (Unit* attacker : player->getAttackers())
            if (Creature* creature = attacker ? attacker->ToCreature() : nullptr)
                if (creature->isWorldBoss() || creature->IsDungeonBoss())
                    return creature;
    }

    return nullptr;
}

void OpenSession(Map* map, Unit* source, char const* trigger, char const* name)
{
    if (!g_cfg.enabled || !MapIsTracked(map))
        return;

    uint32 const instanceId = map->GetInstanceId();
    if (FindSession(instanceId))
        return;

    if (!name)
        name = QueuedInProgressBossName(map);

    auto session = std::make_unique<ObsSession>();
    ObsSession& s = *session;
    s.map = map;
    s.mapId = map->GetId();
    s.instanceId = instanceId;
    s.startMs = getMSTime();
    uint64 const startedAtMs = static_cast<uint64>(std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count());
    s.lastCombatMs = s.startMs;
    s.bossSlug = SlugOf(name ? std::string(name) : ResolveBossName(map, source));
    s.marked = !strcmp(trigger, "mark");

    s.RebuildRoster();
    if (s.roster.empty())
        return;

    std::error_code ec;
    std::filesystem::path dir = std::filesystem::path(g_logsDir) / g_cfg.dir;
    std::filesystem::create_directories(dir, ec);

    std::string fileName = std::to_string(s.mapId) + "_" + std::to_string(instanceId) + "_" + s.bossSlug + "_" +
                           std::to_string(startedAtMs / 1000) + ".ndjson";
    s.path = (dir / fileName).string();

    s.file.open(s.path, std::ios::out | std::ios::trunc);
    if (!s.file.is_open())
    {
        LOG_ERROR("playerbots", "RaidObs: cannot open trace {}", s.path);
        return;
    }

    std::string hdr = "{\"v\":" + std::to_string(SCHEMA_VERSION);
    hdr += ",\"e\":\"hdr\",\"ts\":" + std::to_string(startedAtMs);
    hdr += ",\"map\":" + std::to_string(s.mapId);
    hdr += ",\"inst\":" + std::to_string(instanceId);
    hdr += ",\"diff\":" + std::to_string(static_cast<uint32>(map->GetDifficulty()));
    hdr += ",\"boss\":" + Quoted(s.bossSlug);
    hdr += EnvFieldsJson(instanceId);
    hdr += ",\"roster\":" + s.RosterJson();
    hdr += "}";
    s.Write(hdr);

    // Pre-roll first, so the trace opens before the pull rather than at it. These carry a negative
    // stamp, which is what marks them as leading up to the engage.
    //
    // Taken out from under the lock before being written: a 25-man ring is hundreds of kilobytes and
    // flushing it inline would block every other map thread's probe path on a disk write.
    std::deque<PreRollEntry> preRoll;
    std::unordered_map<uint64, std::string> preRollUnits;
    {
        std::lock_guard<std::mutex> guard(g_registryMutex);
        auto it = g_preRoll.find(instanceId);
        if (it != g_preRoll.end())
        {
            preRoll = std::move(it->second.entries);
            preRollUnits = std::move(it->second.unitRecords);
            g_preRoll.erase(it);
        }
    }

    // Ahead of the rows referencing them, as a live snapshot names what it samples. Some describe a
    // pet that expired during the pre-roll, which is the whole point: nothing else can name it now.
    for (auto const& [key, fields] : preRollUnits)
        s.EnsureUnitRecord(key, fields);

    for (PreRollEntry const& entry : preRoll)
    {
        for (uint32 spellId : entry.castSpells)
            s.EnsureSpell(spellId);

        s.EmitSnapshot(entry.ms, entry.payload);
    }

    s.Emit(s.startMs, "pull",
         "\"boss\":" + Quoted(s.bossSlug) + ",\"src\":\"" + trigger + "\"");

    s.SeedWatched(source);

    {
        std::lock_guard<std::mutex> guard(g_registryMutex);
        g_sessions[instanceId] = std::move(session);
        RefreshActiveFlag();
    }

    LOG_INFO("playerbots", "RaidObs: recording {} -> {}", s.bossSlug, s.path);
}

// Only asked at the close, and never for `shutdown` or `mapgone`, which are the two outcomes that can
// reach here with the map thread pool already gone.
bool ObsSession::RosterMostlyDead()
{
    uint32 present = 0;
    uint32 dead = 0;
    for (ObjectGuid guid : roster)
    {
        Player* player = ObjectAccessor::FindPlayer(guid);
        if (!player || !player->IsInWorld())
            continue;

        ++present;
        if (!player->IsAlive())
            ++dead;
    }

    return present && static_cast<float>(dead) / static_cast<float>(present) > OBS_WIPE_DEAD_SHARE;
}

void CloseSession(uint32 instanceId, char const* outcome)
{
    // Node coverage lives on the engines until something asks for it, and the probes it comes back
    // through resolve their session out of the registry - so this has to run before the session is
    // unregistered below, while Active() is still true. Map-thread work, like FlushTick: the two
    // outcomes skipped here are the ones that arrive with the map thread pool already gone, not an
    // arbitrary pair of names.
    if (strcmp(outcome, "shutdown") != 0 && strcmp(outcome, "mapgone") != 0)
    {
        if (ObsSession* live = FindSession(instanceId))
        {
            for (ObjectGuid guid : live->roster)
                if (Player* member = ObjectAccessor::FindPlayer(guid))
                    if (PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member))
                        memberAI->ObsDrainCoverage();
        }
    }

    std::unique_ptr<ObsSession> session;
    {
        std::lock_guard<std::mutex> guard(g_registryMutex);
        auto it = g_sessions.find(instanceId);
        if (it == g_sessions.end())
            return;

        session = std::move(it->second);
        g_sessions.erase(it);
        RefreshActiveFlag();
    }

    // The pass each bot was mid-way through has nothing after it to close it.
    for (auto& entry : session->bots)
        session->FlushTick(entry.first, entry.second);

    session->FlushCheats();
    session->EmitCoverage();

    // Hodir's script reports NOT_STARTED when the raid releases, so a 23-of-24 wipe was filed under
    // `reset`. What the roster looked like outranks what the script settled on - taken from the latch
    // first, since by the time an idle close runs the raid has had 30 seconds to run back alive.
    char const* result = outcome;
    if ((!strcmp(outcome, "reset") || !strcmp(outcome, "idle")) &&
        (session->sawMostlyDead || session->RosterMostlyDead()))
        result = "wipe";

    session->Emit(getMSTime(), "end", std::string("\"out\":\"") + result + "\"", true);
    session->Flush();
    session->file.close();

    // A session opens on a boss state change and lasts until the encounter resets, so a room the raid
    // only walked through opens and closes one over and over: 55 Gluth files three seconds apart, none
    // of them a pull, all of them counted by anything reading the corpus. lastCombatMs still sitting
    // at startMs means nobody in the raid was ever in combat, which is the honest test for that.
    //
    // Combat alone isn't enough either: after a Yogg wipe the human re-engaged Sara with 23 of 24 dead
    // and used .die, and that was filed as a one-death wipe.
    bool const noCombat = session->lastCombatMs == session->startMs;
    if (noCombat || !session->sawRaidAlive)
    {
        std::error_code discard;
        std::filesystem::remove(session->path, discard);
        LOG_INFO("playerbots", "RaidObs: dropped {} ({}, {})", session->path, result,
                 noCombat ? "no combat ever happened" : "the raid was dead whenever anyone was in combat");
        return;
    }

    LOG_INFO("playerbots", "RaidObs: closed {} ({}, {} bytes)", session->path, result,
             session->bytes.load(std::memory_order_relaxed));
}

// The instance-script hook fires before the core has decided anything: it discards the change while
// a boss loads from the DB, and refuses DONE while a world-boss minion is still alive. So the hook
// only queues the boss id and the state that actually stuck is read here, one map update later -
// which is also after the engage hook has had its chance to name the trace after the creature.
void ProcessPendingBossState(Map* map, uint32 instanceId)
{
    std::vector<uint32> pending;
    {
        std::lock_guard<std::mutex> guard(g_registryMutex);
        auto it = g_pendingBossState.find(instanceId);
        if (it == g_pendingBossState.end())
            return;

        pending = std::move(it->second);
        g_pendingBossState.erase(it);
    }

    InstanceMap* instance = map->ToInstanceMap();
    InstanceScript* script = instance ? instance->GetInstanceScript() : nullptr;
    if (!script)
        return;

    for (uint32 bossId : pending)
    {
        switch (script->GetBossState(bossId))
        {
            case IN_PROGRESS:
            {
                char const* const registered = RegisteredBossName(map->GetId(), bossId);
                ObsSession* open = registered ? FindSession(instanceId) : nullptr;
                if (open && open->bossSlug != SlugOf(registered))
                {
                    // A trash pull still inside its idle window is a separate pull, not this one.
                    if (open->marked)
                        CloseSession(instanceId, "idle");
                    else
                    {
                        open->Rename(SlugOf(registered));
                        open->bossId = bossId;
                    }
                }

                OpenSession(map, FindEngagedBoss(map), "bossstate", registered);
                if (ObsSession* live = FindSession(instanceId);
                    live && (!live->bossId || script->GetBossState(*live->bossId) != IN_PROGRESS))
                    live->bossId = bossId;
                break;
            }
            case DONE:
                CloseSession(instanceId, "kill");
                break;
            case FAIL:
                CloseSession(instanceId, "wipe");
                break;
            case NOT_STARTED:
                if (ObsSession const* live = FindSession(instanceId);
                    !live || !live->bossId || *live->bossId == bossId)
                    CloseSession(instanceId, "reset");
                break;
            default:
                break;
        }
    }
}

namespace
{
// With nobody alive the pull is lost, whatever the script still answers
bool AnyAliveNonGmPlayer(Map* map)
{
    Map::PlayerList const& players = map->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
        if (Player* player = it->GetSource())
            if (player->IsAlive() && !player->IsGameMaster())
                return true;

    return false;
}
}  // namespace

// A boss-state script's DONE already closed its trace, so only scripts without boss state act on it.
// A kill's DONE lands in the same call stack as its credit, so the encounter is normally down by now.
// Still up means part of it is alive (heroic Icehowl dying before the worms): latch, the fall decides.
void ProcessPendingCredit(Map* map, uint32 instanceId)
{
    {
        std::lock_guard<std::mutex> guard(g_registryMutex);
        if (!g_pendingCredit.erase(instanceId))
            return;
    }

    InstanceMap* instance = map->ToInstanceMap();
    InstanceScript* script = instance ? instance->GetInstanceScript() : nullptr;
    if (!script || script->GetEncounterCount())
        return;

    if (AnyAliveNonGmPlayer(map) && script->IsEncounterInProgress())
    {
        if (ObsSession* session = FindSession(instanceId))
            session->credited = true;
        return;
    }

    CloseSession(instanceId, "kill");
}

bool ObsSession::EncounterFellAfterCombat(bool inCombat)
{
    InstanceMap* instance = map ? map->ToInstanceMap() : nullptr;
    InstanceScript* script = instance ? instance->GetInstanceScript() : nullptr;
    if (!script || script->GetEncounterCount())
        return false;

    bool const inProgress = AnyAliveNonGmPlayer(map) && script->IsEncounterInProgress();
    bool const fell = encounterInProgress && !inProgress && combatWhileInProgress;

    encounterInProgress = inProgress;
    combatWhileInProgress = inProgress && (combatWhileInProgress || inCombat);
    return fell;
}

bool ObsSession::AnyRaidMemberInCombat()
{
    for (ObjectGuid guid : roster)
        if (Player* player = ObjectAccessor::FindPlayer(guid))
            if (player->IsInWorld() && player->IsInCombat())
                return true;

    return false;
}

// --- map and script events ----------------------------------------------------

void OnMapUpdate(Map* map, uint32 diff)
{
    if (!g_cfg.enabled || !MapIsTracked(map))
        return;

    uint32 const instanceId = map->GetInstanceId();
    uint32 const now = getMSTime();

    ProcessPendingBossState(map, instanceId);
    ProcessPendingCredit(map, instanceId);

    ObsSession* session = FindSession(instanceId);
    if (!session)
    {
        // No pull open: keep sampling into a ring so the trace can start before the engage.
        if (!g_cfg.preRollMs)
            return;

        // The accumulator lives with the ring rather than in a thread_local, so both are dropped
        // together when the instance goes away instead of one node leaking per instance ever created.
        {
            std::lock_guard<std::mutex> guard(g_registryMutex);
            PreRollRing& ring = g_preRoll[instanceId];
            ring.accumMs += diff;
            if (ring.accumMs < g_cfg.snapshotIntervalMs)
                return;

            ring.accumMs = 0;
        }

        std::vector<ObjectGuid> roster;
        Map::PlayerList const& players = map->GetPlayers();
        for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
            if (Player* player = it->GetSource())
                if (player->IsInWorld())
                    roster.push_back(player->GetGUID());

        if (roster.empty())
            return;

        std::vector<uint32> casting;
        std::unordered_map<uint64, std::string> named;
        SnapshotRows payload = BuildSnapshotPayload(map, roster, {}, nullptr, &casting, &named);

        std::lock_guard<std::mutex> guard(g_registryMutex);
        PreRollRing& ring = g_preRoll[instanceId];
        ring.entries.push_back({now, std::move(payload), std::move(casting)});
        if (ring.unitRecords.size() < OBS_MAX_PREROLL_UNITS)
            ring.unitRecords.merge(named);
        while (!ring.entries.empty() && getMSTimeDiff(ring.entries.front().ms, now) > g_cfg.preRollMs)
            ring.entries.pop_front();

        return;
    }

    ObsSession& s = *session;
    s.sinceSnapshotMs += diff;
    s.sinceRosterMs += diff;
    s.sinceFlushMs += diff;

    if (s.sinceRosterMs >= OBS_ROSTER_REFRESH_MS)
    {
        s.sinceRosterMs = 0;
        s.RebuildRoster();
        s.PruneWatched();
        s.PruneAuras(now);
    }

    if (s.sinceSnapshotMs >= g_cfg.snapshotIntervalMs)
    {
        // Subtracted rather than cleared: clearing throws away the overshoot every tick, which turned a
        // configured 250 ms into a measured 314 ms. A tick long enough to owe two samples banks no
        // credit for the one it missed - that sample is gone either way.
        s.sinceSnapshotMs -= g_cfg.snapshotIntervalMs;
        if (s.sinceSnapshotMs >= g_cfg.snapshotIntervalMs)
            s.sinceSnapshotMs = 0;

        s.EmitSnapshot(now, BuildSnapshotPayload(map, s.roster, s.watched, &s));
    }

    if (s.sinceFlushMs >= OBS_FLUSH_INTERVAL_MS)
    {
        s.sinceFlushMs = 0;
        s.Flush();
    }

    bool const inCombat = s.AnyRaidMemberInCombat();
    if (inCombat)
    {
        s.lastCombatMs = now;

        // Sampled during the fight rather than at the close, where idleCloseMs has already given the
        // raid 30 seconds to release and run back - long enough that the check in CloseSession sees a
        // healthy roster and files a 31-death attempt as `idle`.
        if (!s.sawMostlyDead || !s.sawRaidAlive)
        {
            bool const mostlyDead = s.RosterMostlyDead();
            s.sawMostlyDead = s.sawMostlyDead || mostlyDead;
            s.sawRaidAlive = s.sawRaidAlive || !mostlyDead;
        }
    }

    // A latched credit is a kill only if the raid is still up when the encounter ends. CloseSession's
    // roster rule turns `reset` into `wipe` when most of the raid died.
    if (s.EncounterFellAfterCombat(inCombat))
    {
        CloseSession(instanceId, s.credited && !s.RosterMostlyDead() ? "kill" : "reset");
        return;
    }

    // Credited but never fell: VoA's override stays true all through Wintergrasp war time.
    if (!inCombat && g_cfg.idleCloseMs && getMSTimeDiff(s.lastCombatMs, now) > g_cfg.idleCloseMs)
        CloseSession(instanceId, s.credited ? "kill" : "idle");
}

void OnMapDestroyed(Map* map)
{
    if (!map)
        return;

    uint32 const instanceId = map->GetInstanceId();
    CloseSession(instanceId, "mapgone");

    std::lock_guard<std::mutex> guard(g_registryMutex);
    g_preRoll.erase(instanceId);
    g_pendingBossState.erase(instanceId);
    g_pendingCredit.erase(instanceId);
}

void OnBossState(uint32 bossId, Map* map)
{
    if (!g_cfg.enabled || !MapIsTracked(map))
        return;

    std::lock_guard<std::mutex> guard(g_registryMutex);
    std::vector<uint32>& pending = g_pendingBossState[map->GetInstanceId()];
    if (std::find(pending.begin(), pending.end(), bossId) == pending.end())
        pending.push_back(bossId);
}

void OnEncounterCredit(Map* map)
{
    if (!g_cfg.enabled || !MapIsTracked(map) || !FindSession(map->GetInstanceId()))
        return;

    std::lock_guard<std::mutex> guard(g_registryMutex);
    g_pendingCredit.insert(map->GetInstanceId());
}

void OnPlayerLeavingMap(Player* player)
{
    if (!CoversBot(player))
        return;

    if (PlayerbotAI* botAI = GET_PLAYERBOT_AI(player))
        botAI->ObsDrainCoverage();
}

// The first boss to actually swing at the raid, for a trace that opened before it could see one.
void ObsSession::UpgradeBossName(Creature* boss)
{
    if (!map || !boss)
        return;

    UpgradeBossName(SlugOf(ResolveBossName(map, boss)));
}

// A session opened off a boss state change, or off a MarkPull whose boss lookup came back empty, can
// only name itself after the map - two of ten traces on 2026-08-31 were filed as `ulduar`, one an Iron
// Assembly wipe and one a Thorim wipe, and a Yogg-Saron wipe on 2026-09-04. The filename and hdr.boss
// are the only way to pick a trace, so anything that later learns the encounter fixes both. Only ever
// upgrades the map-name fallback: a session that already named itself is never renamed.
void ObsSession::UpgradeBossName(std::string const& slug)
{
    if (!map || bossSlug != SlugOf(map->GetMapName()))
        return;

    Rename(slug);
}

void ObsSession::Rename(std::string const& slug)
{
    if (!map || path.empty() || slug.empty() || slug == bossSlug)
        return;

    std::filesystem::path const from(path);
    std::filesystem::path to = from;
    // Same stem apart from the slug, so the timestamp that pairs a trace with a server log survives.
    to.replace_filename(std::to_string(mapId) + "_" + std::to_string(instanceId) + "_" + slug + "_" +
                        from.stem().string().substr(from.stem().string().find_last_of('_') + 1) + ".ndjson");

    Flush();
    file.close();
    lastRows.clear();
    lastHazards.clear();
    for (auto& bot : bots)
        for (auto& aura : bot.second.auras)
            aura.second.logged = false;

    std::error_code ec;
    std::filesystem::rename(from, to, ec);
    if (ec)
    {
        // Reopen the original and carry on under the map name. A trace that keeps recording under a
        // poor name beats one that stops.
        file.open(path, std::ios::out | std::ios::app);
        LOG_ERROR("playerbots", "RaidObs: cannot rename trace {} -> {}", path, to.string());
        return;
    }

    path = to.string();
    file.open(path, std::ios::out | std::ios::app);
    if (!file.is_open())
    {
        LOG_ERROR("playerbots", "RaidObs: lost trace {} after rename", path);
        return;
    }

    std::string const was = bossSlug;
    bossSlug = slug;

    // hdr.boss is on line one of a file that is only ever appended to, so the correction goes in the
    // stream instead. Readers that trust the header get the old name; the filename is right either way.
    Emit(getMSTime(), "pull", "\"boss\":" + Quoted(bossSlug) + ",\"src\":\"rename\",\"was\":" + Quoted(was));

    LOG_INFO("playerbots", "RaidObs: renamed {} -> {}", was, path);
}

void OnCreatureEngage(Unit* creature, Unit* victim)
{
    // A pet or totem counts: the hook fires once, and a creature sent at its nearest target can open
    // on one, never to engage a player here
    if (!g_cfg.enabled || !creature || !victim || !victim->GetCharmerOrOwnerPlayerOrPlayerItself())
        return;

    Creature* asCreature = creature->ToCreature();
    if (!asCreature)
        return;

    Map* map = creature->GetMap();
    if (!MapIsTracked(map))
        return;

    bool const isBoss = asCreature->isWorldBoss() || asCreature->IsDungeonBoss();

    ObsSession* session = FindSession(map->GetInstanceId());
    if (!session)
    {
        if (isBoss)
            OpenSession(map, creature, "engage");

        session = FindSession(map->GetInstanceId());
        if (!session)
            return;
    }

    if (isBoss)
        session->UpgradeBossName(asCreature);

    session->WatchCreature(asCreature);
}

// Renames rather than doing nothing when a trace is already open: a session that beat the strategy
// to the pull is exactly the one carrying the map name, since whatever opened it had no boss to name
// it after.
void MarkPull(Map* map, Unit* source, char const* name)
{
    if (!map)
        return;

    if (ObsSession* session = FindSession(map->GetInstanceId()))
    {
        if (name && *name)
            session->UpgradeBossName(SlugOf(name));
        else if (Creature* boss = source ? source->ToCreature() : nullptr)
            session->UpgradeBossName(boss);

        return;
    }

    OpenSession(map, source, "mark", name && *name ? name : nullptr);
}

void NamePull(Map* map, char const* bossName)
{
    if (!Active() || !map || !bossName || !*bossName)
        return;

    if (ObsSession* session = FindSession(map->GetInstanceId()))
        session->UpgradeBossName(SlugOf(bossName));
}
}  // namespace RaidObs
