// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/ActionMovement.h"
#include "Kismet/KismetMathLibrary.h"

#include "PathFinding.h"
#include "Components/TimelineComponent.h"

void UActionMovement::ExecuteAction(int indexHit, AAUnitActor* UnitActor)
{
	FTileData* fileData = Grid->GridData.Find(indexHit);
	if (fileData && fileData->States.Contains(ETileState::Reachable) && fileData->Types != ETileType::Block)
	{
		UnitSelected = UnitActor;
		UnitIndex = UnitActor->CurrentUnitIndex;
		targetIndex = indexHit;
		if(UnitIndex != targetIndex)
		{
			FindPath();
			Grid->RemoveUnitFromTile(UnitIndex);
			Grid->AddUnitToTile(indexHit, UnitSelected);
			if(UnitActor->InTutorial == false)
			UnitSelected->canMove = false;


			CleanGrid();
		}
		//animation
		
	}

}
bool UActionMovement::CanExecute(AAUnitActor* UnitSelect)
{
	return UnitSelect->canMove;
}



void UActionMovement::StartAction(int indexUnit, AAUnitActor* UnitActor)
{
	startIndex = indexUnit;
	UnitSelected = UnitActor;
	CleanGrid();
	FindRange();
}



void UActionMovement::CleanGrid()
{
	if(!OpenList.IsEmpty())
	{
		for (int caseReveal : OpenList)
		{
			Grid->RemoveStateFromTile(caseReveal, ETileState::Reachable);
		
		}	
	}
}




void UActionMovement::FindRange()
{
	
	int DeplacementMax = UnitSelected->DeplacementUnit;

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

		TArray<int> Neighbors = Grid->GetNeighbors(currentIndex,false);

		for (int neighbor : Neighbors)
		{
			FTileData* fileData = Grid->GridData.Find(neighbor);
			if (fileData)
			{
				if ((fileData->Types == ETileType::Block && fileData->ObstacleDimension == UnitSelected->UnitDimension)|| fileData->UnitOnTile)continue;
				if (fileData->Types == ETileType::Wall)continue;
				
				int NeighborCost = fileData->cost;
				int NewCost = currentCost + NeighborCost;

				if (NewCost <= DeplacementMax)
				{
					if (!ListCost.Contains(neighbor) || NewCost < ListCost[neighbor])

						ListCost.FindOrAdd(neighbor) = NewCost;

					if (!OpenList.Contains(neighbor))
					{
						OpenList.Add(neighbor);
						Grid->AddStateToTile(neighbor, ETileState::Reachable);
					}

				
				}
			}
		}
	}

}



void UActionMovement::FindPath()
{

	if (UPathFinding::FindPath(Grid, UnitIndex, targetIndex, FinalPath, UnitSelected->UnitDimension))
	{
		UnitSelected->MoveUnit(FinalPath);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Chemin pas trouver"));
	}


}






