/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesTargets.h"

#include <string>

#include "BloodPrincesBombs.h"
#include "BloodPrincesNuclei.h"
#include "BloodPrincesTanks.h"
#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Timer.h"

namespace IccBloodPrinces
{
namespace
{
constexpr float BRAKE_CAP = 0.9f;
constexpr float BRAKE_RELEASE = 0.8f;
constexpr float SPLASH_GUARD = 12.0f;

struct TargetMemo
{
    uint32 instance = 0;
    ObjectGuid bot;
    uint32 ms = 0;
    Unit* pick = nullptr;
};

bool IsPrinceUnit(Unit* unit)
{
    uint32 const entry = unit ? unit->GetEntry() : 0;
    return entry == NPC_BPC_VALANAR || entry == NPC_BPC_KELESETH || entry == NPC_BPC_TALDARAM;
}

Player* OwnerOf(BpcState const& st, Player* bot, uint8 bit)
{
    for (auto const& [guid, mask] : st.tank)
        if (mask & bit)
            if (Player* owner = ObjectAccessor::FindPlayer(guid))
                if (owner->IsAlive() && IccSameInstance(bot, owner))
                    return owner;

    return nullptr;
}

Unit* ResolveTarget(PlayerbotAI* botAI, BpcState const& st)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!tank && !IsRaidDpsBot(bot))
        return nullptr;

    if (Creature* nucleus = NucleusGrab(st, bot))
    {
        NoteDerived(bot, "bpc.target", "nucleus");
        if (RaidObs::Active())
            NoteDerived(bot, "bpc.nucleus", "hit " + std::to_string(bot->GetAuraCount(SPELL_BPC_SHADOW_RESONANCE)));

        return nucleus;
    }

    if (uint8 const owned = OwnedBy(st, bot))
        if (Creature* prince = OwnedPick(botAI, owned))
        {
            NoteDerived(bot, "bpc.target", prince->GetVictim() == bot ? "owned" : "recover");
            return prince;
        }

    if (Creature* bomb = ShotFor(st, bot))
    {
        NoteDerived(bot, "bpc.target", "bomb");
        return bomb;
    }

    Creature* empowered = EmpoweredPrince(bot);
    bool const braked = empowered && st.brake.count(bot->GetGUID());
    if (Unit* skull = GetRaidHumanSkull(botAI, &IsPrinceUnit))
        if (!braked || skull != empowered)
        {
            NoteDerived(bot, "bpc.target", "skull");
            return skull;
        }

    if (braked)
    {
        NoteDerived(bot, "bpc.target", "brake");
        return nullptr;
    }

    NoteDerived(bot, "bpc.target", empowered ? "empowered" : "none");
    return empowered;
}
}

Unit* GetBpcTarget(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    thread_local TargetMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.bot != bot->GetGUID() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.bot = bot->GetGUID();
        memo.ms = now;
        memo.pick = ResolveTarget(botAI, *st);
    }

    return memo.pick;
}

bool IsBpcAreaDamageHeld(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || IsTankPlayer(bot))
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    auto const close = [&](Unit* unit)
    { return unit->GetExactDist2d(bot) < SPLASH_GUARD || (target && unit->GetExactDist2d(target) < SPLASH_GUARD); };

    Creature* empowered = EmpoweredPrince(bot);
    for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_KELESETH, BPC_PRINCE_TALDARAM})
        if (Creature* prince = LivePrince(bot, bit))
            if (prince != empowered && close(prince))
                return true;

    for (Creature* nucleus : Resolve(bot, st->nuclei))
        if (close(nucleus))
            return true;

    return false;
}

Unit* GetBpcDirectHitTarget(PlayerbotAI* botAI)
{
    Unit* pick = GetBpcTarget(botAI);
    uint32 const entry = pick ? pick->GetEntry() : 0;
    return entry == NPC_BPC_KINETIC_BOMB || entry == NPC_BPC_DARK_NUCLEUS ? pick : nullptr;
}

bool IsBpcDirectHitPick(PlayerbotAI* botAI) { return GetBpcDirectHitTarget(botAI) != nullptr; }

Creature* GetBpcBrakeTarget(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && st->brake.count(bot->GetGUID()) ? EmpoweredPrince(bot) : nullptr;
}

bool IsBpcBraked(PlayerbotAI* botAI) { return GetBpcBrakeTarget(botAI) != nullptr; }

void UpdateBrake(BpcState& st, Player* bot)
{
    bool hold = false;
    Creature* empowered = EmpoweredPrince(bot);
    uint8 const bit = PrinceBit(empowered);
    if (empowered && IsDutyBot(bot) && !PlayerbotAI::IsHeal(bot) && !(OwnedBy(st, bot) & bit))
    {
        Unit* reference = OwnerOf(st, bot, bit);
        if (!reference || empowered->GetThreatMgr().GetThreat(reference) <= 0.0f)
            reference = empowered->GetVictim();

        if (reference && reference != bot)
        {
            float const top = empowered->GetThreatMgr().GetThreat(reference);
            float const own = empowered->GetThreatMgr().GetThreat(bot);
            float const share = st.brake.count(bot->GetGUID()) ? BRAKE_RELEASE : BRAKE_CAP;
            hold = top > 0.0f && own > 0.0f && own >= share * top;
        }
    }

    if (hold)
        st.brake.insert(bot->GetGUID());
    else
        st.brake.erase(bot->GetGUID());
}
}
