/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GruulStrategy.h"
#include "CreateNextAction.h"
#include "GruulActions.h"
#include "GruulMultipliers.h"

void RaidGruulsLairStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    // General
    triggers.push_back(
        new TriggerNode(
            "gruul's lair no encounter in progress",
            {
                CreateNextAction<GruulsLairResetEncounterStatesAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    // High King Maulgar
    triggers.push_back(
        new TriggerNode(
            "high king maulgar three ogres need melee tanks",
            {
                CreateNextAction<HighKingMaulgarMeleeTanksPositionBossesAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "high king maulgar krosh needs mage tank",
            {
                CreateNextAction<HighKingMaulgarMageTankAttackKroshAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "high king maulgar kiggler needs moonkin tank",
            {
                CreateNextAction<HighKingMaulgarMoonkinTankAttackKigglerAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "high king maulgar determining kill order",
            {
                CreateNextAction<HighKingMaulgarAssignDpsPriorityAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "high king maulgar channeling whirlwind",
            {
                CreateNextAction<HighKingMaulgarRunAwayFromWhirlwindAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "high king maulgar should stand back from krosh",
            {
                CreateNextAction<HighKingMaulgarBackAwayFromKroshAction>(ACTION_RAID + 3.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "high king maulgar wild fel stalker spawned",
            {
                CreateNextAction<HighKingMaulgarBanishFelStalkerAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "high king maulgar pulling ogre council",
            {
                CreateNextAction<HighKingMaulgarMisdirectOgresToTanksAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    // Gruul the Dragonkiller
    triggers.push_back(
        new TriggerNode(
            "gruul the dragonkiller should be tanked",
            {
                CreateNextAction<GruulTheDragonkillerTanksPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "gruul the dragonkiller ranged should spread",
            {
                CreateNextAction<GruulTheDragonkillerSpreadRangedAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "gruul the dragonkiller in cave in",
            {
                CreateNextAction<GruulTheDragonkillerGetOutOfCaveInAction>(ACTION_EMERGENCY + 7.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "gruul the dragonkiller incoming shatter",
            {
                CreateNextAction<GruulTheDragonkillerShatterSpreadAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );
}

void RaidGruulsLairStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    // General
    multipliers.push_back(new GruulsLairDelayDpsCooldownsMultiplier(botAI));

    // High King Maulgar
    multipliers.push_back(new HighKingMaulgarControlTankActionsMultiplier(botAI));
    multipliers.push_back(new HighKingMaulgarRestrictTauntingMultiplier(botAI));
    multipliers.push_back(new HighKingMaulgarDisableDpsAssistMultiplier(botAI));
    multipliers.push_back(new HighKingMaulgarAvoidWhirlwindMultiplier(botAI));
    multipliers.push_back(new HighKingMaulgarControlHunterActionsMultiplier(botAI));
    multipliers.push_back(new HighKingMaulgarControlMageTankActionsMultiplier(botAI));

    // Gruul the Dragonkiller
    multipliers.push_back(new GruulTheDragonkillerControlTankMovementMultiplier(botAI));
    multipliers.push_back(new GruulTheDragonkillerStaySpreadForShatterMultiplier(botAI));
    multipliers.push_back(new GruulTheDragonkillerControlAvoidanceMultiplier(botAI));
    multipliers.push_back(new GruulTheDragonkillerHoldWhileSnaredMultiplier(botAI));
}
