/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesDefensives.h"

#include <algorithm>
#include <cstddef>
#include <vector>

#include "BloodPrincesFlames.h"
#include "BloodPrincesNuclei.h"
#include "BloodPrincesTanks.h"
#include "BossAuraTriggers.h"
#include "Creature.h"
#include "ICCData.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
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
constexpr uint32 SPELL_ANTI_MAGIC_SHELL = 48707;
constexpr uint32 LANCE_FLIGHT_MS = 1000;

constexpr float AURA_REACH = 40.0f;
constexpr float SACRIFICE_MIN_PCT = 50.0f;
constexpr int32 SACRIFICE_CAST_LEFT_MS = 2500;
constexpr uint32 PRISON_TICKS_AHEAD = 3;
constexpr uint32 PRISON_TICK_MS = 1000;
constexpr uint32 HYMN_AFTER_LANDING_MS = 4000;
constexpr float HYMN_HURT_PCT = 80.0f;
constexpr std::ptrdiff_t HYMN_MIN_HURT = 3;
constexpr float HYMN_REACH = 40.0f;
constexpr char const* HYMN_DUE = "due";
constexpr uint32 KELESETH_HEAL_STACKS = 3;
constexpr int32 HOLDER_BUFF_REFRESH_MS = 5000;
constexpr RaidDefensiveScope BPC_PRISON_SCOPE{ICC_MAP_ID, "icc.cover", "bpc.prison"};

struct ExternalSpell
{
    char const* name;
    uint8 playerClass;
    bool cheatsDeath;
};

constexpr ExternalSpell EXTERNALS[] = {
    {"pain suppression", CLASS_PRIEST, false},
    {"guardian spirit", CLASS_PRIEST, true},
    {"hand of sacrifice", CLASS_PALADIN, false},
};

struct HolderBuff
{
    char const* name;
    uint32 spellId;
};

constexpr HolderBuff HOLDER_BUFFS[] = {
    {"beacon of light", SPELL_BPC_BEACON_OF_LIGHT},
    {"sacred shield", SPELL_BPC_SACRED_SHIELD},
};

using IcecrownHelpers::CanPayFor;
using IcecrownHelpers::IsHeroic;

Spell* KelesethLance(Creature* keleseth, bool empoweredOnly)
{
    Spell* cast = keleseth ? keleseth->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
    if (!cast)
        return nullptr;

    uint32 const id = cast->GetSpellInfo()->Id;
    if (id == sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_EMPOWERED_SHADOW_LANCE, keleseth))
        return cast;

    return !empoweredOnly && id == sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_SHADOW_LANCE, keleseth) ? cast
                                                                                                         : nullptr;
}

uint32 AverageHit(SpellEffectInfo const& effect)
{
    return static_cast<uint32>(std::max(effect.BasePoints + (effect.DieSides + 1) / 2, 0));
}

bool HasExternal(Player* target)
{
    return target->HasAura(SPELL_BPC_PAIN_SUPPRESSION) || target->HasAura(SPELL_BPC_GUARDIAN_SPIRIT) ||
           target->HasAura(SPELL_BPC_HAND_OF_SACRIFICE);
}

bool ExternalSaves(SpellInfo const* info, Player* healer, Player* target, float expected)
{
    float kept = 1.0f;
    float passed = 0.0f;
    for (SpellEffectInfo const& effect : info->Effects)
    {
        if (effect.ApplyAuraName == SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN)
            kept *= 1.0f + static_cast<float>(effect.CalcValue(healer)) / 100.0f;
        else if (effect.ApplyAuraName == SPELL_AURA_SPLIT_DAMAGE_PCT)
            passed += static_cast<float>(effect.CalcValue(healer)) / 100.0f;
    }

    if (expected * std::max(kept - passed, 0.0f) >= static_cast<float>(target->GetHealth()))
        return false;

    float const floor = RAID_DEFENSIVE_FLOOR_PCT / 100.0f * static_cast<float>(healer->GetMaxHealth());
    return passed <= 0.0f || static_cast<float>(healer->GetHealth()) - expected * passed >= floor;
}

