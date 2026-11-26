/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaGauntletKicks.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellMgr.h"
#include "SvalnaGauntletState.h"

namespace IccSvalna
{
namespace
{
bool CastingShadowBolt(Creature* deathbringer)
{
    return Casting(deathbringer, sSpellMgr->GetSpellIdForDifficulty(SPELL_SS_EMPOWERED_SHADOW_BOLT, deathbringer));
}
}

bool CastToStopOf(Creature* add, CastToStop& cast)
{
    switch (add ? add->GetEntry() : 0)
    {
        case NPC_SS_DEATHBRINGER:
            if (Casting(add, SPELL_SS_SUMMON_UNDEAD))
                cast = {0, "summon", Stop::Stun};
            else if (CastingShadowBolt(add))
                cast = {2, "bolt", Stop::Kick};
            else
                return false;

            return true;
        case NPC_SS_FROSTBINDER:
            if (!Casting(add, SPELL_SS_FROZEN_ORB))
                return false;

            cast = {1, "orb", Stop::Stun};
            return true;
        default:
            return false;
    }
}

Unit* GetSsGauntletInterrupt(PlayerbotAI* botAI, char const*& spell)
{
    GauntletState const* st = LiveGauntlet(botAI);
    Player* bot = botAI->GetBot();
    spell = nullptr;
    if (!st || !IsDutyBot(bot))
        return nullptr;

    Creature* caster = KickFor(st->kicks, bot);
    CastToStop cast;
    spell = caster && CastToStopOf(caster, cast) ? ReadyKick(bot, caster, cast.stop) : nullptr;
    NoteDerived(bot, "ss.gauntlet.interrupt", spell ? cast.note : "none");
    return spell ? caster : nullptr;
}
}
