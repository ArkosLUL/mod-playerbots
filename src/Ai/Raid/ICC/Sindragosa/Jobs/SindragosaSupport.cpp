/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaSupport.h"

#include <string>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr uint32 COVER_FROM_MS = 18000;
constexpr uint32 COVER_BUFFET_STACKS = 5;
constexpr float COVER_RANGE = 40.0f;
constexpr uint32 SPELL_SG_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_SG_GUARDIAN_SPIRIT = 47788;
constexpr uint32 SPELL_SG_HAND_OF_SACRIFICE = 6940;
constexpr uint32 FREEDOM_AIR_MS = 6000;
constexpr uint32 FREEDOM_HOLDER_STACKS = 3;
constexpr float FREEDOM_RANGE = 30.0f;
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;

bool Covered(Player* holder)
{
    return holder->HasAura(SPELL_SG_PAIN_SUPPRESSION) || holder->HasAura(SPELL_SG_GUARDIAN_SPIRIT) ||
           holder->HasAura(SPELL_SG_HAND_OF_SACRIFICE);
}

char const* CoverSpell(Player* healer, Unit* holder)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(healer);
    if (!ai)
        return nullptr;

    std::vector<char const*> names;
    if (healer->getClass() == CLASS_PRIEST)
        names = {"pain suppression", "guardian spirit"};
    else if (healer->getClass() == CLASS_PALADIN)
        names = {"hand of sacrifice"};

    for (char const* name : names)
    {
        uint32 const spellId = ai->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && healer->IsWithinCombatRange(holder, healer->GetSpellMaxRangeForTarget(holder, info)) &&
            ai->CanCastSpell(spellId, holder))
            return name;
    }

    return nullptr;
}
}

void AssignFreedom(SgState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    st.freedom.clear();
    if (!boss->IsInCombat())
        return;

    uint32 const breathId = sSpellMgr->GetSpellIdForDifficulty(SPELL_SG_FROST_BREATH, boss);
    std::vector<Player*> wanted;
    if (st.phase == IccSindragosaPhaseId::Air)
    {
        if (getMSTimeDiff(st.airStartMs, now) <= FREEDOM_AIR_MS)
            for (Player* member : members)
                if (IsTankPlayer(member) && member->HasAura(breathId) && !IsTombed(member))
                    wanted.push_back(member);
    }
    else if (Player* holder = PlayerOf(bot, st.holder))
    {
        if (holder->GetAuraCount(breathId) >= FREEDOM_HOLDER_STACKS)
            wanted.push_back(holder);
    }

    std::unordered_set<ObjectGuid> busy;
    for (Player* target : wanted)
    {
        if (target->HasAura(SPELL_SG_HAND_OF_FREEDOM))
            continue;

        Player* best = nullptr;
        float bestDistance = 0.0f;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || member->getClass() != CLASS_PALADIN || busy.count(member->GetGUID()) ||
                IsTombed(member) || !member->HasSpell(SPELL_SG_HAND_OF_FREEDOM) ||
                member->GetSpellHistory()->HasCooldown(SPELL_SG_HAND_OF_FREEDOM))
                continue;

            float const distance = member->GetExactDist(target);
            if (distance <= FREEDOM_RANGE && (!best || distance < bestDistance))
            {
                best = member;
                bestDistance = distance;
            }
        }

        if (best)
        {
            busy.insert(best->GetGUID());
            st.freedom[best->GetGUID()] = target->GetGUID();
        }
    }
}

void AssignCover(SgState& st, Player* bot, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    st.coverBy.Clear();
    Player* holder = PlayerOf(bot, st.holder);
    bool const swapDue = st.swapper && !st.swapMissed;
    bool const window =
        CastingBreath(boss) || (st.lastBreathMs && getMSTimeDiff(st.lastBreathMs, now) >= COVER_FROM_MS);
    if (st.phase != IccSindragosaPhaseId::Last || !holder || swapDue || !window ||
        BuffetStacks(holder, boss) < COVER_BUFFET_STACKS || Covered(holder))
        return;

    Player* best = nullptr;
    float bestDistance = 0.0f;
    for (Player* member : members)
    {
        auto const bs = st.bots.find(member->GetGUID());
        if (!IsDutyBot(member) || !IsHealer(member) || IsTombed(member) ||
            (bs != st.bots.end() && bs->second.unchainedHeld))
            continue;

        float const distance = member->GetExactDist(holder);
        if (distance > COVER_RANGE || (best && distance >= bestDistance) || !member->IsWithinLOSInMap(holder) ||
            !CoverSpell(member, holder))
            continue;

        best = member;
        bestDistance = distance;
    }

    if (best)
        st.coverBy = best->GetGUID();
}

Unit* GetSgCoverTarget(PlayerbotAI* botAI, std::string& spell)
{
    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !IsHealer(bot) || !IsDutyBot(bot))
        return nullptr;

    SgBotState const* bs = BotOf(*st, bot);
    bool const held = bs && bs->unchainedHeld;
    Player* holder = st->coverBy == bot->GetGUID() && !held ? PlayerOf(bot, st->holder) : nullptr;
    char const* name = holder && !Covered(holder) ? CoverSpell(bot, holder) : nullptr;
    NoteDerived(bot, "sg.cover", name ? name : "none");
    if (!name)
        return nullptr;

    spell = name;
    return holder;
}

Unit* GetSgFreedomTarget(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    SgBotState const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!st || (bs && bs->unchainedHeld) || IsTombed(bot))
        return nullptr;

    auto const itr = st->freedom.find(bot->GetGUID());
    Player* target = itr != st->freedom.end() ? PlayerOf(bot, itr->second) : nullptr;
    if (!target || target->HasAura(SPELL_SG_HAND_OF_FREEDOM) || bot->GetExactDist(target) > FREEDOM_RANGE ||
        !bot->IsWithinLOSInMap(target))
        return nullptr;

    return botAI->CanCastSpell("hand of freedom", target) ? target : nullptr;
}

Unit* GetSgBeaconHealTarget(PlayerbotAI* botAI, std::string& spell)
{
    SgState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || st->beaconed.empty() || !IsDutyBot(bot) || !IsHealer(bot) || IsTombed(bot))
        return nullptr;

    SgBotState const* bs = BotOf(*st, bot);
    if (bs && bs->unchainedHeld)
        return nullptr;

    std::vector<char const*> names;
    switch (bot->getClass())
    {
        case CLASS_PRIEST:
            names = {"renew", "power word: shield"};
            break;
        case CLASS_DRUID:
            names = {"rejuvenation"};
            break;
        case CLASS_SHAMAN:
            names = {"riptide"};
            break;
        default:
            return nullptr;
    }

    for (ObjectGuid const& guid : st->beaconed)
    {
        Player* member = PlayerOf(bot, guid);
        if (!member || IsTombed(member) || bot->GetExactDist(member) > HEAL_REACH || !bot->IsWithinLOSInMap(member))
            continue;

        for (char const* name : names)
        {
            bool const shield = std::string(name) == "power word: shield";
            if (shield && (member->HasAura(SPELL_WEAKENED_SOUL) || botAI->HasAura(name, member)))
                continue;

            if (!shield && botAI->HasAura(name, member, false, true))
                continue;

            if (botAI->CanCastSpell(name, member))
            {
                spell = name;
                return member;
            }
        }
    }

    return nullptr;
}
}