char const* ReadyExternal(Player* healer, Player* target, float expected)
{
    PlayerbotAI* healerAI = GET_PLAYERBOT_AI(healer);
    if (!healerAI || healer == target || !IsDutyBot(healer) || !healer->IsAlive() || !PlayerbotAI::IsHeal(healer) ||
        healer->HasUnitState(UNIT_STATE_LOST_CONTROL) || healer->HasUnitFlag(UNIT_FLAG_SILENCED) ||
        !healer->IsWithinLOSInMap(target))
        return nullptr;

    for (ExternalSpell const& external : EXTERNALS)
    {
        if (healer->getClass() != external.playerClass)
            continue;

        uint32 const spellId = healerAI->GetAiObjectContext()->GetValue<uint32>("spell id", external.name)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && healer->HasSpell(spellId) && !healer->GetSpellHistory()->HasCooldown(spellId) &&
            CanPayFor(healer, info) &&
            healer->IsWithinCombatRange(target, healer->GetSpellMaxRangeForTarget(target, info)) &&
            (external.cheatsDeath || ExternalSaves(info, healer, target, expected)))
            return external.name;
    }

    return nullptr;
}

bool SacrificeReady(Player* member)
{
    PlayerbotAI* memberAI = member->getClass() == CLASS_PALADIN ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!memberAI || !IsDutyBot(member) || !member->IsAlive() || !RaidHasDivineGuardian(member) ||
        member->GetHealthPct() < SACRIFICE_MIN_PCT)
        return false;

    uint32 const spellId = RaidCoverSpellId(memberAI, RaidCover::DivineSacrifice);
    return spellId && member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId);
}

bool FlameCoverDue(BpcState const& st, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Unit* chased = nullptr;
    Creature* ball = InfernoBall(st, bot, chased);
    if (!ball || ball->GetExactDist2d(chased) > BALL_SPEED * FLAME_LEAD_S || bot->GetExactDist(chased) > AURA_REACH ||
        !bot->GetAuraOfRankedSpell(SPELL_FIRE_RESISTANCE_AURA_RANK_1, bot->GetGUID()))
        return false;

    uint32 const spellId = RaidCoverSpellId(botAI, RaidCover::AuraMastery);
    return spellId && bot->HasSpell(spellId) && botAI->CanCastSpell(spellId, bot);
}

bool VortexCoverDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* valanar = LivePrince(bot, BPC_PRINCE_VALANAR);
    Spell* cast = valanar ? valanar->FindCurrentSpellBySpellId(
                                sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_EMPOWERED_SHOCK_VORTEX, valanar))
                          : nullptr;
    SpellInfo const* guardian = sSpellMgr->GetSpellInfo(SPELL_BPC_DIVINE_GUARDIAN);
    if (!cast || !guardian || cast->GetCastTimeRemaining() > SACRIFICE_CAST_LEFT_MS || !SacrificeReady(bot))
        return false;

    std::vector<Player*> const members = MembersOnMap(bot);
    if (std::any_of(members.begin(), members.end(),
                    [](Player* member) { return member->HasAura(SPELL_BPC_DIVINE_GUARDIAN); }))
        return false;

    float const vortexReach = cast->GetSpellInfo()->Effects[EFFECT_0].CalcRadius();
    float const guardianReach = guardian->Effects[EFFECT_0].CalcRadius();
    auto const guarded = [&](Player* paladin)
    {
        return std::count_if(members.begin(), members.end(),
                             [&](Player* member)
                             {
                                 return member->GetExactDist2d(valanar) <= vortexReach &&
                                        member->GetExactDist(paladin) <= guardianReach;
                             });
    };

    auto const mine = guarded(bot);
    if (!mine)
        return false;

    for (Player* member : members)
    {
        if (member == bot || !SacrificeReady(member))
            continue;

        auto const theirs = guarded(member);
        if (theirs > mine || (theirs == mine && member->GetGUID() < bot->GetGUID()))
            return false;
    }

    return botAI->CanCastSpell(RaidCoverSpellId(botAI, RaidCover::DivineSacrifice), bot);
}

uint32 HymnSpell(Player* member)
{
    PlayerbotAI* memberAI = member->getClass() == CLASS_PRIEST ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!memberAI || !IsDutyBot(member) || !member->IsAlive() || !PlayerbotAI::IsHeal(member) ||
        member->HasUnitState(UNIT_STATE_LOST_CONTROL))
        return 0;

    return RaidCoverSpellId(memberAI, RaidCover::DivineHymn);
}

bool HymnReady(Player* member)
{
    uint32 const spellId = HymnSpell(member);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId) &&
           CanPayFor(member, info);
}

bool HymnFree(BpcState const& st, Player* member)
{
    return HymnReady(member) && !BallChasing(st, member) && !st.soak.count(member->GetGUID());
}

bool HymnChanneling(Player* member)
{
    Spell const* channel = member->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    return channel && channel->GetSpellInfo()->Id == SPELL_BPC_DIVINE_HYMN;
}

