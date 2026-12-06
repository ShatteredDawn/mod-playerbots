/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_RAIDZULAMANACTIONS_H
#define _PLAYERBOT_RAIDZULAMANACTIONS_H

#include "Action.h"
#include "AttackAction.h"
#include "MovementActions.h"
#include "ZAHelpers.h"
#include <string>

// General

class ZulAmanResetEncounterStatesAction : public Action
{
public:
    ZulAmanResetEncounterStatesAction(PlayerbotAI* botAI)
        : Action(botAI, "zul'aman reset encounter states") {}
    bool Execute(Event event) override;
};

class ZulAmanMisdirectBossToMainTankAction : public Action
{
public:
    ZulAmanMisdirectBossToMainTankAction(
        PlayerbotAI* botAI, std::string const& name, std::string const& bossName)
        : Action(botAI, name), _bossName(bossName) {}
    bool Execute(Event event) override;

private:
    std::string const _bossName;
};

class AkilzonMisdirectionToMainTankAction : public ZulAmanMisdirectBossToMainTankAction
{
public:
    AkilzonMisdirectionToMainTankAction(PlayerbotAI* botAI)
        : ZulAmanMisdirectBossToMainTankAction(botAI, "akil'zon misdirect boss to main tank", "akil'zon") {}
};

class NalorakkMisdirectionToMainTankAction : public ZulAmanMisdirectBossToMainTankAction
{
public:
    NalorakkMisdirectionToMainTankAction(PlayerbotAI* botAI)
        : ZulAmanMisdirectBossToMainTankAction(botAI, "nalorakk misdirect boss to main tank", "nalorakk") {}
};

class JanalaiMisdirectionToMainTankAction : public ZulAmanMisdirectBossToMainTankAction
{
public:
    JanalaiMisdirectionToMainTankAction(PlayerbotAI* botAI)
        : ZulAmanMisdirectBossToMainTankAction(botAI, "jan'alai misdirect boss to main tank", "jan'alai") {}
};

class HalazziMisdirectionToMainTankAction : public ZulAmanMisdirectBossToMainTankAction
{
public:
    HalazziMisdirectionToMainTankAction(PlayerbotAI* botAI)
        : ZulAmanMisdirectBossToMainTankAction(botAI, "halazzi misdirect boss to main tank", "halazzi") {}
};

class HexLordMalacrassMisdirectionToMainTankAction : public ZulAmanMisdirectBossToMainTankAction
{
public:
    HexLordMalacrassMisdirectionToMainTankAction(PlayerbotAI* botAI)
        : ZulAmanMisdirectBossToMainTankAction(botAI, "hex lord malacrass misdirect boss to main tank", "hex lord malacrass") {}
};

class ZuljinMisdirectionToMainTankAction : public ZulAmanMisdirectBossToMainTankAction
{
public:
    ZuljinMisdirectionToMainTankAction(PlayerbotAI* botAI)
        : ZulAmanMisdirectBossToMainTankAction(botAI, "zul'jin misdirect boss to main tank", "zul'jin") {}
};

class ZulAmanTanksPositionBossAction : public AttackAction
{
public:
    ZulAmanTanksPositionBossAction(
        PlayerbotAI* botAI, std::string const& name, std::string const& bossName,
        Position const& position)
        : AttackAction(botAI, name), _bossName(bossName), _position(position) {}
    bool Execute(Event event) override;

private:
    std::string const _bossName;
    Position const _position;
};

class AkilzonTanksPositionBossAction : public ZulAmanTanksPositionBossAction
{
public:
    AkilzonTanksPositionBossAction(PlayerbotAI* botAI)
        : ZulAmanTanksPositionBossAction(botAI, "akil'zon tanks position boss", "akil'zon", ZaHelpers::AKILZON_TANK_POSITION) {}
};

class JanalaiTanksPositionBossAction : public ZulAmanTanksPositionBossAction
{
public:
    JanalaiTanksPositionBossAction(PlayerbotAI* botAI)
        : ZulAmanTanksPositionBossAction(botAI, "jan'alai tanks position boss", "jan'alai", ZaHelpers::JANALAI_TANK_POSITION) {}
};

class HalazziTanksPositionBossAction : public ZulAmanTanksPositionBossAction
{
public:
    HalazziTanksPositionBossAction(PlayerbotAI* botAI)
        : ZulAmanTanksPositionBossAction(botAI, "halazzi main tank position boss", "halazzi", ZaHelpers::HALAZZI_TANK_POSITION) {}
};

class ZuljinTanksPositionBossAction : public ZulAmanTanksPositionBossAction
{
public:
    ZuljinTanksPositionBossAction(PlayerbotAI* botAI)
        : ZulAmanTanksPositionBossAction(botAI, "zul'jin tanks position boss", "zul'jin", ZaHelpers::ZULJIN_TANK_POSITION) {}
};

class ZulAmanSpreadRangedAction : public MovementAction
{
public:
    ZulAmanSpreadRangedAction(
        PlayerbotAI* botAI, std::string const& name, float minDistance)
        : MovementAction(botAI, name), _minDistance(minDistance) {}
    bool Execute(Event event) override;

private:
    float const _minDistance;
};

class AkilzonSpreadRangedAction : public ZulAmanSpreadRangedAction
{
public:
    AkilzonSpreadRangedAction(PlayerbotAI* botAI)
        : ZulAmanSpreadRangedAction(botAI, "akil'zon spread ranged", 13.0f) {}
};

