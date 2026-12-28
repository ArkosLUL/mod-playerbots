/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionTanks.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <tuple>

#include "HalionAdds.h"
#include "HalionBall.h"
#include "HalionCommon.h"
#include "HalionHeals.h"
#include "HalionPredict.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSData.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
enum class Need : uint8
{
    None,
    Low,
    Death,
    Breath,
    Handover,
    Volley,
    Step,
    Inferno
};

constexpr std::array<char const*, 8> NEED_TEXTS = {"",
                                                   "you are low",
                                                   "his next hits would kill you",
                                                   "his breath is coming",
                                                   "Halion wakes with nobody else on him",
                                                   "the beams are about to fire",
                                                   "your dragon hits harder now",
                                                   "the Living Inferno is on you"};

constexpr float LOW_PCT = 40.0f;
constexpr float LOW_HARD_PCT = 65.0f;
constexpr float BREATH_HEROIC_PCT = 70.0f;
constexpr float BREATH_NORMAL_PCT = 50.0f;
constexpr float LAST_RESORT_PCT = 25.0f;
constexpr float DESPERATE_PCT = 30.0f;
constexpr float DESPERATE_HARD_PCT = 45.0f;
constexpr uint32 OPENING_MS = 10000;
constexpr uint32 HANDOVER_BIG_MS = 3000;
constexpr uint32 HANDOVER_SMALL_MS = 16000;
constexpr float VOLLEY_AHEAD = 3.0f;
constexpr float VOLLEY_BEGUN = -1.0f;
constexpr uint32 HARD_STEP = 7;
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr float DOOR_WITHIN = 14.0f;
constexpr float DOOR_EARLY = 2.0f;
constexpr float PRE_HEAL_ENTRY = 6.0f;
constexpr uint32 DOOR_EMBERS = 3;
constexpr float SACRIFICE_MIN_PCT = 50.0f;
constexpr float SACRIFICE_HEALER_PCT = 90.0f;
constexpr float EXTERNAL_EARLY_PCT = 80.0f;
constexpr float PRE_HEAL_VOLLEY = 5.0f;
constexpr float PRE_HEAL_WAKE_PCT = 52.5f;
constexpr uint32 PRE_HEAL_WAKE_MS = 10000;
constexpr float HEAL_REACH = 39.0f;
constexpr float CARRIER_FROM_PCT = 95.0f;
constexpr uint32 SPELL_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_GUARDIAN_SPIRIT = 47788;
constexpr uint32 SPELL_HAND_OF_SACRIFICE = 6940;
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;
constexpr uint32 SPELL_DIVINE_PROTECTION = 498;
constexpr uint32 SPELL_FORBEARANCE = 25771;
constexpr uint32 SPELL_AVENGING_WRATH_MARKER = 61987;
constexpr float WAKE_AHEAD = 2.0f;
constexpr int32 HELPER_REACT_MS = 300;

struct Cut
{
    uint32 spellId = 0;
    char const* name = nullptr;
};

constexpr std::array<Cut, 4> CUTS = {{{871, "shield wall"},
                                      {SPELL_DIVINE_PROTECTION, "divine protection"},
                                      {22812, "barkskin"},
                                      {48792, "icebound fortitude"}}};

bool Holds(HalionState const& state, Player* player)
{
    HalionDragon const& dragon = DragonIn(state, RealmOf(player));
    return dragon.active && dragon.victim == player->GetGUID() && IsTankPlayer(player);
}

bool HitsHard(HalionState const& state, Player* tank, uint32 now)
{
    RsHalionPlan::RaidSize const size = SizeOf(tank);
    return size.big && size.heroic &&
           (state.stage != HalionStage::Physical || getMSTimeDiff(state.startedMs, now) < OPENING_MS);
}

bool WakesOnHim(HalionState const& state, Player* tank)
{
    return state.stage == HalionStage::Twilight && DutyOf(state, tank) == Duty::PhysicalTank &&
           RealmOf(tank) == HalionRealm::Physical && state.pace.changes && state.pace.changeIn <= WAKE_AHEAD;
}

