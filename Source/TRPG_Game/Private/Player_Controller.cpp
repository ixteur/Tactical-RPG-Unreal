// Fill out your copyright notice in the Description page of Project Settings.


#include "Player_Controller.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputMappingContext.h"

#include "TacticalGameState.h"
#include "DescriptionWidget.h"
#include "Character/AUnitActor.h"
#include "Kismet/GameplayStatics.h"
#include "Actions/PlayerAction.h"




void APlayer_Controller::BeginPlay()
{

	GridReference = Cast<AGrid>(UGameplayStatics::GetActorOfClass(GetWorld(), AGrid::StaticClass()));
	GS = GetWorld()->GetGameState<ATacticalGameState>();

	if (GridReference->ListUnit.Num() > 0)
	{
		UnitSelected = GridReference->ListUnit[0];
	}

	Super::BeginPlay();

	this->bShowMouseCursor = true;
	this->bEnableClickEvents = true;
	this->bEnableMouseOverEvents = true;


	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(this->GetLocalPlayer()))
	{
		if (GridMappingContext)
		{
			Subsystem->AddMappingContext(GridMappingContext, 0);

		}
		


		if (UEnhancedInputComponent* EIC = CastChecked<UEnhancedInputComponent>(this->InputComponent))
		{
			EIC->BindAction(LeftClick, ETriggerEvent::Started, this, &APlayer_Controller::OnLeftClick);
			EIC->BindAction(Switch, ETriggerEvent::Started, this, &APlayer_Controller::OnSwitch);
			EIC->BindAction(PauseGame, ETriggerEvent::Started, this, &APlayer_Controller::OnPause);
			
		}

	}

	if (WidgetDescriptionClass)
	{
		WidgetDescription = CreateWidget<UDescriptionWidget>(this, WidgetDescriptionClass);
	}

}

void APlayer_Controller::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateHoveredTile();

}


void APlayer_Controller::OnLeftClick()
{
	
	if (CurrentAction)
	{
		CurrentAction->ExecuteAction(CurrentIndex, UnitSelected);
		OnUnitSelectedChanged.Broadcast(UnitSelected);

	}

	/*
	if (IsIndexValid(CurrentIndex))
	{

		AddStateToTile(CurrentIndex, ETileState::Selected);

	}
	*/
}

void APlayer_Controller::OnSwitch(const FInputActionValue& Value)
{
	float AxisValue = Value.Get<float>();
	if (GridReference->ListUnit.Num() == 0 || UnitSelected->isActing == true) return;

	
	if (AxisValue > 0.0f) 
	{
		CurrentUnitIndex++;
		if (CurrentUnitIndex >= GridReference->ListUnit.Num())
		{
			CurrentUnitIndex = 0; 
		}
		
	}
	else if (AxisValue < 0.0f) 
	{
		CurrentUnitIndex--;
		if (CurrentUnitIndex < 0)
		{
			CurrentUnitIndex = GridReference->ListUnit.Num() - 1;
		}
		
	}

	UnitSelected = GridReference->ListUnit[CurrentUnitIndex];
	OnUnitSelectedChanged.Broadcast(UnitSelected);
	callMoveCam(UnitSelected->GetActorLocation());
	ChangeDim();
	
	if (UnitSelected && CurrentAction)
	{
		CurrentAction->CleanGrid();
	}
}

void APlayer_Controller::OnPause()
{
	SetPause(true);
	bShowMouseCursor = true;

	if (MenuPauseClass)
	{
		MenuPause = CreateWidget<UUserWidget>(this, MenuPauseClass);
		if (MenuPause)
		{
			MenuPause->AddToViewport(10); 

			
			FInputModeUIOnly InputModeData;
			InputModeData.SetWidgetToFocus(MenuPause->TakeWidget());
			InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

			SetInputMode(InputModeData);

			
			this->bEnableClickEvents = false;
			this->bEnableMouseOverEvents = false;
		}
	}
		
}



void APlayer_Controller::ChangeDim()
{

	if (GS)
	{
		if(UnitSelected->UnitDimension != GS->CurrentDimension)
		{
		
			GS->SwitchDimension();
			OnUnitSelectedChanged.Broadcast(UnitSelected);
	
		}
	
	}

}

void APlayer_Controller::UpdateHoveredTile()
{
	FHitResult Hit;
	if (this && this->GetHitResultUnderCursor(ECC_Grid, false, Hit))
	{
		CurrentIndex = Hit.Item;
		if (!GridReference)return;

		if (CurrentIndex != (GridReference->PreviousHoveredIndex))
		{
			if (GridReference->IsIndexValid(GridReference->PreviousHoveredIndex))
			{
				(GridReference->RemoveStateFromTile(GridReference->PreviousHoveredIndex, ETileState::Hovered));
			}
			if (GridReference->IsIndexValid(CurrentIndex))
			{
				FTileData* fileData = GridReference->GridData.Find(CurrentIndex);
				if(fileData && fileData->UnitOnTile)
				{
					AAUnitActor* UnitHovered = fileData->UnitOnTile;
					if (WidgetDescription)
					{
						//recuperer dcompetence structure de l'unit
						WidgetDescription->SetupInfo(UnitHovered->UnitType,UnitHovered->DescriptionUnit);
						if (!WidgetDescription->IsInViewport())
						{
							WidgetDescription->AddToViewport();
						}
					}
					
				}
				else 
				{
					if (WidgetDescription && WidgetDescription->IsInViewport())
					{
						WidgetDescription->RemoveFromParent();
					}
					
				}


				GridReference->AddStateToTile(CurrentIndex, ETileState::Hovered);
			}
			GridReference->PreviousHoveredIndex = CurrentIndex;

			
		}

	
	}
	
}




void APlayer_Controller::SetSelectedAction(TSubclassOf<UPlayerAction> NewActionClass)
{
	if (!NewActionClass || UnitSelected->isActing == true) return;

	if (CurrentAction)
	{
		CurrentAction->CleanGrid();
	}
	
	UPlayerAction* NewAction = NewObject<UPlayerAction>(this, NewActionClass);

	//d'abord verifier si on peux executer action
	NewAction->Grid = this->GridReference;
	NewAction->PC = this;

	
	CurrentAction = NewAction;
	CurrentAction->StartAction(UnitSelected->CurrentUnitIndex, UnitSelected);
	OnUnitSelectedChanged.Broadcast(UnitSelected);
}

void APlayer_Controller::SwitchControl(bool isActive)
{
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(this->GetLocalPlayer()))
	{
		if (isActive)
		{
			
			if(!UnitSelected)
			{
				UnitSelected = GridReference->ListUnit[0];
				
			}

			Subsystem->AddMappingContext(GridMappingContext, 0);
			this->bEnableClickEvents = true;
			this->bEnableMouseOverEvents = true;


			//reset bouton de mon unit� selectionner quand je reprends control
			OnUnitSelectedChanged.Broadcast(UnitSelected);

		}
		else
		{
			
			Subsystem->RemoveMappingContext(GridMappingContext);
			
			this->bEnableClickEvents = false;
			this->bEnableMouseOverEvents = false;

	
		}
	}

}


void APlayer_Controller::callMoveCam(FVector TargetPos)
{
	MoveCamera(TargetPos);
}



	
