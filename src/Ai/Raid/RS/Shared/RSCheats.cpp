/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSCheats.h"

#include <unordered_map>

#include "Creature.h"
#include "Halion.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSData.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "ThreatManager.h"
#include "Timer.h"

using namespace RsHalion;

namespace
{
struct CheatState
{
    uint32 tankAuraLastApply = 0;
    uint32 addBuffLastApply = 0;
    uint32 halionRootLastScan = 0;
    std::unordered_map<ObjectGuid, uint32> breathTwilightGrant;
    std::unordered_map<ObjectGuid, uint32> breathPhysicalGrant;
    std::unordered_map<ObjectGuid, uint32> p3RescueGrant;
    std::unordered_map<ObjectGuid, uint32> consumptionGrant;
};

RaidInstanceState<CheatState> cheatStates;

void NoteCheat(Player* bot, char const* key, Unit* target = nullptr) { RaidObs::NoteCheat(bot, key, target); }

void GrantBarrier(Player* player, char const* key)
{
    player->AddAura(RS_SPELL_MAGIC_BARRIER, player);
    NoteCheat(player, key);
}

void HandleTankAuras(Creature* creature)
{
    uint32 const instanceId = creature->GetMap()->GetInstanceId();
    uint32 const now = getMSTime();

    uint32& last = cheatStates.For(instanceId).tankAuraLastApply;
    if (last != 0 && getMSTimeDiff(last, now) < 2000)
        return;
    last = now;

    Map::PlayerList const& players = creature->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (!player || !player->IsAlive() || !GET_PLAYERBOT_AI(player) || !PlayerbotAI::IsTank(player))
            continue;
        RsCheatKeepAura(player, "hal.tankaura", RS_SPELL_PAIN_SUPPRESION);
    }
}

void HandleAddBuff(Creature* creature)
{
    uint32 const instanceId = creature->GetMap()->GetInstanceId();
    uint32 const now = getMSTime();

    uint32& last = cheatStates.For(instanceId).addBuffLastApply;
    if (last != 0 && getMSTimeDiff(last, now) < 2000)
        return;
    last = now;

    bool addsAlive = false;
    Map::PlayerList const& players = creature->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (!player)
            continue;
        if (Creature* add = player->FindNearestCreature(NPC_LIVING_INFERNO, 200.0f); add && add->IsAlive())
        {
            addsAlive = true;
            break;
        }
        if (Creature* add = player->FindNearestCreature(NPC_LIVING_EMBER, 200.0f); add && add->IsAlive())
        {
            addsAlive = true;
            break;
        }
    }

    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (!player || !player->IsAlive() || !GET_PLAYERBOT_AI(player))
            continue;
        bool const wantEmpowered = addsAlive && !player->HasAura(SPELL_TWILIGHT_REALM);
        if (wantEmpowered)
            RsCheatKeepAura(player, "hal.addbuff", RS_SPELL_EMPOWERED_BLOOD);
        else if (player->HasAura(RS_SPELL_EMPOWERED_BLOOD))
            player->RemoveAura(RS_SPELL_EMPOWERED_BLOOD);
    }
}

void HandleP3TankRescue(Creature* creature)
{
    uint32 const now = getMSTime();
    uint32 const rescueMs = 5000;
    float const bossHp = creature->GetHealthPct();

    auto& grantStart = cheatStates.For(creature->GetMap()->GetInstanceId()).p3RescueGrant;

    Map::PlayerList const& players = creature->GetMap()->GetPlayers();

    bool physicalHealerAlive = false;
    bool twilightHealerAlive = false;
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (!player || !player->IsAlive() || !PlayerbotAI::IsHeal(player))
            continue;
        if (RsHalionInTwilight(player))
            twilightHealerAlive = true;
        else
            physicalHealerAlive = true;
    }

    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (!player || !player->IsAlive() || !GET_PLAYERBOT_AI(player) || !PlayerbotAI::IsTank(player))
            continue;

        bool const tankTwilight = RsHalionInTwilight(player);
        bool const healerInRealm = tankTwilight ? twilightHealerAlive : physicalHealerAlive;

        ObjectGuid const guid = player->GetGUID();

        if (!tankTwilight && bossHp >= 46.0f)
        {
            GrantBarrier(player, "hal.rescue");
            grantStart.erase(guid);
            continue;
        }

        if (bossHp > 50.0f)
            continue;

        auto granted = grantStart.find(guid);

        if (granted != grantStart.end())
        {
            if (getMSTimeDiff(granted->second, now) >= rescueMs)
            {
                player->RemoveAura(RS_SPELL_MAGIC_BARRIER);
                grantStart.erase(granted);
            }
            else
                GrantBarrier(player, "hal.rescue");
            continue;
        }

        if (!player->HealthAbovePct(50) && healerInRealm)
        {
            GrantBarrier(player, "hal.rescue");
            grantStart[guid] = now;
        }
    }
}

