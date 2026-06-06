// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/ActionPassRound.h"
#include "FightManager.h"
#include "FightInterface.h"

void UActionPassRound::StartAction(int indexUnit, AAUnitActor* UnitActor)
{

	//call dans FightManager SwitchTeam(true);
    if (AFightManager::Instance)
    {
        AFightManager::Instance->SwitchTeam(true);
    }
}
