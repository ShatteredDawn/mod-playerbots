/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HyjalStrategy.h"
#include "CreateNextAction.h"
#include "HyjalMultipliers.h"
#include "HyjalActions.h"

void RaidHyjalStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    // General
    triggers.push_back(
        new TriggerNode(
            "hyjal no encounter in progress",
            {
                CreateNextAction<HyjalResetEncounterStatesAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    // Rage Winterchill
    triggers.push_back(
        new TriggerNode(
            "rage winterchill pulling boss",
            {
                CreateNextAction<RageWinterchillMisdirectBossToMainTankAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "rage winterchill should be tanked",
            {
                CreateNextAction<RageWinterchillMainTankPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "rage winterchill ranged should spread",
            {
                CreateNextAction<RageWinterchillSpreadRangedInCircleAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "rage winterchill melee near death and decay",
            {
                CreateNextAction<RageWinterchillMeleeManeuverThroughDeathAndDecayAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "rage winterchill ranged in death and decay",
            {
                CreateNextAction<RageWinterchillRangedGetOutOfDeathAndDecayAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    // Anetheron
    triggers.push_back(
        new TriggerNode(
            "anetheron pulling boss or infernal",
            {
                CreateNextAction<AnetheronMisdirectBossAndInfernalsToTanksAction>(ACTION_RAID + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "anetheron should be tanked",
            {
                CreateNextAction<AnetheronMainTankPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "anetheron ranged should spread",
            {
                CreateNextAction<AnetheronSpreadRangedInCircleAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "anetheron targeted by infernal",
            {
                CreateNextAction<AnetheronBringInfernalToInfernalTankAction>(ACTION_EMERGENCY + 7.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "anetheron near inferno target",
            {
                CreateNextAction<AnetheronMoveAwayFromInfernoTargetAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "anetheron infernals pulse immolation",
            {
                CreateNextAction<AnetheronGetOutOfImmolationAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "anetheron infernals should be tanked away",
            {
                CreateNextAction<AnetheronBringInfernalToInfernalTankAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "anetheron should divide dps",
            {
                CreateNextAction<AnetheronAssignDpsPriorityAction>(ACTION_RAID)
            }
        )
    );

    // Kaz'rogal
    triggers.push_back(
        new TriggerNode(
            "kaz'rogal pulling boss",
            {
                CreateNextAction<KazrogalMisdirectBossToMainTankAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kaz'rogal should be tanked",
            {
                CreateNextAction<KazrogalMainTankPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kaz'rogal can split malevolent cleave damage",
            {
                CreateNextAction<KazrogalAssistTanksMoveInFrontAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kaz'rogal ranged should avoid war stomp",
            {
                CreateNextAction<KazrogalSpreadRangedInArcAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kaz'rogal low on mana",
            {
                CreateNextAction<KazrogalMoveAwayFromGroupAction>(ACTION_EMERGENCY + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kaz'rogal hunter should preserve mana",
            {
                CreateNextAction<KazrogalActivateAspectOfTheViperAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kaz'rogal mark on mage or paladin",
            {
                CreateNextAction<HyjalRemoveDangerousDotAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kaz'rogal immunity no longer needed",
            {
                CreateNextAction<KazrogalCancelImmunityAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kaz'rogal warlock should manage mana",
            {
                CreateNextAction<KazrogalWarlockManageManaAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    // Azgalor
    triggers.push_back(
        new TriggerNode(
            "azgalor pulling boss",
            {
                CreateNextAction<AzgalorMisdirectBossToMainTankAction>(ACTION_RAID + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "azgalor should be tanked",
            {
                CreateNextAction<AzgalorMainTankPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "azgalor ranged should spread",
            {
                CreateNextAction<AzgalorDisperseRangedAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "azgalor melee near rain of fire",
            {
                CreateNextAction<AzgalorMeleeManeuverThroughFireAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "azgalor ranged in rain of fire",
            {
                CreateNextAction<AzgalorRangedGetOutOfRainOfFireAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "azgalor bot is doomed",
            {
                CreateNextAction<AzgalorMoveToDoomguardTankAction>(ACTION_EMERGENCY + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "azgalor should control doomguards",
            {
                CreateNextAction<AzgalorTankPositionDoomguardAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "azgalor should divide dps",
            {
                CreateNextAction<AzgalorDetermineDpsPriorityAction>(ACTION_RAID)
            }
        )
    );

    // Archimonde
    triggers.push_back(
        new TriggerNode(
            "archimonde pulling boss",
            {
                CreateNextAction<ArchimondeMisdirectBossToMainTankAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "archimonde should be tanked",
            {
                CreateNextAction<ArchimondeMainTankPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "archimonde shaman should protect against fear",
            {
                CreateNextAction<ArchimondeSetTremorTotemAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "archimonde casting air burst",
            {
                CreateNextAction<ArchimondeKeepAirBurstAwayFromTankAction>(ACTION_EMERGENCY + 8.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "archimonde ranged should spread",
            {
                CreateNextAction<ArchimondeSpreadRangedAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "archimonde near doomfire",
            {
                CreateNextAction<ArchimondeAvoidDoomfireAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "archimonde stood in doomfire",
            {
                CreateNextAction<HyjalRemoveDangerousDotAction>(ACTION_EMERGENCY + 7.0f)
            }
        )
    );
}

void RaidHyjalStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    // General
    multipliers.push_back(new HyjalDelayDpsCooldownsMultiplier(botAI));
    multipliers.push_back(new HyjalDisableDisperseAndTankFaceMultiplier(botAI));

    // Rage Winterchill
    multipliers.push_back(new RageWinterchillMeleeControlAvoidanceMultiplier(botAI));
    multipliers.push_back(new RageWinterchillRangedControlAvoidanceMultiplier(botAI));

    // Anetheron
    multipliers.push_back(new AnetheronDisableAssistTargetingMultiplier(botAI));
    multipliers.push_back(new AnetheronAvoidAccidentalInfernalAggroMultiplier(botAI));
    multipliers.push_back(new AnetheronInfernalTargetRunToPositionMultiplier(botAI));
    multipliers.push_back(new AnetheronControlMovementMultiplier(botAI));
    multipliers.push_back(new AnetheronControlMisdirectionMultiplier(botAI));

    // Kaz'rogal
    multipliers.push_back(new KazrogalControlLowManaMovementMultiplier(botAI));
    multipliers.push_back(new KazrogalKeepAspectOfTheViperActiveMultiplier(botAI));

    // Azgalor
    multipliers.push_back(new AzgalorDisableAutoTargetingAndPositioningMultiplier(botAI));
    multipliers.push_back(new AzgalorDoomedBotPrioritizePositioningMultiplier(botAI));
    multipliers.push_back(new AzgalorMeleeDpsControlAvoidanceMultiplier(botAI));
    multipliers.push_back(new AzgalorRangedControlAvoidanceMultiplier(botAI));

    // Archimonde
    multipliers.push_back(new ArchimondeControlDoomfireAvoidanceMultiplier(botAI));
    multipliers.push_back(new ArchimondeSetTremorTotemMultiplier(botAI));
}
