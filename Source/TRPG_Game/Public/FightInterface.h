// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include  "UObject/Interface.h"
#include "FightInterface.generated.h"


UINTERFACE(MinimalAPI, BlueprintType)
class UFightInterface : public UInterface
{
	GENERATED_BODY()
	
};

class IFightInterface
{
	GENERATED_BODY()

public:
	
	virtual void SwitchTeam(bool Switch) = 0;
};