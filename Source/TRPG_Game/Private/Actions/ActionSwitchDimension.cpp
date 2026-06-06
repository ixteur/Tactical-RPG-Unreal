// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/ActionSwitchDimension.h"

#include "TacticalGameState.h"


void UActionSwitchDimension::StartAction(int indexUnit, AAUnitActor* UnitActor)
{
	if(UnitActor->canSwitch)
	UnitActor->SwitchDimension();

	
	
}

bool UActionSwitchDimension::CanExecute(AAUnitActor* UnitSelect)
{
	return UnitSelect->canSwitch;
}
