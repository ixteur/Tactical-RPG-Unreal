// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include  "UObject/Interface.h"

#include "DimensionInterface.generated.h"

UENUM(BlueprintType)
enum class EDimension : uint8
{
	Dimension_A    UMETA(DisplayName = "Reality"),
	Dimension_B    UMETA(DisplayName = "Astral")
};



UINTERFACE(MinimalAPI, BlueprintType)
class  UDimensionInterface : public UInterface
{
	GENERATED_BODY()
	
};

class IDimensionInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Dimension")
	void OnRefreshDimension(EDimension NewWorldDim);
	
};