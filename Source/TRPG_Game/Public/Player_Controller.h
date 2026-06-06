// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "Blueprint/UserWidget.h"
#include "InputActionValue.h"
#include "Player_Controller.generated.h"


#define ECC_Grid ECC_GameTraceChannel1

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUnitChanged, AAUnitActor*, NewUnit);

class AAUnitActor;

UCLASS()
class TRPG_GAME_API APlayer_Controller : public APlayerController
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* GridMappingContext;

	UFUNCTION()
	void SetSelectedAction(TSubclassOf<UPlayerAction> NewActionClass);

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnUnitChanged OnUnitSelectedChanged;

	UFUNCTION(BlueprintImplementableEvent, Category = "Camera")
	void MoveCamera(FVector NewLocation);

	void SwitchControl(bool isActive);

	void callMoveCam(FVector TargetPos);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Unit")
	AAUnitActor* UnitSelected;

private:

	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* LeftClick;

	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* Switch;

	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputAction* PauseGame;


	UPROPERTY(EditAnywhere, Category = "Action")
	class UActionAttack* ActionAttack;

	UPROPERTY()
	class UPlayerAction* CurrentAction;

	UPROPERTY()
	class AGrid* GridReference;


	int CurrentIndex;


	int CurrentUnitIndex = 0;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	

	UFUNCTION()
	void OnLeftClick();

	UFUNCTION()
	void OnSwitch(const FInputActionValue& value);

	UFUNCTION()
	void ChangeDim();

	UFUNCTION()
	void OnPause();

	void UpdateHoveredTile();

	class ATacticalGameState* GS;



	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> MenuPauseClass;

	UPROPERTY()
	UUserWidget* MenuPause;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<class UDescriptionWidget> WidgetDescriptionClass;

	UPROPERTY()
	class UDescriptionWidget*  WidgetDescription;
	
};
