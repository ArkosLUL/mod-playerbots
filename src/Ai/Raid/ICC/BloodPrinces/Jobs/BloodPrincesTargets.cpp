/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesTargets.h"

#include <algorithm>
#include <string>
#include <vector>

#include "BloodPrincesBombs.h"
#include "BloodPrincesNuclei.h"
#include "BloodPrincesTanks.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccBloodPrinces
{
namespace
{
constexpr float BRAKE_CAP = 0.9f;
constexpr float BRAKE_CAP_FAR = 1.1f;
constexpr float BRAKE_RELEASE_GAP = 0.1f;
constexpr float BRAKE_MELEE_SLACK = 3.0f;
constexpr float SPLASH_GUARD = 12.0f;

struct TargetMemo
{
    uint32 instance = 0;
    ObjectGuid bot;
    uint32 ms = 0;
    Unit* pick = nullptr;
};

bool IsEmpoweredPrinceUnit(Unit* unit)
{
    switch (unit ? unit->GetEntry() : 0)
    {
        case NPC_BPC_VALANAR:
            return unit->HasAura(SPELL_BPC_INVOCATION_VALANAR);
        case NPC_BPC_KELESETH:
            return unit->HasAura(SPELL_BPC_INVOCATION_KELESETH);
        case NPC_BPC_TALDARAM:
            return unit->HasAura(SPELL_BPC_INVOCATION_TALDARAM);
        default:
            return false;
    }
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

    char const* why = nullptr;
    if (uint8 const owned = OwnedBy(st, bot))
        if (Creature* prince = OwnedPick(botAI, owned, why))
        {
            NoteDerived(bot, "bpc.target", why);
            return prince;
        }

    if (Creature* bomb = ShotFor(st, bot))
    {
        NoteDerived(bot, "bpc.target", "bomb");
        return bomb;
    }

    if (Creature* keleseth = MisdirectPick(st, bot))
    {
        NoteDerived(bot, "bpc.target", "misdirect");
        return keleseth;
    }

    Creature* empowered = EmpoweredPrince(bot);
    bool const braked = empowered && st.brake.count(bot->GetGUID());
    if (Unit* skull = GetRaidHumanSkull(botAI, &IsEmpoweredPrinceUnit))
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

bool IdlePrince(Unit* unit) { return PrinceBit(unit) && unit->IsAlive() && !IsEmpoweredPrinceUnit(unit); }

bool HandsOff(BpcState const& st, Player* bot, Unit* unit)
{
    switch (unit ? unit->GetEntry() : 0)
    {
        case NPC_BPC_KINETIC_BOMB:
            return ShotFor(st, bot) != unit;
        case NPC_BPC_DARK_NUCLEUS:
            return !IsNucleusOwner(st, bot);
        case NPC_BPC_VALANAR:
        case NPC_BPC_KELESETH:
        case NPC_BPC_TALDARAM:
            return !(OwnedBy(st, bot) & PrinceBit(unit)) && IdlePrince(unit) && MisdirectPick(st, bot) != unit;
        default:
            return false;
    }
}

bool MinionHandsOff(BpcState const& st, Player* bot, Creature* minion, Unit* unit)
{
    switch (unit ? unit->GetEntry() : 0)
    {
        case NPC_BPC_KINETIC_BOMB:
            return minion != bot->GetGuardianPet() || PetShotFor(st, bot) != unit;
        case NPC_BPC_DARK_NUCLEUS:
            return true;
        case NPC_BPC_VALANAR:
        case NPC_BPC_KELESETH:
        case NPC_BPC_TALDARAM:
            return IdlePrince(unit);
        default:
            return false;
    }
}

std::vector<Creature*> MinionsOnHandsOff(BpcState const& st, Player* bot)
{
    std::vector<Creature*> out;
    for (Unit* controlled : bot->m_Controlled)
    {
        Creature* minion = controlled ? controlled->ToCreature() : nullptr;
        if (minion && minion->IsAlive() && !minion->IsTotem() && MinionHandsOff(st, bot, minion, minion->GetVictim()))
            out.push_back(minion);
    }

    return out;
}

Unit* AutoRepeatTarget(Player* bot)
{
    Spell* autoRepeat = bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);
    return autoRepeat ? ObjectAccessor::GetUnit(*bot, autoRepeat->m_targets.GetUnitTargetGUID()) : nullptr;
}

bool PetSpellSplashes(SpellInfo const* info)
{
    if (!info || info->IsPositive())
        return false;

    if (info->IsTargetingArea() || info->IsAffectingArea())
        return true;

    for (SpellEffectInfo const& effect : info->Effects)
        if (effect.ChainTarget > 1)
            return true;

    return false;
}

bool NucleusNearPet(BpcState const& st, Player* bot, Pet* pet)
{
    Unit* victim = pet->GetVictim();
    for (Creature* nucleus : Resolve(bot, st.nuclei))
        if (nucleus != victim && (nucleus->GetExactDist2d(pet) < SPLASH_GUARD ||
                                  (victim && nucleus->GetExactDist2d(victim) < SPLASH_GUARD)))
            return true;

    return false;
}

void RestorePetSplash(Pet* pet, std::vector<uint32> const& spells)
{
    for (uint32 const spellId : spells)
        if (SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId))
            if (pet->HasSpell(spellId))
                pet->ToggleAutocast(info, true);
}
}

