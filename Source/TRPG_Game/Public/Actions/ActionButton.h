// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "Actions/PlayerAction.h"
#include "ActionButton.generated.h"

class UButton;
class UPlayerAction;
class APlayerController;

UCLASS()
class TRPG_GAME_API UActionButton : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UPlayerAction> ActionClass;


	UPROPERTY()
	class APlayer_Controller* playerController;

	UPROPERTY(meta = (BindWidget))
	UButton* ActionButton;

	UFUNCTION()
	void RefreshButton(class AAUnitActor* NewUnit);

private:

	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnButtonClicked();

	class ATacticalGameState* GS;
};
