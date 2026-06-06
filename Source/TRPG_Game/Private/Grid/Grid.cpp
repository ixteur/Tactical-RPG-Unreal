// Fill out your copyright notice in the Description page of Project Settings.


#include "Grid/Grid.h"

#include "Kismet/GameplayStatics.h"

#include "Character/AUnitActor.h"
#include "Components/SceneComponent.h"
#include "Components/InstancedStaticMeshComponent.h"


// Sets default values
AGrid::AGrid()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject <USceneComponent>(TEXT("Mesh"));

	ISM = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("ISM"));
	ISM->SetupAttachment(RootComponent);

	ISM->SetCollisionResponseToChannel(ECC_Grid, ECR_Block);
	ISM->NumCustomDataFloats = 4;

}

void AGrid::OnConstruction(const FTransform& transform)
{

	Super::OnConstruction(transform);

	
	if (!ISM) return;

	ISM->ClearInstances();
	GridData.Empty();

	if (!MeshAsset) return;

	ISM->SetStaticMesh(MeshAsset);
	ISM->SetMaterial(0, GridMaterial);

	for (int i = 0; i < TileCount; i++)
	{
		for (int j = 0; j < TileCount; j++)
		{
			FTransform instanceTransfrom = FTransform(FVector(i * TileSize, j * TileSize, 1.0f));
			int index = ISM->AddInstance(instanceTransfrom);


			GridData.Add(index, FTileData()).Transform = instanceTransfrom;
		}

	}
	
}

// Called when the game starts or when spawned
void AGrid::BeginPlay()
{
	Super::BeginPlay();

	
	if (!ISM) return;

	ISM->ClearInstances();
	GridData.Empty();

	if (!MeshAsset) return;

	ISM->SetStaticMesh(MeshAsset);
	ISM->SetMaterial(0, GridMaterial);

	for (int i = 0; i < TileCount; i++)
	{
		for (int j = 0; j < TileCount; j++)
		{
			FTransform instanceTransfrom = FTransform(FVector(i * TileSize, j * TileSize, 1.0f));
			int index = ISM->AddInstance(instanceTransfrom);


			GridData.Add(index, FTileData()).Transform = instanceTransfrom;
		}

	}


	
	for (AAUnitActor* CurrentUnit : ListUnit)
	{
	
		FVector RelativeLoc = CurrentUnit->GetActorLocation() - GetActorLocation();

		int X = FMath::FloorToInt(RelativeLoc.X / TileSize);
		int Y = FMath::FloorToInt(RelativeLoc.Y / TileSize);
		int Index;

		if (X >= 0 && X < TileCount && Y >= 0 && Y < TileCount)
		{
			Index = (X * TileCount) + Y;
			AddUnitToTile(Index, CurrentUnit);
		}

	}

	for (AAUnitActor* Enemy : ListEnemies)
	{

		FVector RelativeLoc = Enemy->GetActorLocation() - GetActorLocation();

		int X = FMath::FloorToInt(RelativeLoc.X / TileSize);
		int Y = FMath::FloorToInt(RelativeLoc.Y / TileSize);
		int Index;

		if (X >= 0 && X < TileCount && Y >= 0 && Y < TileCount)
		{
			Index = (X * TileCount) + Y;
			AddUnitToTile(Index, Enemy);
		}

	}


}

// Called every frame
void AGrid::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	

}




void AGrid::UpdateTileVisuals(int index)
{
	if (!GridData.Contains(index)) return;

	const TArray<ETileState>& States = GridData[index].States;
	bool isFilled;
	FLinearColor Color = GetColorFromStates(States, isFilled);
	ISM->SetCustomDataValue(index, 0, Color.R);
	ISM->SetCustomDataValue(index, 1, Color.G);
	ISM->SetCustomDataValue(index, 2, Color.B);
	ISM->SetCustomDataValue(index, 3, isFilled);
}



bool AGrid::IsIndexValid(int index)
{
	return index != -999;

}



void AGrid::AddStateToTile(int index, ETileState State)
{
	if (GridData.Contains(index) && !GridData[index].States.Contains(State))
	{
		GridData[index].States.Add(State);
		UpdateTileVisuals(index);
	}

}

void AGrid::RemoveStateFromTile(int index, ETileState State)
{
	if (GridData.Contains(index) && GridData[index].States.Contains(State))
	{
		GridData[index].States.Remove(State);
		UpdateTileVisuals(index);
	}

}



FLinearColor AGrid::GetColorFromStates(const TArray<ETileState>& States, bool& outIsFilled) const
{
	FLinearColor Color = FLinearColor::Transparent;
	outIsFilled = 0;

	TArray<ETileState> AllStates;
	ColorStates.GetKeys(AllStates);

	outIsFilled = 1;

	for (ETileState State : TEnumRange<ETileState>())
	{

		if (States.Contains(State))
			return Color = ColorStates[State];
	}


	for (int i = AllStates.Num() - 1; i >= 0; i--)
	{
		if (States.Contains(AllStates[i]))
		{
			Color = ColorStates[AllStates[i]];

			return Color;
		}

	}

	outIsFilled = 0;
	return Color = ColorStates[ETileState::None];
}



TArray<int> AGrid::GetNeighbors(const int index, bool diagonals) const
{
	TArray<int> Neighbors;

	int X = index / TileCount;
	int Y = index % TileCount;

	TArray<FIntPoint> DirectionsDroites = { {1,0},{-1,0},{0,1},{0,-1} };
	TArray<FIntPoint> DirectionsDiagonales = { {1,1}, {1,-1}, {-1,1}, {-1,-1} };

	for (const FIntPoint& Dir : DirectionsDroites)
	{
		int NeighborX = X + Dir.X;
		int NeighborY = Y + Dir.Y;

		if (NeighborX >= 0 && NeighborX < TileCount && NeighborY >= 0 && NeighborY < TileCount)
		{
			int NeighborIndex = NeighborX * TileCount + NeighborY;
			Neighbors.Add(NeighborIndex);
		}

	}

	if(diagonals == true)
	{
		for (const FIntPoint& Dir : DirectionsDiagonales)
		{
			int NeighborX = X + Dir.X;
			int NeighborY = Y + Dir.Y;

			if (NeighborX >= 0 && NeighborX < TileCount && NeighborY >= 0 && NeighborY < TileCount)
			{
				int NeighborIndex = NeighborX * TileCount + NeighborY;
				Neighbors.Add(NeighborIndex);
			}

		}
	
	}

	

	return Neighbors;
}






//Logique des Units

void AGrid::AddUnitToTile(int TileIndex, AAUnitActor* Unit)
{

	FTileData* TileStruct = GridData.Find(TileIndex);

	if (TileStruct)
	{
		TileStruct->UnitOnTile = Unit;
		Unit->CurrentUnitIndex = TileIndex;
	

		FTransform T;
		if (ISM->GetInstanceTransform(TileIndex, T, true))
		{
			FVector TileLoc = T.GetLocation();
			FVector UnitLoc = Unit->GetActorLocation();

		}
	}

}

void AGrid::RemoveUnitFromTile(int TileIndex)
{
	FTileData* TileStruct = GridData.Find(TileIndex);
	if (TileStruct)
	{
		TileStruct->UnitOnTile = NULL;
	}

}

