// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/IAController.h"
#include "PathFinding.h"
#include "Grid/Grid.h"
#include "Character/AUnitActor.h"

#include "FightManager.h"
#include "FightInterface.h"


AIAController::AIAController()
{
 	
	PrimaryActorTick.bCanEverTick = true;

}
void AIAController::BeginPlay()
{
	Super::BeginPlay();
	
}
void AIAController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}



void AIAController::StartIA(AGrid* grid)
{
	Grid = grid;
	CurrentUnitIndexList = 0;
	UnitAttacked = nullptr;
	PlayerUnitFind = false;


	UnitSelected = Grid->ListEnemies[CurrentUnitIndexList];
	UE_LOG(LogTemp, Warning, TEXT("sTART"));
	FindMovement();

}

void AIAController::NextUnit()
{
	if (!UnitSelected) return;

	
	UnitSelected->OnAttackFinished.RemoveAll(this);

	CurrentUnitIndexList++;

	

	if (CurrentUnitIndexList < Grid->ListEnemies.Num())
	{
		UnitSelected = Grid->ListEnemies[CurrentUnitIndexList];
		
		FindMovement();
	}
	else
	{
		if (AFightManager::Instance)
		{
			AFightManager::Instance->SwitchTeam(true);
		}
	}
}



void AIAController::FindMovement()
{
	UnitSelected->UnitPlayed();
	int DeplacementMax = UnitSelected->DeplacementUnit;

	ListMovement.Empty();
	ListCost.Empty();

	ListMovement.Add(UnitSelected->CurrentUnitIndex);
	ListCost.Add(UnitSelected->CurrentUnitIndex, 0);


	int ListIndex = 0;

	while (ListIndex < ListMovement.Num())
	{
		int currentIndex = ListMovement[ListIndex];
		currentCost = ListCost[currentIndex];
		ListIndex++;

		TArray<int> Neighbors = Grid->GetNeighbors(currentIndex, false);

		for (int neighbor : Neighbors)
		{
			FTileData* fileData = Grid->GridData.Find(neighbor);
			if (fileData)
			{
				if ((fileData->Types == ETileType::Block && fileData->ObstacleDimension == UnitSelected->UnitDimension) || fileData->UnitOnTile)continue;
				if (fileData->Types == ETileType::Wall)continue;

				int NeighborCost = fileData->cost;
				int NewCost = currentCost + NeighborCost;

				if (NewCost <= DeplacementMax)
				{
					if (!ListCost.Contains(neighbor) || NewCost < ListCost[neighbor])

						ListCost.FindOrAdd(neighbor) = NewCost;

					if (!ListMovement.Contains(neighbor))
					{
						ListMovement.Add(neighbor);
						
					}


				}
			}
		}
	}

	FindBestAttack();
}

void AIAController::FindBestAttack()
{

	int MaxAttackRange = UnitSelected->MaxAttackRange;
	int MinAttackRange = UnitSelected->MinAttackRange;
	bool diagonals = UnitSelected->DiagonalsAttack;

	int CurrentActionCost = -999;
	PlayerUnitFind = false;
	IndexMovFinal = UnitSelected->CurrentUnitIndex;


	UnitCloser();
	

	for (int movement : ListMovement)
	{

		if (!PlayerUnitFind)
		{
			int ActionCost = CostAction(movement, false);

			if (ActionCost > CurrentActionCost)
			{
				CurrentActionCost = ActionCost;
				IndexMovFinal =  movement;
			}

		}


		ListAttack.Empty();
		ListCostAttack.Empty();

		ListAttack.Add(movement);
		ListCostAttack.Add(movement, 0);

			int ListIndex = 0;

			while (ListIndex < ListAttack.Num())
			{
				int currentIndex = ListAttack[ListIndex];
				currentCost = ListCostAttack[currentIndex];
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
							if (!ListCostAttack.Contains(neighbor) || NewCost < ListCostAttack[neighbor])

								ListCostAttack.FindOrAdd(neighbor) = NewCost;

							if (!ListAttack.Contains(neighbor))
							{
								ListAttack.Add(neighbor);

								if (NewCost > MinAttackRange)
								{

									//si il y a une unit sur la case et que elle est dans l'equipe joueur
									if (fileData->UnitOnTile && fileData->UnitOnTile->team == 1)
									{
										
										int AttackScore = CostAction(movement, true);

										if (!PlayerUnitFind || AttackScore > CurrentActionCost)
										{
											
											WantSwitch = (fileData->UnitOnTile->UnitDimension != UnitSelected->UnitDimension);

											
											PlayerUnitFind = true;
											CurrentActionCost = AttackScore;
											IndexMovFinal = movement;
											UnitAttacked = fileData->UnitOnTile;

										}

									}
								}
							}
						}
					}
				}
			}
	}

		ExecuteAction();

	
}


