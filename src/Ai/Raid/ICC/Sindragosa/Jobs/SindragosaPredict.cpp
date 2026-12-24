/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaPredict.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <tuple>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SindragosaBuffet.h"
#include "SindragosaHeals.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Trigger.h"

namespace IccSindragosa
{
namespace
{
constexpr float LATER_SWING_SHARE = 0.6f;
constexpr float BREATH_CONE_DEG = 24.0f;
constexpr float RESIST_SPREAD = 0.2f;
constexpr float RESIST_STEPS = 10.0f;
constexpr char const* BEACON_TRIGGER = "beacon of light on tank";

uint8 AheadRank(Player* healer)
{
    switch (healer->getClass())
    {
        case CLASS_PALADIN:
            return 0;
        case CLASS_SHAMAN:
            return 1;
        case CLASS_DRUID:
            return 2;
        default:
            return 3;
    }
}

bool PredictsHits(SgState const& st) { return st.phase != IccSindragosaPhaseId::Air; }

bool UnableToHeal(SgState const& st, Player* healer)
{
    SgBotState const* bs = BotOf(st, healer);
    return IsTombed(healer) || (bs && bs->unchainedHeld);
}

bool Walks(SgState const& st, Player* healer)
{
    SgBotState const* bs = BotOf(st, healer);
    return bs && bs->walk != WalkKind::None && !bs->walkParked;
}

bool WalksOnly(SgState const& st, Player* healer)
{
    return Walks(st, healer) && BotOf(st, healer)->walk != WalkKind::Stand;
}

bool HealsAhead(SgState const& st, Player* healer, Player* holder)
{
    auto const duty = st.healer.find(healer->GetGUID());
    return st.phase == IccSindragosaPhaseId::Last && holder && duty != st.healer.end() &&
           static_cast<HealDuty>(duty->second) == HealDuty::Tanks && !UnableToHeal(st, healer) && !Walks(st, healer) &&
           !CarriesUnchained(healer) && !IsBeaconed(healer) && PredictiveHealing::InHealReach(healer, holder);
}

std::vector<PredictiveHealing::Healer> PredictedHealers(SgState const& st, std::vector<Player*> const& members,
                                                        Player* holder)
{
    std::vector<Player*> bots;
    for (Player* member : members)
        if (IsDutyBot(member) && IsHealer(member) && member->IsAlive())
            bots.push_back(member);

    std::sort(bots.begin(), bots.end(),
              [](Player* a, Player* b)
              { return std::make_tuple(AheadRank(a), a->GetGUID()) < std::make_tuple(AheadRank(b), b->GetGUID()); });

    bool named = false;
    std::vector<PredictiveHealing::Healer> healers;
    for (Player* healer : bots)
    {
        bool const ahead = !named && HealsAhead(st, healer, holder);
        named = named || ahead;
        healers.push_back({healer, ahead});
    }

    return healers;
}

float BreathArc(SpellInfo const* breath)
{
    SpellCone const* cone = sSpellMgr->GetSpellCone(breath->Id);
    return (cone ? static_cast<float>(cone->cone_degrees) : BREATH_CONE_DEG) * static_cast<float>(M_PI) / 180.0f;
}

uint32 MostBreath(Creature* boss, Player* tank, SpellInfo const* breath)
{
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        SpellEffectInfo const& effect = breath->Effects[i];
        if (effect.Effect != SPELL_EFFECT_SCHOOL_DAMAGE)
            continue;

        uint32 const most = static_cast<uint32>(std::max(effect.BasePoints + effect.DieSides, 0));
        uint32 const done = boss->SpellDamageBonusDone(tank, breath, most, SPELL_DIRECT_DAMAGE, i);
        float const taken =
            static_cast<float>(tank->SpellDamageBonusTaken(boss, breath, done, SPELL_DIRECT_DAMAGE));
        float const resist = Unit::GetEffectiveResistChance(boss, breath->GetSchoolMask(), tank);
        float const least = std::max(std::floor((resist - RESIST_SPREAD) * RESIST_STEPS) + 1.0f, 0.0f) / RESIST_STEPS;
        return static_cast<uint32>(taken * (1.0f - least));
    }

