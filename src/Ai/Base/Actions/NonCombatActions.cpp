/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "NonCombatActions.h"
#include "Event.h"
#include "Playerbots.h"
#include <algorithm>
#include <cmath>

bool EatAction::Execute(Event event)
{
    if (botAI->HasCheat(BotCheatMask::food))
    {
        // if (bot->IsNonMeleeSpellCast(true))
        //     return false;

        bot->ClearUnitState(UNIT_STATE_CHASE);
        bot->ClearUnitState(UNIT_STATE_FOLLOW);

        if (bot->isMoving())
        {
            bot->GetMotionMaster()->Clear(false);
            bot->StopMoving();
        }

        bot->SetStandState(UNIT_STAND_STATE_SIT);
        botAI->InterruptSpell();

        float delay;

        // 25990 restores 5% per 2s tick; wait whole ticks so the meal finishes.
        delay = std::max(1.0f, std::ceil((100.0f - bot->GetHealthPct()) / 5.0f)) * 2 * IN_MILLISECONDS;

        botAI->SetNextCheckDelay(delay);

        bot->AddAura(25990, bot);
        return true;
    }

    return UseItemAction::Execute(event);
}

bool EatAction::isUseful()
{
    return UseItemAction::isUseful() &&
        AI_VALUE2(uint8, "health", "self target") < 100;
}

bool EatAction::isPossible()
{
    return !bot->IsInCombat() &&
        !bot->IsMounted() &&
        !botAI->HasAnyAuraOf(GetTarget(), "dire bear form", "bear form", "cat form", "travel form",
            "aquatic form","flight form", "swift flight form", nullptr) &&
        (botAI->HasCheat(BotCheatMask::food) || UseItemAction::isPossible());
}
