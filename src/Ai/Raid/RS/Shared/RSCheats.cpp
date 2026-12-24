/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSCheats.h"

#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "ThreatManager.h"

namespace
{
void NoteCheat(Player* bot, char const* key, Unit* target = nullptr) { RaidObs::NoteCheat(bot, key, target); }
}

void RsCheatForceThreat(PlayerbotAI* botAI, char const* key, Unit* target)
{
    Player* bot = botAI->GetBot();
    if (!botAI->HasCheat(BotCheatMask::raid) || !target || target->GetVictim() == bot)
        return;

    ThreatManager& mgr = target->GetThreatMgr();
    mgr.AddThreat(bot, 1000000.0f, nullptr, true, true);
    mgr.FixateTarget(bot);
    NoteCheat(bot, key, target);
}

void RsCheatResetTaunt(PlayerbotAI* botAI, char const* key, uint32 tauntId)
{
    if (!botAI->HasCheat(BotCheatMask::raid))
        return;

    Player* bot = botAI->GetBot();
    bool const onCooldown = bot->GetSpellHistory()->HasCooldown(tauntId);
    bot->GetSpellHistory()->ResetCooldown(tauntId, true);
    if (onCooldown)
        NoteCheat(bot, key);
}

void RsCheatFacing(Player* bot, char const* key, Unit* target, float orientation)
{
    target->SetFacingTo(orientation);
    NoteCheat(bot, key, target);
}

void RsCheatKeepAura(Player* bot, char const* key, uint32 spellId)
{
    if (bot->HasAura(spellId))
        return;

    bot->AddAura(spellId, bot);
    NoteCheat(bot, key);
}