void HandleBreathGodMode(Creature* boss, uint32 const* breathIds, size_t breathCount, bool twilight)
{
    uint32 const now = getMSTime();
    uint32 const holdMs = 1000;

    bool casting = false;
    for (size_t i = 0; i < breathCount; ++i)
    {
        if (boss->FindCurrentSpellBySpellId(breathIds[i]))
        {
            casting = true;
            break;
        }
    }

    CheatState& state = cheatStates.For(boss->GetMap()->GetInstanceId());
    std::unordered_map<ObjectGuid, uint32>& grantStart =
        twilight ? state.breathTwilightGrant : state.breathPhysicalGrant;

    Map::PlayerList const& players = boss->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (!player || !player->IsAlive() || !GET_PLAYERBOT_AI(player) || PlayerbotAI::IsTank(player) ||
            RsHalionInTwilight(player) != twilight)
            continue;

        ObjectGuid const guid = player->GetGUID();
        if (casting)
        {
            GrantBarrier(player, "hal.breathbarrier");
            grantStart[guid] = now;
            continue;
        }

        auto granted = grantStart.find(guid);
        if (granted == grantStart.end())
            continue;

        if (getMSTimeDiff(granted->second, now) >= holdMs)
        {
            player->RemoveAura(RS_SPELL_MAGIC_BARRIER);
            grantStart.erase(granted);
        }
        else
            GrantBarrier(player, "hal.breathbarrier");
    }
}

void HandleCombustionDispel(Creature* physical)
{
    Map::PlayerList const& players = physical->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (!player || !player->IsAlive() || GET_PLAYERBOT_AI(player))
            continue;
        if (!RsHalionHasCombustion(player) || !RsHalionCombustionPlayerSafe(player))
            continue;

        RsCheatExpireAuras(player, "hal.humancombustion", {SPELL_FIERY_COMBUSTION, SPELL_MARK_OF_COMBUSTION});
    }
}

void HandleConsumptionGodMode(Creature* twilight)
{
    if (!twilight->GetMap()->IsHeroic())
        return;

    uint32 const now = getMSTime();
    uint32 const holdMs = 2000;

    auto& grantStart = cheatStates.For(twilight->GetMap()->GetInstanceId()).consumptionGrant;

    Map::PlayerList const& players = twilight->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (!player || !player->IsAlive() || !GET_PLAYERBOT_AI(player))
            continue;

        ObjectGuid const guid = player->GetGUID();
        if (player->HasAura(SPELL_SOUL_CONSUMPTION))
        {
            GrantBarrier(player, "hal.consumebarrier");
            grantStart[guid] = now;
            continue;
        }

        auto granted = grantStart.find(guid);
        if (granted == grantStart.end())
            continue;

        if (getMSTimeDiff(granted->second, now) >= holdMs)
        {
            player->RemoveAura(RS_SPELL_MAGIC_BARRIER);
            grantStart.erase(granted);
        }
        else
            GrantBarrier(player, "hal.consumebarrier");
    }
}