Need NeedOf(HalionState const& state, Player* tank, uint32 now)
{
    if (WakesOnHim(state, tank))
        return Need::Handover;

    if (!Holds(state, tank))
        return Need::None;

    HalionRealm const realm = RealmOf(tank);
    HalionDragon const& dragon = DragonIn(state, realm);
    float const pct = tank->GetHealthPct();
    bool const hard = HitsHard(state, tank, now);
    if (IsHalionDeathDue(state, tank))
        return Need::Death;

    if (pct < (hard ? LOW_HARD_PCT : LOW_PCT))
        return Need::Low;

    RsHalionPlan::RaidSize const size = SizeOf(tank);
    if (state.stage == HalionStage::Both && realm == HalionRealm::Physical &&
        getMSTimeDiff(dragon.activeMs, now) < (size.big ? HANDOVER_BIG_MS : HANDOVER_SMALL_MS))
        return Need::Handover;

    if (realm == HalionRealm::Physical && InfernoComes(state, tank, now))
        return Need::Inferno;

    if (dragon.breathing && pct < (size.heroic ? BREATH_HEROIC_PCT : BREATH_NORMAL_PCT))
        return Need::Breath;

    if ((realm == HalionRealm::Physical ? state.physicalStep : state.twilightStep) >= HARD_STEP)
        return Need::Step;

    if (realm == HalionRealm::Twilight)
    {
        float const startsIn = VolleyOf(state, now).startsIn;
        if (startsIn <= VOLLEY_AHEAD && startsIn >= VOLLEY_BEGUN)
            return Need::Volley;
    }

    return dragon.breathing && hard ? Need::Breath : Need::None;
}

bool HelpsOnlyBySwing(HalionState const& state, Player* tank, Need need)
{
    return need != Need::Breath && (need != Need::Death || !DragonIn(state, RealmOf(tank)).breathing);
}

bool CutsHits(Player* tank)
{
    return std::any_of(CUTS.begin(), CUTS.end(), [tank](Cut const& cut) { return tank->HasAura(cut.spellId); });
}

Cut const* ReadyCut(PlayerbotAI* botAI, Player* tank)
{
    if (CutsHits(tank))
        return nullptr;

    for (Cut const& cut : CUTS)
    {
        SpellInfo const* info = tank->HasSpell(cut.spellId) ? sSpellMgr->GetSpellInfo(cut.spellId) : nullptr;
        bool const locked = cut.spellId == SPELL_DIVINE_PROTECTION &&
                            (tank->HasAura(SPELL_FORBEARANCE) || tank->HasAura(SPELL_AVENGING_WRATH_MARKER));
        if (info && !locked && botAI->CanCastSpell(cut.spellId, tank) &&
            info->CalcPowerCost(tank, info->GetSchoolMask()) <=
                static_cast<int32>(tank->GetPower(Powers(info->PowerType))))
            return &cut;
    }

    return nullptr;
}

bool IsCovered(HalionState const& state, Player* tank, Need need, uint32 now)
{
    if (!RunningTankDefensive(tank, HelpsOnlyBySwing(state, tank, need), 0))
        return false;

    bool const needsCut = need == Need::Death || (need == Need::Low && HitsHard(state, tank, now));
    return !needsCut || CutsHits(tank);
}

bool SavesForAdds(Player* tank, Need need)
{
    RsHalionPlan::RaidSize const size = SizeOf(tank);
    bool const early = need == Need::Breath || need == Need::Volley || need == Need::Step;
    return size.big && size.heroic && RealmOf(tank) == HalionRealm::Physical && early &&
           ReadyTankDefensiveCount(tank, false) < 2;
}

bool EntryWithin(HalionState const& state, float seconds)
{
    return state.stage == HalionStage::Physical && state.pace.changes && state.pace.changeIn <= seconds;
}

bool AtTheDoor(HalionState const& state, Player* tank, uint32 now)
{
    if (DutyOf(state, tank) != Duty::TwilightTank || RealmOf(tank) != HalionRealm::Physical)
        return false;

    if (EntryWithin(state, DOOR_EARLY))
        return !WaveFalls(state, now) && !state.infernos && state.embers <= DOOR_EMBERS && !HasCombustion(tank);

    return state.stage == HalionStage::Twilight && state.entry == HalionEntry::Tank &&
           RsHalionPlan::Distance(At(tank), state.physical.at) <= DOOR_WITHIN;
}

bool WantsExternal(HalionState const& state, Player* tank, uint32 now)
{
    if (HasExternal(tank))
        return false;

    if (AtTheDoor(state, tank, now))
        return true;

    Need const need = NeedOf(state, tank, now);
    if (need == Need::None || (need == Need::Breath && tank->GetHealthPct() >= BREATH_HEROIC_PCT))
        return false;

    bool const early = need == Need::Volley || need == Need::Inferno;
    if (early && tank->GetHealthPct() >= EXTERNAL_EARLY_PCT && HitsHard(state, tank, now))
        return false;

    bool const bySwing = HelpsOnlyBySwing(state, tank, need);
    bool const ready = !SavesForAdds(tank, need) && ReadyTankDefensiveSpell(tank, bySwing, 0, 0);
    bool const covered = IsCovered(state, tank, need, now);
    if (need == Need::Death && covered)
        return true;

    return (!ready && !covered) ||
           ((need == Need::Low || need == Need::Death) &&
            tank->GetHealthPct() < (HitsHard(state, tank, now) ? DESPERATE_HARD_PCT : DESPERATE_PCT));
}

