/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TOCStrategy.h"
#include "CreateNextAction.h"
#include "TOCActions.h"

#include "TOCMultipliers.h"

void WotlkDungeonToCStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "toc lance",
            {
                CreateNextAction<ToCLanceAction>(ACTION_RAID + 5.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "toc ue lance",
            {
                CreateNextAction<ToCUELanceAction>(ACTION_RAID + 2.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "toc mount near",
            {
                CreateNextAction<ToCMountAction>(ACTION_RAID + 4.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "toc mounted",
            {
                CreateNextAction<ToCMountedAction>(ACTION_RAID + 6.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "toc eadric",
            {
                CreateNextAction<ToCEadricAction>(ACTION_RAID + 3.0f)
            }
        )
    );

}

void WotlkDungeonToCStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new ToCJoustMultiplier(botAI));
}
