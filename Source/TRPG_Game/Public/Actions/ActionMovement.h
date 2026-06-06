// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actions/PlayerAction.h"
#include "ActionMovement.generated.h"



UCLASS()
class TRPG_GAME_API UActionMovement : public UPlayerAction
{
	GENERATED_BODY()

	void ExecuteAction(int indexHit, AAUnitActor* UnitActor)override;
	void StartAction(int indexUnit, AAUnitActor* UnitActor)override;
	bool CanExecute(AAUnitActor* UnitSelect)override;

private:

	 AAUnitActor* UnitSelected;
	

	//Range
	TArray<int> OpenList;
	TMap<int, int> ListCost;
	int startIndex;
	int currentCost;

	int UnitIndex;
	int targetIndex;
	TArray<int> FinalPath;
	
	void CleanGrid()override;
	void FindRange();
	void FindPath();
	
	
};
