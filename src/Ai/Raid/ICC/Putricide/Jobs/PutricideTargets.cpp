/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideTargets.h"

#include <algorithm>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "PutricideStands.h"
#include "PutricideState.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccPutricide
{
namespace
{
constexpr float BRAKE_CAP = 0.9f;
constexpr float BRAKE_RELEASE = 0.8f;
constexpr float GATE_PHASE1_PCT = 84.0f;
constexpr float GATE_PHASE2_PCT = 37.0f;
constexpr float GATE_OPEN_PCT = 83.0f;
constexpr uint32 BOSS_LOSS_MIN_MS = 5000;
constexpr float TRANSITION_PHASE1_PCT = 80.0f;
constexpr float TRANSITION_PHASE2_PCT = 35.0f;
constexpr uint32 GATE_ENERGY_CAP_MS = 45000;
constexpr uint32 GATE_HOLD_CAP_MS = 120000;
constexpr uint32 GATE_ADD_CAP_MS = 60000;
constexpr uint32 GATE_DRIVER_ENERGY = 90;
constexpr uint32 EXPERIMENT_LANDS_MS = 8500;
constexpr int32 EXPERIMENT_LEAD_MS = 10000;
constexpr int32 EXPERIMENT_LATE_MS = 10000;
constexpr float PUSH_START_SLACK_MS = 2000.0f;
constexpr float PUSH_KEEP_SLACK_MS = -1500.0f;
constexpr float PUSH_LEAD_CAP_MS = 30000.0f;
constexpr float PUSH_COMMIT_PCT = 0.6f;
constexpr uint32 EXPERIMENT_FIRST_MS = 30000;
constexpr uint32 EXPERIMENT_EVERY_MS = 35000;
constexpr uint32 TRANSITION_DELAY_MS = 24000;
constexpr uint32 HEROIC_TRANSITION_DELAY_MS = 25000;

struct TargetMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, Unit*> picks;
};

bool IsPpUnit(Unit* unit)
{
    uint32 const entry = unit ? unit->GetEntry() : 0;
    return entry == NPC_PP_PUTRICIDE || entry == NPC_PP_VOLATILE_OOZE || entry == NPC_PP_GAS_CLOUD;
}

bool NearTransition(PpState const& st)
{
    if (st.passive)
        return false;

    if (st.phase == 1)
        return st.healthPct <= GATE_PHASE1_PCT;

    return st.phase == 2 && st.healthPct <= GATE_PHASE2_PCT;
}

uint32 NextExperimentMs(PpState const& st)
{
    uint32 due = st.experimentMs ? st.experimentMs + EXPERIMENT_EVERY_MS : st.engageMs + EXPERIMENT_FIRST_MS;
    bool const delayed = st.phase2Ms && (!st.experimentMs || static_cast<int32>(st.phase2Ms - st.experimentMs) > 0);
    if (delayed)
        due += TRANSITION_DELAY_MS + (st.heroic ? HEROIC_TRANSITION_DELAY_MS : 0);

    return due;
}

float BossLossPerMs(PpState const& st)
{
    return st.bossLossMs >= BOSS_LOSS_MIN_MS ? static_cast<float>(st.bossLossHp) / static_cast<float>(st.bossLossMs)
                                             : 0.0f;
}

float PctToCrossing(PpState const& st)
{
    return std::max(0.0f, st.healthPct - (st.phase == 1 ? TRANSITION_PHASE1_PCT : TRANSITION_PHASE2_PCT));
}

int32 PushLeadMs(PpState const& st)
{
    float const rate = BossLossPerMs(st);
    if (rate <= 0.0f || !st.bossMaxHealth)
        return EXPERIMENT_LEAD_MS;

    float const left = PctToCrossing(st) / 100.0f * static_cast<float>(st.bossMaxHealth);
    float const slack = st.gate.Get() == PpGate::Push ? PUSH_KEEP_SLACK_MS : PUSH_START_SLACK_MS;
    return static_cast<int32>(std::min(left / rate + slack, PUSH_LEAD_CAP_MS));
}

bool ExperimentRunning(PpState const& st, uint32 now)
{
    auto const holds = [now](Add const& add) { return getMSTimeDiff(add.bornMs, now) < GATE_ADD_CAP_MS; };
    return std::any_of(st.oozes.begin(), st.oozes.end(), holds) ||
           std::any_of(st.clouds.begin(), st.clouds.end(), holds);
}

bool ExperimentAhead(PpState const& st, uint32 now, bool capped)
{
    if (st.experimentMs && getMSTimeDiff(st.experimentMs, now) < EXPERIMENT_LANDS_MS)
        return true;

    if (capped || (st.gate.Get() == PpGate::Push && PctToCrossing(st) <= PUSH_COMMIT_PCT))
        return false;

    int32 const untilDue = static_cast<int32>(NextExperimentMs(st) - now);
    return untilDue > -EXPERIMENT_LATE_MS && untilDue < PushLeadMs(st);
}

bool DriverSaving(PpState const& st, bool heroic)
{
    return heroic && st.phase == 1 && !st.abomination.IsEmpty() && st.abomEnergy < GATE_DRIVER_ENERGY;
}

Add const* AddOf(std::vector<Add> const& adds, ObjectGuid guid)
{
    for (Add const& add : adds)
        if (add.guid == guid)
            return &add;

    return nullptr;
}

Unit* ResolveTarget(PlayerbotAI* botAI, PpState const& st, Creature* boss)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if ((!tank && !IsRaidDpsBot(bot)) || RiddenAbomination(bot) || bot->GetGUID() == st.driver.Get())
        return nullptr;

    bool const holder = IsHolder(bot, st);
    bool const braked = st.brake.count(bot->GetGUID()) != 0;
    if (holder && !st.passive)
    {
        NoteDerived(bot, "pp.target", "boss");
        return boss;
    }

    if (!holder)
        if (Unit* skull = GetRaidHumanSkull(botAI, &IsPpUnit))
        {
            if (!braked || skull != boss)
            {
                NoteDerived(bot, "pp.target", "skull");
                return skull;
            }
        }

    Creature* ooze = KillPick(bot, st.oozes);
    Creature* cloud = KillPick(bot, st.clouds);
    bool const ranged = PlayerbotAI::IsRanged(bot);
    float const reach = PpRangedReach(bot);
    if (ranged && ooze && bot->GetExactDist(ooze) > reach)
        ooze = nullptr;
    if (ranged && cloud && bot->GetExactDist(cloud) > reach)
        cloud = nullptr;

    Unit* fallback = braked ? nullptr : boss;
    if (bot->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_OOZE_VARIABLE, bot)))
    {
        NoteDerived(bot, "pp.target", ooze ? "variable ooze" : "variable boss");
        return ooze ? ooze : fallback;
    }

    if (bot->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_GAS_VARIABLE, bot)))
    {
        NoteDerived(bot, "pp.target", cloud ? "variable cloud" : "variable boss");
        return cloud ? static_cast<Unit*>(cloud) : fallback;
    }

    if (Creature* fresh = FreshCloud(st, bot))
    {
        NoteDerived(bot, "pp.target", "cloud");
        return fresh;
    }

    if (ooze)
    {
        NoteDerived(bot, "pp.target", "ooze");
        return ooze;
    }

    if (cloud)
    {
        Add const* add = AddOf(st.clouds, cloud->GetGUID());
        bool const leave = !ranged && add && !CloudHittable(st, *add) && add->victim != bot->GetGUID();
        if (!leave)
        {
            NoteDerived(bot, "pp.target", "cloud");
            return cloud;
        }
    }

    NoteDerived(bot, "pp.target", braked ? "brake" : "boss");
    return fallback;
}

