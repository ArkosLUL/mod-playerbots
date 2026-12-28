/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionThreat.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <limits>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "HalionAdds.h"
#include "HalionCommon.h"
#include "HalionGrips.h"
#include "HalionRoles.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidRedirectThreat.h"
#include "SpellAuraEffects.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
constexpr uint32 TANK_HELD_MS = 2000;
constexpr uint32 RELEASE_AFTER_HIT_MS = 5000;
constexpr uint32 RELEASE_LATEST_MS = 8000;
constexpr uint32 REDIRECT_OPENER_MS = 10000;
constexpr uint32 BRAKE_EARLY_MS = 20000;
constexpr uint32 SPARE_TANK_HOLD_MS = 12000;
constexpr HalionBrake EARLY_BRAKE{0.9f, 0.8f};
constexpr HalionBrake LATER_BRAKE{1.0f, 0.95f};
constexpr float TRICKS_RANGE = 20.0f;
constexpr float TAUNT_RANGE = 30.0f;
constexpr uint32 SPELL_MISDIRECTION_CAST = 34477;
constexpr uint32 SPELL_TRICKS_CAST = 57934;
constexpr uint32 SPELL_TRICKS_PROC = 59628;
constexpr uint32 SPELL_IGNITE_BURN = 12654;
constexpr int32 IGNITE_ROLLED = 20000;
constexpr float AIM_AHEAD = 3.0f;
constexpr float MISDIRECT_AHEAD = 0.7f;
constexpr std::array<char const*, 5> HOLD_NAMES = {"none", "opener", "threat", "balance", "aim"};

bool IsOutsideHunter(Player* player)
{
    return IsDutyBot(player) && player->getClass() == CLASS_HUNTER && RealmOf(player) == HalionRealm::Physical;
}

bool KeepsMisdirection(HalionState const& state, Player* bot)
{
    RsHalionPlan::RaidSize const size = SizeOf(bot);
    if (!size.big || !size.heroic || state.stage != HalionStage::Both || !IsOutsideHunter(bot))
        return false;

    std::vector<Player*> const members = MembersOf(bot);
    return std::none_of(members.begin(), members.end(),
                        [bot](Player* member) {
                            return member->IsAlive() && IsOutsideHunter(member) && member->GetGUID() < bot->GetGUID();
                        });
}

bool LeavesTwilight(HalionState const& state, Player* bot)
{
    auto const side = state.side.find(bot->GetGUID());
    return RealmOf(bot) == HalionRealm::Twilight && side != state.side.end() &&
           side->second == HalionRealm::Physical;
}

bool SavesForOutside(HalionState const& state, Player* bot)
{
    if (RealmOf(bot) != HalionRealm::Twilight)
        return false;

    if (state.stage == HalionStage::Twilight)
        return state.twilight.healthPct <= LEAVERS_KNOWN_PCT && ChangesRealm(state, bot);

    return LeavesTwilight(state, bot);
}

bool RedirectReady(Player* bot)
{
    if (bot->getClass() == CLASS_HUNTER)
        return EncounterHelpers::CanUseMisdirection(bot);

    return bot->getClass() == CLASS_ROGUE && bot->HasSpell(SPELL_TRICKS_CAST) &&
           !bot->GetSpellHistory()->HasCooldown(SPELL_TRICKS_CAST);
}

void ReleaseDragon(HalionDragon& dragon, Player* bot, bool afterLead, uint32 now)
{
    if (!dragon.active || dragon.released)
        return;

    if (!IsTankPlayer(PlayerOf(bot, dragon.victim)) || (afterLead && dragon.homing.leads))
        dragon.heldMs = 0;
    else if (!dragon.heldMs)
        dragon.heldMs = now;

    dragon.released = (dragon.heldMs && getMSTimeDiff(dragon.heldMs, now) >= TANK_HELD_MS) ||
                      (dragon.firstVictimMs && getMSTimeDiff(dragon.firstVictimMs, now) >= RELEASE_AFTER_HIT_MS) ||
                      getMSTimeDiff(dragon.activeMs, now) >= RELEASE_LATEST_MS;
}

