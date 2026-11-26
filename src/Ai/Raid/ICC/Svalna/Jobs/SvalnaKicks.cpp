/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaKicks.h"

#include <utility>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellMgr.h"

namespace IccSvalna
{
namespace
{
bool CastingFlashHeal(Creature* arnath)
{
    return Casting(arnath, sSpellMgr->GetSpellIdForDifficulty(SPELL_SS_ARNATH_FLASH_HEAL, arnath));
}

bool ArnathKickable(Creature* arnath)
{
    return Casting(arnath, SPELL_SS_DOMINATE_MIND) || CastingFlashHeal(arnath);
}
}

void AssignArnathKicks(SsState& st, Player* bot, std::vector<Player*> const& members)
{
    std::vector<std::pair<Creature*, Stop>> casters;
    if (Creature* arnath = FightingCaptain(bot, 0))
        if (ArnathKickable(arnath))
            casters.emplace_back(arnath, Stop::Kick);

    std::vector<Player*> kickers;
    for (Player* member : members)
        if (!st.spear.count(member->GetGUID()))
            kickers.push_back(member);

    AssignKicks(st.kicks, casters, kickers);
}

Unit* GetSsInterrupt(PlayerbotAI* botAI, char const*& spell)
{
    SsState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    spell = nullptr;
    if (!st || !IsDutyBot(bot))
        return nullptr;

    Creature* arnath = KickFor(st->kicks, bot);
    spell = arnath && ArnathKickable(arnath) ? ReadyKick(bot, arnath, Stop::Kick) : nullptr;
    if (!spell)
    {
        NoteDerived(bot, "ss.interrupt", "none");
        return nullptr;
    }

    NoteDerived(bot, "ss.interrupt", Casting(arnath, SPELL_SS_DOMINATE_MIND) ? "dominate" : "heal");
    return arnath;
}
}
