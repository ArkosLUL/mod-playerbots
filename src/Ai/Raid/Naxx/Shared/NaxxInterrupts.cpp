/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxInterrupts.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidRows.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace Naxxramas
{
std::vector<std::string> const CLASS_KICKS = {
    "kick", "kick on enemy healer", "pummel", "pummel on enemy healer", "shield bash", "shield bash on enemy healer",
    "mind freeze", "strangulate", "wind shear", "wind shear on enemy healer", "counterspell",
    "counterspell on enemy healer", "silencing shot"};

namespace
{
struct Kick
{
    uint8 playerClass;
    uint32 spellId;
};

constexpr Kick KICKS[] = {{CLASS_ROGUE, 1766},   {CLASS_WARRIOR, 6552}, {CLASS_WARRIOR, 72},
                          {CLASS_DEATH_KNIGHT, 47528}, {CLASS_SHAMAN, 57994}, {CLASS_HUNTER, 34490},
                          {CLASS_MAGE, 2139},    {CLASS_DEATH_KNIGHT, 47476}};

bool CanPay(Player* member, SpellInfo const* info)
{
    return info->PowerType >= MAX_POWERS ||
           static_cast<int32>(member->GetPower(Powers(info->PowerType))) >= info->CalcPowerCost(member, info->GetSchoolMask());
}
}

uint32 ReadyKick(Player* member, Unit* target)
{
    for (Kick const& kick : KICKS)
        if (kick.playerClass == member->getClass() && member->HasSpell(kick.spellId) &&
            CanPay(member, sSpellMgr->AssertSpellInfo(kick.spellId)) &&
            EncounterHelpers::IsInSpellReach(member, target, kick.spellId) &&
            RaidRows::AiOf(member)->CanCastSpell(kick.spellId, target))
            return kick.spellId;

    return 0;
}

uint32 KickCooldown(uint32 spellId) { return sSpellMgr->AssertSpellInfo(spellId)->GetRecoveryTime(); }
}
