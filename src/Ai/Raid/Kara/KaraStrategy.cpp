/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "KaraStrategy.h"
#include "AiObjectContext.h"
#include "CreateNextAction.h"
#include "KaraActions.h"
#include "KaraHelpers.h"
#include "KaraMultipliers.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"

void RaidKarazhanStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    // General
    triggers.push_back(
        new TriggerNode(
            "karazhan bot is not in combat",
            {
                CreateNextAction<KarazhanResetEncounterStatesAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "karazhan enemies cast fear",
            {
                CreateNextAction<KarazhanCastFearProtectionSpellAction>(ACTION_RAID)
            }
        )
    );

    // Trash
    triggers.push_back(
        new TriggerNode(
            "mana warp is about to explode",
            {
                CreateNextAction<ManaWarpStunCreatureBeforeWarpBreachAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    // Attumen the Huntsman
    triggers.push_back(
        new TriggerNode(
            "attumen the huntsman phase one active",
            {
                CreateNextAction<AttumenTheHuntsmanHandlePhaseOneAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "attumen the huntsman phase two active",
            {
                CreateNextAction<AttumenTheHuntsmanHandlePhaseTwoAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "attumen the huntsman phase transition",
            {
                CreateNextAction<AttumenTheHuntsmanSetDpsTimerAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    // Moroes
    triggers.push_back(
        new TriggerNode(
            "moroes should prioritize adds",
            {
                CreateNextAction<MoroesMarkTargetAction>(ACTION_RAID)
            }
        )
    );

    // Maiden of Virtue
    triggers.push_back(
        new TriggerNode(
            "maiden of virtue boss engaged by tanks",
            {
                CreateNextAction<MaidenOfVirtueTankPositionBossAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "maiden of virtue holy wrath deals chain damage",
            {
                CreateNextAction<MaidenOfVirtuePositionRangedBetweenPillarsAction>(ACTION_RAID + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "maiden of virtue grounding totem consumes holy fire",
            {
                CreateNextAction<MaidenOfVirtueSetGroundingTotemAction>(ACTION_RAID)
            }
        )
    );

    // The Big Bad Wolf
    triggers.push_back(
        new TriggerNode(
            "big bad wolf boss is chasing little red riding hood",
            {
                CreateNextAction<BigBadWolfLittleRedRidingHoodRunAwayAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "big bad wolf boss engaged by tank",
            {
                CreateNextAction<BigBadWolfPositionBossAction>(ACTION_RAID)
            }
        )
    );

    // Romulo and Julianne
    triggers.push_back(
        new TriggerNode(
            "romulo and julianne both bosses revived",
            {
                CreateNextAction<RomuloAndJulianneMarkTargetAction>(ACTION_RAID)
            }
        )
    );

    // The Wizard of Oz
    triggers.push_back(
        new TriggerNode(
            "wizard of oz need target priority",
            {
                CreateNextAction<WizardOfOzMarkTargetAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "wizard of oz strawman is vulnerable to fire",
            {
                CreateNextAction<WizardOfOzScorchStrawmanAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    // The Curator
    triggers.push_back(
        new TriggerNode(
            "the curator astral flare spawned",
            {
                CreateNextAction<TheCuratorMarkAstralFlareAction>(ACTION_RAID + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "the curator boss engaged by tanks",
            {
                CreateNextAction<TheCuratorPositionBossAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "the curator boss engaged by ranged",
            {
                CreateNextAction<TheCuratorSpreadRangedAction>(ACTION_RAID)
            }
        )
    );

    // Terestian Illhoof
    triggers.push_back(
        new TriggerNode(
            "terestian illhoof should prioritize chains",
            {
                CreateNextAction<TerestianIllhoofMarkTargetAction>(ACTION_RAID)
            }
        )
    );

    // Shade of Aran
    triggers.push_back(
        new TriggerNode(
            "shade of aran arcane explosion is casting",
            {
                CreateNextAction<ShadeOfAranRunAwayFromArcaneExplosionAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "shade of aran flame wreath is active",
            {
                CreateNextAction<ShadeOfAranStopMovingDuringFlameWreathAction>(ACTION_EMERGENCY + 7.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "shade of aran conjured elementals summoned",
            {
                CreateNextAction<ShadeOfAranMarkConjuredElementalAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "shade of aran boss casts counterspell nearby",
            {
                CreateNextAction<ShadeOfAranRangedMaintainDistanceAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    // Netherspite
    triggers.push_back(
        new TriggerNode(
            "netherspite red beam is active",
            {
                CreateNextAction<NetherspiteBlockRedBeamAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "netherspite blue beam is active",
            {
                CreateNextAction<NetherspiteBlockBlueBeamAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "netherspite green beam is active",
            {
                CreateNextAction<NetherspiteBlockGreenBeamAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "netherspite bot is not beam blocker",
            {
                CreateNextAction<NetherspiteAvoidBeamAndVoidZoneAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "netherspite boss is banished",
            {
                CreateNextAction<NetherspiteBanishPhaseAvoidVoidZoneAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "netherspite should manage timers and trackers",
            {
                CreateNextAction<NetherspiteManageTimersAndTrackersAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    // Prince Malchezaar
    triggers.push_back(
        new TriggerNode(
            "prince malchezaar bot is enfeebled",
            {
                CreateNextAction<PrinceMalchezaarEnfeebledBotAvoidHazardAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "prince malchezaar engaged by non-tanks",
            {
                CreateNextAction<PrinceMalchezaarNonTankAvoidInfernalAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "prince malchezaar boss engaged by tanks",
            {
                CreateNextAction<PrinceMalchezaarTanksPositionBossAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    // Nightbane
    triggers.push_back(
        new TriggerNode(
            "nightbane boss engaged by tanks",
            {
                CreateNextAction<NightbaneGroundPhaseTanksPositionBossAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "nightbane ground phase engaged by ranged",
            {
                CreateNextAction<NightbaneGroundPhaseCoordinateRangedMovementAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "nightbane pets ignore collision to chase flying boss",
            {
                CreateNextAction<NightbaneControlPetAggressionAction>(ACTION_RAID + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "nightbane boss is flying",
            {
                CreateNextAction<NightbaneFlightPhaseStackAndMoveAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "nightbane bot went out of bounds",
            {
                CreateNextAction<NightbaneTeleportBackToTerraceAction>(ACTION_EMERGENCY + 9.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "nightbane should manage timers and trackers",
            {
                CreateNextAction<NightbaneManageTimersAndTrackersAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );
}

void RaidKarazhanStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new KarazhanSetTremorTotemMultiplier(botAI));
    multipliers.push_back(new AttumenTheHuntsmanDisableAutomaticTargetingMultiplier(botAI));
    multipliers.push_back(new AttumenTheHuntsmanStayStackedMultiplier(botAI));
    multipliers.push_back(new AttumenTheHuntsmanWaitForDpsMultiplier(botAI));
    multipliers.push_back(new MaidenOfVirtueDisableCombatFormationMoveMultiplier(botAI));
    multipliers.push_back(new MaidenOfVirtueSetGroundingTotemMultiplier(botAI));
    multipliers.push_back(new TheCuratorDisableTankAssistMultiplier(botAI));
    multipliers.push_back(new TheCuratorDisableCombatFormationMoveMultiplier(botAI));
    multipliers.push_back(new TheCuratorDelayBloodlustAndHeroismMultiplier(botAI));
    multipliers.push_back(new TerestianIllhoofDontDotFiendishImpsMultiplier(botAI));
    multipliers.push_back(new ShadeOfAranArcaneExplosionRunAwayMultiplier(botAI));
    multipliers.push_back(new ShadeOfAranFlameWreathDisableMovementMultiplier(botAI));
    multipliers.push_back(new NetherspiteKeepBlockingBeamMultiplier(botAI));
    multipliers.push_back(new NetherspiteWaitForDpsMultiplier(botAI));
    multipliers.push_back(new PrinceMalchezaarEnfeebleMultiplier(botAI));
    multipliers.push_back(new PrinceMalchezaarDelayBloodlustAndHeroismMultiplier(botAI));
    multipliers.push_back(new NightbaneDisablePetsMultiplier(botAI));
    multipliers.push_back(new NightbaneWaitForDpsMultiplier(botAI));
    multipliers.push_back(new NightbaneDisableAvoidAoeMultiplier(botAI));
    multipliers.push_back(new NightbaneDisableMovementMultiplier(botAI));
}

void RaidKarazhanStrategy::AppendTargetExclusions(
    GuidSet& exclusions, TargetValueExclusionType /*type*/)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    Unit* nightbane = AI_VALUE2(Unit*, "find target", "nightbane");
    if (nightbane && nightbane->GetPositionZ() > KaraHelpers::NIGHTBANE_FLIGHT_Z)
        exclusions.insert(nightbane->GetGUID());
}
