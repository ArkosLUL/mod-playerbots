/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JaraxxusCommon.h"

#include <algorithm>

#include "AiObjectContext.h"
#include "JaraxxusState.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCJaraxxus
{
namespace
{
constexpr uint32 SCAN_STALE_MS = 1000;

RaidTickViews<JaraxxusView> tickViews;

std::vector<Creature*> Living(Player* bot, GuidVector const& guids)
{
    std::vector<Creature*> living;
    for (ObjectGuid const& guid : guids)
        if (Creature* creature = bot->GetMap()->GetCreature(guid); creature && creature->IsAlive())
            living.push_back(creature);

    return living;
}

JaraxxusView Look(Player* bot)
{
    JaraxxusView view;
    JaraxxusState const* state = StateOf(bot);
    if (state && state->scan.valid && getMSTimeDiff(state->scan.stampMs, getMSTime()) <= SCAN_STALE_MS)
        view.scan = &state->scan;

    for (Creature* boss : Living(bot, view.scan->units[JARAXXUS]))
        if (!view.boss && !boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
            view.boss = boss;

    return view;
}
}

JaraxxusView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

std::vector<Creature*> const& UnitsOf(Player* bot, JaraxxusUnit kind)
{
    JaraxxusView& view = ViewOf(bot);
    return Once(view.units[kind], [&] { return Living(bot, view.scan->units[kind]); });
}

JaraxxusUnit KindOf(Unit const* unit)
{
    return static_cast<JaraxxusUnit>(std::ranges::find(UNIT_ENTRIES, unit->GetEntry()) - UNIT_ENTRIES.begin());
}

bool IsJaraxxusAdd(Unit const* unit) { return unit && KindOf(unit) > JARAXXUS && KindOf(unit) < LEGION_FLAME; }

bool IsKissed(Player* player) { return ToCAura(player, SPELL_MISTRESS_KISS); }

bool IsFlameCarrier(Player* player)
{
    return ToCAura(player, SPELL_LEGION_FLAME) || ToCAura(player, SPELL_LEGION_FLAME_TRAIL);
}

bool HasCastTime(Player* bot, std::string const& spell)
{
    uint32 const spellId = AiOf(bot)->GetAiObjectContext()->GetValue<uint32>("spell id", spell)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && (info->IsChanneled() || info->CalcCastTime(bot) > 0);
}
}