    return 0;
}

void AddBreath(PredictiveHealing::Fight& fight, Creature* boss)
{
    Spell* cast = BreathCast(boss);
    float const arc = cast ? BreathArc(cast->GetSpellInfo()) : 0.0f;
    bool const noted = RaidObs::Active();
    for (Player* tank : fight.tanks)
    {
        uint32 const size = cast && boss->HasInArc(arc, tank) ? MostBreath(boss, tank, cast->GetSpellInfo()) : 0;
        if (size)
            fight.casts.push_back(
                {tank->GetGUID(),
                 {boss->GetGUID(), static_cast<uint32>(std::max(cast->GetCastTimeRemaining(), 0)), size, false}});

        if (noted)
            NoteDerived(tank, "sg.breathhit", size ? std::to_string(size) : std::string("none"));
    }
}

Player* LowestHurt(std::vector<Player*> const& members, Player* healer, Player* holder)
{
    Player* lowest = nullptr;
    float below = sPlayerbotAIConfig.AlmostFullHealth;
    for (Player* member : members)
    {
        float const health = member->GetHealthPct();
        if (member == holder || !member->IsAlive() || IsTombed(member) || health >= below ||
            !PredictiveHealing::InHealReach(healer, member))
            continue;

        lowest = member;
        below = health;
    }

    return lowest;
}

bool IsDying(Player* member)
{
    return member->IsAlive() && !IsTombed(member) && !IsTankPlayer(member) &&
           member->GetHealthPct() < sPlayerbotAIConfig.CriticalHealth;
}

bool BeaconFirst(PlayerbotAI* botAI)
{
    if (botAI->GetBot()->getClass() != CLASS_PALADIN || GetSgLowHolder(botAI))
        return false;

    Trigger* beacon = botAI->GetAiObjectContext()->GetTrigger(BEACON_TRIGGER);
    return beacon && beacon->IsActive();
}

bool TooLate(PlayerbotAI* botAI, uint32 spellId) { return IsSgCastLate(botAI, sSpellMgr->GetSpellInfo(spellId)); }
}

void UpdatePrediction(SgState& st, Player* bot, Creature* boss, uint32 now)
{
    if (!PredictiveHealing::BeginRun(st.prediction, now))
        return;

    if (!PredictsHits(st) || !boss->IsInCombat())
    {
        PredictiveHealing::Stop(st.prediction);
        return;
    }

    PredictiveHealing::Fight fight;
    fight.members = MembersOnMap(bot);
    Unit* const holder = boss->GetVictim();
    for (Player* member : fight.members)
        if (member->IsAlive() && !IsTombed(member) && (IsTankPlayer(member) || RoleOf(st, member) != TankRole::None))
            fight.tanks.push_back(member);

    std::stable_partition(fight.tanks.begin(), fight.tanks.end(), [holder](Player* tank) { return tank == holder; });
    Player* const held = !fight.tanks.empty() && fight.tanks.front() == holder ? fight.tanks.front() : nullptr;
    fight.attackers.push_back({boss, LATER_SWING_SHARE});
    AddBreath(fight, boss);
    fight.healers = PredictedHealers(st, fight.members, held);
    fight.busy = [&st](Player* healer) { return UnableToHeal(st, healer) || WalksOnly(st, healer); };
    fight.instantsOnly = [&st](Player* healer) { return Walks(st, healer); };
    fight.spellHeld = [](Player* healer, uint32 spellId) { return TooLate(GET_PLAYERBOT_AI(healer), spellId); };
    fight.beaconFeed = [&fight, held](Player* healer) { return LowestHurt(fight.members, healer, held); };
    fight.dying = &IsDying;
    fight.tankHealDue = [](Player* healer) { return GetSgLowHolder(GET_PLAYERBOT_AI(healer)) != nullptr; };
    PredictiveHealing::Run(st.prediction, bot, fight, now);
}

Player* GetSgHealAhead(PlayerbotAI* botAI, PredictiveHealing::HealAhead& plan, bool& hold)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || bot->isMoving() || UnableToHeal(*st, bot) || Walks(*st, bot))
        return nullptr;

    PredictiveHealing::HealAhead const* due = PredictiveHealing::DueAhead(st->prediction, bot, hold);
    if (!due || TooLate(botAI, due->spell) || BeaconFirst(botAI))
        return nullptr;

    plan = *due;
    Player* target = PlayerOf(bot, plan.target);
    return target && target->IsAlive() ? target : nullptr;
}

Player* GetSgSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer& answer)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    PredictiveHealing::SpikeAnswer const* due =
        st && bot->IsAlive() && !UnableToHeal(*st, bot) ? PredictiveHealing::DueSpike(st->prediction, bot) : nullptr;
    if (!due)
        return nullptr;

    answer = *due;
    Player* tank = PlayerOf(bot, answer.tank);
    return tank && tank->IsAlive() && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}

bool CastSgSpikeHeal(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer const& answer, Player* tank)
{
    SgState const* st = LiveStateOf(botAI);
    return st && PredictiveHealing::CastSpike(botAI, answer, tank, Walks(*st, botAI->GetBot()),
                                              [botAI](uint32 spellId) { return TooLate(botAI, spellId); });
}
}
