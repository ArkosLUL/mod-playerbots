/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesState.h"

#include <list>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "BloodPrincesBombs.h"
#include "BloodPrincesDefensives.h"
#include "BloodPrincesDispels.h"
#include "BloodPrincesFlames.h"
#include "BloodPrincesPlaces.h"
#include "BloodPrincesStands.h"
#include "BloodPrincesStateWrite.h"
#include "BloodPrincesTanks.h"
#include "BloodPrincesTargets.h"
#include "Creature.h"
#include "GenericBuffUtils.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCData.h"
#include "ICCSharedHelpers.h"
#include "PaladinBlessingAction.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Timer.h"

namespace IccBloodPrinces
{
namespace
{
constexpr float SCAN_RANGE = 100.0f;
constexpr uint32 SCAN_MS = 200;
constexpr uint32 DUTY_MS = 250;
constexpr float KELESETH_PARKED = 15.0f;
constexpr float KELESETH_DRIFTED = 19.0f;
constexpr float BOMB_LANDED_RISE = 6.0f;
constexpr uint32 BOMB_UNEXPLODED_LIFE_MS = 59000;

void Scan(BpcState& st, Player* bot, uint32 now)
{
    if (st.scanned && getMSTimeDiff(st.scanMs, now) < SCAN_MS)
        return;

    if (!st.scanned)
        st.pullMs = now;

    st.scanned = true;
    st.scanMs = now;
    auto const collect = [bot](uint32 entry, std::vector<ObjectGuid>& out)
    {
        out.clear();
        std::list<Creature*> found;
        bot->GetCreatureListWithEntryInGrid(found, entry, SCAN_RANGE);
        for (Creature* unit : found)
            if (unit->IsAlive())
                out.push_back(unit->GetGUID());
    };

    collect(NPC_BPC_KINETIC_BOMB, st.bombs);
    collect(NPC_BPC_DARK_NUCLEUS, st.nuclei);

    std::vector<ObjectGuid> targets;
    collect(NPC_BPC_KINETIC_BOMB_TARGET, targets);
    st.bombTargets.clear();
    for (Creature* target : Resolve(bot, targets))
        st.bombTargets.push_back(target->GetPosition());

    std::unordered_map<ObjectGuid, BombSeen> seen;
    std::vector<ObjectGuid> unexploded;
    for (Creature* bomb : Resolve(bot, st.bombs))
    {
        auto const before = st.bombSeen.find(bomb->GetGUID());
        seen[bomb->GetGUID()] = {BombRise(st, bomb), before != st.bombSeen.end() ? before->second.firstMs : now};
        if (!bomb->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            unexploded.push_back(bomb->GetGUID());
        else if (st.landedBombs.insert(bomb->GetGUID()).second)
            st.landedMs = now;
    }

    st.bombs = std::move(unexploded);

    for (auto const& [guid, last] : st.bombSeen)
        if (!seen.count(guid) && last.rise <= BOMB_LANDED_RISE &&
            getMSTimeDiff(last.firstMs, now) < BOMB_UNEXPLODED_LIFE_MS && st.landedBombs.insert(guid).second)
            st.landedMs = now;

    st.bombSeen = std::move(seen);

    std::vector<ObjectGuid> plain;
    collect(NPC_BPC_BALL_OF_FLAME, plain);
    collect(NPC_BPC_BALL_OF_INFERNO_FLAME, st.balls);
    st.balls.insert(st.balls.end(), plain.begin(), plain.end());

    std::vector<ObjectGuid> vortices;
    collect(NPC_BPC_SHOCK_VORTEX, vortices);
    st.vortices.clear();
    for (Creature* vortex : Resolve(bot, vortices))
        st.vortices.push_back(vortex->GetPosition());
}

void RefreshDuties(BpcState& st, Player* bot, Creature* valanar, uint32 now)
{
    if (st.dutiesRan && getMSTimeDiff(st.dutyMs, now) < DUTY_MS)
        return;

    st.dutiesRan = true;
    st.dutyMs = now;
    std::vector<Player*> const members = MembersOnMap(bot);
    AssignTanks(st, members, SplitsPrincePair(bot));
    AssignMisdirect(st, bot, members, now);
    DropOpeningNodes(st);
    AssignBombs(st, bot, members);
    TrackBombShots(st, members, now);
    AssignPetBombs(st, bot, members);
    AssignSoak(st, bot, members);
    UpdateScatter(st, members, valanar, now);
    UpdatePlaces(st, members, EmpoweredPrince(bot), now);
    AssignHymn(st, members);
    UpdateDispel(st, bot, members);

    if (Creature* keleseth = LivePrince(bot, BPC_PRINCE_KELESETH))
    {
        float const off = keleseth->GetExactDist2d(ICC_BPC_KELESETH_SPOT);
        st.kelesethParked = st.kelesethParked ? off <= KELESETH_DRIFTED : off <= KELESETH_PARKED;
    }
}

void NoteDuties(BpcState const& st, Player* bot)
{
    if (!RaidObs::Active())
        return;

    if (st.bomb.count(bot->GetGUID()))
    {
        bool const walking = PlaceWalkOf(st, bot) == PlaceWalk::Bomb;
        NoteDerived(bot, "bpc.juggle", ShotFor(st, bot) ? "shoot" : walking ? "walk" : "wait");
    }

    NotePlace(st, bot);
    auto const hits = st.scatterHits.find(bot->GetGUID());
    NoteDerived(bot, "bpc.hits", hits != st.scatterHits.end() ? std::to_string(hits->second) : "none");
}

bool OpeningReady(Player* bot)
{
    Group* group = bot->GetGroup();
    if (!group)
        return bot->IsAlive();

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !IccSameInstance(bot, member))
            continue;

        if (!member->IsAlive() || ai::buff::IsWithinPostLoginBuffGrace(member))
            return false;

        PlayerbotAI* memberAI = member->getClass() == CLASS_PALADIN ? GET_PLAYERBOT_AI(member) : nullptr;
        if (memberAI && ai::blessing::PaladinBlessingPlanner(memberAI).Plan().spellId)
            return false;
    }

    return true;
}

void TickBpcOpening(PlayerbotAI* botAI, Player* bot)
{
    if (!GetBpcIdleValanar(botAI))
        return;

    BpcState& st = bpcStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    if (!st.dutiesRan || getMSTimeDiff(st.dutyMs, now) >= DUTY_MS)
    {
        st.dutiesRan = true;
        st.dutyMs = now;
        std::vector<Player*> const members = MembersOnMap(bot);
        AssignTanks(st, members, SplitsPrincePair(bot));
        AssignOpeningNodes(st, members);
        st.openingReady = st.openingReady || OpeningReady(bot);
    }

    UpdateOpeningStand(st, botAI);
}
}

void TickBpcEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot || bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    Creature* boss = GetBpcValanar(botAI);
    if (!boss)
    {
        TickBpcOpening(botAI, bot);
        return;
    }

    BpcState& st = bpcStates.For(bot->GetInstanceId());
    uint32 const now = getMSTime();
    Scan(st, bot, now);
    RefreshDuties(st, bot, boss, now);
    EndMisdirect(st, bot, now);
    UpdateBrake(st, bot);
    HoldPetSplash(st, bot);
    CallHumanTank(st, bot, now);
    GetBpcEmpoweredPrince(botAI);
    NoteDuties(st, bot);
    UpdateStand(st, bot);
}

void ResetBpcEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (BpcState* st = bpcStates.Find(bot->GetInstanceId()))
        ReleasePetSplash(*st, bot);

    bpcStates.Reset(bot->GetInstanceId());
}
}