void NoteTank(HalionState const& state, HalionDragon& dragon, Player* bot)
{
    Player* holder = dragon.active ? PlayerOf(bot, dragon.victim) : nullptr;
    if (holder && (IsTankPlayer(holder) || OwnsDragon(state, holder)))
        dragon.lastTank = dragon.victim;
}

Player* DragonTank(HalionState const& state, Player* bot)
{
    return HolderOf(state, bot, RealmOf(bot) == HalionRealm::Twilight ? Duty::TwilightTank : Duty::PhysicalTank);
}

bool NearsTheTank(HalionState const& state, Player* bot, HalionDragon const& dragon, bool braked)
{
    Creature* unit = DragonUnit(state, bot);
    Player* tank = PlayerOf(bot, dragon.victim);
    if (!tank || tank == bot || !IsTankPlayer(tank))
        tank = DragonTank(state, bot);

    if (!unit || !tank || tank == bot || RealmOf(tank) != RealmOf(bot))
        return false;

    HalionBrake const brake = BrakeOf(dragon, getMSTime());
    float const own = unit->GetThreatMgr().GetThreat(bot);
    return own > 0.0f && own >= (braked ? brake.until : brake.from) * unit->GetThreatMgr().GetThreat(tank);
}

bool IsBraked(HalionState const& state, Player* player)
{
    auto const mine = state.mine.find(player->GetGUID());
    return mine != state.mine.end() &&
           (mine->second.hold == HalionHold::Opener || mine->second.hold == HalionHold::Threat ||
            mine->second.hold == HalionHold::Aim);
}

bool SavesShots(HalionState const& state, Player* bot)
{
    return state.stage == HalionStage::Both && IsOutsideHunter(bot) && EncounterHelpers::CanUseMisdirection(bot) &&
           !HasCombustion(bot) && HolderOf(state, bot, Duty::PhysicalTank);
}

bool AimsNow(HalionState const& state, Player* bot, float ahead)
{
    return SavesShots(state, bot) && InfernoLandsIn(state, getMSTime()) <= ahead;
}

std::vector<char const*> PullsOf(Player* tank)
{
    switch (tank->getClass())
    {
        case CLASS_PALADIN:
            return {"avenger's shield"};
        case CLASS_WARRIOR:
            return {"heroic throw"};
        case CLASS_DEATH_KNIGHT:
            return {"icy touch", "death coil"};
        case CLASS_DRUID:
            return {"faerie fire (feral)"};
        default:
            return {};
    }
}

bool MayStayInside(HalionState const& state, Player* bot, uint32 now)
{
    return state.stage == HalionStage::Both && getMSTimeDiff(state.stageMs, now) < RELEASE_LATEST_MS &&
           IsDutyBot(bot) && !IsTankPlayer(bot) && DutyOf(state, bot) == Duty::OutsideDamage &&
           LeavesTwilight(state, bot);
}

bool HoldsAsSpareTank(HalionState const& state, Player* bot, HalionDragon const& dragon)
{
    return IsTankPlayer(bot) && getMSTimeDiff(dragon.activeMs, getMSTime()) < SPARE_TANK_HOLD_MS &&
           DragonTank(state, bot);
}

HalionHold HoldFor(HalionState const& state, Player* bot, HalionHold before)
{
    if (AimsNow(state, bot, AIM_AHEAD))
        return HalionHold::Aim;

    HalionDragon const& dragon = DragonIn(state, RealmOf(bot));
    if (!dragon.active || !IsDutyBot(bot) || IsHealer(bot) || OwnsDragon(state, bot) || RedirectRuns(bot))
        return HalionHold::None;

    if (!dragon.released || HoldsAsSpareTank(state, bot, dragon) || WaitsForIgnite(state, bot, getMSTime()))
        return HalionHold::Opener;

    if (NearsTheTank(state, bot, dragon, before == HalionHold::Threat))
        return HalionHold::Threat;

    return state.eased.count(bot->GetGUID()) ? HalionHold::Balance : HalionHold::None;
}

