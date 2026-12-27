/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KelthuzadSupport.h"
#include "Creature.h"
#include "NaxxInterrupts.h"
#include "NaxxSupport.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "Timer.h"
#include <algorithm>
#include <initializer_list>
#include <utility>

namespace NaxxKelthuzad
{
std::vector<std::string> const RAID_SAVES = {"divine hymn", "tranquility", "divine sacrifice"};

namespace
{
constexpr uint32 SPELL_FROST_BLAST = 27808;
constexpr uint32 SPELL_FROSTBOLT_VOLLEY_10 = 28479;
constexpr uint32 SPELL_FROSTBOLT_VOLLEY_25 = 55807;

std::vector<std::string> const SHIELDED_HEALS = {
    "holy shock", "holy light", "riptide", "healing wave", "penance", "greater heal", "swiftmend", "nourish",
    "rejuvenation"};

constexpr float BLAST_TICK_PCT = 26.0f;
constexpr float BLAST_SPARE_PCT = 10.0f;
constexpr float HEAL_YARDS = 40.0f;
constexpr int32 OWN_CAST_MOST_MS = 500;

constexpr std::ptrdiff_t MANY_GUARDIANS = 3;

constexpr std::ptrdiff_t MANY_HURT = 3;
constexpr float HURT_PCT = 40.0f;
constexpr uint32 LATE_VOLLEY = 2;
constexpr uint32 SAME_VOLLEY_MS = 6000;
constexpr uint32 RAID_SAVE_CAST_MS = 3000;
constexpr uint32 RAID_SAVE_GAP_MS = 15000;

bool InDanger(Player* victim)
{
    Aura const* blast = victim && victim->IsAlive() ? victim->GetAura(SPELL_FROST_BLAST) : nullptr;
    float const ticksLeft = blast ? (blast->GetDuration() + 999) / 1000 : 0;
    return blast && victim->GetHealthPct() < BLAST_TICK_PCT * ticksLeft + BLAST_SPARE_PCT;
}

bool MayRescue(KelthuzadEncounterState const& state, Player* member)
{
    return IsDutyBot(member) && PlayerbotAI::IsHeal(member) && member->IsAlive() && !Chained(member) &&
           !Frozen(member) && !state.control.count(member->GetGUID()) && state.raidSaver.Get() != member->GetGUID();
}

void CutCastElsewhere(Player* healer, Player* victim)
{
    Spell* spell = healer->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (spell && spell->m_targets.GetUnitTarget() != victim && spell->GetCastTimeRemaining() > OWN_CAST_MOST_MS)
        CutCast(healer);
}

void NoteVolley(KelthuzadEncounterState& state, std::vector<Player*> const& raid, uint32 now)
{
    bool const up = std::any_of(raid.begin(), raid.end(),
                                [](Player* member)
                                {
                                    return member->HasAura(SPELL_FROSTBOLT_VOLLEY_10) ||
                                           member->HasAura(SPELL_FROSTBOLT_VOLLEY_25);
                                });
    if (!up || (state.volleyMs && getMSTimeDiff(state.volleyMs, now) < SAME_VOLLEY_MS))
        return;

    state.volleyMs = now;
    state.missedSavers.clear();
    state.lateVolleys += state.phase == KelthuzadPhase::Guardians ? 1 : 0;
}

bool CanSave(Player* member) { return member->IsAlive() && !Frozen(member) && !Chained(member); }

std::pair<Player*, RaidCover> SaverWith(KelthuzadEncounterState const& state, std::vector<Player*> const& raid,
                                        std::initializer_list<RaidCover> covers)
{
    for (RaidCover const cover : covers)
        for (Player* member : raid)
        {
            bool const rescues = IsRaidCoverChannel(cover) && state.rescue.count(member->GetGUID());
            if (!rescues && CanSave(member) && !state.missedSavers.count(member->GetGUID()) &&
                ReadyRaidCover(member, cover))
                return {member, cover};
        }

    return {nullptr, RaidCover::None};
}

bool HasSaved(Player* saver, RaidCover cover)
{
    uint32 const spellId = RaidCoverSpellId(AiOf(saver), cover);
    return spellId && saver->GetSpellHistory()->HasCooldown(spellId);
}

void SettleRaidSaver(KelthuzadEncounterState& state, Player* bot, uint32 now)
{
    ObjectGuid const guid = state.raidSaver.Get();
    if (!guid)
        return;

    Player* saver = ObjectAccessor::GetPlayer(*bot, guid);
    if (saver && HasSaved(saver, state.raidSave))
    {
        state.raidSavedMs = now;
        state.volleyAnswered = state.lateVolleys >= LATE_VOLLEY;
        state.missedSavers.clear();
    }
    else if (saver && CanSave(saver) && getMSTimeDiff(state.raidSaverMs, now) <= RAID_SAVE_CAST_MS)
        return;
    else
        state.missedSavers.insert(guid);

    state.raidSaver = ObjectGuid::Empty;
}
}

Player* FrozenPatient(Player* bot)
{
    auto const& rescue = KelthuzadStateOf(bot).rescue;
    auto const duty = rescue.find(bot->GetGUID());
    Player* victim = duty == rescue.end() ? nullptr : ObjectAccessor::GetPlayer(*bot, duty->second);
    return InDanger(victim) ? victim : nullptr;
}

bool HealFrozen(Player* bot)
{
    Player* victim = FrozenPatient(bot);
    return CastRaidThroughputHeal(AiOf(bot), victim) ||
           (victim && victim->HasAuraType(SPELL_AURA_SCHOOL_IMMUNITY) &&
            std::any_of(SHIELDED_HEALS.begin(), SHIELDED_HEALS.end(),
                        [=](std::string const& heal) { return AiOf(bot)->CastSpell(heal, victim); }));
}

uint32 TankButton(Player* bot, char const* note)
{
    if (!InFight(bot))
        return 0;

    auto const& guardians = ViewOf(bot).guardians;
    bool const swarmed = HoldsGuardians(bot) && std::count_if(guardians.begin(), guardians.end(),
                                                              [bot](Creature* guardian) {
                                                                  return HeldBy(guardian) == bot;
                                                              }) >= MANY_GUARDIANS;
    bool const bolted = KelthuzadStateOf(bot).boltOpen && HeldBy(ViewOf(bot).boss) == bot && PlayerbotAI::IsTank(bot);
    return swarmed || bolted ? NextTankDefensive(AiOf(bot), bot, note, !bolted) : 0;
}

uint32 RaidSaveDue(Player* bot)
{
    KelthuzadEncounterState const& state = KelthuzadStateOf(bot);
    return Fighting(bot) && state.raidSaver.Get() == bot->GetGUID() ? ReadyRaidCover(bot, state.raidSave) : 0;
}

bool CastRaidSave(Player* bot)
{
    uint32 const spellId = RaidSaveDue(bot);
    if (!spellId || !AiOf(bot)->CastSpell(spellId, bot))
        return false;

    FinishRaidCover(AiOf(bot), KelthuzadStateOf(bot).raidSave);
    return true;
}

void UpdateRescues(KelthuzadEncounterState& state, Player* bot)
{
    std::vector<ObjectGuid> ended;
    for (auto const& [healerGuid, victimGuid] : state.rescue)
    {
        Player* healer = ObjectAccessor::GetPlayer(*bot, healerGuid);
        if (!healer || !MayRescue(state, healer) || !InDanger(ObjectAccessor::GetPlayer(*bot, victimGuid)))
            ended.push_back(healerGuid);
    }
    for (ObjectGuid const& healerGuid : ended)
        state.rescue.erase(healerGuid);

    std::vector<Player*> const raid = LivingRaiders(bot);
    std::vector<Player*> victims = raid;
    std::erase_if(victims,
                  [&state](Player* member)
                  {
                      return !InDanger(member) ||
                             std::any_of(state.rescue.begin(), state.rescue.end(), [member](auto const& duty)
                                         { return duty.second == member->GetGUID(); });
                  });
    std::sort(victims.begin(), victims.end(),
              [](Player* lhs, Player* rhs) { return lhs->GetHealthPct() < rhs->GetHealthPct(); });
    for (Player* victim : victims)
    {
        Player* healer = NearestTo(victim, raid,
                                   [&](Player* member)
                                   {
                                       return MayRescue(state, member) && !state.rescue.count(member->GetGUID()) &&
                                              !member->GetCurrentSpell(CURRENT_CHANNELED_SPELL) &&
                                              member->IsWithinCombatRange(victim, HEAL_YARDS);
                                   });
        if (!healer)
            continue;

        state.rescue[healer->GetGUID()] = victim->GetGUID();
        CutCastElsewhere(healer, victim);
    }
}

void UpdateRaidSaver(KelthuzadEncounterState& state, Player* bot, uint32 now)
{
    std::vector<Player*> const raid = LivingRaiders(bot);
    NoteVolley(state, raid, now);

    SettleRaidSaver(state, bot, now);
    if (state.raidSaver.Get() || (state.raidSavedMs && getMSTimeDiff(state.raidSavedMs, now) < RAID_SAVE_GAP_MS))
        return;

    bool const manyHurt =
        std::count_if(raid.begin(), raid.end(), [](Player* member)
                      { return Frozen(member) || member->GetHealthPct() < HURT_PCT; }) >= MANY_HURT;
    bool const lateVolley = state.lateVolleys >= LATE_VOLLEY && !state.volleyAnswered;
    if (!manyHurt && !lateVolley)
    {
        state.missedSavers.clear();
        return;
    }

    auto const [saver, cover] =
        manyHurt
            ? SaverWith(state, raid, {RaidCover::DivineSacrifice, RaidCover::DivineHymn, RaidCover::Tranquility})
            : SaverWith(state, raid, {RaidCover::DivineHymn, RaidCover::Tranquility, RaidCover::DivineSacrifice});
    if (!saver)
        return;

    state.raidSave = cover;
    state.raidSaverMs = now;
    state.raidSaver = saver->GetGUID();
    state.rescue.erase(saver->GetGUID());
    CutCast(saver);
}
}
