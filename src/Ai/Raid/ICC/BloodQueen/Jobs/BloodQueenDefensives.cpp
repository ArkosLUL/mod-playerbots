/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodQueenDefensives.h"

#include <algorithm>

#include "Creature.h"
#include "ICCSeams.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccBloodQueen
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;

constexpr uint32 BERSERK_MS = 330000;
constexpr uint32 END_WINDOW_MS = 60000;

constexpr uint32 WHIRL_FLIGHT_MS = 850;
constexpr float WHIRL_TICKS = 3.0f;
constexpr float PRESENCE_PER_STACK = 0.05f;

bool EndWindow(BqlState const& st, uint32 now)
{
    return st.pullMs && getMSTimeDiff(st.pullMs, now) >= BERSERK_MS - END_WINDOW_MS;
}
}

void CallHumanTank(BqlState& st, Player* sender, Creature* queen, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;
    bool const end = EndWindow(st, now);
    for (Player* member : MembersOnMap(sender))
    {
        if (IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        bool const held = queen->GetVictim() == member;
        bool const linked = member->HasAura(SPELL_BQL_BLOOD_MIRROR_LINK);
        bool const low = member->GetHealthPct() < BQL_TANK_DEFENSIVE_PCT;
        if ((!held && !linked) || (!low && !end))
            continue;

        uint32 const spellId = ReadyTankDefensiveSpell(member, held, 0, 0);
        if (spellId)
            CallHumanTankDefensive(sender, member, spellId, 0, low ? "you are low" : "Berserk is a minute away",
                                   "bql.humancall");
    }
}

bool GetBqlWhirlHit(PlayerbotAI* botAI, RaidPredictedHit& hit)
{
    Creature* queen = GetBqlQueen(botAI);
    Aura* whirl = queen ? queen->GetAura(SPELL_BQL_BLOODBOLT_WHIRL) : nullptr;
    AuraEffect* effect = whirl ? whirl->GetEffect(EFFECT_0) : nullptr;
    if (!effect)
        return false;

    int32 const ticksLeft = effect->GetTotalTicks() - static_cast<int32>(effect->GetTickNumber());
    SpellInfo const* bolt = sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_WHIRL_BOLT, queen));
    SpellInfo const* shroud =
        sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_BQL_SHROUD_OF_SORROW, queen));
    if (ticksLeft <= 0 || !bolt || !shroud)
        return false;

    auto const base = [](SpellInfo const* info)
    {
        SpellEffectInfo const& damage = info->Effects[EFFECT_0];
        return static_cast<float>(std::max(damage.BasePoints + (damage.DieSides + 1) / 2, 0));
    };

    float const left = static_cast<float>(ticksLeft);
    float const presence = 1.0f + PRESENCE_PER_STACK * static_cast<float>(queen->GetAuraCount(SPELL_BQL_PRESENCE));
    hit = RaidPredictedHit();
    hit.startMs = getMSTime() + static_cast<uint32>(std::max(effect->GetPeriodicTimer(), 0)) + WHIRL_FLIGHT_MS;
    hit.durationMs = static_cast<uint32>((ticksLeft - 1) * std::max(effect->GetAmplitude(), 0));
    hit.damage = static_cast<uint32>((base(bolt) * left / WHIRL_TICKS + base(shroud) * left) * presence);
    hit.school = SPELL_SCHOOL_MASK_SHADOW;
    return true;
}

RaidCover GetBqlWhirlCover(PlayerbotAI* botAI)
{
    if (!IsBqlLive(botAI))
        return RaidCover::None;

    RaidPredictedHit hit;
    return GetRaidCover(botAI, ICC_DEFENSIVE_SCOPE, GetBqlWhirlHit(botAI, hit) ? &hit : nullptr);
}

bool IsBqlWhirlCoverHeld(PlayerbotAI* botAI)
{
    RaidPredictedHit hit;
    return GetBqlWhirlHit(botAI, hit) && RaidHitLeadIn(hit);
}

uint32 GetBqlTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    Creature* queen = nullptr;
    BqlState const* st = LiveState(botAI, &queen);
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || (!tank && RoleOf(*st, bot) != TankRole::Mirror))
        return 0;

    bool const held = queen->GetVictim() == bot;
    bool const linked = bot->HasAura(SPELL_BQL_BLOOD_MIRROR_LINK);
    bool const low = bot->GetHealthPct() < BQL_TANK_DEFENSIVE_PCT;
    bool const end = EndWindow(*st, getMSTime()) && (held || linked);
    if (!low && !end)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    if (!tank)
        return NextPhysicalDefensive(botAI, bot, noteKind, 0);

    return NextTankDefensive(botAI, bot, noteKind, held);
}

bool IsBqlTankDefensiveHeld(PlayerbotAI* botAI)
{
    BqlState const* st = LiveState(botAI);
    return st && botAI->GetBot()->GetHealthPct() >= BQL_TANK_LAST_RESORT_PCT && !EndWindow(*st, getMSTime());
}
}
