/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutDefensives.h"

#include <algorithm>
#include <iterator>
#include <string>
#include <tuple>
#include <vector>

#include "AiFactory.h"
#include "Creature.h"
#include "Festergut.h"
#include "ICCSeams.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidResistAura.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccFestergut
{
namespace
{
constexpr float INOCULATED_CUT = 0.25f;
constexpr uint32 INOCULATED_MAX = 3;
constexpr uint32 SPELL_FG_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_FG_GUARDIAN_SPIRIT = 47788;
constexpr uint32 SPELL_FG_HAND_OF_SACRIFICE = 6940;

struct TankExternal
{
    char const* name;
    uint8 cls;
};

constexpr TankExternal TANK_EXTERNALS[] = {
    {"pain suppression", CLASS_PRIEST}, {"hand of sacrifice", CLASS_PALADIN}, {"guardian spirit", CLASS_PRIEST}};
constexpr size_t NO_EXTERNAL = std::size(TANK_EXTERNALS);

using IcecrownHelpers::CanPayFor;

bool ExternalCaster(Player* member)
{
    if (!IsDutyBot(member) || !member->IsAlive() || IsTankPlayer(member))
        return false;

    return member->getClass() == CLASS_PALADIN || (member->getClass() == CLASS_PRIEST && IsHealer(member));
}

std::vector<char const*> SacrificeHots(Player* healer)
{
    switch (healer->getClass())
    {
        case CLASS_PRIEST:
            return {"renew"};
        case CLASS_DRUID:
            return {"rejuvenation"};
        case CLASS_SHAMAN:
            return {"riptide"};
        default:
            return {};
    }
}

SpellInfo const* InReach(PlayerbotAI* casterAI, Player* caster, Unit* target, char const* name)
{
    uint32 const spellId = casterAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && caster->IsWithinCombatRange(target, caster->GetSpellMaxRangeForTarget(target, info)) ? info
                                                                                                         : nullptr;
}

bool BlightWindow(FgState const& state, Player* tank, uint32 stacks)
{
    if (stacks >= FG_BLIGHT_MAJOR)
        return true;

    auto const spent = state.minorSpent.find(tank->GetGUID());
    return stacks >= FG_BLIGHT_MINOR && (spent == state.minorSpent.end() || spent->second != state.blightCycle);
}

Player* ExternalHolder(Creature* boss)
{
    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holder || !holder->IsAlive() || !IsTankPlayer(holder) || BlightStacks(boss) < FG_BLIGHT_MAJOR ||
        holder->HasAura(SPELL_FG_PAIN_SUPPRESSION) || holder->HasAura(SPELL_FG_GUARDIAN_SPIRIT) ||
        holder->HasAura(SPELL_FG_HAND_OF_SACRIFICE))
        return nullptr;

    return holder;
}

char const* ExternalBlocker(PlayerbotAI* casterAI, Player* caster, Player* holder, TankExternal const& external,
                            SpellInfo const*& info)
{
    info = nullptr;
    if (external.cls == CLASS_PALADIN && caster->GetHealthPct() < FG_SACRIFICE_HEALTH_PCT)
        return "health";

    uint32 const spellId = casterAI->GetAiObjectContext()->GetValue<uint32>("spell id", external.name)->Get();
    info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || !caster->HasSpell(info->Id))
        return "spell";

    if (!caster->IsWithinCombatRange(holder, caster->GetSpellMaxRangeForTarget(holder, info)))
        return "range";

    if (caster->GetSpellHistory()->HasCooldown(info->Id))
        return "cooldown";

    return CanPayFor(caster, info) ? nullptr : "mana";
}

size_t ReadyExternal(Player* caster, Player* holder, bool castNow)
{
    PlayerbotAI* casterAI = GET_PLAYERBOT_AI(caster);
    if (!casterAI || caster == holder || !ExternalCaster(caster) || !caster->IsWithinLOSInMap(holder))
        return NO_EXTERNAL;

    for (size_t i = 0; i < NO_EXTERNAL; ++i)
    {
        TankExternal const& external = TANK_EXTERNALS[i];
        SpellInfo const* info = nullptr;
        if (external.cls != caster->getClass() || ExternalBlocker(casterAI, caster, holder, external, info))
            continue;

        if (!castNow || casterAI->CanCastSpell(info->Id, holder))
            return i;
    }

    return NO_EXTERNAL;
}

