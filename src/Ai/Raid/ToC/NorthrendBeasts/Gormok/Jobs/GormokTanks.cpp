/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GormokTanks.h"

#include <algorithm>
#include <utility>

#include "IcehowlCharge.h"
#include "NorthrendBeastsState.h"
#include "NorthrendBeastsTanks.h"
#include "ObjectAccessor.h"
#include "PaladinHelper.h"
#include "SpellMgr.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 GORMOK_IMPALE_SWAP_STACKS = 3;
constexpr uint32 GORMOK_IMPALE_DEFENSIVE_STACKS = 5;
constexpr uint32 GORMOK_HOP_RESET_STACKS = 2;
constexpr float GORMOK_HOP_RANGE = 30.0f;
constexpr uint32 HOP_FORBEARANCE = 25771;
constexpr uint32 HOP_DEAL_MS = 3000;
constexpr std::array<uint32, 3> HAND_OF_PROTECTION = {ai::paladin::SPELL_HAND_OF_PROTECTION,
                                                      ai::paladin::SPELL_HAND_OF_PROTECTION_RANK_2,
                                                      ai::paladin::SPELL_HAND_OF_PROTECTION_RANK_3};

uint32 ImpaleStacks(Unit* unit)
{
    return unit->GetAuraCount(sSpellMgr->GetSpellIdForDifficulty(SPELL_IMPALE, unit));
}

uint32 ProtectionSpell(Player* paladin)
{
    AiObjectContext* context = AiOf(paladin)->GetAiObjectContext();
    return AI_VALUE2(uint32, "spell id", "hand of protection");
}

bool CanProtect(Player* paladin, Player* target)
{
    if (!AiOf(paladin) || paladin->getClass() != CLASS_PALADIN || paladin->HasUnitState(UNIT_STATE_LOST_CONTROL) ||
        paladin->IsNonMeleeSpellCast(false))
        return false;

    uint32 const spellId = ProtectionSpell(paladin);
    return spellId && !paladin->GetSpellHistory()->HasCooldown(spellId) &&
           paladin->GetExactDist2d(target) <= GORMOK_HOP_RANGE && paladin->IsWithinLOSInMap(target) &&
           AiOf(paladin)->CanCastSpell(spellId, target);
}

uint32 CasterRank(Player* paladin, Player* target)
{
    if (paladin == target)
        return 0;

    return PlayerbotAI::IsHeal(paladin) ? 3 : IsBeastsTank(paladin) ? 2 : 1;
}
}

bool HoldGormok(BeastsTankAction& tank, Player* bot)
{
    Creature* gormok = EngagedBeast(bot, GORMOK);
    if (!gormok)
        return false;

    if (CurrentTargetOf(bot) != gormok)
        return tank.Attack(gormok);

    if (gormok->GetVictim() && !IsBeastsTank(HeldBy(gormok)) && EncounterHelpers::CastClassTaunt(AiOf(bot), gormok))
        return true;

    return !LatchedLane(bot) && tank.DragBossToAnchor(gormok, ARENA_CENTER);
}

Unit* GormokToSwapOnto(Player* bot) { return DutyOf(bot) == SWAP_GORMOK ? EngagedBeast(bot, GORMOK) : nullptr; }

Creature* GormokToTaunt(Player* bot)
{
    Creature* gormok = DutyOf(bot) == SWAP_GORMOK ? EngagedBeast(bot, GORMOK) : nullptr;
    Player* holder = gormok ? HolderOf(bot, HOLD_GORMOK) : nullptr;
    if (!holder || gormok->GetVictim() != holder)
        return nullptr;

    uint32 const theirs = ImpaleStacks(holder);
    uint32 const mine = ImpaleStacks(bot);
    bool const full = theirs >= GORMOK_IMPALE_SWAP_STACKS;
    NoteDerived(bot, "nb.swap", full && mine ? "wait mine=" + std::to_string(mine)
                                             : (full ? "go v=" : "wait v=") + std::to_string(theirs));
    return full && !mine ? gormok : nullptr;
}

bool TauntForSwap(BeastsTankAction& tank, Player* bot)
{
    Creature* gormok = GormokToTaunt(bot);
    return gormok && (EncounterHelpers::CastClassTaunt(AiOf(bot), gormok) ||
                      (CurrentTargetOf(bot) != gormok && tank.Attack(gormok)));
}

bool NeedsImpaleDefensive(Player* bot)
{
    Creature* gormok = DutyOf(bot) == HOLD_GORMOK ? EngagedBeast(bot, GORMOK) : nullptr;
    if (!gormok || gormok->GetVictim() != bot)
        return false;

    uint32 const stacks = ImpaleStacks(bot);
    return stacks >= GORMOK_IMPALE_DEFENSIVE_STACKS ||
           (stacks >= GORMOK_IMPALE_SWAP_STACKS && !HolderOf(bot, SWAP_GORMOK));
}

void RefreshImpaleReset(Player* bot, ImpaleResetState& state)
{
    std::vector<Player*> const raiders = LivingRaiders(bot);
    auto const needsReset = [bot](Player* member)
    {
        return IsBeastsTank(member) && !HoldsAnyBeast(bot, member) && ImpaleStacks(member) >= GORMOK_HOP_RESET_STACKS &&
               !member->HasAura(HOP_FORBEARANCE) && !member->IsImmunedToDamage(SPELL_SCHOOL_MASK_NORMAL);
    };
    Player* target = Among(raiders, state.target);
    if (target && Among(raiders, state.caster) && getMSTimeDiff(state.dealtMs, state.readMs) < HOP_DEAL_MS &&
        needsReset(target))
        return;

    state.target.Clear();
    state.caster.Clear();
    target = Lowest(raiders, needsReset, [](Player* member) { return -static_cast<int32>(ImpaleStacks(member)); });
    if (!target)
        return;

    auto const canProtect = [bot, target](Player* member)
    { return !HoldsAnyBeast(bot, member) && CanProtect(member, target); };
    if (Player* caster = Lowest(raiders, canProtect, [target](Player* paladin)
                                { return std::pair(CasterRank(paladin, target), paladin->GetGUID().GetRawValue()); }))
    {
        state.target = target->GetGUID();
        state.caster = caster->GetGUID();
        state.dealtMs = state.readMs;
    }
}

Player* ImpaleResetTarget(Player* bot)
{
    ImpaleResetState const* state = FreshPart(bot, &BeastsFight::impaleReset);
    if (!state || bot->getClass() != CLASS_PALADIN)
        return nullptr;

    Player* target =
        state->caster == bot->GetGUID() ? ObjectAccessor::GetPlayer(bot->GetMap(), state->target) : nullptr;
    NoteDerivedUnit(bot, "nb.hop", target ? "cast " : "", target);
    return target;
}

bool ResetImpale(Player* bot)
{
    Player* target = ImpaleResetTarget(bot);
    uint32 const spellId = target ? ProtectionSpell(bot) : 0;
    return spellId && AiOf(bot)->CastSpell(spellId, target);
}

bool ProtectionToCancel(Player* bot)
{
    return bot->IsAlive() && ViewOf(bot).tank && !ImpaleStacks(bot) &&
           std::ranges::any_of(HAND_OF_PROTECTION, [bot](uint32 rank) { return bot->HasAura(rank); });
}

bool CancelProtection(Player* bot)
{
    if (!ProtectionToCancel(bot))
        return false;

    for (uint32 rank : HAND_OF_PROTECTION)
        bot->RemoveAurasDueToSpell(rank, ObjectGuid::Empty, 0, AURA_REMOVE_BY_CANCEL);

    return true;
}
}
