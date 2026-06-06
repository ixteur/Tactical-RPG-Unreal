// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "Components/TextBlock.h"
#include "DescriptionWidget.generated.h"


UCLASS()
class TRPG_GAME_API UDescriptionWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

    UPROPERTY(meta = (BindWidget))
    UTextBlock* Name;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* Description;


    void SetupInfo(FString NameAbility,  FString description);

};
