/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCSindragosaGauntletKicks.h"

#include <algorithm>
#include <string>
#include <vector>

#include "Creature.h"
#include "ICCSindragosaGauntletState.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace IccSindragosa
{
namespace
{
constexpr float MELEE_INTERRUPT_RANGE = 5.0f;
constexpr uint8 SORCERESS_TIER = 0;

bool CanPayFor(Player* bot, SpellInfo const* info)
{
    if (info->PowerType >= static_cast<uint32>(MAX_POWERS))
        return true;

    return static_cast<int32>(bot->GetPower(Powers(info->PowerType))) >=
           info->CalcPowerCost(bot, info->GetSchoolMask());
}

char const* ReadyInterrupt(Player* member, Unit* caster)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_CASTING))
        return nullptr;

    static char const* const interrupts[] = {"kick",        "pummel",       "shield bash",
                                             "mind freeze", "counterspell", "wind shear"};
    for (char const* interrupt : interrupts)
    {
        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", interrupt)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !CanPayFor(member, info) || info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
            continue;

        float const range = member->GetSpellMaxRangeForTarget(caster, info);
        bool const inReach = range <= MELEE_INTERRUPT_RANGE ? member->IsWithinMeleeRange(caster)
                                                            : member->IsWithinCombatRange(caster, range);
        if (inReach && memberAI->CanCastSpell(spellId, caster))
            return interrupt;
    }

    return nullptr;
}
}

Unit* GetSgGauntletKickTarget(PlayerbotAI* botAI, std::string& spell)
{
    GauntletState const* st = LiveGauntlet(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot))
        return nullptr;

    for (ObjectGuid const& guid : st->adds[SORCERESS_TIER])
    {
        Creature* sorceress = bot->GetMap()->GetCreature(guid);
        if (!sorceress || !sorceress->IsAlive() ||
            !Casting(sorceress, sSpellMgr->GetSpellIdForDifficulty(SPELL_SG_GAUNTLET_ICE_TOMB, sorceress)))
            continue;

        char const* interrupt = ReadyInterrupt(bot, sorceress);
        if (!interrupt)
            continue;

        std::vector<Player*> const members = MembersOnMap(bot);
        bool const first = std::none_of(members.begin(), members.end(),
                                        [&](Player* member)
                                        {
                                            return member->GetGUID() < bot->GetGUID() && IsDutyBot(member) &&
                                                   ReadyInterrupt(member, sorceress);
                                        });
        if (!first)
            continue;

        Note(bot, "sg.gauntlet.kick", "sorceress");
        spell = interrupt;
        return sorceress;
    }

    Note(bot, "sg.gauntlet.kick", "none");
    return nullptr;
}
}