std::string HandBlocker(Player* paladin, Player* holder)
{
    PlayerbotAI* paladinAI = GET_PLAYERBOT_AI(paladin);
    if (!paladinAI || !paladin->IsAlive())
        return "dead";

    if (IsTankPlayer(paladin))
        return "tank";

    if (!paladin->IsWithinLOSInMap(holder))
        return "los";

    TankExternal const* hand = std::find_if(std::begin(TANK_EXTERNALS), std::end(TANK_EXTERNALS),
                                            [](TankExternal const& external) { return external.cls == CLASS_PALADIN; });
    SpellInfo const* info = nullptr;
    if (char const* blocked = ExternalBlocker(paladinAI, paladin, holder, *hand, info))
        return blocked;

    return info->Id == SPELL_FG_HAND_OF_SACRIFICE ? "ready" : "ready " + std::to_string(info->Id);
}

void NoteHandBlockers(Player* holder, std::vector<Player*> const& members)
{
    for (Player* member : members)
        if (member->getClass() == CLASS_PALADIN && IsDutyBot(member) && member != holder)
            NoteDerived(member, "fg.handwhy", holder ? HandBlocker(member, holder) : std::string("idle"));
}
}

bool KeepsLastButton(Player* tank, uint32 stacks)
{
    return ReadyTankDefensiveCount(tank, true) == 1 &&
           (stacks < FG_BLIGHT_MAJOR || tank->GetHealthPct() >= FG_TANK_LAST_BUTTON_PCT);
}

void UpdateBlight(FgState& state, Creature* boss)
{
    uint32 const stacks = BlightStacks(boss);
    if (stacks < state.blightLast)
        ++state.blightCycle;

    state.blightLast = stacks;
}

void UpdateExternal(FgState& state, Creature* boss, std::vector<Player*> const& members)
{
    state.externalBy = ObjectGuid::Empty;
    Player* holder = ExternalHolder(boss);
    NoteHandBlockers(holder, members);
    if (!holder)
        return;

    Player* pick = nullptr;
    std::tuple<size_t, bool, float, ObjectGuid> pickRank;
    for (Player* member : members)
    {
        size_t const external = ReadyExternal(member, holder, false);
        if (external == NO_EXTERNAL)
            continue;

        auto const rank =
            std::make_tuple(external, IsHealer(member), member->GetExactDist2d(holder), member->GetGUID());
        if (!pick || rank < pickRank)
        {
            pick = member;
            pickRank = rank;
        }
    }

    if (pick)
        state.externalBy = pick->GetGUID();
}

uint32 GetFgTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    FgState const* state = LiveState(botAI);
    Creature* boss = state ? GetFgBoss(botAI) : nullptr;
    Player* bot = botAI->GetBot();
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return 0;

    uint32 const stacks = BlightStacks(boss);
    bool const window = bot->GetHealthPct() < FG_TANK_DEFENSIVE_PCT ||
                        (boss->GetVictim() == bot && BlightWindow(*state, bot, stacks));
    char const* held = !window ? "idle" : (KeepsLastButton(bot, stacks) ? "kept" : nullptr);
    if (held)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, held);

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, true);
}

bool IsFgTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsFgFight(botAI) && botAI->GetBot()->GetHealthPct() >= FG_TANK_LAST_RESORT_PCT;
}

Unit* GetFgTankExternal(PlayerbotAI* botAI, std::string& spell)
{
    Player* bot = botAI->GetBot();
    FgState const* state = LiveState(botAI);
    Creature* boss = state ? GetFgBoss(botAI) : nullptr;
    if (!boss || !ExternalCaster(bot))
        return nullptr;

    Player* holder = state->externalBy == bot->GetGUID() ? ExternalHolder(boss) : nullptr;
    size_t const external = holder ? ReadyExternal(bot, holder, true) : NO_EXTERNAL;
    bool const due = external != NO_EXTERNAL;
    NoteDerived(bot, "fg.external", due ? TANK_EXTERNALS[external].name : "none");
    if (!due)
        return nullptr;

    spell = TANK_EXTERNALS[external].name;
    return holder;
}