char const* ExternalSpell(Player* helper, Player* tank)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(helper);
    std::vector<char const*> names;
    if (helper->getClass() == CLASS_PRIEST)
        names = {"pain suppression", "guardian spirit"};
    else if (CanSacrifice(helper))
        names = {"hand of sacrifice"};

    for (char const* name : names)
    {
        uint32 const spellId = ai->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && helper->HasSpell(spellId) && !helper->GetSpellHistory()->HasCooldown(spellId) &&
            helper->IsWithinCombatRange(tank, helper->GetSpellMaxRangeForTarget(tank, info)) &&
            static_cast<int32>(helper->GetPower(POWER_MANA)) >= info->CalcPowerCost(helper, info->GetSchoolMask()) &&
            helper->IsWithinLOSInMap(tank))
            return name;
    }

    return nullptr;
}

Player* PickHelper(HalionState const& state, Player* tank, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    std::tuple<bool, bool, float> bestKey;
    for (Player* member : members)
    {
        if (member == tank || !IsDutyBot(member) || !member->InSamePhase(tank) || state.external.count(member->GetGUID()))
            continue;

        std::tuple<bool, bool, float> const key(member->IsNonMeleeSpellCast(false), member->getClass() == CLASS_PALADIN,
                                                member->GetExactDist(tank));
        if ((!best || key < bestKey) && ExternalSpell(member, tank))
        {
            best = member;
            bestKey = key;
        }
    }

    return best;
}

void FreeHelper(HalionState const& state, Player* helper, Player* tank)
{
    Spell* cast = helper->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (cast && cast->getState() == SPELL_STATE_PREPARING && cast->GetCastTimeRemaining() > HELPER_REACT_MS &&
        IsHalionDeathDue(state, tank))
        helper->InterruptSpell(CURRENT_GENERIC_SPELL);
}

bool WantsPreHeal(HalionState const& state, Player* tank, uint32 now)
{
    Duty const duty = DutyOf(state, tank);
    if (duty == Duty::TwilightTank)
    {
        if (RealmOf(tank) == HalionRealm::Physical)
            return state.stage == HalionStage::Twilight || EntryWithin(state, PRE_HEAL_ENTRY);

        return VolleyOf(state, now).startsIn <= PRE_HEAL_VOLLEY;
    }

    if (duty != Duty::PhysicalTank || RealmOf(tank) != HalionRealm::Physical)
        return false;

    return (state.stage == HalionStage::Twilight && state.twilight.active &&
            state.twilight.healthPct <= PRE_HEAL_WAKE_PCT) ||
           (state.stage == HalionStage::Both && getMSTimeDiff(state.stageMs, now) < PRE_HEAL_WAKE_MS);
}

std::vector<char const*> PreHeals(Player* healer)
{
    switch (healer->getClass())
    {
        case CLASS_PRIEST:
            return {"power word: shield", "renew"};
        case CLASS_DRUID:
            return {"rejuvenation", "lifebloom"};
        case CLASS_SHAMAN:
            return {"riptide"};
        case CLASS_PALADIN:
            return {"sacred shield"};
        default:
            return {};
    }
}

Player* SnaredCarrier(HalionState const& state, Player* healer)
{
    if (RealmOf(healer) != HalionRealm::Twilight || !IsHeroicRaid(healer))
        return nullptr;

    for (auto const& [guid, carrier] : state.carriers)
    {
        Player* player = carrier.realm == HalionRealm::Twilight ? PlayerOf(healer, guid) : nullptr;
        if (!player || player == healer || player->GetHealthPct() >= CARRIER_FROM_PCT)
            continue;

        if (NearestHealerTo(player, false) == healer)
            return player;
    }

    return nullptr;
}

bool LacksPreHeal(PlayerbotAI* botAI, Player* tank, std::string const& name)
{
    if (name == "power word: shield")
        return !tank->HasAura(SPELL_WEAKENED_SOUL) && !botAI->HasAura(name, tank);

    return !botAI->HasAura(name, tank, false, true);
}
}

