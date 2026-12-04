/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "ZAStrategy.h"
#include "CreateNextAction.h"
#include "ZA/ZAActions.h"
#include "ZAMultipliers.h"

void RaidZulAmanStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    // General
    triggers.push_back(
        new TriggerNode(
            "zul'aman no encounter in progress",
            {
                CreateNextAction<ZulAmanResetEncounterStatesAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    // Trash
    triggers.push_back(
        new TriggerNode(
            "amani'shi medicine man summoned ward",
            {
                CreateNextAction<AmanishiMedicineManMarkWardAction>(ACTION_RAID)
            }
        )
    );

    // Akil'zon <Eagle Avatar>
    triggers.push_back(
        new TriggerNode(
            "akil'zon pulling boss",
            {
                CreateNextAction<AkilzonMisdirectionToMainTankAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "akil'zon should be tanked",
            {
                CreateNextAction<AzilzonTanksPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "akil'zon spread for static disruption",
            {
                CreateNextAction<AkilzonSpreadRangedAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "akil'zon electrical storm incoming",
            {
                CreateNextAction<AkilzonMoveToEyeOfTheStormAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "akil'zon should track electrical storm",
            {
                CreateNextAction<AkilzonStartElectricalStormTimerAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    // Nalorakk <Bear Avatar>
    triggers.push_back(
        new TriggerNode(
            "nalorakk pulling boss",
            {
                CreateNextAction<NalorakkMisdirectionToMainTankAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "nalorakk both forms should be tanked",
            {
                CreateNextAction<NalorakkTanksPositionBossAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "nalorakk spread for surge",
            {
                CreateNextAction<NalorakkSpreadRangedAction>(ACTION_RAID)
            }
        )
    );

    // Jan'alai <Dragonhawk Avatar>
    triggers.push_back(
        new TriggerNode(
            "jan'alai pulling boss",
            {
                CreateNextAction<JanalaiMisdirectionToMainTankAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "jan'alai should be tanked",
            {
                CreateNextAction<JanalaiTanksPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "jan'alai spread for flame breath",
            {
                CreateNextAction<JanalaiSpreadRangedInCircleAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "jan'alai is fire bombing",
            {
                CreateNextAction<JanalaiAvoidFireBombsAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "jan'alai amani'shi hatchers spawned",
            {
                CreateNextAction<JanalaiMarkAmanishiHatchersAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    // Halazzi <Lynx Avatar>
    triggers.push_back(
        new TriggerNode(
            "halazzi pulling boss",
            {
                CreateNextAction<HalazziMisdirectionToMainTankAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "halazzi should be tanked",
            {
                CreateNextAction<HalazziTanksPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "halazzi spirit lynx has appeared",
            {
                CreateNextAction<HalazziFirstAssistTankAttackSpiritLynxAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "halazzi should focus dps",
            {
                CreateNextAction<HalazziDpsAttackTotemAndBossAction>(ACTION_RAID)
            }
        )
    );

    // Hex Lord Malacrass
    triggers.push_back(
        new TriggerNode(
            "hex lord malacrass pulling boss",
            {
                CreateNextAction<HexLordMalacrassMisdirectionToMainTankAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "hex lord malacrass should prioritize adds",
            {
                CreateNextAction<HexLordMalacrassAssignDpsPriorityAction>(ACTION_EMERGENCY)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "hex lord malacrass channeling whirlwind",
            {
                CreateNextAction<HexLordMalacrassRunAwayFromWhirlwindAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "hex lord malacrass freezing trap placed",
            {
                CreateNextAction<HexLordMalacrassMoveAwayFromFreezingTrapAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    // Zul'jin
    triggers.push_back(
        new TriggerNode(
            "zul'jin pulling boss",
            {
                CreateNextAction<ZuljinMisdirectionToMainTankAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "zul'jin should be tanked",
            {
                CreateNextAction<ZuljinTanksPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "zul'jin channeling whirlwind in troll form",
            {
                CreateNextAction<ZuljinRunAwayFromWhirlwindAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "zul'jin creeping paralysis in bear form",
            {
                CreateNextAction<ZuljinMassDispelCreepingParalysisAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "zul'jin summoning cyclones in eagle form",
            {
                CreateNextAction<ZuljinPositionRangedForCyclonesAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "zul'jin spread for dragonhawk aoe",
            {
                CreateNextAction<ZuljinSpreadRangedAction>(ACTION_RAID)
            }
        )
    );
}

void RaidZulAmanStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    // General
    multipliers.push_back(new ZulAmanDelayDpsCooldownsMultiplier(botAI));
    multipliers.push_back(new ZulAmanDisableTankActionsMultiplier(botAI));
    multipliers.push_back(new ZulAmanControlMisdirectionMultiplier(botAI));
    multipliers.push_back(new ZulAmanDisableCombatFormationMoveMultiplier(botAI));
    multipliers.push_back(new ZulAmanAvoidWhirlwindMultiplier(botAI));

    // Akil'zon <Eagle Avatar>
    multipliers.push_back(new AkilzonStayInEyeOfTheStormMultiplier(this->botAI));

    // Jan'alai <Dragonhawk Avatar>
    multipliers.push_back(new JanalaiStayAwayFromFireBombsMultiplier(this->botAI));
    multipliers.push_back(new JanalaiDoNotCrowdControlHatchersMultiplier(this->botAI));

    // Halazzi <Lynx Avatar>
    multipliers.push_back(new HalazziDisableAutoDpsTargetingMultiplier(botAI));

    // Hex Lord Malacrass
    multipliers.push_back(new HexLordMalacrassUnstableAfflictionMultiplier(botAI));
    multipliers.push_back(new HexLordMalacrassSpellReflectionMultiplier(botAI));
    multipliers.push_back(new HexLordMalacrassStayAwayFromFreezingTrapMultiplier(botAI));

    // Zul'jin
    multipliers.push_back(new ZuljinStopAttackingDuringPhaseChangeMultiplier(botAI));
    multipliers.push_back(new ZuljinEagleDisableAvoidAoeMultiplier(botAI));
}
