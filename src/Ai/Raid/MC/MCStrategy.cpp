/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MCStrategy.h"
#include "MCHelpers.h"

#include "CreateNextAction.h"
#include "MCActions.h"
#include "MCMultipliers.h"
#include "Playerbots.h"
#include "Strategy.h"

using namespace MoltenCoreHelpers;
#include "MCActions.h"

void RaidMcStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    // Lucifron
    triggers.push_back(
        new TriggerNode(
            "mc lucifron shadow resistance",
            {
                CreateNextAction<LucifronShadowResistanceAction>(ACTION_RAID)
            }
        )
    );

    // Magmadar
    // TODO: Fear ward / tremor totem, or general anti-fear strat development. Same as King Dred (Drak'Tharon) and faction commander (Nexus).
    triggers.push_back(
        new TriggerNode(
            "mc magmadar fire resistance",
            {
                CreateNextAction<MagmadarFireResistanceAction>(ACTION_RAID)
            }
        )
    );

    // Gehennas
    triggers.push_back(
        new TriggerNode(
            "mc gehennas shadow resistance",
            {
                CreateNextAction<GehennasShadowResistanceAction>(ACTION_RAID)
            }
        )
    );

    // Garr
    triggers.push_back(
        new TriggerNode(
            "mc garr fire resistance",
            {
                CreateNextAction<GarrFireResistanceAction>(ACTION_RAID)
            }
        )
    );

    // Baron Geddon
    triggers.push_back(
        new TriggerNode(
            "mc baron geddon fire resistance",
            {
                CreateNextAction<BaronGeddonFireResistanceAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "mc living bomb debuff",
            {
                CreateNextAction<McMoveFromGroupAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "mc baron geddon inferno",
            {
                CreateNextAction<McMoveFromBaronGeddonAction>(ACTION_RAID)
            }
        )
    );

    // Shazzrah
    triggers.push_back(
        new TriggerNode(
            "mc shazzrah ranged",
            {
                CreateNextAction<McShazzrahMoveAwayAction>(ACTION_RAID)
            }
        )
    );

    // Sulfuron Harbinger
    // Alternatively, shadow resistance is also possible.
    triggers.push_back(
        new TriggerNode(
            "mc sulfuron harbinger fire resistance",
            {
                CreateNextAction<SulfuronHarbingerFireResistanceAction>(ACTION_RAID)
            }
        )
    );

    // Golemagg the Incinerator
    triggers.push_back(
        new TriggerNode(
            "mc golemagg fire resistance",
            {
                CreateNextAction<GolemaggTheIncineratorFireResistanceAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "mc golemagg mark boss",
            {
                CreateNextAction<McGolemaggMarkBossAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "mc golemagg is main tank",
            {
                CreateNextAction<McGolemaggMainTankAttackGolemaggAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "mc golemagg is assist tank",
            {
                CreateNextAction<McGolemaggAssistTankAttackCoreRagerAction>(ACTION_RAID)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "mc golemagg magma splash",
            {
                CreateNextAction<McGolemaggBackOffAction>(ACTION_RAID + 1.0f)
            }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "mc golemagg is healer",
            {
                CreateNextAction<McGolemaggHealerPositionAction>(ACTION_RAID)
            }
        )
    );

    // Majordomo Executus
    triggers.push_back(
        new TriggerNode(
            "mc majordomo shadow resistance",
            {
                CreateNextAction<MajordomoExecutusShadowResistanceAction>(ACTION_RAID)
            }
        )
    );

    // Ragnaros
    triggers.push_back(
        new TriggerNode(
            "mc ragnaros fire resistance",
            {
                CreateNextAction<RagnarosFireResistanceAction>(ACTION_RAID)
            }
        )
    );

    // Trash
    triggers.push_back(
        new TriggerNode(
            "mc core hound mark",
            {
                CreateNextAction<McCoreHoundMarkAction>(ACTION_RAID)
            }
        )
    );

    // Anywhere in MC: escaping a lava pool outranks everything else.
    triggers.push_back(
        new TriggerNode(
            "mc in lava",
            {
                CreateNextAction<McMoveFromLavaAction>(ACTION_RAID + 1.0f)
            }
        )
    );
}

void RaidMcStrategy::InitMultipliers(std::vector<Multiplier*>& multipliers)
{
    multipliers.push_back(new GarrDisableDpsAoeMultiplier(botAI));
    multipliers.push_back(new BaronGeddonAbilityMultiplier(botAI));
    multipliers.push_back(new GolemaggMultiplier(botAI));
}

void RaidMcStrategy::AppendTargetExclusions(GuidSet& exclusions, TargetValueExclusionType type)
{
    if (type != TargetValueExclusionType::Dps && type != TargetValueExclusionType::Attacker)
        return;

    // Damage into these is wasted: Core Ragers are unkillable while Golemagg
    // lives (full heal at 50%), and Majordomo reflects and cannot die; his
    // encounter ends when the eight adds are dead. Tanks still pick them up
    // through their own target selection.
    AiObjectContext* context = botAI->GetAiObjectContext();
    bool const golemaggAlive = AI_VALUE2(Unit*, "find target", "golemagg the incinerator") != nullptr;
    for (ObjectGuid const guid : AI_VALUE(GuidVector, "attackers"))
    {
        Unit* unit = botAI->GetUnit(guid);
        if (!unit)
            continue;

        if ((golemaggAlive && unit->GetEntry() == NPC_CORE_RAGER) || unit->GetEntry() == NPC_MAJORDOMO_EXECUTUS)
            exclusions.insert(guid);
    }
}