class NalorakkSpreadRangedAction : public ZulAmanSpreadRangedAction
{
public:
    NalorakkSpreadRangedAction(PlayerbotAI* botAI)
        : ZulAmanSpreadRangedAction(botAI, "nalorakk spread ranged", 11.0f) {}
};

class ZuljinSpreadRangedAction : public ZulAmanSpreadRangedAction
{
public:
    ZuljinSpreadRangedAction(PlayerbotAI* botAI)
        : ZulAmanSpreadRangedAction(botAI, "zul'jin spread ranged", 6.0f) {}
};

class ZulAmanRunAwayFromWhirlwindAction : public MovementAction
{
public:
    ZulAmanRunAwayFromWhirlwindAction(
        PlayerbotAI* botAI, std::string const& name, std::string const& bossName)
        : MovementAction(botAI, name), _bossName(bossName) {}
    bool Execute(Event event) override;

private:
    std::string const _bossName;
};

class HexLordMalacrassRunAwayFromWhirlwindAction : public ZulAmanRunAwayFromWhirlwindAction
{
public:
    HexLordMalacrassRunAwayFromWhirlwindAction(PlayerbotAI* botAI)
        : ZulAmanRunAwayFromWhirlwindAction(botAI, "hex lord malacrass run away from whirlwind", "hex lord malacrass") {}
};

class ZuljinRunAwayFromWhirlwindAction : public ZulAmanRunAwayFromWhirlwindAction
{
public:
    ZuljinRunAwayFromWhirlwindAction(PlayerbotAI* botAI)
        : ZulAmanRunAwayFromWhirlwindAction(botAI, "zul'jin run away from whirlwind", "zul'jin") {}
};

// Trash

class AmanishiMedicineManMarkWardAction : public Action
{
public:
    AmanishiMedicineManMarkWardAction(PlayerbotAI* botAI)
        : Action(botAI, "amani'shi medicine man mark ward") {}
    bool Execute(Event event) override;
};

// Akil'zon <Eagle Avatar>

class AkilzonMoveToEyeOfTheStormAction : public MovementAction
{
public:
    AkilzonMoveToEyeOfTheStormAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "akil'zon move to eye of the storm") {}
    bool Execute(Event event) override;
};

class AkilzonStartElectricalStormTimerAction : public Action
{
public:
    AkilzonStartElectricalStormTimerAction(PlayerbotAI* botAI)
        : Action(botAI, "akil'zon start electrical storm timer") {}
    bool Execute(Event event) override;
};

// Nalorakk <Bear Avatar>

class NalorakkTanksPositionBossAction : public AttackAction
{
public:
    NalorakkTanksPositionBossAction(PlayerbotAI* botAI)
        : AttackAction(botAI, "nalorakk tanks position boss") {}
    bool Execute(Event event) override;
};

// Jan'alai <Dragonhawk Avatar>

class JanalaiSpreadRangedInCircleAction : public MovementAction
{
public:
    JanalaiSpreadRangedInCircleAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "jan'alai spread ranged in circle") {}
    bool Execute(Event event) override;
};

class JanalaiAvoidFireBombsAction : public MovementAction
{
public:
    JanalaiAvoidFireBombsAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "jan'alai avoid fire bombs") {}
    bool Execute(Event event) override;
};

class JanalaiMarkAmanishiHatchersAction : public Action
{
public:
    JanalaiMarkAmanishiHatchersAction(PlayerbotAI* botAI)
        : Action(botAI, "jan'alai mark amani'shi hatchers") {}
    bool Execute(Event event) override;
};

// Halazzi <Lynx Avatar>

class HalazziFirstAssistTankAttackSpiritLynxAction : public AttackAction
{
public:
    HalazziFirstAssistTankAttackSpiritLynxAction(PlayerbotAI* botAI)
        : AttackAction(botAI, "halazzi first assist tank attack spirit lynx") {}
    bool Execute(Event event) override;
};

class HalazziDpsAttackTotemAndBossAction : public AttackAction
{
public:
    HalazziDpsAttackTotemAndBossAction(PlayerbotAI* botAI)
        : AttackAction(botAI, "halazzi dps attack totem and boss") {}
    bool Execute(Event event) override;
};

// Hex Lord Malacrass

class HexLordMalacrassAssignDpsPriorityAction : public AttackAction
{
public:
    HexLordMalacrassAssignDpsPriorityAction(PlayerbotAI* botAI)
        : AttackAction(botAI,  "hex lord malacrass assign dps priority") {}
    bool Execute(Event event) override;
};

class HexLordMalacrassMoveAwayFromFreezingTrapAction : public MovementAction
{
public:
    HexLordMalacrassMoveAwayFromFreezingTrapAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "hex lord malacrass move away from freezing trap") {}
    bool Execute(Event event) override;
};

// Zul'jin

class ZuljinMassDispelCreepingParalysisAction : public Action
{
public:
    ZuljinMassDispelCreepingParalysisAction(PlayerbotAI* botAI)
        : Action(botAI, "zul'jin mass dispel creeping paralysis") {}
    bool Execute(Event event) override;
};

class ZuljinPositionRangedForCyclonesAction : public MovementAction
{
public:
    ZuljinPositionRangedForCyclonesAction(PlayerbotAI* botAI)
        : MovementAction(botAI, "zul'jin position ranged for cyclones") {}
    bool Execute(Event event) override;
};

#endif