void HandleConsumptionDispel(Creature* twilight)
{
    float const bossX = twilight->GetPositionX();
    float const bossY = twilight->GetPositionY();

    Map::PlayerList const& players = twilight->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (!player || !player->IsAlive() || GET_PLAYERBOT_AI(player))
            continue;
        if (!RsHalionHasConsumption(player))
            continue;

        float const distToBoss = player->GetExactDist2d(bossX, bossY);
        if (distToBoss < RS_HALION_CONSUMPTION_OUT_DIST - RS_HALION_CONSUMPTION_OUT_REACH)
            continue;

        RsCheatExpireAuras(player, "hal.humanconsumption", {SPELL_SOUL_CONSUMPTION, SPELL_MARK_OF_CONSUMPTION});
    }
}

void HandleTwilightHalionRoot(Creature* creature)
{
    Player* twilightTank = nullptr;
    Map::PlayerList const& players = creature->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (player && player->IsAlive() && PlayerbotAI::IsTank(player) && RsHalionInTwilight(player))
        {
            twilightTank = player;
            break;
        }
    }

    bool const shouldRoot = creature->IsAlive() && creature->IsInCombat() && twilightTank;
    bool const rooted = creature->HasUnitState(UNIT_STATE_ROOT);

    if (shouldRoot && !rooted)
        creature->SetControlled(true, UNIT_STATE_ROOT);
    else if (!shouldRoot && rooted)
        creature->SetControlled(false, UNIT_STATE_ROOT);

    if (shouldRoot)
    {
        NoteCheat(twilightTank, "hal.twiroot", creature);

        Position const& home = creature->GetHomePosition();
        if (creature->GetExactDist2d(home.GetPositionX(), home.GetPositionY()) > 3.0f)
        {
            creature->NearTeleportTo(home.GetPositionX(), home.GetPositionY(),
                                     home.GetPositionZ(), home.GetOrientation());
            NoteCheat(twilightTank, "hal.teleport", creature);
        }
    }

    if (creature->IsAlive() && creature->IsInCombat())
    {
        HandleTankAuras(creature);
        HandleAddBuff(creature);
        static uint32 const darkBreathIds[] = {
            SPELL_DARK_BREATH, SPELL_DARK_BREATH_25N, SPELL_DARK_BREATH_10H, SPELL_DARK_BREATH_25H
        };
        HandleBreathGodMode(creature, darkBreathIds, sizeof(darkBreathIds) / sizeof(darkBreathIds[0]), true);
        HandleConsumptionDispel(creature);
        HandleConsumptionGodMode(creature);
    }
}

void HandleHalionRoot(Creature* creature)
{
    uint32 const instanceId = creature->GetMap()->GetInstanceId();

    bool const fightActive = creature->IsAlive() && creature->IsInCombat();

    if (!fightActive)
    {
        if (creature->HasUnitState(UNIT_STATE_ROOT))
            creature->SetControlled(false, UNIT_STATE_ROOT);
        cheatStates.Reset(instanceId);
        return;
    }

    HandleTankAuras(creature);
    HandleAddBuff(creature);

    static uint32 const flameBreathIds[] = {
        SPELL_FLAME_BREATH, SPELL_FLAME_BREATH_ALT1, SPELL_FLAME_BREATH_ALT2, SPELL_FLAME_BREATH_ALT3,
        SPELL_FLAME_BREATH_ALT4, SPELL_FLAME_BREATH_ALT5, SPELL_FLAME_BREATH_ALT6
    };
    HandleBreathGodMode(creature, flameBreathIds, sizeof(flameBreathIds) / sizeof(flameBreathIds[0]), false);
    HandleCombustionDispel(creature);

    bool const physicalActive = creature->GetDisplayId() == creature->GetNativeDisplayId();

    if (!physicalActive)
    {
        if (creature->HasUnitState(UNIT_STATE_ROOT))
            creature->SetControlled(false, UNIT_STATE_ROOT);
        return;
    }

    if (creature->GetMap()->IsHeroic() && !creature->HealthAbovePct(51))
        HandleP3TankRescue(creature);

    uint32 const now = getMSTime();
    uint32& last = cheatStates.For(instanceId).halionRootLastScan;
    if (last != 0 && getMSTimeDiff(last, now) < 1000)
        return;
    last = now;

    Player* mainTank = nullptr;
    Map::PlayerList const& players = creature->GetMap()->GetPlayers();
    for (Map::PlayerList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        Player* player = it->GetSource();
        if (player && player->IsAlive() && PlayerbotAI::IsMainTank(player))
        {
            mainTank = player;
            break;
        }
    }

    bool const shouldRoot = mainTank != nullptr;
    bool const rooted = creature->HasUnitState(UNIT_STATE_ROOT);

    if (shouldRoot && !rooted)
        creature->SetControlled(true, UNIT_STATE_ROOT);
    else if (!shouldRoot && rooted)
        creature->SetControlled(false, UNIT_STATE_ROOT);

    if (shouldRoot)
        NoteCheat(mainTank, "hal.root", creature);
}
}

