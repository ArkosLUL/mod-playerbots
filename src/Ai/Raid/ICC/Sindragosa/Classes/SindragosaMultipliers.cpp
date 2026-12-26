/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaMultipliers.h"

#include <set>
#include <string>

#include "Creature.h"
#include "GenericSpellActions.h"
#include "SindragosaBuffet.h"
#include "SindragosaCommon.h"
#include "SindragosaHeals.h"
#include "SindragosaSupport.h"
#include "SindragosaUnchained.h"
#include "PaladinActions.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "PriestActions.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"
#include "ShamanActions.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace IccSindragosa;

namespace
{
constexpr float BRAKE_AREA_REACH = 30.0f;
constexpr float CHAIN_PARTNER_REACH = 5.0f;

constexpr uint8 KIND_DOT = 1 << 0;
constexpr uint8 KIND_SPLASH = 1 << 1;
constexpr uint8 KIND_CHAIN = 1 << 2;

std::set<std::string> const PASSIVE_SPLASHES = {"blade flurry", "sweeping strikes", "bladestorm", "killing spree"};

bool MostlyPeriodic(SpellInfo const* info, Player* caster)
{
    if (!info || info->IsChanneled())
        return false;

    int32 const duration = info->GetMaxDuration();
    float periodic = 0.0f;
    float direct = 0.0f;
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        SpellEffectInfo const& effect = info->Effects[i];
        if (effect.Effect == SPELL_EFFECT_SCHOOL_DAMAGE)
        {
            direct += static_cast<float>(effect.CalcValue(caster));
            continue;
        }

        if (effect.Effect != SPELL_EFFECT_APPLY_AURA)
            continue;

        if (effect.ApplyAuraName == SPELL_AURA_PERIODIC_DAMAGE_PERCENT)
            return true;

        if (effect.ApplyAuraName != SPELL_AURA_PERIODIC_DAMAGE && effect.ApplyAuraName != SPELL_AURA_PERIODIC_LEECH)
            continue;

        if (duration <= 0 || effect.Amplitude <= 0)
            return true;

        periodic += static_cast<float>(effect.CalcValue(caster)) * static_cast<float>(duration / effect.Amplitude);
    }

    return periodic > direct;
}

bool AidsMember(Action* action)
{
    return dynamic_cast<HealPartyMemberAction*>(action) || dynamic_cast<CastAoeHealSpellAction*>(action) ||
           dynamic_cast<CurePartyMemberAction*>(action) || dynamic_cast<BuffOnPartyAction*>(action) ||
           dynamic_cast<GroupBuffOnPartyAction*>(action) || dynamic_cast<BuffOnMainTankAction*>(action) ||
           dynamic_cast<CastProtectSpellAction*>(action);
}

bool CastsExternal(Action* action)
{
    return dynamic_cast<CastPainSuppressionOnPartyAction*>(action) ||
           dynamic_cast<CastGuardianSpiritOnPartyAction*>(action) ||
           dynamic_cast<CastHandOfSacrificeOnPartyAction*>(action);
}
}

float IccSindragosaBrakeMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action) || !IsSgRestrained(botAI))
        return 1.0f;

    Creature* boss = GetSgBoss(botAI);
    if (!boss)
        return 1.0f;

    Unit* target = action->GetTarget();
    if (target == boss || (!target && AI_VALUE(Unit*, "current target") == boss))
        return 0.0f;

    return IsRaidAreaDamage(botAI, action, _splash) && bot->GetExactDist2d(boss) <= BRAKE_AREA_REACH ? 0.0f : 1.0f;
}

float IccSindragosaHolderHealMultiplier::GetValue(Action* action)
{
    uint32 const now = getMSTime();
    if (now != _checkedMs)
    {
        _checkedMs = now;
        _first = GetSgHealFirst(botAI);
        _covered = GetSgCoveredHolder(botAI);
    }

    if (!action)
        return 1.0f;

    if (_covered && CastsExternal(action) && action->GetTarget() == _covered)
        return 0.0f;

    if (dynamic_cast<CastGuardianSpiritOnPartyAction*>(action) && IsSgSpiritSaved(botAI, action->GetTarget()))
        return 0.0f;

    return _first && AidsMember(action) && action->GetTarget() != _first ? 0.0f : 1.0f;
}