int AIAController::CostAction(int indexMovement,bool Attacking)
{
	if (!UnitAttacked) return 0;

	int ActionCost = 0;
	
	ActionCost += (100 - UnitAttacked->Health);


	TArray<int32> TempPath;

	bool HasPath = UPathFinding::FindPath(Grid,indexMovement,UnitAttacked->CurrentUnitIndex,
		TempPath,UnitSelected->UnitDimension);

	if (!HasPath)
	{
		return -999999;
	}

	int distance = TempPath.Num();

	if(Attacking)
	{
		ActionCost += distance;
	}
	else
	{
		ActionCost -= distance;
	}
	
	
	return ActionCost;
}


void AIAController::ExecuteAction()
{
	
	UnitSelected->OnMoveFinished.AddUObject(this, &AIAController::StartAttack);
	PathFinding();
	UnitSelected->MoveUnit(FinalPath);
	Grid->RemoveUnitFromTile(UnitSelected->CurrentUnitIndex);
	Grid->AddUnitToTile(IndexMovFinal, UnitSelected);

}


void AIAController::StartAttack()
{
	if (!UnitSelected) {
		UE_LOG(LogTemp, Error, TEXT("UnitSelected est NULL "));
		return;
	}

	UnitSelected->OnMoveFinished.RemoveAll(this);
	

	bool SwitchBlocked = WantSwitch && (UnitSelected->DimensionLockDuration > 0);

	if (!PlayerUnitFind || !UnitAttacked || SwitchBlocked)
	{
		
		if (UnitSelected->DimensionLockDuration > 0) UnitSelected->DimensionLockDuration--;
		NextUnit();
		return;
	}

	if (WantSwitch)
	{
		
		if (UnitSelected->marked)
		{
			UnitSelected->ApplyDamage(25);
			if (UnitSelected->CurrentHealth <= 0)
			{
				UnitAttacked->LevelUp();
				return;
				
			}
			UnitSelected->marked = false;
			UnitSelected->ActivateEffect();
		}
		UnitSelected->SwitchDimension();
		WantSwitch = false;
		
	}

	if (UnitSelected->DimensionLockDuration > 0)
	{
		UnitSelected->DimensionLockDuration--;
	}
	else
	{
		UnitSelected->ActivateEffect();
	}
	
	UnitSelected->OnAttackFinished.AddUObject(this, &AIAController::Damage);
	UnitSelected->Attack(UnitAttacked);
	
}

void AIAController::Damage()
{
	UE_LOG(LogTemp, Warning, TEXT("DEBUG: L'attaque de %s est terminee"), *UnitSelected->GetName());
	NextUnit();
}



void AIAController::UnitCloser()
{
	int CurrentActionCost = -999;
	AAUnitActor* BestTarget = nullptr;

	if (Grid->ListUnit.Num() == 0) return;

	//trouvez index de l'unite la plus proche et avec le moin de vie
	for (AAUnitActor* UnitPlayer : Grid->ListUnit)
	{
		UnitAttacked = UnitPlayer;
		int ActionCost = CostAction(UnitSelected->CurrentUnitIndex,false);
	

		if (ActionCost > CurrentActionCost)
		{
			CurrentActionCost = ActionCost;
			BestTarget = UnitPlayer;
		}
		
	}

	UnitAttacked = BestTarget;

	
}


void AIAController::PathFinding()
{
	int32 UnitIndex = UnitSelected->CurrentUnitIndex;
	int32 targetIndex = IndexMovFinal;

	//targetindex = endroit ou doit bouger
	//UnitIndex = positon de l'unite qui bouge 


	UPathFinding::FindPath(Grid, UnitIndex, targetIndex, FinalPath, UnitSelected->UnitDimension);


}