Creature* HeldBoss(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    PpState const* st = LiveState(botAI, &boss);
    return st && IsPpGateHolding(*st) && st->brake.count(botAI->GetBot()->GetGUID()) ? boss : nullptr;
}

std::vector<Creature*> MinionsOn(Player* bot, Unit* target)
{
    std::vector<Creature*> out;
    for (Unit* controlled : bot->m_Controlled)
    {
        Creature* minion = controlled ? controlled->ToCreature() : nullptr;
        if (minion && !minion->IsTotem() && EncounterHelpers::IsControllableMinion(minion) &&
            minion->GetVictim() == target)
            out.push_back(minion);
    }

    return out;
}

void UpdateGateState(PpState& st, bool heroic, uint32 now)
{
    if ((!heroic && st.phase == 1) || !NearTransition(st))
    {
        st.gateSinceMs = 0;
        st.gate = PpGate::Off;
        return;
    }

    if (!st.gateSinceMs)
        st.gateSinceMs = now;

    if (st.phase == 1 && st.healthPct > GATE_OPEN_PCT && NoAdd(st))
    {
        st.gate = PpGate::Open;
        return;
    }

    bool const capped = getMSTimeDiff(st.gateSinceMs, now) >= GATE_HOLD_CAP_MS;
    if (!capped && ExperimentRunning(st, now))
        st.gate = PpGate::HoldAdd;
    else if (ExperimentAhead(st, now, capped))
        st.gate = PpGate::HoldExperiment;
    else if (getMSTimeDiff(st.gateSinceMs, now) < GATE_ENERGY_CAP_MS && DriverSaving(st, heroic))
        st.gate = PpGate::HoldEnergy;
    else
        st.gate = PpGate::Push;
}
}

