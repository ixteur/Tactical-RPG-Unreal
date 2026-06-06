// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actions/PlayerAction.h"
#include "ActionPassRound.generated.h"


UCLASS()
class TRPG_GAME_API UActionPassRound : public UPlayerAction
{
	GENERATED_BODY()
	
	void StartAction(int indexUnit, AAUnitActor* UnitActor)override;

};
