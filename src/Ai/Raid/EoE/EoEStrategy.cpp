/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "EoEStrategy.h"
#include "EoEActions.h"
#include "EoEMultipliers.h"
#include "Strategy.h"

void RaidEoEStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "malygos",
            {
                CreateNextAction<MalygosPositionAction>(ACTION_MOVE)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "malygos",
            {
                CreateNextAction<MalygosTargetAction>(ACTION_RAID + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "group flying",
            {
                CreateNextAction<EoEFlyDrakeAction>(ACTION_NORMAL + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "drake combat",
            {
                CreateNextAction<EoEDrakeAttackAction>(ACTION_NORMAL + 5.0f)
            }
        )
    );
}

void RaidEoEStrategy::InitMultipliers(std::vector<Multiplier*> &multipliers)
{
    multipliers.push_back(new MalygosMultiplier(botAI));
}
