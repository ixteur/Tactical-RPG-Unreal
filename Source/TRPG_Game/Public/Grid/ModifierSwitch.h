// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Grid/TypeModifier.h"

#include "DimensionInterface.h"
#include "ModifierSwitch.generated.h"


UCLASS()
class TRPG_GAME_API AModifierSwitch : public ATypeModifier, public IDimensionInterface
{
	GENERATED_BODY()
	
public:
	virtual void ApplyModification() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dimension")
	EDimension Dimension;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Material")
	UMaterialInterface* GhostMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Material")
	UMaterialInterface* NormalMaterial;

	virtual void OnRefreshDimension_Implementation(EDimension NewWorldDim) override;

	
};
