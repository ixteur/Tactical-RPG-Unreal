// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FightInterface.h"

#include "VictoryWidget.h"
#include "Blueprint/UserWidget.h"
#include "FightManager.generated.h"

UENUM(BlueprintType)
enum class ETeamPlayed : uint8
{
	None        UMETA(DisplayName = "None"),
	Player UMETA(DisplayName = "Player"),
	Enemy      UMETA(DisplayName = "Enemy")

};


UCLASS()
class TRPG_GAME_API AFightManager : public AActor, public IFightInterface
{
	GENERATED_BODY()
	
public:	
	AFightManager();
	virtual void Tick(float DeltaTime) override;
	virtual void SwitchTeam(bool Switch)override;

	static AFightManager* Instance;
	
	UPROPERTY(EditAnywhere, Category = "Combat")
	class AIAController* IAManager; 

	UPROPERTY(BlueprintReadWrite, Category = "UI")
	class UUserWidget* ActionsWidget;

	UPROPERTY()
	ETeamPlayed TeamPlayed = ETeamPlayed::Player;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UVictoryWidget> MenuVictoryClass;

	UPROPERTY()
	UVictoryWidget* MenuVictory;


	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> MenuDefeatClass;

	UPROPERTY()
	UUserWidget* MenuDefeat;


protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void FightResult(class AAUnitActor* UnitDead);

	void Victory();
	void Defeat();

	class AGrid* Grid;
	class APlayer_Controller* playerController;

	int Played = 0;

	int Round = 1;


};
