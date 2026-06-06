// Fill out your copyright notice in the Description page of Project Settings.


#include "Ability/SwapAbility.h"





void USwapAbility::ShowTile(AGrid* grid, AAUnitActor* UnitSelected)
{
	Grid = grid;
	Range = 1000;

	indexTileRemove.Empty();

	for (AAUnitActor* Unit : Grid->ListUnit)
	{
		float Distance = FVector::Dist(UnitSelected->GetActorLocation(), Unit->GetActorLocation());

		if (Distance <= Range && Unit->CurrentUnitIndex != UnitSelected->CurrentUnitIndex && Unit->UnitDimension != UnitSelected->UnitDimension)
		{
			Grid->AddStateToTile(Unit->CurrentUnitIndex, ETileState::Attackable);
			indexTileRemove.Add(Unit->CurrentUnitIndex);
			
			
		}

	}
}

void USwapAbility::CleanGrid()
{
	if (!indexTileRemove.IsEmpty())
	{
		for (int caseReveal : indexTileRemove)
		{
			Grid->RemoveStateFromTile(caseReveal, ETileState::Attackable);
		}
	}


}



bool USwapAbility::CanExecute(int indexHit, AAUnitActor* UnitActor)
{

	
	FTileData* fileData = Grid->GridData.Find(indexHit);

	if (fileData && fileData->States.Contains(ETileState::Attackable))
	{
		Execute(UnitActor, fileData->UnitOnTile);
		return true;
		
	}

	return false;
}

void USwapAbility::Execute(AAUnitActor* UnitSelected, AAUnitActor* UnitTakeEffect)
{
	if (!UnitSelected ||!UnitTakeEffect) return;

	
	FVector LocationA = UnitSelected->GetActorLocation();
	int32 IndexA = UnitSelected->CurrentUnitIndex;

	FVector LocationB = UnitTakeEffect->GetActorLocation();
	int32 IndexB = UnitTakeEffect->CurrentUnitIndex;


	Grid->RemoveUnitFromTile(IndexA);
	Grid->RemoveUnitFromTile(IndexB);

	UnitSelected->SetActorLocation(LocationB);
	UnitTakeEffect->SetActorLocation(LocationA);

	UnitSelected->CurrentUnitIndex = IndexB;
	UnitTakeEffect->CurrentUnitIndex = IndexA;

	Grid->AddUnitToTile(UnitSelected->CurrentUnitIndex, UnitSelected);
	Grid->AddUnitToTile(UnitTakeEffect->CurrentUnitIndex, UnitTakeEffect);

	CleanGrid();
}
