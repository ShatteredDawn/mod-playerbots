/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SethStrategy.h"
#include "CreateNextAction.h"
#include "SethMultipliers.h"
#include "SethActions.h"
#include "SethTriggers.h"

void TbcDungeonSethekkHallsStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "time-lost controller drops charming totem",
            {
                CreateNextAction<TimeLostControllerMarkCharmingTotemWithSkullAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "sethekk prophet casts fear",
            {
                CreateNextAction<SethekkProphetSetTremorTotemAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "darkweaver syth boss summons elementals",
            {
                CreateNextAction<DarkweaverSythMarkElementalsWithSkullAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "anzu encounter has two phases",
            {
                CreateNextAction<AnzuAlternateMarksOnBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "anzu bird spirits provide buffs",
            {
                CreateNextAction<AnzuCastHealOverTimeSpellOnBirdSpiritAction>(ACTION_HIGH)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "talon king ikiss boss engaged by tank",
            {
                CreateNextAction<TalonKingIkissTankMoveBossToPillarPositionAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "talon king ikiss ranged prepare for arcane explosion",
            {
                CreateNextAction<TalonKingIkissRangedStayNearVictimOfBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "talon king ikiss boss casting arcane explosion",
            {
                CreateNextAction<TalonKingIkissLosArcaneExplosionAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "talon king ikiss boss out of los",
            {
                CreateNextAction<TalonKingIkissMoveToWithinLosAction>(ACTION_RAID + 1.0f)
            }
        )
    );
}

void TbcDungeonSethekkHallsStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new SethekkProphetSetTremorTotemMultiplier(botAI));
    multipliers.push_back(new AnzuControlSpellCastingWithSpellBombMultiplier(botAI));
    multipliers.push_back(new TalonKingIkissDelayBloodlustAndHeroismMultiplier(botAI));
    multipliers.push_back(new TalonKingIkissControlMovementMultiplier(botAI));
}
