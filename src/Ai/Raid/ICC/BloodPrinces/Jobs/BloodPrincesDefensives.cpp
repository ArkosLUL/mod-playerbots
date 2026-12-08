/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesDefensives.h"

#include <algorithm>

#include "BloodPrincesFlames.h"
#include "BloodPrincesNuclei.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccBloodPrinces
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr float FLAME_LEAD_S = 1.5f;
constexpr float FLAME_FLOOR = 0.25f;
constexpr uint32 FLAME_TAIL_MS = 500;
constexpr uint32 SPELL_DISPERSION = 47585;
constexpr uint32 SPELL_CLOAK_OF_SHADOWS = 31224;
constexpr uint32 LANCE_FLIGHT_MS = 1000;
}

uint32 GetBpcTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return 0;

    Creature* keleseth = LivePrince(bot, BPC_PRINCE_KELESETH);
    bool const lance = keleseth && keleseth->GetVictim() == bot && keleseth->HasAura(SPELL_BPC_INVOCATION_KELESETH);
    if (!lance && bot->GetHealthPct() >= BPC_TANK_DEFENSIVE_PCT)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, !lance);
}

bool IsBpcTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsBpcLive(botAI) && botAI->GetBot()->GetHealthPct() >= BPC_TANK_LAST_RESORT_PCT;
}

bool IsBpcProtectOnOwner(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    if (!st)
        return false;

    Unit* pick = botAI->GetAiObjectContext()->GetValue<Unit*>("party member to protect no tank")->Get();
    Player* member = pick ? pick->ToPlayer() : nullptr;
    return member && OwnedBy(*st, member);
}

bool GetBpcLanceHit(PlayerbotAI* botAI, RaidPredictedHit& hit)
{
    if (!IsBpcStandIn(botAI))
        return false;

    Player* bot = botAI->GetBot();
    Creature* keleseth = LivePrince(bot, BPC_PRINCE_KELESETH);
    Spell* cast = keleseth ? keleseth->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
    if (!cast || cast->m_targets.GetUnitTargetGUID() != bot->GetGUID())
        return false;

    uint32 const id = cast->GetSpellInfo()->Id;
    if (id != sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_SHADOW_LANCE, keleseth) &&
        id != sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_EMPOWERED_SHADOW_LANCE, keleseth))
        return false;

    SpellEffectInfo const& effect = cast->GetSpellInfo()->Effects[EFFECT_0];
    hit = RaidPredictedHit();
    hit.startMs = getMSTime() + static_cast<uint32>(std::max(0, cast->GetCastTimeRemaining()));
    hit.durationMs = LANCE_FLIGHT_MS;
    hit.damage = static_cast<uint32>(std::max(effect.BasePoints + (effect.DieSides + 1) / 2, 0));
    hit.school = SPELL_SCHOOL_MASK_SHADOW;
    hit.keepVictim = true;
    return true;
}

uint32 GetBpcFlameDefensive(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* ball = st ? BallChasing(*st, bot) : nullptr;
    Unit* landing = ball ? ball->GetVictim() : nullptr;
    if (!st || !landing || ball->GetEntry() != NPC_BPC_BALL_OF_INFERNO_FLAME ||
        ball->GetExactDist2d(landing) > BALL_SPEED * FLAME_LEAD_S || landing->GetExactDist2d(bot) >= BALL_CLEAR)
    {
        if (st)
            NoteDerived(bot, "bpc.flame", "idle");

        return 0;
    }

    SpellInfo const* flames = sSpellMgr->GetSpellInfo(sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_FLAMES, ball));
    float damage = flames ? static_cast<float>(std::max(flames->Effects[EFFECT_0].BasePoints +
                                                            (flames->Effects[EFFECT_0].DieSides + 1) / 2,
                                                        0))
                          : 0.0f;
    uint32 const procId = sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_BALL_OF_FLAMES_PROC, ball);
    if (AuraEffect const* bonus = ball->GetAuraEffect(procId, EFFECT_1))
        damage += static_cast<float>(std::max(bonus->GetAmount(), 0));

    if (static_cast<float>(bot->GetHealth()) - damage >= FLAME_FLOOR * static_cast<float>(bot->GetMaxHealth()))
    {
        NoteDerived(bot, "bpc.flame", "safe");
        return 0;
    }

    uint32 const needMs = static_cast<uint32>(ball->GetExactDist2d(landing) / BALL_SPEED * 1000.0f) + FLAME_TAIL_MS;
    uint32 spellId = NextMagicDefensive(botAI, bot, nullptr, needMs);
    if (spellId == SPELL_CLOAK_OF_SHADOWS)
        spellId = 0;

    if (!spellId && bot->getClass() == CLASS_PRIEST && bot->HasSpell(SPELL_DISPERSION) &&
        botAI->CanCastSpell(SPELL_DISPERSION, bot))
        spellId = SPELL_DISPERSION;

    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    NoteDerived(bot, "bpc.flame", info ? info->SpellName[0] : "none");
    return spellId;
}

void CallHumanTank(BpcState& st, Player* sender, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;

    Creature* keleseth = LivePrince(sender, BPC_PRINCE_KELESETH);
    bool const lancing = keleseth && keleseth->HasAura(SPELL_BPC_INVOCATION_KELESETH);
    for (Player* member : MembersOnMap(sender))
    {
        if (IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        bool const lanced = lancing && keleseth->GetVictim() == member;
        bool hit = lanced;
        for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_TALDARAM})
            if (Creature* prince = LivePrince(sender, bit))
                hit = hit || prince->GetVictim() == member;

        bool const low = hit && member->GetHealthPct() < BPC_TANK_DEFENSIVE_PCT;
        if (!lanced && !low)
            continue;

        uint32 const spellId = ReadyTankDefensiveSpell(member, !lanced, 0, 0);
        if (spellId)
            CallHumanTankDefensive(sender, member, spellId, 0,
                                   lanced ? "Keleseth's Shadow Lance is empowered" : "you are low", "bpc.humancall");
    }
}
}
