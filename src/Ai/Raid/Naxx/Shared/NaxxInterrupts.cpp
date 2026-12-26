/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxInterrupts.h"
#include "EncounterHelpers.h"
#include "NaxxFight.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <tuple>

namespace Naxxramas
{
std::vector<std::string> const CLASS_INTERRUPTS = {
    "kick", "kick on enemy healer", "pummel", "pummel on enemy healer", "shield bash", "shield bash on enemy healer",
    "mind freeze", "strangulate", "wind shear", "wind shear on enemy healer", "counterspell",
    "counterspell on enemy healer", "silencing shot"};

namespace
{
struct Interrupter
{
    uint8 playerClass;
    uint32 spellId;
};

constexpr Interrupter INTERRUPTS[] = {
    {CLASS_ROGUE, 1766},   {CLASS_WARRIOR, 6552}, {CLASS_WARRIOR, 72}, {CLASS_DEATH_KNIGHT, 47528},
    {CLASS_SHAMAN, 57994}, {CLASS_HUNTER, 34490}, {CLASS_MAGE, 2139},  {CLASS_DEATH_KNIGHT, 47476}};

uint32 CooldownOf(uint32 spellId) { return sSpellMgr->AssertSpellInfo(spellId)->GetRecoveryTime(); }
}

bool CanPay(Player* member, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return info && (info->PowerType >= MAX_POWERS || static_cast<int32>(member->GetPower(Powers(info->PowerType))) >=
                                                         info->CalcPowerCost(member, info->GetSchoolMask()));
}

void CutCast(Player* member)
{
    member->InterruptSpell(CURRENT_GENERIC_SPELL, false);
    member->InterruptSpell(CURRENT_CHANNELED_SPELL, false);
}

uint32 ReadyInterrupt(Player* member, Unit* target)
{
    if (!IsDutyBot(member) || !member->IsAlive())
        return 0;

    for (Interrupter const& row : INTERRUPTS)
        if (row.playerClass == member->getClass() && CanPay(member, row.spellId) &&
            AiOf(member)->CanCastSpell(row.spellId, target) &&
            EncounterHelpers::IsInSpellReach(member, target, row.spellId))
            return row.spellId;

    return 0;
}

Player* NextInterrupter(Player* bot, Unit* target, std::function<bool(Player*)> const& mayAsk)
{
    return Lowest(LivingRaiders(bot), [&](Player* member) { return mayAsk(member) && ReadyInterrupt(member, target); },
                  [target](Player* member)
                  {
                      return std::make_tuple(PlayerbotAI::IsTank(member), StandsOff(member),
                                             CooldownOf(ReadyInterrupt(member, target)), member->GetGUID());
                  });
}
}
