/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TKStrategy.h"
#include "CreateNextAction.h"
#include "TKActions.h"
#include "TKMultipliers.h"

void RaidTempestKeepStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    // General
    triggers.push_back(
        new TriggerNode(
            "tempest keep no encounter in progress",
            {
                CreateNextAction<TempestKeepResetEncounterStatesAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "tempest keep stuck falling",
            {
                CreateNextAction<TempestKeepClearStaleFallingFlagAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    // Trash
    triggers.push_back(
        new TriggerNode(
            "crimson hand centurion casts arcane flurry",
            {
                CreateNextAction<CrimsonHandCenturionCastPolymorphAction>(ACTION_RAID)
            }
        )
    );

    // Al'ar <Phoenix God>
    triggers.push_back(
        new TriggerNode(
            "al'ar pulling boss",
            {
                CreateNextAction<AlarMisdirectBossToMainTankAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "al'ar flies between platforms",
            {
                CreateNextAction<AlarBossTanksMoveBetweenPlatformsAction>(ACTION_RAID),
                CreateNextAction<AlarMeleeDpsMoveBetweenPlatformsAction>(ACTION_RAID),
                CreateNextAction<AlarRangedAndEmberTankMoveUnderPlatformsAction>(ACTION_RAID + 3.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "al'ar embers explode upon death",
            {
                CreateNextAction<AlarAssistTanksPickUpEmbersAction>(ACTION_RAID + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "al'ar should assign non-tank target",
            {
                CreateNextAction<AlarAssignNonTankTargetAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "al'ar incoming flame quills",
            {
                CreateNextAction<AlarJumpFromPlatformAction>(ACTION_EMERGENCY + 7.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "al'ar rising from the ashes",
            {
                CreateNextAction<AlarMoveAwayFromRebirthAction>(ACTION_EMERGENCY + 7.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "al'ar in phase 2",
            {
                CreateNextAction<AlarSwapTanksOnBossAction>(ACTION_EMERGENCY + 2.0f),
                CreateNextAction<AlarAvoidFlamePatchesAndDiveBombsAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "al'ar should manage phase tracker",
            {
                CreateNextAction<AlarManagePhaseTrackerAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    // Void Reaver
    triggers.push_back(
        new TriggerNode(
            "void reaver should be tanked",
            {
                CreateNextAction<VoidReaverTanksPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "void reaver knock away pulls aggro to non-tanks",
            {
                CreateNextAction<VoidReaverUseAggroDumpAbilityAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "void reaver ranged should stand back",
            {
                CreateNextAction<VoidReaverRangedBackOffAndSpreadAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "void reaver arcane orb is incoming",
            {
                CreateNextAction<VoidReaverAvoidArcaneOrbAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    // High Astromancer Solarian
    triggers.push_back(
        new TriggerNode(
            "high astromancer solarian should be tanked",
            {
                CreateNextAction<HighAstromancerSolarianMainTankPickUpBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode("high astromancer solarian wrath of the astromancer",
            {
                CreateNextAction<HighAstromancerSolarianMoveAwayFromGroupAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "high astromancer solarian solarium priests spawned",
            {
                CreateNextAction<HighAstromancerSolarianTargetSolariumPriestsAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    // Kael'thas Sunstrider <Lord of the Blood Elves>
    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider chased by thaladred",
            {
                CreateNextAction<KaelthasSunstriderKiteThaladredAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider pulling tankable advisors",
            {
                CreateNextAction<KaelthasSunstriderMisdirectAdvisorsToTanksAction>(ACTION_EMERGENCY + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider sanguinar or telonicus should be tanked",
            {
                CreateNextAction<KaelthasSunstriderMeleeTanksPositionAdvisorsAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider capernian should be tanked by warlock",
            {
                CreateNextAction<KaelthasSunstriderWarlockTankPositionCapernianAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider should stand back from capernian",
            {
                CreateNextAction<KaelthasSunstriderSpreadAndMoveAwayFromCapernianAction>(ACTION_RAID + 2)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider should hold phase 3 positions",
            {
                CreateNextAction<KaelthasSunstriderHandleAdvisorRolesInPhase3Action>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider determining advisor kill order",
            {
                CreateNextAction<KaelthasSunstriderAssignAdvisorDpsPriorityAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider should manage advisor dps timer",
            {
                CreateNextAction<KaelthasSunstriderManageAdvisorDpsTimerAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider legendary weapons are alive",
            {
                CreateNextAction<KaelthasSunstriderAssignLegendaryWeaponDpsPriorityAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider legendary axe casts whirlwind",
            {
                CreateNextAction<KaelthasSunstriderMoveDevastationAwayAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider legendary weapons are dead",
            {
                CreateNextAction<KaelthasSunstriderLootLegendaryWeaponsAction>(ACTION_NORMAL)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider legendary weapons are equipped",
            {
                CreateNextAction<KaelthasSunstriderUseLegendaryWeaponsAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider legendary weapons were lost",
            {
                CreateNextAction<KaelthasSunstriderReequipGearAction>(ACTION_EMERGENCY + 11.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider has entered the fight",
            {
                CreateNextAction<KaelthasSunstriderTanksPositionBossAction>(ACTION_RAID),
                CreateNextAction<KaelthasSunstriderAvoidFlameStrikeAction>(ACTION_EMERGENCY + 8.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider should assign final phase target",
            {
                CreateNextAction<KaelthasSunstriderAssignFinalPhaseTargetAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider raid member is mind controlled",
            {
                CreateNextAction<KaelthasSunstriderBreakMindControlAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kael'thas sunstrider in gravity lapse phase",
            {
                CreateNextAction<KaelthasSunstriderSpreadOutInMidairAction>(ACTION_RAID + 1.0f)
            }
        )
    );
}

void RaidTempestKeepStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    // Alar <Phoenix God>
    multipliers.push_back(new AlarSuppressGapClosersMultiplier(botAI));
    multipliers.push_back(new AlarControlMovementMultiplier(botAI));
    multipliers.push_back(new AlarDisableAutomaticTargetingMultiplier(botAI));
    multipliers.push_back(new AlarStayAwayFromRebirthMultiplier(botAI));
    multipliers.push_back(new AlarControlTauntingMultiplier(botAI));

    // Void Reaver
    multipliers.push_back(new VoidReaverMaintainPositionsMultiplier(botAI));

    // High Astromancer Solarian
    multipliers.push_back(new HighAstromancerSolarianDisableMeleeTargetingMultiplier(botAI));
    multipliers.push_back(new HighAstromancerSolarianWrathStayAwayMultiplier(botAI));

    // Kael'thas Sunstrider <Lord of the Blood Elves>
    multipliers.push_back(new KaelthasSunstriderWaitForDpsMultiplier(botAI));
    multipliers.push_back(new KaelthasSunstriderKiteThaladredMultiplier(botAI));
    multipliers.push_back(new KaelthasSunstriderControlMisdirectionMultiplier(botAI));
    multipliers.push_back(new KaelthasSunstriderKeepDistanceFromCapernianMultiplier(botAI));
    // multipliers.push_back(new KaelthasSunstriderDisableWarlockTankSoulshatterMultiplier(botAI));
    multipliers.push_back(new KaelthasSunstriderManageWeaponTankingMultiplier(botAI));
    multipliers.push_back(new KaelthasSunstriderSuppressEquipUpgradeMultiplier(botAI));
    multipliers.push_back(new KaelthasSunstriderManageAutomaticTargetingMultiplier(botAI));
    multipliers.push_back(new KaelthasSunstriderDisableDisperseMultiplier(botAI));
    multipliers.push_back(new KaelthasSunstriderPrepareForPhase3Multiplier(botAI));
    multipliers.push_back(new KaelthasSunstriderDelayCooldownsMultiplier(botAI));
    multipliers.push_back(new KaelthasSunstriderStaySpreadDuringGravityLapseMultiplier(botAI));
}
