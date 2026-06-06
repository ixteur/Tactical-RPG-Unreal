// Fill out your copyright notice in the Description page of Project Settings.


#include "Ability/MarkAbility.h"

void UMarkAbility::ShowTile(AGrid* grid, AAUnitActor* UnitSelected)
{

	// mark case attackable donc recupe range attack 
	

	Grid = grid;
	Range = 260;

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

void UMarkAbility::CleanGrid()
{

	if (!indexTileRemove.IsEmpty())
	{
		for (int caseReveal : indexTileRemove)
		{
			Grid->RemoveStateFromTile(caseReveal, ETileState::Attackable);
		}
	}

}

bool UMarkAbility::CanExecute(int indexHit, AAUnitActor* UnitActor)
{
	FTileData* fileData = Grid->GridData.Find(indexHit);

	if (fileData && fileData->States.Contains(ETileState::Attackable))
	{
		Execute(UnitActor, fileData->UnitOnTile);
		return true;

	}

	return false;
}

void UMarkAbility::Execute(AAUnitActor* UnitSelected, AAUnitActor* UnitTakeEffect)
{
	UnitTakeEffect->marked = true;
	UnitTakeEffect->ActivateEffect();
	CleanGrid();
}
