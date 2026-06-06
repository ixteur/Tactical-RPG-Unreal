// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IAController.generated.h"

UCLASS()
class TRPG_GAME_API AIAController : public AActor
{
	GENERATED_BODY()
	
public:	
	
	AIAController();
	virtual void Tick(float DeltaTime) override;

	void StartIA(class AGrid* Grid);

protected:
	
	virtual void BeginPlay() override;

private:

	class AGrid* Grid;
	class AAUnitActor* UnitSelected;
	void NextUnit();
	int CurrentUnitIndexList = 0;

	void FindMovement();
	TArray<int> ListMovement;
	TMap<int, int> ListCost;
	int currentCost;


	void FindBestAttack();
	TMap<int, int> ListCostAttack;
	TArray<int> ListAttack;

	int CostAction(int indexMovement, bool NotCloser);
	class AAUnitActor* UnitAttacked;
	
	int IndexMovFinal = 0;

	void ExecuteAction();

	void PathFinding();
	void UnitCloser();

	bool PlayerUnitFind = false;
	bool WantSwitch = false;

	TArray<int> FinalPath;

	void StartAttack();
	void Damage();
	

	
};
