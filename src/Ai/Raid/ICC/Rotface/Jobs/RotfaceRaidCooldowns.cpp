/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceRaidCooldowns.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDefensive.h"
#include "Spell.h"
#include "SpellHistory.h"
#include "Timer.h"

namespace IccRotface
{
namespace
{
constexpr uint32 SPELL_RF_DIVINE_SACRIFICE = 64205;
constexpr uint32 SPELL_RF_DIVINE_GUARDIAN = 70940;
constexpr uint32 SPELL_RF_BLOODLUST = 2825;
constexpr uint32 SPELL_RF_HEROISM = 32182;
constexpr uint32 SPELL_RF_SATED = 57724;
constexpr uint32 SPELL_RF_EXHAUSTION = 57723;
constexpr int32 SACRIFICE_LEAD_MS = 1000;
constexpr uint32 SACRIFICE_LOCKOUT_MS = 15000;
constexpr float SACRIFICE_MIN_PCT = 50.0f;
constexpr uint32 LUST_AFTER_MS = 5000;

bool ExplosionDue(RfState const& st, Player* bot)
{
    for (Creature* ooze : Resolve(bot, st.bigOozes))
        if (Spell* cast = ooze->FindCurrentSpellBySpellId(SPELL_RF_UNSTABLE_OOZE_EXPLOSION))
            if (cast->GetCastTimeRemaining() <= SACRIFICE_LEAD_MS)
                return true;

    return false;
}

bool CanSacrifice(RfState const& st, Player* member)
{
    return member->getClass() == CLASS_PALADIN && IsDutyBot(member) && member->IsAlive() &&
           !IsKiterBot(member, st) && !member->HasUnitState(UNIT_STATE_LOST_CONTROL) &&
           member->HasSpell(SPELL_RF_DIVINE_SACRIFICE) &&
           !member->GetSpellHistory()->HasCooldown(SPELL_RF_DIVINE_SACRIFICE) && RaidHasDivineGuardian(member) &&
           member->GetHealthPct() >= SACRIFICE_MIN_PCT;
}

char const* ReadyLust(Player* shaman)
{
    PlayerbotAI* shamanAI = GET_PLAYERBOT_AI(shaman);
    if (!shamanAI || shaman->getClass() != CLASS_SHAMAN || !IsDutyBot(shaman) || !shaman->IsAlive() ||
        shaman->HasAura(SPELL_RF_SATED) || shaman->HasAura(SPELL_RF_EXHAUSTION))
        return nullptr;

    for (char const* lust : {"heroism", "bloodlust"})
        if (shamanAI->CanCastSpell(lust, shaman))
            return lust;

    return nullptr;
}
}

void UpdateSacrifice(RfState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    bool const covered = std::any_of(members.begin(), members.end(), [](Player* member)
                                     {
                                         return member->HasAura(SPELL_RF_DIVINE_GUARDIAN) ||
                                                member->HasAura(SPELL_RF_DIVINE_SACRIFICE);
                                     });
    if (covered)
    {
        st.coverSeen = true;
        st.coverMs = now;
    }

    Player* pick = nullptr;
    bool const lockedOut = st.coverSeen && getMSTimeDiff(st.coverMs, now) < SACRIFICE_LOCKOUT_MS;
    if (!lockedOut && ExplosionDue(st, bot))
        for (Player* member : members)
            if (CanSacrifice(st, member) &&
                (!pick || member->GetExactDist2d(ICC_RF_CENTER) < pick->GetExactDist2d(ICC_RF_CENTER)))
                pick = member;

    st.sacrificer = pick ? pick->GetGUID() : ObjectGuid::Empty;
}

bool IsRfSacrificeDue(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && st->sacrificer.Get() == bot->GetGUID() && botAI->CanCastSpell(SPELL_RF_DIVINE_SACRIFICE, bot);
}

char const* GetRfLust(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !st->engaged || getMSTimeDiff(st->engagedMs, getMSTime()) < LUST_AFTER_MS || !ReadyLust(bot))
        return nullptr;

    std::vector<Player*> const members = MembersOnMap(bot);
    if (std::any_of(members.begin(), members.end(), [](Player* member)
                    { return member->HasAura(SPELL_RF_HEROISM) || member->HasAura(SPELL_RF_BLOODLUST); }))
        return nullptr;

    Player* pick = nullptr;
    for (Player* member : members)
        if ((!pick || member->GetGUID() < pick->GetGUID()) && ReadyLust(member))
            pick = member;

    return pick == bot ? ReadyLust(bot) : nullptr;
}
}
