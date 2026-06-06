// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Grid/Grid.h"
#include "GameFramework/Actor.h"

#include "TypeModifier.generated.h"

UCLASS()
class TRPG_GAME_API ATypeModifier : public AActor
{
	GENERATED_BODY()
	
public:	
	ATypeModifier();

	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	 ETileType TypesTiles;

	 UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	 UStaticMeshComponent* Mesh; 

	 UPROPERTY(EditAnywhere, Category = "Grid Editor")
	 class UBoxComponent* ModificaterBox;

	 UPROPERTY()
	 AGrid* Grid;

	 virtual void ApplyModification();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


};
