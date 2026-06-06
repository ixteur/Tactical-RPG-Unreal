// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Character/AUnitActor.h"
#include "Grid/Grid.h"
#include "UObject/NoExportTypes.h"
#include "BaseAbility.generated.h"




UCLASS()
class TRPG_GAME_API UBaseAbility : public UObject
{
	GENERATED_BODY()
	
public:
	virtual void ShowTile(AGrid* grid,AAUnitActor* UnitSelected);
	virtual void CleanGrid();
	virtual bool CanExecute(int indexHit, AAUnitActor* UnitActor);
	virtual void Execute(AAUnitActor* UnitSelected, AAUnitActor* UnitTakeEffect);

	AGrid* Grid;


};