bool HymnWindow(BpcState const& st)
{
    return st.landedMs && getMSTimeDiff(st.landedMs, getMSTime()) <= HYMN_AFTER_LANDING_MS;
}

std::ptrdiff_t HurtInHymnReach(Player* priest, std::vector<Player*> const& members)
{
    return std::count_if(members.begin(), members.end(), [priest](Player* member)
                         { return member->GetHealthPct() < HYMN_HURT_PCT && member->GetExactDist(priest) <= HYMN_REACH; });
}

void ReleaseHymn(BpcState& st)
{
    std::vector<ObjectGuid> const dealt(st.hymn.begin(), st.hymn.end());
    for (ObjectGuid const& guid : dealt)
        st.hymn.erase(guid);
}

Player* DealtHymn(BpcState const& st, std::vector<Player*> const& members)
{
    for (Player* member : members)
        if (st.hymn.count(member->GetGUID()) && HymnFree(st, member))
            return member;

    return nullptr;
}

Player* PickHymn(BpcState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    std::ptrdiff_t most = HYMN_MIN_HURT;
    for (Player* member : members)
    {
        if (!HymnFree(st, member))
            continue;

        std::ptrdiff_t const hurt = HurtInHymnReach(member, members);
        if (hurt > most || (hurt == most && (!best || member->GetGUID() < best->GetGUID())))
        {
            best = member;
            most = hurt;
        }
    }

    return best;
}

void BreakHealForHymn(Player* priest)
{
    SpellInfo const* hymn = sSpellMgr->GetSpellInfo(HymnSpell(priest));
    Spell const* cast = priest->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!hymn || !cast || cast->getState() != SPELL_STATE_PREPARING ||
        priest->GetSpellHistory()->HasGlobalCooldown(hymn))
        return;

    if (PlayerbotAI* priestAI = GET_PLAYERBOT_AI(priest))
        priestAI->RequestSpellInterrupt();
}

char const* HymnCoverCheck(BpcState const& st, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!HymnWindow(st) || !st.hymn.count(bot->GetGUID()) || !HymnFree(st, bot))
        return "none";

    std::vector<Player*> const members = MembersOnMap(bot);
    if (std::any_of(members.begin(), members.end(), &HymnChanneling))
        return "channel";

    if (bot->isMoving())
        return bot->GetMotionMaster()->GetMotionSlotType(MOTION_SLOT_CONTROLLED) != EFFECT_MOTION_TYPE ? HYMN_DUE
                                                                                                       : "knocked";

    return botAI->CanCastSpell(RaidCoverSpellId(botAI, RaidCover::DivineHymn), bot) ? HYMN_DUE : "cast";
}

bool HymnCoverDue(BpcState const& st, PlayerbotAI* botAI)
{
    char const* check = HymnCoverCheck(st, botAI);
    NoteDerived(botAI->GetBot(), "bpc.hymncast", check);
    return check == HYMN_DUE;
}

Player* EmpoweredKelesethHolder(BpcState const& st, Player* bot)
{
    Creature* keleseth = LivePrince(bot, BPC_PRINCE_KELESETH);
    if (!keleseth || !keleseth->HasAura(SPELL_BPC_INVOCATION_KELESETH))
        return nullptr;

    if (Player* owner = OwnerOf(st, bot, BPC_PRINCE_KELESETH))
        return owner;

    Player* human = keleseth->GetVictim() ? keleseth->GetVictim()->ToPlayer() : nullptr;
    return human && !IsDutyBot(human) && IsTankPlayer(human) ? human : nullptr;
}

Player* HolderToBuff(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || bot->getClass() != CLASS_PALADIN || !IsDutyBot(bot) || !PlayerbotAI::IsHeal(bot))
        return nullptr;

    Player* holder = EmpoweredKelesethHolder(*st, bot);
    Aura const* beacon = holder ? holder->GetAura(SPELL_BPC_BEACON_OF_LIGHT) : nullptr;
    return holder != bot && (!beacon || beacon->GetCasterGUID() == bot->GetGUID()) ? holder : nullptr;
}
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
    Spell* cast = KelesethLance(LivePrince(bot, BPC_PRINCE_KELESETH), false);
    if (!cast || cast->m_targets.GetUnitTargetGUID() != bot->GetGUID())
        return false;

    hit = RaidPredictedHit();
    hit.startMs = getMSTime() + static_cast<uint32>(std::max(0, cast->GetCastTimeRemaining()));
    hit.durationMs = LANCE_FLIGHT_MS;
    hit.damage = AverageHit(cast->GetSpellInfo()->Effects[EFFECT_0]);
    hit.school = SPELL_SCHOOL_MASK_SHADOW;
    hit.keepVictim = true;
    return true;
}

