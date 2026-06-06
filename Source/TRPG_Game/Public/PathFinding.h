// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Grid/Grid.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PathFinding.generated.h"

USTRUCT(BlueprintType)
struct FTilePath
{
	GENERATED_BODY()

	int indexCase = -1;

	int g_cost = 0;
	int h_cost = 0;
	int f_cost = 0;

	int parentIndex = -1;
	int Cost;
};

UCLASS()
class TRPG_GAME_API UPathFinding : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	static bool FindPath(AGrid* Grid, int32 UnitIndex, int32 targetIndex, TArray<int32>& FinalPath, EDimension UnitDim);
	
	static TArray<FTilePath> GetNeighbors(const int index, AGrid* Grid);
	static int Octile(int indexStart, int indexEnd, AGrid* Grid);


};
