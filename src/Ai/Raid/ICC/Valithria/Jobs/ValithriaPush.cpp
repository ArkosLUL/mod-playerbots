/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaPush.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "ValithriaKite.h"

namespace IccValithria
{
namespace
{
constexpr float GUARDIAN_RANGE = 40.0f;
constexpr float AMPLIFY_RANGE = 30.0f;

bool PushWindow(Creature* valithria, Player* bot)
{
    if (valithria->GetHealthPct() < VD_PUSH_PCT)
        return false;

    bool vigor = false;
    for (Player* member : MembersOnMap(bot))
    {
        if (!IsHealer(member))
            continue;

        if (IsDutyBot(member) && Dreaming(member))
            return false;

        vigor = vigor || member->HasAura(VigorId(member));
    }

    return vigor;
}

bool LustRunning(Player* bot)
{
    for (Player* member : MembersOnMap(bot))
        if (member->HasAura(SPELL_VD_BLOODLUST) || member->HasAura(SPELL_VD_HEROISM))
            return true;

    return false;
}

char const* ReadyLust(Player* shaman)
{
    PlayerbotAI* shamanAI = GET_PLAYERBOT_AI(shaman);
    if (!shamanAI || shaman->getClass() != CLASS_SHAMAN || shaman->HasAura(SPELL_VD_EXHAUSTION) ||
        shaman->HasAura(SPELL_VD_SATED))
        return nullptr;

    for (char const* lust : {"heroism", "bloodlust"})
        if (shamanAI->CanCastSpell(lust, shaman))
            return lust;

    return nullptr;
}

bool CanGuardSpirit(Player* priest, Creature* valithria)
{
    PlayerbotAI* priestAI = GET_PLAYERBOT_AI(priest);
    return priestAI && priest->getClass() == CLASS_PRIEST && priest->GetExactDist(valithria) <= GUARDIAN_RANGE &&
           priestAI->CanCastSpell("guardian spirit", valithria) && priest->IsWithinLOSInMap(valithria);
}

bool CanAmplify(VdState const& st, Player* mage, Creature* valithria)
{
    PlayerbotAI* mageAI = GET_PLAYERBOT_AI(mage);
    return mageAI && mage->getClass() == CLASS_MAGE && IsDutyBot(mage) && !Dreaming(mage) && !Kiting(st, mage) &&
           mage->GetExactDist(valithria) <= AMPLIFY_RANGE && mageAI->CanCastSpell("amplify magic", valithria) &&
           mage->IsWithinLOSInMap(valithria);
}
}

bool IsVdPushWindow(PlayerbotAI* botAI)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    if (!st)
        return false;

    bool const open = PushWindow(valithria, botAI->GetBot());
    NoteDerived(botAI->GetBot(), "vd.push", open ? "open" : "closed");
    return open;
}

char const* GetVdLust(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_SHAMAN || !IsDutyBot(bot) || Dreaming(bot))
        return nullptr;

    VdState const* st = LiveState(botAI);
    char const* lust = st && !Kiting(*st, bot) ? ReadyLust(bot) : nullptr;
    if (!lust || !IsVdPushWindow(botAI) || LustRunning(bot))
        return nullptr;

    for (Player* member : MembersOnMap(bot))
        if (member->GetGUID() < bot->GetGUID() && IsDutyBot(member) && !Dreaming(member) && !Kiting(*st, member) &&
            ReadyLust(member))
            return nullptr;

    return lust;
}

Creature* GetVdGuardianSpiritTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_PRIEST || !IsDutyBot(bot) || !IsHealer(bot) || Dreaming(bot))
        return nullptr;

    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    if (!st || Kiting(*st, bot) || valithria->HasAura(SPELL_VD_GUARDIAN_SPIRIT) || !CanGuardSpirit(bot, valithria) ||
        !IsVdPushWindow(botAI))
        return nullptr;

    for (Player* member : MembersOnMap(bot))
        if (member->GetGUID() < bot->GetGUID() && IsDutyBot(member) && IsHealer(member) && !Dreaming(member) &&
            !Kiting(*st, member) && CanGuardSpirit(member, valithria))
            return nullptr;

    return valithria;
}

Creature* GetVdAmplifyTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_MAGE)
        return nullptr;

    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    if (!st || botAI->HasAura("amplify magic", valithria) || !CanAmplify(*st, bot, valithria))
        return nullptr;

    for (Player* member : MembersOnMap(bot))
        if (member->GetGUID() < bot->GetGUID() && CanAmplify(*st, member, valithria))
            return nullptr;

    return valithria;
}
}