void UpdateGate(PpState& st, bool heroic, uint32 now)
{
    UpdateGateState(st, heroic, now);
    st.raidOnHim = !st.passive && NoAdd(st) && !IsPpGateHolding(st);
}

bool IsPpGateHolding(PpState const& st)
{
    PpGate const gate = st.gate.Get();
    return gate == PpGate::HoldAdd || gate == PpGate::HoldExperiment || gate == PpGate::HoldEnergy;
}

void UpdateBrake(PpState& st, Player* bot, Creature* boss)
{
    bool hold = false;
    Unit* holder = boss->GetVictim();
    if (!holder)
        holder = MemberOf(bot, st.phase == 3 ? st.lastTank : st.waiter.Get());

    if (IsDutyBot(bot) && !PlayerbotAI::IsHeal(bot) && holder && holder != bot && !RiddenAbomination(bot))
    {
        float const top = boss->GetThreatMgr().GetThreat(holder);
        float const own = boss->GetThreatMgr().GetThreat(bot);
        float const share = st.brake.count(bot->GetGUID()) ? BRAKE_RELEASE : BRAKE_CAP;
        hold = IsPpGateHolding(st) || (top > 0.0f && own > 0.0f && own >= share * top);
    }

    if (hold)
        st.brake.insert(bot->GetGUID());
    else
        st.brake.erase(bot->GetGUID());
}

Unit* GetPpTarget(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    PpState const* st = LiveState(botAI, &boss);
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

bool IsPpBraked(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    return st && st->brake.count(botAI->GetBot()->GetGUID());
}

bool IsPpMinionOnHeldBoss(PlayerbotAI* botAI)
{
    Creature* boss = HeldBoss(botAI);
    return boss && !MinionsOn(botAI->GetBot(), boss).empty();
}

bool StopPpMinionsOnHeldBoss(PlayerbotAI* botAI)
{
    Creature* boss = HeldBoss(botAI);
    if (!boss)
        return false;

    std::vector<Creature*> const minions = MinionsOn(botAI->GetBot(), boss);
    Unit* pick = minions.empty() ? nullptr : GetPpTarget(botAI);
    for (Creature* minion : minions)
        if (!pick || pick == boss || !EncounterHelpers::CommandPetAttack(minion, pick))
            minion->AttackStop();

    return !minions.empty();
}

namespace
{
std::vector<uint32> PetBuffs(Pet* pet)
{
    std::vector<uint32> buffs;
    for (uint8 pos = 0; pos < pet->GetPetAutoSpellSize(); ++pos)
    {
        uint32 const spellId = pet->GetPetAutoSpellOnPos(pos);
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && info->IsPositive() && pet->HasSpell(spellId))
            buffs.push_back(spellId);
    }

    return buffs;
}
}

bool IsPpPetHeld(PlayerbotAI* botAI)
{
    if (!IsDutyBot(botAI->GetBot()))
        return false;

    if (GetPpBoss(botAI))
    {
        PpState const* st = LiveState(botAI);
        return !st || !st->petsFree.Get();
    }

    PpOpening const* op = OpeningState(botAI);
    return op && op->ready && PpLeaderInLab(botAI);
}

bool IsPpPetBuffing(Player* bot)
{
    Pet* pet = bot->GetPet();
    return pet && pet->IsAlive() && !PetBuffs(pet).empty();
}

bool HoldPpPetBuffs(Player* bot, bool held, std::vector<uint32>& heldBuffs)
{
    Pet* pet = bot->GetPet();
    if (!pet || !pet->IsAlive())
        return false;

    if (held)
    {
        std::vector<uint32> const buffs = PetBuffs(pet);
        for (uint32 const spellId : buffs)
        {
            pet->ToggleAutocast(sSpellMgr->GetSpellInfo(spellId), false);
            if (std::find(heldBuffs.begin(), heldBuffs.end(), spellId) == heldBuffs.end())
                heldBuffs.push_back(spellId);
        }

        if (!buffs.empty())
            NoteDerived(bot, "pp.petbuffs", "held");

        return !buffs.empty();
    }

    if (heldBuffs.empty())
        return false;

    for (uint32 const spellId : heldBuffs)
        if (SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId))
            if (pet->HasSpell(spellId))
                pet->ToggleAutocast(info, true);

    heldBuffs.clear();
    NoteDerived(bot, "pp.petbuffs", "free");
    return true;
}
}
