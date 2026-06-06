// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ability/BaseAbility.h"
#include "StuckAbility.generated.h"


UCLASS()
class TRPG_GAME_API UStuckAbility : public UBaseAbility
{
	GENERATED_BODY()

	void ShowTile(AGrid* grid, AAUnitActor* UnitSelected) override;
	void CleanGrid() override;
	bool CanExecute(int indexHit, AAUnitActor* UnitActor) override;
	void Execute(AAUnitActor* UnitSelected, AAUnitActor* UnitTakeEffect)override;



private:
	TArray<int> indexTileRemove;
	int Range = 0;

};
