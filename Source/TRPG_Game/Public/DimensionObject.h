// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DimensionInterface.h"
#include "DimensionObject.generated.h"

UCLASS()
class TRPG_GAME_API ADimensionObject : public AActor, public IDimensionInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADimensionObject();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* RootSceneComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshDimensionA;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshDimensionB;

	virtual void OnRefreshDimension_Implementation(EDimension NewWorldDim) override;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	
	
};