void UpdateExternals(HalionState& state, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::vector<ObjectGuid> done;
    for (auto const& [helper, tank] : state.external)
    {
        Player* caster = PlayerOf(bot, helper);
        Player* target = PlayerOf(bot, tank);
        if (!caster || !target || !caster->InSamePhase(target) || !WantsExternal(state, target, now) ||
            !ExternalSpell(caster, target))
            done.push_back(helper);
    }

    for (ObjectGuid const& guid : done)
        state.external.erase(guid);

    for (Player* tank : members)
    {
        bool dealt = false;
        for (auto const& [helper, helped] : state.external)
            dealt = dealt || helped == tank->GetGUID();

        if (dealt || !IsTankPlayer(tank) || !WantsExternal(state, tank, now))
            continue;

        if (Player* helper = PickHelper(state, tank, members))
        {
            state.external.Set(helper->GetGUID(), tank->GetGUID());
            FreeHelper(state, helper, tank);
        }
    }
}

void CallHumanTanks(HalionState& state, Player* sender, std::vector<Player*> const& members, uint32 now)
{
    if (getMSTimeDiff(state.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    state.humanCallMs = now;
    for (Player* member : members)
    {
        if (IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        Need const need = NeedOf(state, member, now);
        uint32 const spellId =
            need != Need::None ? ReadyTankDefensiveSpell(member, HelpsOnlyBySwing(state, member, need), 0, 0) : 0;
        if (spellId)
            CallHumanTankDefensive(sender, member, spellId, 0, NEED_TEXTS[static_cast<std::size_t>(need)],
                                   "hal.humancall");
    }
}

uint32 GetHalionTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot))
        return 0;

    uint32 const now = getMSTime();
    Need const need = NeedOf(*state, bot, now);
    if (need != Need::None && !SavesForAdds(bot, need))
    {
        if (Cut const* cut = need == Need::Death || need == Need::Handover ? ReadyCut(botAI, bot) : nullptr)
        {
            if (noteKind)
                NoteDerived(bot, noteKind, cut->name);

            return cut->spellId;
        }

        bool const bySwing = HelpsOnlyBySwing(*state, bot, need);
        uint32 const second = RunningTankDefensive(bot, bySwing, 0) && !IsCovered(*state, bot, need, now) &&
                                      !HasExternal(bot)
                                  ? ReadyTankDefensiveSpell(bot, bySwing, 0, 0)
                                  : 0;
        if (!second || !botAI->CanCastSpell(second, bot))
            return NextTankDefensive(botAI, bot, noteKind, bySwing);

        if (noteKind)
            NoteDerived(bot, noteKind, ReadyTankDefensive(bot, bySwing));

        return second;
    }

    if (noteKind)
        NoteDerived(bot, noteKind, "idle");

    return 0;
}

bool IsHalionTankDefensiveHeld(PlayerbotAI* botAI)
{
    return LiveState(botAI) && IsDutyBot(botAI->GetBot()) && botAI->GetBot()->GetHealthPct() >= LAST_RESORT_PCT;
}

bool HasExternal(Player* tank)
{
    return tank->HasAura(SPELL_PAIN_SUPPRESSION) || tank->HasAura(SPELL_GUARDIAN_SPIRIT) ||
           tank->HasAura(SPELL_HAND_OF_SACRIFICE);
}

bool CanSacrifice(Player* helper)
{
    bool const frail = IsHeroicRaid(helper) && IsHealer(helper);
    return helper->getClass() == CLASS_PALADIN &&
           helper->GetHealthPct() >= (frail ? SACRIFICE_HEALER_PCT : SACRIFICE_MIN_PCT);
}

Player* GetHalionExternalTarget(PlayerbotAI* botAI, std::string& spell)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot))
        return nullptr;

    auto const itr = state->external.find(bot->GetGUID());
    Player* tank = itr != state->external.end() ? PlayerOf(bot, itr->second) : nullptr;
    char const* name = tank && !HasExternal(tank) ? ExternalSpell(bot, tank) : nullptr;
    if (!name)
        return nullptr;

    spell = name;
    return tank;
}

Player* GetHalionPreHealTarget(PlayerbotAI* botAI, std::string& spell)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot) || !IsHealer(bot) || IsHalionHealEarly(botAI))
        return nullptr;

    uint32 const now = getMSTime();
    std::vector<Player*> wanted;
    for (Duty const duty : {Duty::TwilightTank, Duty::PhysicalTank})
        if (Player* tank = HolderOf(*state, bot, duty))
            if (WantsPreHeal(*state, tank, now))
                wanted.push_back(tank);

    if (Player* carrier = SnaredCarrier(*state, bot))
        wanted.push_back(carrier);

    for (Player* player : wanted)
    {
        if (!player->InSamePhase(bot) || bot->GetExactDist(player) > HEAL_REACH || !bot->IsWithinLOSInMap(player))
            continue;

        for (char const* name : PreHeals(bot))
            if (LacksPreHeal(botAI, player, name) && botAI->CanCastSpell(name, player))
            {
                spell = name;
                return player;
            }
    }

    return nullptr;
}
}