void RsCheatForceThreat(PlayerbotAI* botAI, char const* key, Unit* target)
{
    Player* bot = botAI->GetBot();
    if (!botAI->HasCheat(BotCheatMask::raid) || !target || target->GetVictim() == bot)
        return;

    ThreatManager& mgr = target->GetThreatMgr();
    mgr.AddThreat(bot, 1000000.0f, nullptr, true, true);
    mgr.FixateTarget(bot);
    NoteCheat(bot, key, target);
}

void RsCheatAddThreat(PlayerbotAI* botAI, char const* key, Unit* target)
{
    Player* bot = botAI->GetBot();
    if (!botAI->HasCheat(BotCheatMask::raid) || target->GetVictim() == bot)
        return;

    target->GetThreatMgr().AddThreat(bot, 1000000.0f, nullptr, true, true);
    NoteCheat(bot, key, target);
}

void RsCheatFixate(PlayerbotAI* botAI, char const* key, Unit* target)
{
    if (!botAI->HasCheat(BotCheatMask::raid))
        return;

    target->GetThreatMgr().FixateTarget(botAI->GetBot());
    NoteCheat(botAI->GetBot(), key, target);
}

void RsCheatResetTaunt(PlayerbotAI* botAI, char const* key, uint32 tauntId)
{
    if (!botAI->HasCheat(BotCheatMask::raid))
        return;

    Player* bot = botAI->GetBot();
    bool const onCooldown = bot->GetSpellHistory()->HasCooldown(tauntId);
    bot->GetSpellHistory()->ResetCooldown(tauntId, true);
    if (onCooldown)
        NoteCheat(bot, key);
}

void RsCheatFacing(Player* bot, char const* key, Unit* target, float orientation)
{
    target->SetFacingTo(orientation);
    NoteCheat(bot, key, target);
}

void RsCheatKeepAura(Player* bot, char const* key, uint32 spellId)
{
    if (bot->HasAura(spellId))
        return;

    bot->AddAura(spellId, bot);
    NoteCheat(bot, key);
}

void RsCheatBarrierFor(PlayerbotAI* botAI, char const* key, uint32 durationMs)
{
    Player* bot = botAI->GetBot();
    GrantBarrier(bot, key);

    ObjectGuid const guid = bot->GetGUID();
    botAI->AddTimedEvent([guid]()
    {
        if (Player* p = ObjectAccessor::FindPlayer(guid))
            p->RemoveAura(RS_SPELL_MAGIC_BARRIER);
    }, durationMs);
}

void RsCheatExpireAuras(Player* player, char const* key, std::initializer_list<uint32> spellIds)
{
    for (uint32 const spellId : spellIds)
        player->RemoveAurasDueToSpell(spellId, ObjectGuid::Empty, 0, AURA_REMOVE_BY_EXPIRE);
    NoteCheat(player, key);
}

void RsCheatDropAura(Player* player, char const* key, uint32 spellId)
{
    if (!player->HasAura(spellId))
        return;

    player->RemoveAura(spellId);
    NoteCheat(player, key);
}

void RsCheatOnCreatureUpdate(Creature* creature)
{
    if (creature->GetEntry() == NPC_HALION)
        HandleHalionRoot(creature);
    else if (creature->GetEntry() == NPC_TWILIGHT_HALION)
        HandleTwilightHalionRoot(creature);
}
