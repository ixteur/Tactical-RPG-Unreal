// Fill out your copyright notice in the Description page of Project Settings.


#include "FightManager.h"
#include "Grid/Grid.h"
#include "Kismet/GameplayStatics.h"

#include "Character/IAController.h"
#include "Blueprint/UserWidget.h"
#include "Player_Controller.h"
#include "Character/AUnitActor.h"


AFightManager::AFightManager()
{
	PrimaryActorTick.bCanEverTick = true;
	
}

AFightManager* AFightManager::Instance = nullptr;

void AFightManager::BeginPlay()
{
	Super::BeginPlay();

	Grid = Cast<AGrid>(UGameplayStatics::GetActorOfClass(GetWorld(), AGrid::StaticClass()));
	playerController = Cast<APlayer_Controller>(GetWorld()->GetFirstPlayerController());
	Instance = this;

	for (AAUnitActor* Unit : Grid->ListUnit)
	{
		Unit->OnDeath.AddUObject(this, &AFightManager::FightResult);
	}

	for (AAUnitActor* Unit: Grid->ListEnemies)
	{
		Unit->OnDeath.AddUObject(this, &AFightManager::FightResult);
	}

	
}


void AFightManager::SwitchTeam(bool Switch)
{
	if (TeamPlayed == ETeamPlayed::Enemy)
	{
		if (Grid->ListUnit.IsEmpty())
		{
			
			return;
		}


		if (Switch)
		{
			TeamPlayed = ETeamPlayed::Player;
			Played = 0; 
			Round++;

			for (AAUnitActor* Unit : Grid->ListUnit)
			{
				if (Unit) Unit->ResetSkills();
			}

			if (playerController) playerController->SwitchControl(true);
			if (ActionsWidget) ActionsWidget->SetIsEnabled(true);

			
		}
		return; 
	}

	
	if (TeamPlayed == ETeamPlayed::Player)
	{
		if (!Switch) Played++;

		if (Grid->ListEnemies.IsEmpty())
		{

			return;
		}

		if (Switch || (Played >= Grid->ListUnit.Num() && Grid->ListUnit.Num() > 0))
		{
			Played = 0;
			TeamPlayed = ETeamPlayed::Enemy;

			
			if (playerController) playerController->SwitchControl(false);
			if (ActionsWidget) ActionsWidget->SetIsEnabled(false);

			if (IAManager) IAManager->StartIA(Grid);
		}
	}

}



void AFightManager::FightResult(AAUnitActor* UnitDead)
{
	
	Grid->ListEnemies.Remove(UnitDead);
	Grid->ListUnit.Remove(UnitDead);

	if (Grid->ListEnemies.IsEmpty())
	{ 
		Victory(); 
		
	}
	if (Grid->ListUnit.IsEmpty())
	{ 
		Defeat(); 
	}

}


void AFightManager::Victory()
{
	playerController->SetPause(true);
	playerController->bShowMouseCursor = true;

	if (MenuVictoryClass)
	{
		MenuVictory = CreateWidget<UVictoryWidget>(GetWorld(), MenuVictoryClass);
		if (MenuVictory)
		{
			AAUnitActor* BestUnit = nullptr;
			int BestScore = -1;

			for (AAUnitActor* Unit : Grid->ListUnit)
			{
				if (Unit && Unit->ActionsCount > BestScore)
				{
					BestScore = Unit->ActionsCount;
					BestUnit = Unit;
				}
			}

	
			MenuVictory->SetupStats(Grid->ListUnit.Num(), Round, BestUnit->UnitType);
			MenuVictory->AddToViewport();


			FInputModeUIOnly InputModeData;
			InputModeData.SetWidgetToFocus(MenuVictory->TakeWidget());
			InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

			playerController->SetInputMode(InputModeData);


			playerController->bEnableClickEvents = false;
			playerController->bEnableMouseOverEvents = false;
		}
	}
	UE_LOG(LogTemp, Warning, TEXT("Gangez"));
}


void AFightManager::Defeat()
{
	playerController->SetPause(true);
	playerController->bShowMouseCursor = true;

	if (MenuDefeatClass)
	{
		MenuDefeat = CreateWidget<UUserWidget>(GetWorld(), MenuDefeatClass);
		if (MenuDefeat)
		{
		
			MenuDefeat->AddToViewport();
			

			FInputModeUIOnly InputModeData;
			InputModeData.SetWidgetToFocus(MenuDefeat->TakeWidget());
			InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

			playerController->SetInputMode(InputModeData);


			playerController->bEnableClickEvents = false;
			playerController->bEnableMouseOverEvents = false;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Deafate"));
	

}




void AFightManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