bool KeepsADebuffUp(Player* player)
{
    return player->getClass() == CLASS_PALADIN || player->getClass() == CLASS_ROGUE;
}

void StopInside(HalionState& state, std::vector<Player*> const& dealers)
{
    std::vector<Player*> bots;
    std::copy_if(dealers.begin(), dealers.end(), std::back_inserter(bots), &IsDutyBot);
    std::sort(bots.begin(), bots.end(),
              [](Player* a, Player* b)
              {
                  bool const first = KeepsADebuffUp(a);
                  return first != KeepsADebuffUp(b) ? first : a->GetGUID() < b->GetGUID();
              });

    std::size_t const stopped = RsHalionPlan::DealersToStopInside(state.physicalStep, dealers.size());
    for (std::size_t index = bots.size() - std::min(stopped, bots.size()); index < bots.size(); ++index)
        state.eased.insert(bots[index]->GetGUID());
}

void StopOutside(HalionState& state, std::vector<Player*> const& members, std::size_t inside, uint32 now)
{
    std::size_t room = RsHalionPlan::DealersOnTheDragon(state.physicalStep, inside);
    if (room > members.size())
        return;

    std::vector<Player*> dealers;
    for (Player* member : LivingIn(members, HalionRealm::Physical))
    {
        if (DutyOf(state, member) != Duty::OutsideDamage || IsBraked(state, member))
            continue;

        bool const human = !IsDutyBot(member);
        if (human && member->GetTarget() == state.physical.guid)
            room -= std::min<std::size_t>(room, 1);
        else if (!human && !PickAdd(state, member, now))
            dealers.push_back(member);
    }

    std::sort(dealers.begin(), dealers.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });
    for (std::size_t index = room; index < dealers.size(); ++index)
        state.eased.insert(dealers[index]->GetGUID());
}
}

HalionBrake BrakeOf(HalionDragon const& dragon, uint32 now)
{
    return getMSTimeDiff(dragon.activeMs, now) < BRAKE_EARLY_MS ? EARLY_BRAKE : LATER_BRAKE;
}

void UpdateRelease(HalionState& state, Player* bot, uint32 now)
{
    NoteTank(state, state.physical, bot);
    NoteTank(state, state.twilight, bot);
    bool const afterLead = state.stage == HalionStage::Both;
    ReleaseDragon(state.physical, bot, afterLead, now);
    ReleaseDragon(state.twilight, bot, afterLead, now);
}

void UpdateHold(HalionState& state, Player* bot)
{
    HalionMine& mine = state.mine[bot->GetGUID()];
    mine.hold = HoldFor(state, bot, mine.hold);
    NoteDerived(bot, "hal.hold", HOLD_NAMES[static_cast<std::size_t>(mine.hold)]);
}

bool IsSecondRanged(HalionState const& state, Player* bot)
{
    Duty const job = DutyOf(state, bot);
    std::vector<Player*> const mates = LivingIn(MembersOf(bot), RealmOf(bot));
    auto const before = std::count_if(mates.begin(), mates.end(),
                                      [&](Player* mate)
                                      {
                                          return DutyOf(state, mate) == job && mate->GetGUID() < bot->GetGUID() &&
                                                 PlayerbotAI::IsRanged(mate);
                                      });
    return before % 2 == 1;
}

void UpdateBalance(HalionState& state, std::vector<Player*> const& members, uint32 now)
{
    state.eased.clear();
    if (state.stage != HalionStage::Both || state.burn)
        return;

    std::vector<Player*> const twilight = LivingIn(members, HalionRealm::Twilight);
    std::vector<Player*> inside;
    std::copy_if(twilight.begin(), twilight.end(), std::back_inserter(inside),
                 [&state](Player* member) { return DutyOf(state, member) == Duty::InsideDamage; });
    StopInside(state, inside);
    StopOutside(state, members, inside.size(), now);
}

