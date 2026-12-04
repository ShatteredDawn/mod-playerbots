/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "UBStrategy.h"
#include "CreateNextAction.h"
#include "Playerbots.h"
#include "UB/UBActions.h"
#include "UBMultipliers.h"

void TbcDungeonUnderbogStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "ub foul spores",
            {
                CreateNextAction<UBRetreatFromFoulSporesAction>(ACTION_EMERGENCY + 10.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "ub spore cloud danger",
            {
                CreateNextAction<UBVacateSporeCloudAction>(ACTION_EMERGENCY + 2.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "ub underbat lash",
            {
                CreateNextAction<UBClearUnderbatBackAction>(ACTION_EMERGENCY + 1.0f)
            }
        )
    );
}

void TbcDungeonUnderbogStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new HungarfenFoulSporesMultiplier(botAI));
    multipliers.push_back(new HungarfenMushroomIgnoreMultiplier(botAI));
    multipliers.push_back(new UnderbatFacingMultiplier(botAI));
}

void TbcDungeonUnderbogStrategy::AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType /*type*/)
{
    AiObjectContext* context = botAI->GetAiObjectContext();
    auto const& mushrooms = AI_VALUE_REF(GuidVector, "ub mushrooms");
    exclusions.insert(mushrooms.begin(), mushrooms.end());
}
