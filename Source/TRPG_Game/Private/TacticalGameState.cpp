// Fill out your copyright notice in the Description page of Project Settings.


#include "TacticalGameState.h"
#include "EngineUtils.h"

void ATacticalGameState::SwitchDimension()
{
	if (CurrentDimension == EDimension::Dimension_A)
	{
		CurrentDimension = EDimension::Dimension_B;
		
	}
	else
	{
		CurrentDimension = EDimension::Dimension_A;
	
	}

	for (AActor* Actor : TActorRange<AActor>(GetWorld()))
	{
		if (Actor->Implements<UDimensionInterface>())
		{
			IDimensionInterface::Execute_OnRefreshDimension(Actor, CurrentDimension);
		}
	}

	OnVisualTransition(CurrentDimension);
	
}