bool RedirectRuns(Player* bot)
{
    for (uint32 const spellId : {SPELL_MISDIRECTION_CAST, SPELL_MISDIRECTION_PROC, SPELL_TRICKS_CAST, SPELL_TRICKS_PROC})
        if (bot->HasAura(spellId))
            return true;

    return false;
}

bool WaitsForOutsideTank(HalionState const& state, Player* bot, uint32 now)
{
    return !state.physical.released && MayStayInside(state, bot, now) && !RedirectReady(bot);
}

bool WaitsForIgnite(HalionState const& state, Player* bot, uint32 now)
{
    if (bot->getClass() != CLASS_MAGE || !MayStayInside(state, bot, now))
        return false;

    Creature* dragon = DragonUnit(state, bot);
    AuraEffect* burn = dragon ? dragon->GetAuraEffect(SPELL_IGNITE_BURN, EFFECT_0, bot->GetGUID()) : nullptr;
    return burn && burn->GetAmount() >= IGNITE_ROLLED;
}

bool AimsAtLanding(HalionState const& state, Player const* player)
{
    auto const mine = state.mine.find(player->GetGUID());
    return mine != state.mine.end() && mine->second.hold == HalionHold::Aim;
}

bool OwnsDragon(HalionState const& state, Player const* player)
{
    Duty const duty = DutyOf(state, player);
    return RealmOf(player) == HalionRealm::Twilight ? duty == Duty::TwilightTank : duty == Duty::PhysicalTank;
}

bool LuresDragon(HalionState const& state, Player* player)
{
    HalionRealm const realm = RealmOf(player);
    HalionDragon const& dragon = DragonIn(state, realm);
    if (!dragon.active || !dragon.lastTank || dragon.victim != player->GetGUID() || IsTankPlayer(player) ||
        OwnsDragon(state, player))
        return false;

    Player* tank = PlayerOf(player, dragon.lastTank);
    return !tank || RealmOf(tank) != realm;
}

Creature* GetHalionHeldDragon(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    HalionMine const* mine = state ? MineOf(botAI->GetBot()) : nullptr;
    return mine && mine->hold != HalionHold::None ? DragonUnit(*state, botAI->GetBot()) : nullptr;
}

Player* GetHalionRedirectTank(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot) || !RedirectReady(bot) || SavesForOutside(*state, bot))
        return nullptr;

    uint32 const now = getMSTime();
    HalionDragon const& dragon = DragonIn(*state, RealmOf(bot));
    bool const outside = RealmOf(bot) == HalionRealm::Physical;
    Player* tank = nullptr;
    if (dragon.active && getMSTimeDiff(dragon.activeMs, now) < REDIRECT_OPENER_MS && !KeepsMisdirection(*state, bot))
        tank = DragonTank(*state, bot);
    else if (!outside && dragon.active && !EncounterHelpers::IsMisdirectionActive(bot))
        tank = DragonTank(*state, bot);
    else if (outside && bot->getClass() == CLASS_HUNTER && !HasCombustion(bot) &&
             (LooseInferno(*state, bot, now) || AimsNow(*state, bot, MISDIRECT_AHEAD)))
        tank = HolderOf(*state, bot, Duty::PhysicalTank);
    else if (outside && bot->getClass() == CLASS_ROGUE && PickStrayEmber(*state, bot))
        tank = HolderOf(*state, bot, Duty::EmberTank);

    if (!tank || tank == bot || !tank->InSamePhase(bot))
        return nullptr;

    return bot->getClass() != CLASS_ROGUE || bot->IsWithinCombatRange(tank, TRICKS_RANGE) ? tank : nullptr;
}

