/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "VezaxHolds.h"

#include <algorithm>
#include <list>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "GenericSpellActions.h"
#include "Playerbots.h"
#include "RogueActions.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "ThreatManager.h"
#include "Timer.h"
#include "VezaxAnimus.h"
#include "VezaxState.h"
#include "WarlockActions.h"

namespace UldVezax
{
namespace
{
constexpr CurrentSpellTypes HELD_CASTS[] = {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL, CURRENT_AUTOREPEAT_SPELL};

bool LiveVaporNear(Unit* centre)
{
    std::list<Creature*> vapors;
    centre->GetCreatureListWithEntryInGrid(vapors, NPC_VEZAX_SARONITE_VAPORS, ULDUAR_VEZAX_VAPOR_AREA_CLEARANCE);
    return std::ranges::any_of(vapors, [](Creature* vapor) { return vapor->IsAlive(); });
}

bool HarmsWith(Player* bot, CurrentSpellTypes type, Unit* vezax)
{
    Spell const* spell = bot->GetCurrentSpell(type);
    return spell && spell->m_targets.GetUnitTargetGUID() == vezax->GetGUID() && !spell->GetSpellInfo()->IsPositive();
}

std::vector<Creature*> PetsOf(Player* bot)
{
    std::vector<Creature*> pets;
    for (Unit* controlled : bot->m_Controlled)
        if (Creature* pet = controlled ? controlled->ToCreature() : nullptr; pet && !pet->IsTotem())
            pets.push_back(pet);

    return pets;
}

bool IsDamageAction(Action* action)
{
    return dynamic_cast<MeleeAction*>(action) ||
           (dynamic_cast<CastSpellAction*>(action) && !dynamic_cast<CastBuffSpellAction*>(action) &&
            !dynamic_cast<CastHealingSpellAction*>(action));
}
}

bool HardModePending(Player* bot)
{
    VezaxState const& state = StateOf(bot);
    return ViewOf(bot).engaged && HardMode(bot) && !state.vaporKilled && !state.animusSummoned;
}

bool DamageHeld(Player* bot)
{
    if (!HardMode(bot))
        return false;

    VezaxView const& view = ViewOf(bot);
    float const line = view.tank ? ULDUAR_VEZAX_TANK_HOLD_HEALTH_PCT : ULDUAR_VEZAX_HOLD_HEALTH_PCT;
    bool const held = HardModePending(bot) && !view.vezax->HasAura(SPELL_VEZAX_SARONITE_BARRIER) &&
                      view.vezax->GetHealthPct() <= line;
    NoteDerived(bot, "vezax.hold", !held ? "off" : view.tank ? "tank" : "on");
    return held;
}

bool AreaDamageHeld(Player* bot)
{
    if (AnimusPhase(bot))
        return !ViewOf(bot).tank && !AnimusTarget(bot);

    if (!HardModePending(bot))
        return false;

    Unit* target = CurrentTargetOf(bot);
    return LiveVaporNear(bot) || (target && target != bot && LiveVaporNear(target));
}

bool LustWaitsForTankLead(Player* bot)
{
    VezaxState const& state = StateOf(bot);
    if (!state.animusSummoned || state.animusJoined || !AnimusPhase(bot))
        return false;

    uint32 const sinceMs = state.animusHold.sinceMs;
    return !sinceMs || getMSTimeDiff(sinceMs, getMSTime()) < ULDUAR_VEZAX_ANIMUS_LUST_LEAD_MS;
}

bool HushedPetOut(Player* bot) { return std::ranges::any_of(PetsOf(bot), &IsHushed); }

bool DamageHoldDue(Player* bot)
{
    if (!HardMode(bot))
        return false;

    std::vector<Creature*> const pets = PetsOf(bot);
    auto const passive = [](Creature* pet) { return pet->HasReactState(REACT_PASSIVE); };
    if (!DamageHeld(bot))
        return std::ranges::any_of(pets, [&](Creature* pet) { return passive(pet) && IsHushed(pet); });

    Unit* vezax = ViewOf(bot).vezax;
    return bot->GetVictim() == vezax ||
           std::ranges::any_of(HELD_CASTS, [&](CurrentSpellTypes type) { return HarmsWith(bot, type, vezax); }) ||
           std::ranges::any_of(pets, [&](Creature* pet) { return !passive(pet) || pet->GetVictim() == vezax; });
}

bool HoldDamage(Player* bot)
{
    if (!DamageHeld(bot))
    {
        std::ranges::for_each(PetsOf(bot), &Unhush);
        return false;
    }

    Unit* vezax = ViewOf(bot).vezax;
    for (Creature* pet : PetsOf(bot))
    {
        Hush(pet);
        if (CharmInfo* charm = pet->GetCharmInfo())
            charm->SetIsCommandAttack(false);

        if (pet->GetVictim() == vezax)
        {
            pet->AttackStop();
            pet->GetMotionMaster()->MoveFollow(bot, PET_FOLLOW_DIST, pet->GetFollowAngle());
        }
    }

    if (bot->GetVictim() == vezax)
        bot->AttackStop();

    for (CurrentSpellTypes const type : HELD_CASTS)
        if (HarmsWith(bot, type, vezax))
            bot->InterruptSpell(type);

    return false;
}

bool HoldTargetDue(Player* bot)
{
    if (!ViewOf(bot).engaged)
        return false;

    Unit* target = CurrentTargetOf(bot);
    return !target || (target->GetEntry() != NPC_VEZAX && target->GetEntry() != NPC_VEZAX_SARONITE_ANIMUS);
}

bool AttackVezax(RaidTankAction& act, Player* bot)
{
    if (!HoldTargetDue(bot))
        return false;

    Unit* target = CurrentTargetOf(bot);
    NoteDerived(bot, "vezax.target",
                !target ? "none" : target->GetEntry() == NPC_VEZAX_SARONITE_VAPORS ? "vapor" : "other");

    bool const held = DamageHeld(bot);
    if (!act.Attack(ViewOf(bot).vezax, !held))
        return false;

    if (held)
        bot->AttackStop();

    return true;
}

bool VetoLifeTap(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    return dynamic_cast<CastLifeTapAction*>(action) && ViewOf(bot).engaged;
}

bool VetoTricksOffTanks(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    if (!dynamic_cast<CastTricksOfTheTradeAction*>(action) || !ViewOf(bot).engaged)
        return false;

    Unit* target = AiOf(bot)->GetAiObjectContext()->GetValue<Unit*>("tricks of the trade target")->Get();
    Player* player = target ? target->ToPlayer() : nullptr;
    return !player || !PlayerbotAI::IsTank(player);
}

bool VetoCastOutsideField(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    VezaxView const& view = ViewOf(bot);
    return view.engaged && view.ranged && !view.heal && !view.mainTank && IsDamageAction(action) &&
           !bot->HasAura(SPELL_VEZAX_SHADOW_CRASH_FIELD) && !AnimusTarget(bot);
}

bool VetoPastHolder(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    VezaxView const& view = ViewOf(bot);
    if (view.tank || view.heal || !IsDamageAction(action))
        return false;

    Unit* boss = CurrentTargetOf(bot);
    if (!boss || !boss->IsAlive() ||
        (boss->GetEntry() != NPC_VEZAX && boss->GetEntry() != NPC_VEZAX_SARONITE_ANIMUS))
        return false;

    ThreatManager& threat = boss->GetThreatMgr();
    Player* holder = HeldBy(boss);
    if (!holder || !PlayerbotAI::IsTank(holder))
    {
        holder = EncounterHelpers::GetGroupMainTank(bot);
        if (!holder || holder == bot || (boss->GetEntry() == NPC_VEZAX && !threat.IsThreatenedBy(holder)))
            return false;
    }

    float const own = threat.GetThreat(bot);
    return own > 0.0f && own >= ULDUAR_VEZAX_THREAT_SHARE * threat.GetThreat(holder);
}

float VezaxDamageHoldMultiplier::GetValue(Action* action)
{
    if (!action)
        return 1.0f;

    Reach const reach = _reaches.Get(
        action,
        [action]
        {
            CastSpellAction* spell = dynamic_cast<CastSpellAction*>(action);
            if (!spell || dynamic_cast<CastHealingSpellAction*>(action) || dynamic_cast<CastBuffSpellAction*>(action))
                return Reach::None;

            if (spell->getThreatType() == Action::ActionThreatType::Aoe)
                return Reach::Area;

            return spell->GetTargetName() == "current target" ? Reach::CurrentTarget : Reach::None;
        });
    if (reach == Reach::None || !DamageHeld(bot))
        return 1.0f;

    Unit* target = CurrentTargetOf(bot);
    return reach == Reach::Area || (target && target->GetEntry() == NPC_VEZAX) ? 0.0f : 1.0f;
}
}
