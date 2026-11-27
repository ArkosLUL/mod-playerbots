/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RaidObsSession.h"

#include "Creature.h"
#include "GameTime.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "Timer.h"
#include "Vehicle.h"

#include <algorithm>
#include <unordered_set>
#include <vector>

namespace RaidObs
{
// What the raid puts out, as a running total per bot rather than a record each. The incoming stream
// is one record per hit because a death has to be rewound blow by blow; outgoing damage is only ever
// read as a rate, and a record per swing and tick would be tens of thousands of lines for a number the
// snapshot already carries four times a second.
//
// A pet, totem or guardian is credited to its owner, the way NoteCast resolves relevance: the bot
// chose to have it out, and its damage is the bot's throughput.
void AccrueDamageDealt(Unit* attacker, Unit* victim, uint32 amount)
{
    if (!attacker)
        return;

    ObsSession* session = SessionFor(attacker);
    if (!session)
        return;

    Player* owner = attacker->ToPlayer();
    if (!owner)
        owner = attacker->GetOwner() ? attacker->GetOwner()->ToPlayer() : nullptr;

    if (!owner || !session->Tracks(owner))
        return;

    // Raid on raid is friendly fire or a duel, not throughput, and the incoming stream already has it.
    // Tracks() refuses a non-player before it can name one, so a boss victim costs nothing here.
    if (session->Tracks(victim))
        return;

    session->bots[GuidKey(owner->GetGUID())].damageDealt += amount;
}

// --- combat events ------------------------------------------------------------

// On a vehicle fight the hull takes the damage, and a hull has no roster slot of its own, so it is
// logged while a tracked player rides it. Gunners sit on a turret mounted on the hull, hence one level
// down. A hostile vehicle is skipped: a bot thrown onto Flame Leviathan's seats is riding the boss.
static Player* TrackedRider(ObsSession& s, Unit* vehicle, bool descend)
{
    Vehicle* kit = vehicle->GetVehicleKit();
    if (!kit)
        return nullptr;

    for (auto const& seat : kit->Seats)
    {
        if (seat.second.Passenger.Guid.IsEmpty())
            continue;

        Unit* passenger = ObjectAccessor::GetUnit(*vehicle, seat.second.Passenger.Guid);
        if (!passenger)
            continue;

        Player* rider = passenger->ToPlayer();
        if (!rider && descend && passenger->IsVehicle())
            rider = TrackedRider(s, passenger, false);

        if (rider && !rider->IsHostileTo(vehicle) && s.Tracks(rider))
            return rider;
    }

    return nullptr;
}

static ObsSession* HitOnEntrySession(Unit* attacker, Unit* victim)
{
    Creature* creature = victim->ToCreature();
    ObsSession* session = creature && attacker ? SessionFor(victim) : nullptr;
    if (!session || !session->hitEntries.count(creature->GetEntry()))
        return nullptr;

    Unit* source = attacker->GetCharmerOrOwnerOrSelf();
    return source && source->IsPlayer() && session->Tracks(source) ? session : nullptr;
}

void NoteDamage(Unit* attacker, Unit* victim, SpellInfo const* spell, uint32 amount, int32 overkill,
                uint32 schoolMask, uint32 absorb, uint32 resist)
{
    if (!Active() || !victim || amount < g_cfg.minDamage)
        return;

    AccrueDamageDealt(attacker, victim, amount);

    ProbeTarget probe(victim);
    ObsSession* session = probe ? &probe.Session() : nullptr;
    if (!probe && victim->IsVehicle())
    {
        session = SessionFor(victim);
        if (session && !TrackedRider(*session, victim, true))
            session = nullptr;
    }

    if (!probe && !session)
        session = HitOnEntrySession(attacker, victim);

    if (!session)
        return;

    ObsSession& s = *session;
    uint32 const now = getMSTime();

    if (attacker)
        s.EnsureUnit(attacker);

    uint64 const src = attacker ? GuidKey(attacker->GetGUID()) : 0;
    uint32 const spellId = spell ? spell->Id : 0;

    // A hull gets no rewind ring: the death record that would replay it is players only.
    if (probe)
    {
        BotTrace& trace = probe.Trace();
        trace.damage.push_back({now, src, spellId, amount});
        while (!trace.damage.empty() && getMSTimeDiff(trace.damage.front().ms, now) > g_cfg.deathRewindMs)
            trace.damage.pop_front();
    }
    else
        s.EnsureUnit(victim);

    s.EnsureSpell(spellId);

    std::string fields = "\"s\":" + std::to_string(src);
    fields += ",\"d\":" + std::to_string(GuidKey(victim->GetGUID()));
    fields += ",\"sp\":" + std::to_string(spellId);
    fields += ",\"a\":" + std::to_string(amount);
    fields += ",\"ok\":" + std::to_string(overkill);
    fields += ",\"sc\":" + std::to_string(schoolMask);
    fields += ",\"ab\":" + std::to_string(absorb);
    fields += ",\"rs\":" + std::to_string(resist);
    fields += ",\"hp\":" + Num(victim->GetHealthPct());

    s.Emit(now, "dmg", fields);
}

void NoteKillingBlow(Unit* attacker, Unit* victim, uint32 amount)
{
    if (!Active() || !victim || !amount || amount < victim->GetHealth())
        return;

    ProbeTarget probe(victim);
    if (!probe)
        return;

    if (attacker)
        probe.Session().EnsureUnit(attacker);

    BotTrace& trace = probe.Trace();
    trace.killBlowSource = attacker ? GuidKey(attacker->GetGUID()) : 0;
    trace.killBlowAmount = amount;
    trace.killBlowTick = GameTime::GetGameTimeMS().count();
}

void NoteScriptedWipe(Player* bot)
{
    if (!Active() || !bot)
        return;

    ProbeTarget probe(bot);
    if (!probe)
        return;

    // Cleared in NoteDeath alongside the kill blow. If the command misses - the bot is already dead,
    // or out of the master's party - the flag simply waits for a death that never uses it.
    probe.Trace().scriptedWipe = true;
}

void NoteHeal(Unit* healer, Unit* target, SpellInfo const* spell, uint32 amount, uint32 overheal)
{
    if (!Active() || !g_cfg.logHeals || !target)
        return;

    ProbeTarget probe(target);
    if (!probe)
        return;

    ObsSession& s = probe.Session();
    s.EnsureSpell(spell ? spell->Id : 0);

    std::string fields = "\"s\":" + std::to_string(healer ? GuidKey(healer->GetGUID()) : 0);
    fields += ",\"d\":" + std::to_string(GuidKey(target->GetGUID()));
    fields += ",\"sp\":" + std::to_string(spell ? spell->Id : 0);
    fields += ",\"a\":" + std::to_string(amount);
    fields += ",\"oh\":" + std::to_string(overheal);
    fields += ",\"hp\":" + Num(target->GetHealthPct());

    s.Emit(getMSTime(), "heal", fields);
}

void NoteAbsorb(Unit* victim, Unit* absorbCaster, SpellInfo const* absorbSpell, uint32 amount)
{
    if (!Active() || !victim || !absorbSpell || !amount)
        return;

    ProbeTarget probe(victim);
    if (!probe)
        return;

    probe.Session().EnsureSpell(absorbSpell->Id);

    std::string fields = "\"d\":" + std::to_string(GuidKey(victim->GetGUID()));
    fields += ",\"s\":" + std::to_string(absorbCaster ? GuidKey(absorbCaster->GetGUID()) : 0);
    fields += ",\"sp\":" + std::to_string(absorbSpell->Id);
    fields += ",\"a\":" + std::to_string(amount);

    probe.Session().Emit(getMSTime(), "abs", fields);
}

// Runs inside Unit::_ApplyAura, so it gets the stamp the client-update hook below cannot: that one
// only fires on an apply once Unit::_UpdateSpells flushes the pending flag, while a removal goes out
// synchronously. Hodir's Fury lands and kills in the same tick, so without this the death record has
// only a removal to build from and falls back to the -1 sentinel. Fires twice on a stack refresh,
// which is harmless here because the stamp is idempotent and nothing is emitted.
void NoteAuraApplied(Unit* target, Aura* aura)
{
    if (!Active() || !target || !aura)
        return;

    ProbeTarget probe(target);
    if (!probe)
        return;

    // Same guard as NoteAura: appliedMs is the first application of the current uninterrupted run, not
    // the last refresh. The two feeds must not disagree about that.
    AuraState& state = probe.Trace().auras[aura->GetId()];
    uint32 const now = getMSTime();
    if (!state.appliedMs || state.removedMs)
        state.appliedMs = now;

    state.removedMs = 0;

    // Also filled in NoteAura, but an aura that finds no free visible slot fires neither client update,
    // so this is the only place a complete row for it gets written.
    SpellInfo const* info = aura->GetSpellInfo();

    state.caster = GuidKey(aura->GetCasterGUID());
    state.stacks = aura->GetStackAmount();
    state.duration = aura->GetDuration();
    state.positive = info && info->IsPositive();
}

void NoteAura(Unit* target, Aura* aura, bool removed)
{
    if (!Active() || !target || !aura)
        return;

    ProbeTarget probe(target);
    if (!probe)
        return;

    ObsSession& s = probe.Session();
    uint32 const now = getMSTime();
    uint32 const spellId = aura->GetId();
    uint32 const stacks = aura->GetStackAmount();
    int32 const duration = aura->GetDuration();
    uint64 const key = GuidKey(target->GetGUID());

    // Tracked ahead of the logAuras gate. This set is what a death record reads, and turning the aura
    // stream off must not also empty every death record.
    AuraState& state = s.bots[key].auras[spellId];
    if (removed)
    {
        state.removedMs = now;
    }
    else
    {
        if (!state.appliedMs || state.removedMs)
            state.appliedMs = now;

        state.removedMs = 0;
    }

    // Whether this helps or hurts, from the spell rather than from who cast it. The caster is not a
    // usable proxy in either direction: totems and pets buff from a creature guid, and Biting Cold is
    // applied to the player by the player, through the zone aura's trigger.
    SpellInfo const* info = aura->GetSpellInfo();

    state.caster = GuidKey(aura->GetCasterGUID());
    state.stacks = stacks;
    state.duration = duration;
    state.positive = info && info->IsPositive();

    if (!g_cfg.logAuras)
        return;

    if (removed)
        state.logged = false;
    else
    {
        if (state.positive && state.logged && state.loggedCaster == state.caster && state.loggedStacks == stacks)
            return;

        state.logged = true;
        state.loggedCaster = state.caster;
        state.loggedStacks = stacks;
    }

    s.EnsureSpell(spellId);

    // Null once the caster is gone, which EnsureUnit handles. The guid below stays valid either way,
    // so a caster that despawned before this fired keeps its bare number - the honest answer.
    s.EnsureUnit(aura->GetCaster());

    // trace.py fills skipped fields back in on load, keep its defaults in step with what's skipped here
    std::string fields = "\"d\":" + std::to_string(key);
    fields += ",\"s\":" + std::to_string(state.caster);
    fields += ",\"sp\":" + std::to_string(spellId);
    if (removed)
        fields += ",\"r\":1";
    if (stacks != 1)
        fields += ",\"st\":" + std::to_string(stacks);
    fields += ",\"dur\":" + std::to_string(duration);
    if (!state.positive)
        fields += ",\"p\":0";

    s.Emit(now, "aura", fields);
}

static std::unordered_set<uint32> const DROPPED_UNTARGETED_PROCS = {
    379, 1784, 2895, 3025, 3738, 5302, 6150, 7000, 7376, 7381, 8145, 8146,
    8512, 8515, 8875, 9635, 12536, 12677, 12964, 12970, 13376, 14181, 15258, 15271,
    15290, 15571, 16191, 16246, 16280, 16870, 16886, 16944, 16949, 16954, 16959, 16961,
    17057, 17099, 17206, 17208, 17209, 17210, 17211, 17212, 17214, 17215, 17216, 17217,
    17218, 17219, 17220, 17221, 17222, 17223, 17941, 18461, 18728, 18730, 18737, 18738,
    18739, 18740, 19007, 19579, 19580, 19581, 19582, 19589, 19591, 19596, 19615, 20053,
    20132, 20168, 20267, 20268, 20272, 20719, 20782, 20784, 21156, 21178, 23602, 23690,
    23880, 23885, 24406, 24864, 24866, 24899, 24900, 24905, 24907, 24932, 24948, 25228,
    26888, 27792, 27795, 27827, 28093, 28682, 29077, 29131, 29178, 29442, 29594, 29763,
    30023, 30147, 30148, 30149, 30294, 30708, 31786, 31834, 31930, 31980, 32186, 32216,
    32233, 32409, 32553, 32592, 32612, 32845, 32850, 32851, 32982, 33110, 33151, 33388,
    33391, 33757, 33778, 33867, 34027, 34075, 34084, 34090, 34091, 34123, 34299, 34471,
    34501, 34666, 34667, 34675, 34720, 34837, 34846, 34902, 34903, 34904, 34936, 34947,
    34952, 34953, 34956, 34957, 34958, 35009, 35061, 35099, 35386, 35548, 35695, 35696,
    35697, 35706, 36032, 36491, 39897, 39957, 41425, 41967, 42651, 42845, 42938, 43263,
    43836, 44401, 44450, 44544, 44797, 44949, 45242, 45904, 46585, 46916, 47283, 47570,
    47755, 47804, 47822, 47834, 48076, 48090, 48108, 48153, 48289, 48396, 48418, 48420,
    48421, 48422, 48466, 48503, 48517, 48518, 48537, 49575, 49868, 50163, 50227, 50297,
    50421, 50422, 50449, 50475, 50480, 50590, 50622, 50871, 50872, 51124, 51178, 51206,
    51637, 51996, 52150, 52384, 52437, 52648, 52759, 52858, 52874, 52985, 53000, 53022,
    53184, 53198, 53205, 53220, 53257, 53358, 53365, 53390, 53397, 53398, 53403, 53412,
    53451, 53481, 53485, 53506, 53512, 53555, 53646, 53651, 53817, 54149, 54153, 54171,
    54181, 54197, 54277, 54278, 54404, 54425, 54445, 54508, 54566, 54661, 54741, 54815,
    54817, 54818, 54824, 54828, 54830, 54845, 54879, 54922, 54928, 54929, 54937, 54940,
    55151, 55166, 55195, 55283, 55345, 55379, 55380, 55381, 55382, 55433, 55437, 55439,
    55445, 55446, 55451, 55453, 55475, 55566, 55637, 55640, 55672, 55679, 55687, 55689,
    55775, 55776, 56235, 56242, 56246, 56363, 56368, 56382, 56416, 56446, 56453, 56529,
    56635, 56801, 56803, 56817, 56826, 56830, 57318, 57319, 57458, 57475, 57516, 57522,
    57531, 57627, 57663, 57669, 57722, 57761, 57855, 57857, 57866, 57870, 57877, 57881,
    57894, 57903, 57924, 57925, 57937, 57947, 57954, 57955, 57958, 57961, 57985, 57987,
    58009, 58033, 58038, 58039, 58059, 58063, 58070, 58094, 58095, 58096, 58097, 58098,
    58107, 58227, 58228, 58357, 58362, 58366, 58368, 58370, 58374, 58381, 58385, 58427,
    58428, 58433, 58578, 58613, 58643, 58646, 58647, 58655, 58656, 58670, 58671, 58676,
    58680, 58735, 58736, 58740, 58749, 58750, 58753, 58754, 58757, 58761, 58765, 58774,
    58777, 58792, 58831, 58832, 58833, 58834, 58836, 58876, 58887, 58888, 58889, 58904,
    58914, 59000, 59052, 59072, 59117, 59118, 59219, 59289, 59309, 59578, 59620, 59626,
    59628, 59630, 59667, 59891, 60062, 60064, 60065, 60097, 60200, 60202, 60229, 60233,
    60314, 60437, 60492, 60494, 60503, 60547, 60549, 60551, 60553, 60566, 60567, 60568,
    60569, 60694, 60766, 60795, 60828, 61013, 61017, 61132, 61138, 61261, 61654, 61683,
    61686, 61688, 61777, 61792, 61851, 61889, 61914, 61922, 61987, 61988, 62039, 62069,
    62071, 62126, 62132, 62135, 62157, 62188, 62210, 62293, 62295, 62336, 62371, 62388,
    62438, 62449, 62462, 62470, 62527, 62590, 62600, 62606, 62681, 62712, 62758, 62760,
    62762, 62765, 62800, 62801, 62836, 62861, 62970, 62971, 63023, 63025, 63055, 63066,
    63067, 63068, 63091, 63106, 63167, 63218, 63223, 63229, 63235, 63244, 63249, 63252,
    63254, 63268, 63271, 63279, 63280, 63283, 63302, 63320, 63321, 63334, 63343, 63355,
    63375, 63521, 63536, 63570, 63611, 63701, 63711, 63725, 63734, 63752, 63848, 63881,
    63944, 63962, 63984, 63992, 64002, 64126, 64133, 64155, 64233, 64290, 64292, 64371,
    64372, 64397, 64411, 64417, 64420, 64421, 64428, 64434, 64435, 64464, 64679, 64701,
    64708, 64713, 64739, 64741, 64748, 64765, 64772, 64790, 64823, 64848, 64859, 64861,
    64868, 64883, 64907, 64911, 64913, 64937, 64951, 64963, 64969, 64998, 65000, 65003,
    65004, 65006, 65014, 65019, 65024, 65029, 65037, 65116, 65120, 65134, 65156, 65158,
    65159, 65182, 65220, 65264, 66200, 66233, 66235, 66802, 66803, 66830, 66923, 67116,
    67117, 67177, 67178, 67180, 67181, 67210, 67215, 67218, 67223, 67224, 67242, 67243,
    67351, 67355, 67358, 67360, 67364, 67371, 67383, 67385, 67388, 67391, 67512, 67513,
    67544, 67545, 67603, 67604, 67622, 67623, 67631, 67669, 67671, 67696, 67703, 67708,
    67713, 67750, 67759, 67772, 67773, 68066, 68127, 68128, 68130, 68164, 68251, 68285,
    68361, 68496, 69366, 69369, 70654, 70657, 70721, 70725, 70728, 70747, 70753, 70757,
    70760, 70769, 70804, 70806, 70829, 70840, 70845, 70849, 70855, 70893, 70908, 70947,
    71007, 71069, 71072, 71165, 71167, 71401, 71403, 71570, 71575, 72734, 72752, 72957,
    75447, 75999,
};

void NoteCast(Unit* caster, SpellInfo const* spell, Unit* target, uint32 castTimeMs, bool triggered)
{
    if (!Active() || !caster || !spell)
        return;

    ObsSession* session = SessionFor(caster);
    if (!session)
        return;

    ObsSession& s = *session;

    // Same instance is not the same pull: a Hodir trace picked up 253 casts from a Freya-area mob two
    // rooms away and none at all from its own raid. The roster, its pets and totems, and whatever is
    // being watched are the pull; everything else on the map is somebody else's.
    bool relevant = false;
    bool fromRaid = false;
    if (caster->IsPlayer())
        relevant = fromRaid = s.Tracks(caster);
    else if (s.watched.count(caster->GetGUID()))
        relevant = true;
    else if (Unit* owner = caster->GetOwner())
        relevant = fromRaid = owner->IsPlayer() && s.Tracks(owner);

    if (!relevant)
        return;

    if (fromRaid && triggered && !target && DROPPED_UNTARGETED_PROCS.count(spell->Id))
        return;

    s.EnsureUnit(caster);
    s.EnsureUnit(target);
    s.EnsureSpell(spell->Id);

    // trace.py fills skipped fields back in on load, keep its defaults in step with what's skipped here
    std::string fields = "\"s\":" + std::to_string(GuidKey(caster->GetGUID()));
    fields += ",\"sp\":" + std::to_string(spell->Id);
    if (target)
        fields += ",\"tgt\":" + std::to_string(GuidKey(target->GetGUID()));
    if (castTimeMs)
        fields += ",\"ct\":" + std::to_string(castTimeMs);
    // Written only when set, the way a move omits hpr/hms off anything but a wait, so the ability
    // casts this channel exists for stay the cheap case.
    if (triggered)
        fields += ",\"tr\":1";

    s.Emit(getMSTime(), "cast", fields);
}

void NoteDeath(Unit* unit, Unit* killer)
{
    if (!Active() || !unit || !unit->IsPlayer())
        return;

    ProbeTarget probe(unit);
    if (!probe)
        return;

    ObsSession& s = probe.Session();
    uint32 const now = getMSTime();
    uint64 const key = GuidKey(unit->GetGUID());
    BotTrace& trace = s.bots[key];

    // One death can get here twice. An aura that kills its owner when it comes off - Yogg's Insane -
    // is stripped by Unit::Kill, calls Unit::Kill again, and that nested kill fires this hook before
    // the outer one does. Both land in one world tick, which a real second death never can.
    uint64 const tick = GameTime::GetGameTimeMS().count();
    if (trace.deathTick == tick)
        return;
    trace.deathTick = tick;

    // The pass the bot died in is the one worth reading and nothing else will close it.
    s.FlushTick(key, trace);

    uint64 const blowSource = trace.killBlowTick == tick ? trace.killBlowSource : 0;
    uint32 const blowAmount = trace.killBlowTick == tick ? trace.killBlowAmount : 0;

    // The nested kill names the victim as its own killer, but the hit that started the outer one is
    // already here: only a lethal blow is kept, so its source is what killed the bot.
    uint64 killerKey = killer ? GuidKey(killer->GetGUID()) : 0;
    if (killer == unit && blowAmount && blowSource && blowSource != key)
        killerKey = blowSource;

    std::string fields = "\"g\":" + std::to_string(key);
    fields += ",\"killer\":" + std::to_string(killerKey);
    fields += ",\"x\":" + Num(unit->GetPositionX());
    fields += ",\"y\":" + Num(unit->GetPositionY());
    fields += ",\"z\":" + Num(unit->GetPositionZ());

    std::string dist = "{";
    bool firstDist = true;
    for (ObjectGuid guid : s.watched)
    {
        Creature* creature = s.map ? s.map->GetCreature(guid) : nullptr;
        if (!creature || !creature->IsInWorld())
            continue;

        if (!firstDist)
            dist += ",";
        firstDist = false;
        dist += "\"" + std::to_string(GuidKey(guid)) + "\":" + Num(unit->GetExactDist(creature));
    }
    dist += "}";
    fields += ",\"dist\":" + dist;

    // Read from the tracked set, never from the unit. Unit::Kill calls RemoveAllAurasOnDeath long
    // before OnUnitDeath fires, so by the time this runs the only things still applied are passives and
    // death-persistent auras - which is why v3 death records listed 57 talents and no boss debuff.
    // Anything dropped inside the grace window is still reported, flagged with when it came off.
    std::string auras = "[";
    bool firstAura = true;
    for (auto const& entry : trace.auras)
    {
        AuraState const& state = entry.second;
        if (state.removedMs && getMSTimeDiff(state.removedMs, now) > OBS_DEATH_AURA_GRACE_MS)
            continue;

        if (!firstAura)
            auras += ",";
        firstAura = false;
        auras += "[" + std::to_string(entry.first);
        auras += "," + std::to_string(state.stacks);
        auras += "," + std::to_string(state.duration);
        auras += "," + std::to_string(state.caster);
        auras += "," + std::to_string(state.appliedMs ? s.Stamp(state.appliedMs) : int64(-1));
        auras += "," + std::to_string(state.removedMs ? s.Stamp(state.removedMs) : int64(-1));
        auras += "," + std::string(state.positive ? "1" : "0");
        auras += "]";

        s.EnsureSpell(entry.first);
    }
    auras += "]";
    fields += ",\"auras\":" + auras;

    // Trimmed here as well as on push: the ring only ever loses its front when something new arrives,
    // so a bot that goes untouched for a minute and then dies would otherwise report the hits that
    // landed a minute ago as though they were the ones that killed it. Chronological, because the
    // question a rewind answers is what came last, not what hit hardest.
    std::vector<DamageEntry> rewind;
    for (DamageEntry const& entry : trace.damage)
        if (getMSTimeDiff(entry.ms, now) <= g_cfg.deathRewindMs)
            rewind.push_back(entry);

    std::sort(rewind.begin(), rewind.end(),
              [](DamageEntry const& a, DamageEntry const& b) { return a.ms < b.ms; });

    std::string rewindJson = "[";
    for (std::size_t i = 0; i < rewind.size(); ++i)
    {
        if (i)
            rewindJson += ",";
        rewindJson += "[" + std::to_string(s.Stamp(rewind[i].ms));
        rewindJson += "," + std::to_string(rewind[i].source);
        rewindJson += "," + std::to_string(rewind[i].spellId);
        rewindJson += "," + std::to_string(rewind[i].amount);
        rewindJson += "]";

        s.EnsureSpell(rewind[i].spellId);
    }
    rewindJson += "]";
    fields += ",\"rewind\":" + rewindJson;

    if (blowAmount)
    {
        fields += ",\"blow\":[" + std::to_string(blowSource);
        fields += "," + std::to_string(blowAmount) + "]";
    }

    // Both of these reach Unit::Kill without passing DealDamage, so there is no blow to point at and
    // `killer` is the bot itself. Saying which one it was is the difference between a death worth
    // reading and one that should never have been counted.
    if (!blowAmount && killer == unit)
        fields += trace.scriptedWipe ? ",\"cause\":\"reset\"" : ",\"cause\":\"self\"";

    trace.killBlowSource = 0;
    trace.killBlowAmount = 0;
    trace.killBlowTick = 0;
    trace.scriptedWipe = false;

    if (trace.lastHpMs)
    {
        fields += ",\"hplast\":[" + Num(trace.lastHpPct);
        fields += "," + std::to_string(s.Stamp(trace.lastHpMs)) + "]";
    }

    // One row per verdict per distinct pass, carrying how many passes running produced it. A raw list
    // of every verdict ran to 1300 entries and made up most of the record; the passes repeat verbatim,
    // so this collapses to a handful of rows with the interleaving order intact.
    std::string acts = "[";
    bool firstAct = true;
    for (TickRecord const& record : trace.ticks)
    {
        for (TickEntry const& entry : record.entries)
        {
            if (!firstAct)
                acts += ",";
            firstAct = false;
            acts += "[" + std::to_string(s.Stamp(record.firstMs));
            acts += "," + std::to_string(s.Stamp(record.lastMs));
            acts += "," + Quoted(entry.action);
            acts += "," + Num(entry.relevance);
            acts += "," + Quoted(entry.veto ? "VETO:" + entry.verdict : entry.verdict);
            acts += "," + std::to_string(record.repeats);
            acts += "]";
        }
    }
    acts += "]";
    fields += ",\"acts\":" + acts;

    if (trace.hasMove)
    {
        std::string move = "{\"x\":" + Num(trace.lastMoveX);
        move += ",\"y\":" + Num(trace.lastMoveY);
        move += ",\"z\":" + Num(trace.lastMoveZ);
        move += ",\"by\":" + Quoted(trace.lastMoveBy);
        move += ",\"arrived\":" +
                std::string(unit->GetExactDist2d(trace.lastMoveX, trace.lastMoveY) < 3.0f ? "1" : "0");
        move += "}";
        fields += ",\"lastmove\":" + move;
    }

    s.Emit(now, "death", fields);
    s.Flush();
}
}  // namespace RaidObs
