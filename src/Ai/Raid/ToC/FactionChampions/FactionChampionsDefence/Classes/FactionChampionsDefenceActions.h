#ifndef PLAYERBOTS_RAID_TOCACTIONS_FACTIONCHAMPIONSDEFENCE_H
#define PLAYERBOTS_RAID_TOCACTIONS_FACTIONCHAMPIONSDEFENCE_H

#include "RaidRows.h"

class FactionChampionsAvoidAoeAction : public MovementAction
{
public:
    FactionChampionsAvoidAoeAction(PlayerbotAI* botAI, std::string const& name) : MovementAction(botAI, name) {}
    bool Execute(Event event) override;

private:
    bool IssueLeg(Position const& spot, uint32 now);

    Position _spot;
    Position _lastIssued;
    bool _hasSpot = false;
    uint32 _issuedMs = 0;
};

class FactionChampionsBattleResAction : public Action
{
public:
    FactionChampionsBattleResAction(PlayerbotAI* botAI, std::string const& name) : Action(botAI, name) {}
    bool Execute(Event event) override;
    bool isUseful() override;
    std::vector<NextAction> getPrerequisites() override { return {NextAction("caster form")}; }
};

class FactionChampionsChainRequestAction : public Action
{
public:
    static constexpr char const* Name = "faction champions chain request";

    FactionChampionsChainRequestAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
