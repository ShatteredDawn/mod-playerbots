/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MagStrategy.h"
#include "CreateNextAction.h"
#include "MagMultipliers.h"
#include "MagActions.h"

void RaidMagtheridonStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "magtheridon no encounter in progress",
            {
                CreateNextAction<MagtheridonResetEncounterStatesAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "magtheridon main tank should tank channelers",
            {
                CreateNextAction<MagtheridonMainTankAttackFirstThreeChannelersAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "magtheridon assist tanks should tank channelers",
            {
                CreateNextAction<MagtheridonAssistTanksAttackLastTwoChannelersAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "magtheridon pulling west and east channelers",
            {
                CreateNextAction<MagtheridonMisdirectHellfireChannelersToMainTankAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "magtheridon determining kill order",
            {
                CreateNextAction<MagtheridonAssignDpsPriorityAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "magtheridon burning abyssal spawned",
            {
                CreateNextAction<MagtheridonWarlockCcBurningAbyssalAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "magtheridon should be tanked",
            {
                CreateNextAction<MagtheridonMainTankPositionBossAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "magtheridon should spread ranged",
            {
                CreateNextAction<MagtheridonSpreadRangedAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "magtheridon standing in debris",
            {
                CreateNextAction<MagtheridonMoveOutOfDebrisAction>(ACTION_EMERGENCY + 7.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "magtheridon incoming blast nova",
            {
                CreateNextAction<MagtheridonUseManticronCubeAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "magtheridon need to manage timers and assignments",
            {
                CreateNextAction<MagtheridonUpdateTimersAndAssignmentsAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );
}

void RaidMagtheridonStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new MagtheridonUseManticronCubeMultiplier(botAI));
    multipliers.push_back(new MagtheridonHoldDpsMultiplier(botAI));
    multipliers.push_back(new MagtheridonControlTankActionsMultiplier(botAI));
    multipliers.push_back(new MagtheridonAvoidDebrisDangerMultiplier(botAI));
}