float IccSindragosaCarrierCastMultiplier::GetValue(Action* action)
{
    bool const totem = dynamic_cast<CastCallOfTheElementsAction*>(action) ||
                       (dynamic_cast<CastTotemAction*>(action) && !dynamic_cast<CastManaTideTotemAction*>(action));
    if (!totem && !dynamic_cast<CastDivineFavorAction*>(action))
        return 1.0f;

    return IsSgCarrierSparing(botAI, totem) ? 0.0f : 1.0f;
}

float IccSindragosaTickMultiplier::GetValue(Action* action)
{
    if (!action)
        return 1.0f;

    Cast& spell = _casts.Get(action, [action] { return Cast{dynamic_cast<CastSpellAction*>(action), {}}; });
    uint32 const spellId = spell.cast ? spell.id.Get(botAI, spell.cast) : 0;
    return spellId && IsSgCastLate(botAI, sSpellMgr->GetSpellInfo(spellId)) ? 0.0f : 1.0f;
}

IccSindragosaTombMultiplier::Kind const& IccSindragosaTombMultiplier::KindOf(Action* action)
{
    auto const cached = _kinds.find(action);
    if (cached != _kinds.end())
        return cached->second;

    Kind kind;
    SgActionShape& shape = kind.shape;
    if (CastSpellAction* spell = dynamic_cast<CastSpellAction*>(action))
    {
        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", spell->getSpell())->Get();
        shape.info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (MostlyPeriodic(shape.info, bot))
            kind.flags |= KIND_DOT;

        if (shape.info)
        {
            shape.atCaster =
                !(shape.info->GetExplicitTargetMask() & (TARGET_FLAG_UNIT_MASK | TARGET_FLAG_DEST_LOCATION));
            for (SpellEffectInfo const& effect : shape.info->Effects)
                shape.chain = shape.chain || effect.ChainTarget > 1;
        }
    }

    bool const summon = SummonSplashes(action);
    shape.area = SpellSplashes(botAI, action) && SgSpellDamages(shape.info);
    if (summon || shape.area)
        kind.flags |= KIND_SPLASH;
    else if (MULTI_TARGET_ACTIONS.count(action->getName()))
        kind.flags |= KIND_CHAIN;

    shape.around = summon || PASSIVE_SPLASHES.count(action->getName()) != 0;
    shape.chain = shape.chain || (kind.flags & KIND_CHAIN);
    shape.atCaster = shape.atCaster || summon;
    float const radius = SgAreaRadius(shape.info, bot);
    shape.radius = radius > 0.0f ? radius : SgSpellRadius(shape.info, bot);
    return _kinds.emplace(action, kind).first->second;
}

float IccSindragosaTombMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action))
        return 1.0f;

    Kind const& kind = KindOf(action);
    Unit* target = action->GetTarget();
    if (!target)
        target = AI_VALUE(Unit*, "current target");

    if (!SgAirActionFits(botAI, kind.shape, target))
        return 0.0f;

    uint32 const now = getMSTime();
    if (now != _checkedMs)
    {
        _checkedMs = now;
        GetSgHeldTombs(botAI, _held);
    }

    if (_held.empty())
        return 1.0f;

    if (target && target->GetEntry() == NPC_SG_ICE_TOMB)
        for (SgHeldTomb const& tomb : _held)
            if (tomb.guid == target->GetGUID() &&
                (target->GetHealthPct() <= tomb.floorPct || ((kind.flags & KIND_DOT) && tomb.worn)))
                return 0.0f;

    if (kind.flags & KIND_SPLASH)
        return SgSplashesHeldTomb(_held, kind.shape.info,
                                  kind.shape.atCaster || !target ? bot->GetPosition() : target->GetPosition(),
                                  kind.shape.radius)
                   ? 0.0f
                   : 1.0f;

    if ((kind.flags & KIND_CHAIN) && target)
        for (SgHeldTomb const& tomb : _held)
            if (tomb.guid != target->GetGUID() && tomb.healthPct <= tomb.floorPct &&
                target->GetExactDist2d(tomb.pos) <= CHAIN_PARTNER_REACH)
                return 0.0f;

    return 1.0f;
}
