/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "OSStrategy.h"
#include "CreateNextAction.h"
#include "OSActions.h"
#include "OSMultipliers.h"
#include "Strategy.h"

void RaidOsStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "sartharion tank",
            {
                CreateNextAction<SartharionTankPositionAction>(ACTION_MOVE)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "twilight fissure",
            {
                CreateNextAction<AvoidTwilightFissureAction>(ACTION_RAID + 2.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "flame tsunami",
            {
                CreateNextAction<AvoidFlameTsunamiAction>(ACTION_RAID + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "sartharion dps",
            {
                CreateNextAction<SartharionAttackPriorityAction>(ACTION_RAID)
            }
        )
    );
    // Flank dragon positioning
    triggers.push_back(
        new TriggerNode(
            "sartharion melee positioning",
            {
                CreateNextAction<RearFlankAction>(ACTION_MOVE + 4.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "twilight portal enter",
            {
                CreateNextAction<EnterTwilightPortalAction>(ACTION_RAID + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
        "twilight portal exit",
            {
                CreateNextAction<ExitTwilightPortalAction>(ACTION_RAID + 1.0f)
            }
        )
    );
}

void RaidOsStrategy::InitMultipliers(std::vector<Multiplier*> &multipliers)
{
    multipliers.push_back(new SartharionMultiplier(botAI));
}
