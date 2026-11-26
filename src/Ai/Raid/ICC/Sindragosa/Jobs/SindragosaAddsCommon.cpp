/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaAddsCommon.h"

#include <vector>

#include "Creature.h"
#include "ICCData.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

using namespace EncounterHelpers;

namespace IccSindragosa
{
namespace
{
constexpr float MELEE_KEEP = 3.0f;
}

bool Casting(Unit* caster, uint32 spellId, Spell** out)
{
    Spell* spell = caster ? caster->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
    bool const casting = spell && spell->GetSpellInfo() &&
                         spell->GetSpellInfo()->Id == sSpellMgr->GetSpellIdForDifficulty(spellId, caster);
    if (out)
        *out = casting ? spell : nullptr;

    return casting;
}

Position StepClearOf(Player* bot, Unit* target, std::vector<EncounterHelpers::HazardCircle> const& hazards,
                     float sweep, bool& melee)
{
    melee = target && !PlayerbotAI::IsRanged(bot);
    Position found;
    if (melee)
        found = FindNearestPositionClearOfHazards(bot, hazards, sweep, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  nullptr,
                                                  [target](float x, float y)
                                                  {
                                                      return target->GetExactDist2d(x, y) <=
                                                             target->GetCombatReach() + MELEE_KEEP;
                                                  });

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
    {
        melee = false;
        found = FindNearestPositionClearOfHazards(bot, hazards, sweep, nullptr);
    }

    return found;
}
}
