// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "Components/TextBlock.h"
#include "VictoryWidget.generated.h"


UCLASS()
class TRPG_GAME_API UVictoryWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    
    UPROPERTY(meta = (BindWidget))
    UTextBlock* UnitAlive;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* Round;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* UnitPlay;

  
    void SetupStats(int32 TotalUnit, int32 Round, FString UnitName);



};