void HoldPetSplash(BpcState& st, Player* bot)
{
    Pet* pet = bot->GetPet();
    if (!pet || !pet->IsAlive())
        return;

    if (NucleusNearPet(st, bot, pet))
    {
        std::vector<uint32> splash;
        for (uint8 pos = 0; pos < pet->GetPetAutoSpellSize(); ++pos)
        {
            uint32 const spellId = pet->GetPetAutoSpellOnPos(pos);
            if (pet->HasSpell(spellId) && PetSpellSplashes(sSpellMgr->GetSpellInfo(spellId)))
                splash.push_back(spellId);
        }

        std::vector<uint32>& held = st.petSplash[bot->GetGUID()];
        for (uint32 const spellId : splash)
        {
            pet->ToggleAutocast(sSpellMgr->GetSpellInfo(spellId), false);
            if (std::find(held.begin(), held.end(), spellId) == held.end())
                held.push_back(spellId);
        }

        NoteDerived(bot, "bpc.petsplash", held.empty() ? "none" : "held");
        return;
    }

    auto const held = st.petSplash.find(bot->GetGUID());
    if (held != st.petSplash.end())
    {
        RestorePetSplash(pet, held->second);
        st.petSplash.erase(held);
    }

    NoteDerived(bot, "bpc.petsplash", "free");
}

void ReleasePetSplash(BpcState& st, Player* bot)
{
    for (auto const& [guid, spells] : st.petSplash)
        if (Player* owner = ObjectAccessor::GetPlayer(*bot, guid))
            if (Pet* pet = owner->GetPet())
                RestorePetSplash(pet, spells);

    st.petSplash.clear();
}

bool IsBpcHandsOff(PlayerbotAI* botAI, Unit* unit)
{
    BpcState const* st = unit ? LiveState(botAI) : nullptr;
    return st && HandsOff(*st, botAI->GetBot(), unit);
}

bool IsBpcOnHandsOff(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    Unit* current = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    return HandsOff(*st, bot, bot->GetVictim()) || HandsOff(*st, bot, current) ||
           HandsOff(*st, bot, AutoRepeatTarget(bot)) || !MinionsOnHandsOff(*st, bot).empty();
}

bool StopBpcHandsOff(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    bool stopped = false;
    for (Unit* unit : {bot->GetVictim(), AutoRepeatTarget(bot)})
        if (HandsOff(*st, bot, unit))
            stopped = EncounterHelpers::StopAttackingTarget(bot, unit) || stopped;

    Value<Unit*>* current = botAI->GetAiObjectContext()->GetValue<Unit*>("current target");
    if (HandsOff(*st, bot, current->Get()))
    {
        current->Set(nullptr);
        stopped = true;
    }

    std::vector<Creature*> const minions = MinionsOnHandsOff(*st, bot);
    if (minions.empty())
        return stopped;

    Unit* const petPick = GetBpcPetTarget(botAI);
    Creature* const empowered = EmpoweredPrince(bot);
    for (Creature* minion : minions)
    {
        Unit* pick = petPick && !MinionHandsOff(*st, bot, minion, petPick) ? petPick : empowered;
        if (!pick || !EncounterHelpers::CommandPetAttack(minion, pick))
            minion->AttackStop();
    }

    return true;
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
    bool const tank = IsTankPlayer(bot);
    if (!st || (tank && IsNucleusOwner(*st, bot)))
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    auto const close = [&](Unit* unit)
    { return unit->GetExactDist2d(bot) < SPLASH_GUARD || (target && unit->GetExactDist2d(target) < SPLASH_GUARD); };

    if (!tank)
    {
        Creature* empowered = EmpoweredPrince(bot);
        for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_KELESETH, BPC_PRINCE_TALDARAM})
            if (Creature* prince = LivePrince(bot, bit))
                if (prince != empowered && close(prince))
                    return true;
    }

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
            bool const ranged = bit == BPC_PRINCE_KELESETH && !empowered->IsWithinMeleeRange(bot, BRAKE_MELEE_SLACK);
            float const cap = ranged ? BRAKE_CAP_FAR : BRAKE_CAP;
            float const share = st.brake.count(bot->GetGUID()) ? cap - BRAKE_RELEASE_GAP : cap;
            hold = top > 0.0f && own > 0.0f && own >= share * top;
        }
    }

    if (hold)
        st.brake.insert(bot->GetGUID());
    else
        st.brake.erase(bot->GetGUID());
}
}
