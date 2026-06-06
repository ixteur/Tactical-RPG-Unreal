// Fill out your copyright notice in the Description page of Project Settings.


#include "DimensionObject.h"

// Sets default values
ADimensionObject::ADimensionObject()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootSceneComponent;

	MeshDimensionA = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshDimensionA"));
	MeshDimensionA->SetupAttachment(RootComponent);

	MeshDimensionB = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshDimensionB"));
	MeshDimensionB->SetupAttachment(RootComponent);
	
}

// Called when the game starts or when spawned
void ADimensionObject::BeginPlay()
{
	Super::BeginPlay();
	MeshDimensionA->SetVisibility(true);
}

void ADimensionObject::OnRefreshDimension_Implementation(EDimension NewWorldDim)
{
	if (NewWorldDim == EDimension::Dimension_A)
	{
		MeshDimensionA->SetVisibility(true);
		MeshDimensionB->SetVisibility(false);
		
	}
	else
	{
		MeshDimensionA->SetVisibility(false);
		MeshDimensionB->SetVisibility(true);
	}

}

