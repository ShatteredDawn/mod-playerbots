/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BWLStrategy.h"

#include "BossAuraActions.h"
#include "CreateNextAction.h"
#include "MageActions.h"
#include "BWLActions.h"
#include "BWLMultipliers.h"
#include "MovementActions.h"
#include "Strategy.h"
#include "BWLHelpers.h"
#include "BWLMultipliers.h"
#include "Playerbots.h"

void RaidBwlStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "often",
            {
                CreateNextAction<BwlOnyxiaScaleCloakAuraCheckAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "bwl suppression device",
            {
                CreateNextAction<BwlTurnOffSuppressionDeviceAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "bwl razorgore fire resistance",
            {
            CreateNextAction<BossFireResistanceAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl razorgore not mind controlled",
            {
            CreateNextAction<BwlRazorgoreAvoidAoeAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl razorgore not mind controlled",
            {
            CreateNextAction<BwlRazorgoreMarkBossAction>(ACTION_RAID + 1.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "bwl vaelastrasz fire resistance",
            {
            CreateNextAction<BossFireResistanceAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl vaelastrasz positioning",
            {
            CreateNextAction<RearFlankAction>(ACTION_MOVE + 4.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl vaelastrasz burning adrenaline",
            {
            CreateNextAction<BwlVaelastraszMoveAwayAction>(ACTION_RAID + 5.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "bwl broodlord fire resistance",
            {
                CreateNextAction<BossFireResistanceAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl broodlord ranged too close",
            {
                CreateNextAction<BwlBroodlordRangedMoveAwayAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl firemaw fire resistance",
            {
                CreateNextAction<BossFireResistanceAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "bwl firemaw not victim",
            {
                CreateNextAction<BwlFiremawAvoidBreathAction>(ACTION_MOVE + 4.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl ebonroc not victim",
            {
                CreateNextAction<BwlEbonrocAvoidBreathAction>(ACTION_MOVE + 4.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "bwl flamegor fire resistance",
            {
                CreateNextAction<BossFireResistanceAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl flamegor not victim",
            {
                CreateNextAction<BwlFlamegorAvoidBreathAction>(ACTION_MOVE + 4.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl affliction bronze",
            {
                CreateNextAction<BwlUseHourglassSandAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl nefarian positioning",
            {
                CreateNextAction<BwlNefarianRearFlankAction>(ACTION_MOVE + 4.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "bwl nefarian wild magic",
            {
                CreateNextAction<CastIceBlockAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "bwl wild magic",
            {
                CreateNextAction<CastIceBlockAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "bwl death talon wyrmguard tank",
            {
                CreateNextAction<BwlDeathTalonWyrmguardTankMoveAwayAction>(ACTION_RAID)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "bwl death talon wyrmguard ranged",
            {
                CreateNextAction<BwlDeathTalonWyrmguardRangedMoveAwayAction>(ACTION_RAID)
            }
        )
    );
}

void RaidBwlStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new RazorgoreTankMultiplier(botAI));
    multipliers.push_back(new VaelastraszTankMultiplier(botAI));
    multipliers.push_back(new VaelastraszBurningAdrenalineMultiplier(botAI));
}

void RaidBwlStrategy::AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType type)
{
    if (type != TargetValueExclusionType::Tank)
        return;

    AiObjectContext* context = botAI->GetAiObjectContext();
    if (Unit* broodlord = AI_VALUE2(Unit*, "find target", "broodlord lashlayer"))
    {
        Unit* bossVictim = broodlord->GetVictim();
        Player* bossVictimPlayer = bossVictim ? bossVictim->ToPlayer() : nullptr;

        Unit* bot = botAI->GetBot();
        if (!bossVictimPlayer || !PlayerbotAI::IsTank(bossVictimPlayer) || bossVictim == bot)
        {
            // Only the tank actually holding the boss keeps it as its target at all times.
            // All other tanks may switch to non-whelp targets (other branch).
            // This should not happen, if the elites were killed before the encounter, but just in case...
            // If the boss targets a non-tank, all tanks should ignore the adds and attack the boss only.
            for (ObjectGuid const guid : AI_VALUE(GuidVector, "attackers"))
            {
                Unit* unit = botAI->GetUnit(guid);
                if (unit != broodlord)
                    exclusions.insert(guid);
            }
        }
        else
        {
            // Prevents the tanks from changing targets to a whelp during the encounter.
            // Tanks should build threat on the boss. DPS handles whelps on their own.
            // Change target if it isn't a whelp (boss or respawned elite NPCs).
            for (ObjectGuid const guid : AI_VALUE(GuidVector, "attackers"))
            {
                Unit* unit = botAI->GetUnit(guid);
                if (BlackwingLairHelpers::IsCorruptedWhelp(unit))
                    exclusions.insert(guid);
            }
        }
    }
}
