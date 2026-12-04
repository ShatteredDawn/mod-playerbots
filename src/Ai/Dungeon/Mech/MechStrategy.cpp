/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MechStrategy.h"
#include "CreateNextAction.h"
#include "MechMultipliers.h"
#include "MechTriggers.h"
#include "MechActions.h"

void TbcDungeonMechanarStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "sepethrea kite flame",
            {
                CreateNextAction<SepethreaKiteFlameAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "sepethrea avoid flame",
            {
                CreateNextAction<SepethreaAvoidFlameAction>(ACTION_EMERGENCY + 5.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "sepethrea trail",
            {
                CreateNextAction<SepethreaAvoidTrailAction>(ACTION_EMERGENCY + 4.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "sepethrea focus boss",
            {
                CreateNextAction<SepethreaFocusBossAction>(ACTION_RAID + 2.0f)
            }
        )
    );
}

void TbcDungeonMechanarStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new SepethreaKiteFlameMultiplier(botAI));
    multipliers.push_back(new SepethreaFocusBossMultiplier(botAI));
}
