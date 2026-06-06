// Fill out your copyright notice in the Description page of Project Settings.


#include "Ability/StuckAbility.h"

void UStuckAbility::ShowTile(AGrid* grid, AAUnitActor* UnitSelected)
{
	Grid = grid;
	Range = 500;

	indexTileRemove.Empty();

	for (AAUnitActor* Unit : Grid->ListEnemies)
	{
		float Distance = FVector::Dist(UnitSelected->GetActorLocation(), Unit->GetActorLocation());

		if (Distance <= Range)
		{
			
			Grid->AddStateToTile(Unit->CurrentUnitIndex, ETileState::Attackable);
			indexTileRemove.Add(Unit->CurrentUnitIndex);


		}

	}

}

void UStuckAbility::CleanGrid()
{
	if (!indexTileRemove.IsEmpty())
	{
		for (int caseReveal : indexTileRemove)
		{
			Grid->RemoveStateFromTile(caseReveal, ETileState::Attackable);
		}
	}


}

bool UStuckAbility::CanExecute(int indexHit, AAUnitActor* UnitActor)
{
	FTileData* fileData = Grid->GridData.Find(indexHit);

	if (fileData && fileData->States.Contains(ETileState::Attackable))
	{
		Execute(UnitActor, fileData->UnitOnTile);
		return true;

	}
	return false;
}

void UStuckAbility::Execute(AAUnitActor* UnitSelected, AAUnitActor* UnitTakeEffect)
{
	UnitTakeEffect->DimensionLockDuration = 2;
	UnitTakeEffect->ActivateEffect();
	CleanGrid();
}
