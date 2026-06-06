// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Grid/Grid.h"
#include "Character/AUnitActor.h"
#include "PlayerAction.generated.h"


UCLASS()
class TRPG_GAME_API UPlayerAction : public UObject
{
	GENERATED_BODY()


public:

	UPROPERTY()
	AGrid* Grid;

	UPROPERTY()
	class APlayer_Controller* PC;

	UFUNCTION()
	virtual void StartAction(int indexUnit, AAUnitActor* UnitActor);

	UFUNCTION()
	virtual void ExecuteAction(int indexHit, AAUnitActor* UnitActor);

	UFUNCTION()
	virtual void CleanGrid();

	UFUNCTION()
	virtual bool CanExecute(AAUnitActor* UnitActor);

};
