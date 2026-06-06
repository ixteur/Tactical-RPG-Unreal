// Fill out your copyright notice in the Description page of Project Settings.


#include "PathFinding.h"



bool UPathFinding::FindPath(AGrid* Grid, int32 UnitIndex, int32 targetIndex, TArray<int32>& FinalPath, EDimension UnitDim)
{
	TArray<FTilePath> AllTiles;
	
	FinalPath.Empty();
	const int GridSize = Grid->TileCount * Grid->TileCount;
	AllTiles.Empty();

	AllTiles.SetNum(GridSize);

	
	TSet<int> Closed;

	
	TArray<int> OpenHeap;

	auto HeapCompare = [&](int A, int B)
		{
			return AllTiles[A].f_cost < AllTiles[B].f_cost;
		};

	
	FTilePath& Start = AllTiles[UnitIndex];
	Start.indexCase = UnitIndex;
	Start.g_cost = 0;
	Start.h_cost = Octile(UnitIndex, targetIndex, Grid);
	Start.f_cost = Start.h_cost;

	OpenHeap.HeapPush(UnitIndex, HeapCompare);


	while (OpenHeap.Num() > 0)
	{
		int CurrentIndex;
		OpenHeap.HeapPop(CurrentIndex, HeapCompare);

		if (Closed.Contains(CurrentIndex))
			continue;

		Closed.Add(CurrentIndex);

		FTilePath& Current = AllTiles[CurrentIndex];


		if (CurrentIndex == targetIndex)
		{
			
			int PathIndex = targetIndex;

			while (PathIndex != -1)
			{
				//Grid->AddStateToTile(PathIndex, ETileState::Path);
				FinalPath.Add(PathIndex);
				PathIndex = AllTiles[PathIndex].parentIndex;

			}
			return true;
		}

		//Neighbors
		TArray<FTilePath> Neighbors = GetNeighbors(CurrentIndex, Grid);

		for (const FTilePath& neighbor : Neighbors)
		{
			int NeighborIndex = neighbor.indexCase;


			FTileData* Tile = Grid->GridData.Find(NeighborIndex);
			if (!Tile || (Tile->Types == ETileType::Block && Tile->ObstacleDimension == UnitDim))
				continue;

			if (Tile->UnitOnTile && NeighborIndex != targetIndex)
			{
				continue;
			}

			if (Tile->Types == ETileType::Wall )
				continue;

			if (Closed.Contains(NeighborIndex))
				continue;

			FTilePath& Neighbor = AllTiles[NeighborIndex];

			int NewG = Current.g_cost + neighbor.Cost;


			if (Neighbor.indexCase == -1 || NewG < Neighbor.g_cost)
			{
				Neighbor.indexCase = NeighborIndex;
				Neighbor.g_cost = NewG;
				Neighbor.h_cost = Octile(NeighborIndex, targetIndex,Grid);
				Neighbor.f_cost = Neighbor.g_cost + Neighbor.h_cost;
				Neighbor.parentIndex = CurrentIndex;


				OpenHeap.HeapPush(NeighborIndex, HeapCompare);
			}
		}
	}
	UE_LOG(LogTemp, Warning, TEXT("NO PATH FOUND"));
	return false;

}






int UPathFinding::Octile(int indexStart, int indexEnd, AGrid* Grid)
{

	int  StartX = indexStart / Grid->TileCount;
	int  StartY = indexStart % Grid->TileCount;

	int EndX = indexEnd / Grid->TileCount;
	int EndY = indexEnd % Grid->TileCount;

	int dx = FMath::Abs(StartX - EndX);
	int dy = FMath::Abs(StartY - EndY);


	int resultat = 14 * FMath::Min(dx, dy) + 10 * FMath::Abs(dx - dy);

	return resultat;
}


TArray<FTilePath> UPathFinding::GetNeighbors(const int index, AGrid* Grid)
{
	TArray<FTilePath> Neighbors;

	int X = index / Grid->TileCount;
	int Y = index % Grid->TileCount;


	TArray<FIntPoint> DirectionsDroites = { {1,0},{-1,0},{0,1},{0,-1} };
	//TArray<FIntPoint> DirectionsDiagonales = { {1,1}, {1,-1}, {-1,1}, {-1,-1} };


	for (const FIntPoint& Dir : DirectionsDroites)
	{
		int NeighborX = X + Dir.X;
		int NeighborY = Y + Dir.Y;

		if (NeighborX >= 0 && NeighborX < Grid->TileCount && NeighborY >= 0 && NeighborY < Grid->TileCount)
		{
			int NeighborIndex = NeighborX * Grid->TileCount + NeighborY;
			Neighbors.Add({ NeighborIndex,10 });
		}

	}

	/*
		for (const FIntPoint& Dir : DirectionsDiagonales)
		{
			int NeighborX = X + Dir.X;
			int NeighborY = Y + Dir.Y;

			if (NeighborX >= 0 && NeighborX < Grid->TileCount && NeighborY >= 0 && NeighborY < Grid->TileCount)
			{
				int NeighborIndex = NeighborX * Grid->TileCount + NeighborY;
				Neighbors.Add({ NeighborIndex, 14 });
			}

		}


		*/
	return Neighbors;
}