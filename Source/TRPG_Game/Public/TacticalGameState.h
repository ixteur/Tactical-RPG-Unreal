// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"

#include "DimensionInterface.h"
#include "TacticalGameState.generated.h"


UCLASS()
class TRPG_GAME_API ATacticalGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
    EDimension CurrentDimension = EDimension::Dimension_A;

    UFUNCTION(BlueprintImplementableEvent)
    void OnVisualTransition(EDimension NewDimension);
    
    UFUNCTION(BlueprintCallable)
    void SwitchDimension();

};