Player* GetBpcLanceExternal(PlayerbotAI* botAI, char const*& spell)
{
    spell = nullptr;
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !PlayerbotAI::IsHeal(bot))
        return nullptr;

    Creature* keleseth = LivePrince(bot, BPC_PRINCE_KELESETH);
    Spell* cast = KelesethLance(keleseth, true);
    Unit* aimed = cast ? ObjectAccessor::GetUnit(*bot, cast->m_targets.GetUnitTargetGUID()) : nullptr;
    Player* target = aimed ? aimed->ToPlayer() : nullptr;
    if (!target || !target->IsAlive() || HasExternal(target))
        return nullptr;

    float const resist = Unit::GetEffectiveResistChance(nullptr, SPELL_SCHOOL_MASK_SHADOW, target, nullptr,
                                                        keleseth->GetLevel());
    float const taken =
        target->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, SPELL_SCHOOL_MASK_SHADOW);
    float const expected =
        static_cast<float>(AverageHit(cast->GetSpellInfo()->Effects[EFFECT_0])) * std::max(0.0f, 1.0f - resist) * taken;
    if (static_cast<float>(target->GetHealth()) - expected >=
        RAID_DEFENSIVE_FLOOR_PCT / 100.0f * static_cast<float>(target->GetMaxHealth()))
        return nullptr;

    Player* best = nullptr;
    char const* bestSpell = nullptr;
    for (Player* member : MembersOnMap(bot))
    {
        char const* name = ReadyExternal(member, target, expected);
        if (!name)
            continue;

        float const distance = member->GetExactDist(target);
        if (!best || distance < best->GetExactDist(target) ||
            (distance == best->GetExactDist(target) && member->GetGUID() < best->GetGUID()))
        {
            best = member;
            bestSpell = name;
        }
    }

    if (best != bot)
        return nullptr;

    spell = bestSpell;
    return target;
}

RaidCover GetBpcRaidCover(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !bot->IsAlive())
        return RaidCover::None;

    if (bot->getClass() == CLASS_PRIEST)
        return HymnCoverDue(*st, botAI) ? RaidCover::DivineHymn : RaidCover::None;

    if (bot->getClass() != CLASS_PALADIN)
        return RaidCover::None;

    if (FlameCoverDue(*st, botAI))
        return RaidCover::AuraMastery;

    return VortexCoverDue(botAI) ? RaidCover::DivineSacrifice : RaidCover::None;
}

void AssignHymn(BpcState& st, std::vector<Player*> const& members)
{
    if (!HymnWindow(st))
    {
        ReleaseHymn(st);
        return;
    }

    if (std::any_of(members.begin(), members.end(), &HymnChanneling))
        return;

    Player* priest = DealtHymn(st, members);
    if (!priest)
    {
        ReleaseHymn(st);
        priest = PickHymn(st, members);
        if (!priest)
            return;

        st.hymn.insert(priest->GetGUID());
    }

    BreakHealForHymn(priest);
}

Player* GetBpcKelesethHeal(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !PlayerbotAI::IsHeal(bot) || bot->HasUnitState(UNIT_STATE_LOST_CONTROL))
        return nullptr;

    Creature* keleseth = LivePrince(bot, BPC_PRINCE_KELESETH);
    Unit* victim = keleseth && keleseth->HasAura(SPELL_BPC_INVOCATION_KELESETH) ? keleseth->GetVictim() : nullptr;
    Player* owner = victim ? victim->ToPlayer() : nullptr;
    float const pct = owner ? owner->GetHealthPct() : 100.0f;
    bool const holder =
        owner && ((OwnedBy(*st, owner) & BPC_PRINCE_KELESETH) || (!IsDutyBot(owner) && IsTankPlayer(owner)));
    if (!holder || owner == bot ||
        owner->GetAuraCount(SPELL_BPC_SHADOW_RESONANCE) >= KELESETH_HEAL_STACKS ||
        pct >= sPlayerbotAIConfig.AlmostFullHealth || bot->GetExactDist2d(owner) > sPlayerbotAIConfig.HealDistance ||
        !bot->IsWithinLOSInMap(owner))
    {
        NoteDerived(bot, "bpc.kheal", "none");
        return nullptr;
    }

    float const lower = std::min(pct, static_cast<float>(sPlayerbotAIConfig.MediumHealth));
    for (Player* member : MembersOnMap(bot))
        if (member != owner && member->GetHealthPct() < lower &&
            bot->GetExactDist2d(member) <= sPlayerbotAIConfig.HealDistance)
        {
            NoteDerived(bot, "bpc.kheal", "other");
            return nullptr;
        }

    NoteDerived(bot, "bpc.kheal", "focus");
    return owner;
}

