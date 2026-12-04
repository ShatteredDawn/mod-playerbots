/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RampStrategy.h"
#include "CreateNextAction.h"
#include "Ramp/RampActions.h"
#include "RampMultipliers.h"

void TbcDungeonHellfireRampartsStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    // Watchkeeper Gargolmar
    triggers.push_back(
        new TriggerNode(
            "gargolmar hellfire watchers are active",
            {
                CreateNextAction<GargolmarMarkHellfireWatchersAction>(ACTION_RAID)
            }
        )
    );

    // Omor the Unscarred
    triggers.push_back(
        new TriggerNode(
            "omor treachery aura",
            {
                CreateNextAction<OmorTreacheryAuraFleeFromPlayersAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "omor tank has treachery aura",
            {
                CreateNextAction<OmorTreacheryAuraFleeFromTankAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "omor ranged spread",
            {
                CreateNextAction<OmorRangedSpreadAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "omor fiendish hound is active",
            {
                CreateNextAction<OmorMarkFiendishHoundAction>(ACTION_RAID)
            }
        )
    );

    // Vazruden & Nazan
    triggers.push_back(
        new TriggerNode(
            "vazruden tank position boss",
            {
                CreateNextAction<VazrudenTankPositionBossAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "vazruden boss is active",
            {
                CreateNextAction<VazrudenMarkBossAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "nazan boss tremor totem",
            {
                CreateNextAction<NazanSetTremorTotemAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "nazan boss fire resistance totem",
            {
                CreateNextAction<NazanSetFireResistanceTotemAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "nazan boss fire resistance aura",
            {
                CreateNextAction<NazanSetFireResistanceAuraAction>(ACTION_RAID)
            }
        )
    );
}

void TbcDungeonHellfireRampartsStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new OmorTreacheryAuraFleeFromPlayersMultiplier(botAI));

    multipliers.push_back(new NazanSetTremorTotemMultiplier(botAI));

    multipliers.push_back(new NazanSetFireResistanceTotemMultiplier(botAI));

    multipliers.push_back(new NazanSetFireResistanceAuraMultiplier(botAI));
}
