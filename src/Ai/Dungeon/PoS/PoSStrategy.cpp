/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PoSStrategy.h"
#include "CreateNextAction.h"
#include "PoSActions.h"
#include "PoSMultipliers.h"

void WotlkDungeonPoSStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "ick and krick",
            {
                CreateNextAction<IckAndKrickAction>(ACTION_RAID + 5.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "tyrannus",
            {
                CreateNextAction<TyrannusAction>(ACTION_RAID + 5.0f)
            }
        )
    );
}

void WotlkDungeonPoSStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new IckAndKrickMultiplier(botAI));
}
