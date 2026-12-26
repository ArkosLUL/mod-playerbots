/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsChain.h"

#include <algorithm>
#include <string>

#include "Creature.h"
#include "FactionChampionsDefenceGrip.h"
#include "FactionChampionsTargets.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotTextMgr.h"
#include "Timer.h"
#include "ToCData.h"
#include "ToCRaidWide.h"

namespace ToCFactionChampionsFight
{
using namespace FactionChampionsGripChain;

namespace
{
std::vector<Player*> ChainDks(Player* bot)
{
    std::vector<Player*> dks = Fighters(bot);
    std::erase_if(dks, [](Player* player) { return !CanGrip(player); });
    return dks;
}

Creature* OpenChainOf(Player* bot, GripChainState const*& chain)
{
    chain = ChainOf(bot);
    return chain && !Closed(chain->turns) ? AliveCreature(bot, chain->target.Get()) : nullptr;
}
}

void CloseChain(GripChainState& chain)
{
    chain.target = ObjectGuid::Empty;
    chain.turns = Chain();
    Release(chain.posts, [](auto const&...) { return true; });
}

void AdvanceChain(Player* bot, GripChainState& chain, uint32 now)
{
    auto const stateOf = [bot](uint64 guid)
    {
        Player* dk = ObjectAccessor::GetPlayer(*bot, ObjectGuid(guid));
        LinkState link;
        link.present = dk && dk->IsAlive() && InControl(dk);
        link.gripCooldownMs = link.present ? dk->GetSpellHistory()->GetRemainingCooldown(SPELL_DEATH_GRIP) : 0;
        return link;
    };

    for (Skipped const& skip : Advance(chain.turns, now, stateOf))
    {
        Player* dk = ObjectAccessor::GetPlayer(*bot, ObjectGuid(skip.guid));
        if (!dk)
            continue;

        RaidObs::Note(dk, "fc.linkskip", SkipName(skip.reason));
        PlayerbotAI* dkAI = skip.reason == Skip::Cooldown ? AiOf(dk) : nullptr;
        if (dkAI)
        {
            uint32 const cooldown = dk->GetSpellHistory()->GetRemainingCooldown(SPELL_DEATH_GRIP);
            dkAI->TellMaster(PlayerbotTextMgr::instance().GetBotTextOrDefault(
                "toc_death_grip_skip", "Death Grip ready in %seconds s, skipping my grip",
                {{"%seconds", std::to_string((cooldown + 999) / 1000)}}));
        }
    }
}

void StartChain(Player* bot, GripChainState& chain, Unit* target)
{
    std::vector<Dk> dks;
    for (Player* player : ChainDks(bot))
        dks.push_back({player->GetGUID().GetRawValue(), PlayerbotAI::IsTank(player)});

    uint32 const now = getMSTime();
    CloseChain(chain);
    chain.target = target->GetGUID();
    chain.turns = Open(OrderLinks(dks), now);
    for (std::size_t post = 0; post < chain.turns.links.size(); ++post)
        chain.posts.Set(ObjectGuid(chain.turns.links[post]), static_cast<uint32>(post + 1));

    if (Closed(chain.turns))
    {
        chain.lastTarget = target->GetGUID();
        chain.lastLinkMs = now;
    }
}

Creature* ChainTarget(Player* bot)
{
    GripChainState const* chain = nullptr;
    return OpenChainOf(bot, chain);
}

std::vector<ObjectGuid> ChainGuards(Player* bot)
{
    std::vector<ObjectGuid> guarded;
    GripChainState const* chain = nullptr;
    if (Creature* chained = OpenChainOf(bot, chain))
        guarded.push_back(chained->GetGUID());

    if (chain && !chain->lastTarget.IsEmpty() && getMSTimeDiff(chain->lastLinkMs, getMSTime()) < GRIP_GUARD_TAIL_MS)
        guarded.push_back(chain->lastTarget);

    return guarded;
}

bool ChainGuarded(Player* bot, Unit* champion)
{
    if (MidJump(champion))
        return true;

    std::vector<ObjectGuid> const guarded = ChainGuards(bot);
    return std::ranges::find(guarded, champion->GetGUID()) != guarded.end();
}

bool HasChainLink(Player* bot)
{
    GripChainState const* chain = nullptr;
    return OpenChainOf(bot, chain) && Pending(chain->turns, bot->GetGUID().GetRawValue());
}

GripOrder ChainGripOrder(Player* bot)
{
    GripChainState const* chain = nullptr;
    Creature* target = OpenChainOf(bot, chain);
    uint64 const self = bot->GetGUID().GetRawValue();
    if (!target || !Pending(chain->turns, self))
        return {};

    uint32 const index = static_cast<uint32>(PostOf(chain->turns, self));
    Position const post = GetFactionChampionsChainPost(bot, index, PlayerbotAI::IsTank(bot));
    if (!Due(chain->turns, self, getMSTime(), MidJump(target)))
        return IsToCStagingHeld(AiOf(bot)) ? GripOrder{} : GripOrder{target, post, true};

    if (!Lands(SPELL_DEATH_GRIP, target))
        return {};

    Position const centre = PackCentre(bot).value_or(GetFactionChampionsLandingCentre(bot));
    bool const away = !target->IsInCombat() ||
                      bot->GetExactDist2d(&centre) >= target->GetExactDist2d(&centre) + GRIP_MIN_GAIN;
    if (away && bot->IsWithinCombatRange(target, GRIP_RANGE) && bot->IsWithinLOSInMap(target))
        return {target, bot->GetPosition()};

    float const span = target->GetExactDist2d(&post);
    float const share = span > GRIP_STAND_DIST ? GRIP_STAND_DIST / span : 1.0f;
    Position stand(target->GetPositionX() + (post.GetPositionX() - target->GetPositionX()) * share,
                   target->GetPositionY() + (post.GetPositionY() - target->GetPositionY()) * share,
                   post.GetPositionZ());
    if (ARENA_CENTER.GetExactDist2d(stand) > ARENA_FLOOR_RADIUS)
        stand = GripStand(target, centre).value_or(stand);

    return {target, stand};
}

bool FactionChampionsChainReady(Player* bot)
{
    return std::ranges::any_of(ChainDks(bot), [](Player* dk)
                               { return !dk->GetSpellHistory()->HasCooldown(SPELL_DEATH_GRIP); });
}

bool FactionChampionsChainGripDue(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    GripChainState const* chain = nullptr;
    Creature* target = bot ? OpenChainOf(bot, chain) : nullptr;
    return target && Due(chain->turns, bot->GetGUID().GetRawValue(), getMSTime(), MidJump(target));
}
}
