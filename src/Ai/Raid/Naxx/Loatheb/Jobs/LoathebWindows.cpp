/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebWindows.h"

#include "LoathebSpellIds.h"
#include "NaxxSpellIds.h"
#include "Timer.h"

namespace NaxxLoatheb
{
void BurstWindow::Refresh()
{
    up = helper.UpdateBossAI();
    if (!up)
    {
        fightStartMs = 0;
    }
}

std::optional<float> BurstWindow::Value()
{
    if (!up)
    {
        return std::nullopt;
    }

    uint32 now = getMSTime();
    if (!fightStartMs)
    {
        fightStartMs = now;
    }

    Player* bot = botAI->GetBot();
    if (NaxxSpellIds::GetAnyAura(bot, {NaxxSpellIds::FungalCreep}) || botAI->HasAura("fungal creep", bot))
    {
        return 1.0f;
    }
    return getMSTimeDiff(fightStartMs, now) >= LOATHEB_FALLBACK_MS ? 1.0f : 0.0f;
}
}  // namespace NaxxLoatheb
