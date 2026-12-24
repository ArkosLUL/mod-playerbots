/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionSnare.h"

#include <algorithm>

#include "HalionBall.h"
#include "HalionCommon.h"
#include "HalionState.h"
#include "HalionThreat.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace RsHalion
{
namespace
{
using RsHalionPlan::Clear;
using RsHalionPlan::Distance;

constexpr uint32 SPELL_CONSUMPTION_10H = 75875;
constexpr uint32 SPELL_CONSUMPTION_25H = 75876;
constexpr uint32 SPELL_CAT_FORM = 768;
constexpr uint32 SPELL_BEAR_FORM = 5487;
constexpr uint32 SPELL_DIRE_BEAR_FORM = 9634;
constexpr uint32 SPELL_MOONKIN_FORM = 24858;
constexpr uint32 SPELL_TREE_OF_LIFE = 33891;
constexpr int32 PULSE_MS = 1000;
constexpr int32 FREE_LEAST_MS = 400;
constexpr float WALK_LEAST = 3.0f;

struct Shift
{
    uint32 spellId = 0;
    char const* why = "free";
};

Aura* SnareOn(Player* player)
{
    for (uint32 const spellId : {SPELL_CONSUMPTION_10H, SPELL_CONSUMPTION_25H})
        if (Aura* snare = player->GetAura(spellId))
            return snare;

    return nullptr;
}

bool HoldsSomething(HalionState const& state, Player* tank)
{
    if (OwnsDragon(state, tank) && DragonIn(state, RealmOf(tank)).active)
        return true;

    ObjectGuid const guid = tank->GetGUID();
    return state.physical.victim == guid || state.twilight.victim == guid ||
           std::any_of(state.sightings.begin(), state.sightings.end(),
                       [guid](auto const& entry) { return entry.second.victim == guid; });
}

uint32 FormOf(Player* druid)
{
    switch (druid->GetShapeshiftForm())
    {
        case FORM_CAT:
            return SPELL_CAT_FORM;
        case FORM_BEAR:
            return SPELL_BEAR_FORM;
        case FORM_DIREBEAR:
            return SPELL_DIRE_BEAR_FORM;
        case FORM_MOONKIN:
            return SPELL_MOONKIN_FORM;
        case FORM_TREE:
            return SPELL_TREE_OF_LIFE;
        default:
            break;
    }

    for (uint32 const spellId : {SPELL_TREE_OF_LIFE, SPELL_MOONKIN_FORM})
        if (druid->HasSpell(spellId))
            return spellId;

    return IsTankPlayer(druid) ? SPELL_DIRE_BEAR_FORM : SPELL_CAT_FORM;
}

Shift PlanShift(HalionState const& state, Player* druid, uint32 now)
{
    Aura* snare = SnareOn(druid);
    if (!snare)
        return {};

    HalionMine const* mine = MineOf(druid);
    if (!mine || mine->step == HalionStep::None || Distance(At(druid), mine->to) < WALK_LEAST)
        return {0, "standing"};

    if (IsTankPlayer(druid) && HoldsSomething(state, druid))
        return {0, "tanking"};

    bool const inPatch = !Clear(At(druid), FiresIn(state, RealmOf(druid), now));
    if (snare->GetDuration() - (inPatch ? PULSE_MS : 0) < FREE_LEAST_MS)
        return {0, "next pulse"};

    uint32 const spellId = FormOf(druid);
    SpellInfo const* form = druid->HasSpell(spellId) ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!form)
        return {0, "no form"};

    if (druid->HasUnitState(UNIT_STATE_LOST_CONTROL) || druid->GetSpellHistory()->HasGlobalCooldown(form) ||
        druid->IsNonMeleeSpellCast(false))
        return {0, "busy"};

    if (static_cast<int32>(druid->GetPower(POWER_MANA)) < form->CalcPowerCost(druid, form->GetSchoolMask()))
        return {0, "no mana"};

    return {spellId, "shift"};
}
}

uint32 GetHalionShift(PlayerbotAI* botAI)
{
    HalionState const* state = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!state || bot->getClass() != CLASS_DRUID || !IsDutyBot(bot))
        return 0;

    Shift const shift = PlanShift(*state, bot, getMSTime());
    NoteDerived(bot, "hal.shift", shift.why);
    return shift.spellId;
}

bool RetakeForm(PlayerbotAI* botAI, uint32 spellId)
{
    Player* bot = botAI->GetBot();
    SpellInfo const* form = sSpellMgr->GetSpellInfo(spellId);
    if (!form)
        return false;

    if (form->CheckShapeshift(bot->GetShapeshiftForm()) != SPELL_CAST_OK)
        botAI->RemoveShapeshift();

    return botAI->CastSpell(spellId, bot);
}
}
