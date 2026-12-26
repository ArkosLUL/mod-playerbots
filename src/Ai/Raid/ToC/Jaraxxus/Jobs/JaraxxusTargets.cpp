/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JaraxxusTargets.h"

#include <algorithm>

#include "JaraxxusState.h"
#include "ToCEncounterGate.h"

namespace ToCJaraxxus
{
namespace
{
constexpr float THREAT_CAP = 0.9f;
constexpr float THREAT_RELEASE = 0.8f;

struct Pick
{
    Unit* unit = nullptr;
    char const* why = "none";
};

bool IsSkullTarget(Unit* unit) { return KindOf(unit) < LEGION_FLAME; }

Unit* AddToKill(Player* bot)
{
    if (!Finishing(bot))
        return FocusAdd(bot);

    Unit* current = CurrentTargetOf(bot);
    return IsJaraxxusAdd(current) && current->IsAlive() && Selectable(current) ? current : nullptr;
}

Pick TargetToKill(Player* bot)
{
    if (!ToCEncounterGateOpen(AiOf(bot), ToCEncounter::Jaraxxus))
        return {};

    if (Unit* skull = GetToCHumanSkull(AiOf(bot), &IsSkullTarget))
        return {skull, "skull"};

    if (Unit* add = AddToKill(bot))
        return {add, "add"};

    Unit* boss = JaraxxusOf(bot);
    return boss && boss->IsInCombat() ? Pick{boss, "boss"} : Pick{};
}
}

Unit* FocusAdd(Player* bot)
{
    for (JaraxxusUnit kind : {PORTAL, VOLCANO, MISTRESS, INFERNAL})
        for (Creature* add : UnitsOf(bot, kind))
            if (kind == MISTRESS || kind == INFERNAL || Selectable(add))
                return add;

    return nullptr;
}

Unit* DpsPick(Player* bot)
{
    return Once(ViewOf(bot).dpsPick,
                [bot]() -> Unit*
                {
                    if (!StateOf(bot) || !IsToCDpsBot(bot))
                        return nullptr;

                    Pick const pick = TargetToKill(bot);
                    NoteDerived(bot, "jaraxxus.dps", pick.why);
                    return pick.unit;
                });
}

bool ThreatCapped(Player* bot)
{
    return Once(ViewOf(bot).threatCapped,
                [bot]
                {
                    Unit* boss = IsToCDpsBot(bot) ? JaraxxusOf(bot) : nullptr;
                    Player* tank = boss ? HeldBy(boss) : nullptr;
                    if (!tank || tank == bot || !IsToCTank(tank))
                        return false;

                    float const own = boss->GetThreatMgr().GetThreat(bot);
                    float const held = boss->GetThreatMgr().GetThreat(tank);
                    bool& capped = MineOf(bot).threatCapped;
                    capped = own >= (capped ? THREAT_RELEASE : THREAT_CAP) * held && (capped || own > 0.0f);
                    return capped;
                });
}
}
