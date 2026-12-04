/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MgTStrategy.h"
#include "AiObjectContext.h"
#include "CreateNextAction.h"
#include "MgT/MgTActions.h"
#include "MgTMultipliers.h"
#include "PlayerbotAI.h"

void TbcDungeonMagistersTerraceStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "mgt out of room",
            {
                CreateNextAction<MgTReturnToRoomAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt crystal active",
            {
                CreateNextAction<MgTKillCrystalAction>(ACTION_EMERGENCY + 8.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt in dampening field",
            {
                CreateNextAction<MgTLeaveDampeningFieldAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt priority interrupt",
            {
                CreateNextAction<MgTPriorityInterruptAction>(ACTION_INTERRUPT + 5.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt arcane nova range",
            {
                CreateNextAction<MgTClearArcaneNovaAction>(ACTION_EMERGENCY + 4.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt mage guard at range",
            {
                CreateNextAction<MgTCloseOnMageGuardAction>(ACTION_MOVE + 5.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt enraged wretched",
            {
                CreateNextAction<MgTTauntEnragedWretchedAction>(ACTION_HIGH + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt focus target",
            {
                CreateNextAction<MgTFocusTargetAction>(ACTION_RAID + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt delrissa interrupt",
            {
                CreateNextAction<MgTDelrissaInterruptAction>(ACTION_INTERRUPT + 5.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt delrissa focus target",
            {
                CreateNextAction<MgTDelrissaFocusTargetAction>(ACTION_RAID + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt delrissa tremor totem",
            {
                CreateNextAction<MgTDelrissaTremorTotemAction>(ACTION_HIGH + 5.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt flame strike",
            {
                CreateNextAction<MgTLeaveFlameStrikeAction>(ACTION_EMERGENCY + 7.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt phoenix burn",
            {
                CreateNextAction<MgTLeavePhoenixBurnAction>(ACTION_EMERGENCY + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt kael focus target",
            {
                CreateNextAction<MgTKaelFocusTargetAction>(ACTION_RAID + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt kael interrupt",
            {
                CreateNextAction<MgTKaelInterruptAction>(ACTION_INTERRUPT + 6.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "mgt gravity lapse",
            {
                CreateNextAction<MgTTakeLapseSpotAction>(ACTION_MOVE + 8.0f)
            }
        )
    );
}

void TbcDungeonMagistersTerraceStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new MgTCrystalFocusMultiplier(botAI));
    multipliers.push_back(new MgTFocusOrderMultiplier(botAI));
    multipliers.push_back(new MgTFocusBurstMultiplier(botAI));
    multipliers.push_back(new MgTRoomLeashMultiplier(botAI));
    multipliers.push_back(new MgTDampeningFieldMultiplier(botAI));
    multipliers.push_back(new MgTDelrissaTremorTotemMultiplier(botAI));
    multipliers.push_back(new MgTFlameStrikeMultiplier(botAI));
    multipliers.push_back(new MgTPhoenixBurnMultiplier(botAI));
    multipliers.push_back(new MgTKaelUnattackableMultiplier(botAI));
    multipliers.push_back(new MgTGravityLapseMultiplier(botAI));
}

void TbcDungeonMagistersTerraceStrategy::AppendTargetExclusions(GuidSet& exclusions,
                                                               TargetValueExclusionType type)
{
    AiObjectContext* context = botAI->GetAiObjectContext();

    for (ObjectGuid const guid : context->GetValue<GuidVector>("mgt delrissa pets")->Get())
        exclusions.insert(guid);

    for (ObjectGuid const guid : context->GetValue<GuidVector>("mgt melee phoenix exclusions")->Get())
        exclusions.insert(guid);

    if (type != TargetValueExclusionType::Attacker)
        return;

    for (ObjectGuid const guid : context->GetValue<GuidVector>("mgt focus exclusions")->Get())
        exclusions.insert(guid);
}
