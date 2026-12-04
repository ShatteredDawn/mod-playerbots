/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#pragma once

#include "QueryItemUsageAction.h"

class Player;
class PlayerbotAI;

class TradeStatusExtendedAction : public QueryItemUsageAction
{
public:
    TradeStatusExtendedAction(PlayerbotAI* botAI) : QueryItemUsageAction(botAI, "trade status extended") {}

    bool Execute(Event event) override;
};
