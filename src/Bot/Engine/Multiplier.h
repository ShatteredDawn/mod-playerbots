/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_MULTIPLIER_H
#define _PLAYERBOT_MULTIPLIER_H

#include "AiObject.h"

class Action;
class PlayerbotAI;
struct PerformanceData;

class Multiplier : public AiNamedObject
{
public:
    Multiplier(PlayerbotAI* botAI, std::string const name) : AiNamedObject(botAI, name) {}
    virtual ~Multiplier() {}

    virtual float GetValue(Action&) { return 1.0f; }

    PerformanceData* GetPerfData();
    void NoteBlock();

private:
    PerformanceData* perfData = nullptr;
};

#endif
