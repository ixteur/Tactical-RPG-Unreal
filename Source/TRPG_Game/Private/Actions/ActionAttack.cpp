// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/ActionAttack.h"


void UActionAttack::ExecuteAction(int indexHit, AAUnitActor* UnitActor)
{
	FTileData* fileData = Grid->GridData.Find(indexHit);
	if ((fileData && fileData->States.Contains(ETileState::Attackable) &&
		fileData->UnitOnTile && fileData->UnitOnTile->team == 2) && fileData->UnitOnTile->UnitDimension == UnitActor->UnitDimension) //verifier si unit enemy present sur case 
	{
		int UnitIndex = UnitActor->CurrentUnitIndex;
		int targetIndex = indexHit;
		if (UnitIndex != targetIndex)
		{
			if (UnitActor->InTutorial == false)
			{
				UnitActor->canAttack = false;
				UnitActor->canMove = false;
			}
			
			
			UnitActor->Attack(fileData->UnitOnTile);
			CleanGrid();
		}
		//animation

	}
	
}

bool UActionAttack::CanExecute(AAUnitActor* UnitSelect)
{
	return UnitSelect->canAttack;
}


void UActionAttack::StartAction(int indexUnit, AAUnitActor* UnitActor)
{
	startIndex = indexUnit;
	UnitSelected = UnitActor;
	CleanGrid();
	FindRange();

}



void UActionAttack::FindRange()
{

	int MaxAttackRange = UnitSelected->MaxAttackRange;
	int MinAttackRange = UnitSelected->MinAttackRange;
	bool diagonals = UnitSelected->DiagonalsAttack;

	OpenList.Empty();
	ListCost.Empty();

	OpenList.Add(startIndex);
	ListCost.Add(startIndex, 0);


	int ListIndex = 0;

	while (ListIndex < OpenList.Num())
	{
		int currentIndex = OpenList[ListIndex];
		currentCost = ListCost[currentIndex];
		ListIndex++;

		TArray<int> Neighbors = Grid->GetNeighbors(currentIndex, diagonals);

		for (int neighbor : Neighbors)
		{
			FTileData* fileData = Grid->GridData.Find(neighbor);
			if (fileData)
			{
				//if (fileData->Types == ETileType::Block)continue;

				int NeighborCost = fileData->cost;
				int NewCost = currentCost + NeighborCost;

				if (NewCost <= MaxAttackRange)
				{
					if (!ListCost.Contains(neighbor) || NewCost < ListCost[neighbor])

						ListCost.FindOrAdd(neighbor) = NewCost;

					if (!OpenList.Contains(neighbor))
					{
						OpenList.Add(neighbor);

						if(NewCost > MinAttackRange)
						Grid->AddStateToTile(neighbor, ETileState::Attackable);
					}


				}
			}
		}
	}


}

void UActionAttack::CleanGrid()
{
	if (!OpenList.IsEmpty())
	{
		for (int caseReveal : OpenList)
		{
			Grid->RemoveStateFromTile(caseReveal, ETileState::Attackable);
		}
	}
}