bool IsHalionTricksOwned(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot) || bot->getClass() != CLASS_ROGUE)
        return false;

    if (RealmOf(bot) == HalionRealm::Twilight)
        return true;

    RsHalionPlan::RaidSize const size = SizeOf(bot);
    return size.big && size.heroic && HolderOf(*state, bot, Duty::EmberTank);
}

Unit* GetHalionRedirectDump(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || AimsAtLanding(*state, bot))
        return nullptr;

    Creature* inferno = RealmOf(bot) == HalionRealm::Physical ? LooseInferno(*state, bot, getMSTime()) : nullptr;
    return inferno && bot->IsValidAttackTarget(inferno) ? inferno : DragonUnit(*state, bot);
}

bool IsHalionAiming(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    return state && AimsAtLanding(*state, botAI->GetBot());
}

Creature* GetHalionMisdirected(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return state && IsOutsideHunter(bot) && RedirectRuns(bot) ? LooseInferno(*state, bot, getMSTime()) : nullptr;
}

float GetHalionShotSaving(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    return state && SavesShots(*state, botAI->GetBot()) ? InfernoLandsIn(*state, getMSTime())
                                                        : std::numeric_limits<float>::max();
}

Creature* GetHalionPull(PlayerbotAI* botAI, std::vector<char const*>& spells)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || state->dragonFirst || !IsDutyBot(bot) || DutyOf(*state, bot) != Duty::PhysicalTank ||
        RealmOf(bot) != HalionRealm::Physical)
        return nullptr;

    Creature* inferno = LooseInferno(*state, bot, getMSTime());
    if (!inferno || !bot->IsValidAttackTarget(inferno) || bot->IsWithinMeleeRange(inferno))
        return nullptr;

    for (char const* name : PullsOf(bot))
    {
        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
        if (spellId && EncounterHelpers::IsInSpellReach(bot, inferno, spellId) && botAI->CanCastSpell(spellId, inferno))
            spells.push_back(name);
    }

    return spells.empty() ? nullptr : inferno;
}

bool SavesHalionPull(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return state && state->stage == HalionStage::Both && state->infernosCome && !state->infernos && IsDutyBot(bot) &&
           DutyOf(*state, bot) == Duty::PhysicalTank;
}

Unit* GetHalionTauntTarget(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot))
        return nullptr;

    if (RealmOf(bot) == HalionRealm::Physical && CollectsEmbers(*state, bot))
    {
        if (!EncounterHelpers::ClassTauntReady(botAI))
            return nullptr;

        bool const waits = !state->grip.empty() && DutyOf(*state, bot) == Duty::EmberTank;
        return waits ? GrippedEmber(*state, bot) : PickStrayEmber(*state, bot);
    }

    if (!OwnsDragon(*state, bot))
        return nullptr;

    Creature* dragon = DragonUnit(*state, bot);
    Unit* victim = dragon ? dragon->GetVictim() : nullptr;
    if (!victim || victim == bot || !EncounterHelpers::ClassTauntReady(botAI) || bot->GetExactDist(dragon) > TAUNT_RANGE)
        return nullptr;

    Player* held = victim->ToPlayer();
    bool const humanTank = held && !IsDutyBot(held) && IsTankPlayer(held);
    return humanTank ? nullptr : dragon;
}

Player* GetHalionDefended(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || !IsDutyBot(bot) || bot->getClass() != CLASS_PALADIN || !OwnsDragon(*state, bot) ||
        GetHalionTauntTarget(botAI))
        return nullptr;

    Creature* dragon = DragonUnit(*state, bot);
    Unit* victim = dragon ? dragon->GetVictim() : nullptr;
    Player* held = victim ? victim->ToPlayer() : nullptr;
    if (!held || held == bot || IsTankPlayer(held) || dragon->HasAuraType(SPELL_AURA_MOD_TAUNT))
        return nullptr;

    return botAI->CanCastSpell("righteous defense", held) ? held : nullptr;
}
}
