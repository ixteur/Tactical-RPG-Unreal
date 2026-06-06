// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actions/PlayerAction.h"
#include "ActionAbility.generated.h"


UCLASS()
class TRPG_GAME_API UActionAbility : public UPlayerAction
{
	GENERATED_BODY()
	
	void ExecuteAction(int indexHit, AAUnitActor* UnitActor)override;
	void StartAction(int indexUnit, AAUnitActor* UnitActorex)override;
	bool CanExecute(AAUnitActor* UnitSelect)override;
	void CleanGrid()override;

private:
	AAUnitActor* UnitSelected;
};
