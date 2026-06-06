// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actions/PlayerAction.h"
#include "ActionAttack.generated.h"


UCLASS()
class TRPG_GAME_API UActionAttack : public UPlayerAction
{
	GENERATED_BODY()
	
public:
	void ExecuteAction(int indexHit, AAUnitActor* UnitActor)override;
	void StartAction(int indexUnit, AAUnitActor* UnitActorex)override;
	bool CanExecute(AAUnitActor* UnitSelect)override;

private:
	AAUnitActor* UnitSelected;

	//Range
	TArray<int> OpenList;
	TMap<int, int> ListCost;
	int startIndex;
	int currentCost;


	void CleanGrid()override;
	void FindRange();

};