Unit* GetFgSacrificeHeal(PlayerbotAI* botAI, std::string& spell)
{
    Player* bot = botAI->GetBot();
    Creature* boss = IsDutyBot(bot) && IsHealer(bot) ? GetFgBoss(botAI) : nullptr;
    Unit* victim = boss ? boss->GetVictim() : nullptr;
    Aura const* sacrifice = victim ? victim->GetAura(SPELL_FG_HAND_OF_SACRIFICE) : nullptr;
    Player* paladin = sacrifice ? ObjectAccessor::GetPlayer(*bot, sacrifice->GetCasterGUID()) : nullptr;
    if (!paladin || paladin == bot || !paladin->IsAlive() || !IccSameInstance(bot, paladin) ||
        !bot->IsWithinLOSInMap(paladin))
        return nullptr;

    for (char const* name : SacrificeHots(bot))
    {
        if (botAI->HasAura(name, paladin, false, true) || !InReach(botAI, bot, paladin, name) ||
            !botAI->CanCastSpell(name, paladin))
            continue;

        spell = name;
        return paladin;
    }

    return nullptr;
}

Player* GetFgHolderHeal(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    FgState const* state = LiveState(botAI);
    Creature* boss = state ? GetFgBoss(botAI) : nullptr;
    if (!boss || !bot->IsAlive() || !IsDutyBot(bot) || !IsHealer(bot) ||
        (bot->getClass() != CLASS_PALADIN &&
         (bot->getClass() != CLASS_PRIEST || AiFactory::GetPlayerSpecTab(bot) != PRIEST_TAB_DISCIPLINE)))
        return nullptr;

    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    int32 const sinceBurst = static_cast<int32>(getMSTime() - state->lastBurstMs);
    bool const due = state->petsFree.Get() && state->burstSeen && sinceBurst >= 0 &&
                     sinceBurst <= FG_HOLDER_HEAL_MS && BlightStacks(boss) >= FG_BLIGHT_MINOR && holder &&
                     holder != bot && holder->IsAlive() && IsTankPlayer(holder) && IccSameInstance(bot, holder) &&
                     holder->GetHealthPct() < FG_HOLDER_HEAL_PCT &&
                     bot->GetExactDist2d(holder) <= sPlayerbotAIConfig.HealDistance && bot->IsWithinLOSInMap(holder) &&
                     !IsFgPungentCoverPending(botAI);
    NoteDerived(bot, "fg.holderheal", due ? "due" : "none");
    return due ? holder : nullptr;
}

bool GetFgPungentHit(PlayerbotAI* botAI, RaidPredictedHit& hit, bool own)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetFgBoss(botAI);
    Spell* spell = boss ? boss->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
    SpellInfo const* info = spell ? spell->GetSpellInfo() : nullptr;
    if (!info || info->Id != sSpellMgr->GetSpellIdForDifficulty(SPELL_FG_PUNGENT_BLIGHT, boss))
        return false;

    uint32 const inoculated =
        own ? Stacks(bot, sSpellMgr->GetSpellIdForDifficulty(SPELL_FG_INOCULATED, boss)) : 0;
    SpellEffectInfo const& effect = info->Effects[EFFECT_0];
    float const base = static_cast<float>(std::max(effect.BasePoints + (effect.DieSides + 1) / 2, 0));
    float const cut = 1.0f - INOCULATED_CUT * static_cast<float>(std::min(inoculated, INOCULATED_MAX));

    hit = RaidPredictedHit();
    hit.startMs = getMSTime() + static_cast<uint32>(std::max(spell->GetCastTimeRemaining(), 0));
    hit.damage = static_cast<uint32>(base * cut);
    hit.school = SPELL_SCHOOL_MASK_SHADOW;
    return true;
}

RaidCover GetFgPungentCover(PlayerbotAI* botAI)
{
    if (!IsFgFight(botAI))
        return RaidCover::None;

    RaidPredictedHit hit;
    return GetRaidCover(botAI, ICC_DEFENSIVE_SCOPE, GetFgPungentHit(botAI, hit, false) ? &hit : nullptr);
}

bool IsFgPungentCoverPending(PlayerbotAI* botAI)
{
    RaidPredictedHit hit;
    if (!IsFgFight(botAI) || !GetFgPungentHit(botAI, hit, false))
        return false;

    uint32 const spellId = RaidCoverSpellId(botAI, RaidCoverDealt(botAI, ICC_DEFENSIVE_SCOPE));
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && info->StartRecoveryCategory && !botAI->GetBot()->GetSpellHistory()->HasCooldown(spellId);
}

uint8 IccFestergutResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/) { return RAID_RESIST_SHADOW; }

bool IccFestergutShadowWantsMastery(PlayerbotAI* /*botAI*/) { return true; }
}