Player* GetBpcHolderBuff(PlayerbotAI* botAI, char const*& spell)
{
    spell = nullptr;
    Player* bot = botAI->GetBot();
    Player* holder = HolderToBuff(botAI);
    if (!holder || bot->HasUnitState(UNIT_STATE_LOST_CONTROL) ||
        bot->GetExactDist2d(holder) > sPlayerbotAIConfig.HealDistance || !bot->IsWithinLOSInMap(holder))
        return nullptr;

    for (HolderBuff const& buff : HOLDER_BUFFS)
    {
        Aura const* held = holder->GetAura(buff.spellId);
        if ((held && held->GetDuration() >= HOLDER_BUFF_REFRESH_MS) || !botAI->CanCastSpell(buff.name, holder))
            continue;

        spell = buff.name;
        return holder;
    }

    return nullptr;
}

bool IsBpcHolderBuffer(PlayerbotAI* botAI) { return HolderToBuff(botAI) != nullptr; }

bool GetBpcPrisonHit(PlayerbotAI* botAI, RaidPredictedHit& hit)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* valanar = st ? LivePrince(bot, BPC_PRINCE_VALANAR) : nullptr;
    if (!valanar || !IsHeroic(bot) || !bot->isMoving() || !IsDutyBot(bot))
        return false;

    uint8 const owned = OwnedBy(*st, bot);
    Creature* keleseth = LivePrince(bot, BPC_PRINCE_KELESETH);
    if ((owned & BPC_PRINCE_KELESETH) && keleseth && keleseth->HasAura(SPELL_BPC_INVOCATION_KELESETH))
        return false;

    uint32 const prisonId = sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_SHADOW_PRISON, valanar);
    SpellInfo const* info = sSpellMgr->GetSpellInfo(prisonId);
    if (!info)
        return false;

    uint32 const cap = info->StackAmount ? info->StackAmount : 1;
    uint32 const stacks = bot->GetAuraCount(prisonId);
    uint32 damage = 0;
    for (uint32 tick = 1; tick <= PRISON_TICKS_AHEAD; ++tick)
        damage += AverageHit(info->Effects[EFFECT_0]) +
                  AverageHit(info->Effects[EFFECT_1]) * std::min(stacks + tick, cap);

    hit = RaidPredictedHit();
    hit.startMs = getMSTime() + PRISON_TICK_MS;
    hit.durationMs = (PRISON_TICKS_AHEAD - 1) * PRISON_TICK_MS;
    hit.damage = damage;
    hit.school = SPELL_SCHOOL_MASK_SHADOW;
    hit.keepVictim = owned != 0;
    return true;
}

RaidPersonalPick GetBpcPrisonDefensive(PlayerbotAI* botAI)
{
    RaidPredictedHit hit;
    return GetBpcPrisonHit(botAI, hit) ? GetRaidPersonalDefensive(botAI, BPC_PRISON_SCOPE, &hit) : RaidPersonalPick();
}

RaidPersonalPick GetBpcFlameDefensive(PlayerbotAI* botAI)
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

        return {};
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
        return {};
    }

    uint32 const needMs = static_cast<uint32>(ball->GetExactDist2d(landing) / BALL_SPEED * 1000.0f) + FLAME_TAIL_MS;
    RaidPersonalPick pick;
    pick.spellId = NextMagicDefensive(botAI, bot, nullptr, needMs);
    if (pick.spellId == SPELL_CLOAK_OF_SHADOWS)
        pick.spellId = 0;

    if (!pick && bot->getClass() == CLASS_PRIEST && bot->HasSpell(SPELL_DISPERSION) &&
        botAI->CanCastSpell(SPELL_DISPERSION, bot))
        pick.spellId = SPELL_DISPERSION;

    float const taken =
        bot->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, SPELL_SCHOOL_MASK_FIRE);
    if (!pick && !bot->HasAura(SPELL_ANTI_MAGIC_SHELL) && damage * taken >= static_cast<float>(bot->GetHealth()) &&
        ShouldSpendHealthstone(botAI))
        pick.consumable = "healthstone";

    SpellInfo const* info = pick.spellId ? sSpellMgr->GetSpellInfo(pick.spellId) : nullptr;
    NoteDerived(bot, "bpc.flame", pick.consumable ? pick.consumable : (info ? info->SpellName[0] : "none"));
    return pick;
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
