// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DimensionInterface.h"
#include "Grid.generated.h"

#define ECC_Grid ECC_GameTraceChannel1

class AAUnitActor;

UENUM(BlueprintType)
enum class ETileState : uint8
{
	Selected UMETA(DisplayName = "Selected"),
	Path UMETA(DisplayName = "Path"),
	Hovered UMETA(DisplayName = "Hovered"),
	Attackable UMETA(DisplayName = "Attackable"),
	Reachable UMETA(DisplayName = "Reachable"),
	None UMETA(DisplayName = "None"),
	MAX UMETA(Hidden)

};
ENUM_RANGE_BY_COUNT(ETileState, ETileState::MAX);


UENUM(BlueprintType)
enum class ETileType : uint8
{
	Normal UMETA(DisplayName = "Normal"),
	Block UMETA(DisplayName = "Block"),
	Wall UMETA(DisplayName = "Wall")

};

USTRUCT(BlueprintType)
struct FTileData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<ETileState> States;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ETileType Types;

	UPROPERTY()
	AAUnitActor* UnitOnTile;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Tile")
	int cost = 1;

	UPROPERTY()
	FTransform Transform;

	UPROPERTY(EditAnywhere)
	EDimension ObstacleDimension;

};


UCLASS()
class TRPG_GAME_API AGrid : public AActor
{
	GENERATED_BODY()
	
public:	
	
	AGrid();
	virtual void Tick(float DeltaTime) override;

	virtual void OnConstruction(const FTransform& transform) override;
	void AddStateToTile(int index, ETileState State);
	void RemoveStateFromTile(int index, ETileState State);
	bool IsIndexValid(int index);

	UFUNCTION(BlueprintCallable)
	void AddUnitToTile(int TileIndex, AAUnitActor* Unit);

	UFUNCTION(BlueprintCallable)
	void RemoveUnitFromTile(int TileIndex);


	TArray<int> GetNeighbors(const int index, bool diagonals)const;
	int CurrentIndex;
	int PreviousHoveredIndex;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Combat")
	TArray<AAUnitActor*> ListUnit;

	UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "Combat")
	TArray<AAUnitActor*> ListEnemies;

	UPROPERTY()
	TMap<int32, FTileData> GridData;



	UPROPERTY(EditAnywhere, Category = "Grid")
	int TileSize;

	UPROPERTY(EditAnywhere, Category = "Grid")
	int TileCount;


protected:
	
	virtual void BeginPlay() override;


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid")
	class UStaticMesh* MeshAsset;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid")
	class UMaterialInterface* GridMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid")
	TMap<ETileState, FLinearColor> ColorStates;


private:

	
	void UpdateTileVisuals(int index);
	FLinearColor GetColorFromStates(const TArray<ETileState>& States, bool& outIsFilled)const;

	UInstancedStaticMeshComponent* ISM;


};
