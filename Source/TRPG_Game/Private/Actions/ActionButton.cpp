// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/ActionButton.h"

#include "TacticalGameState.h"
#include "Character/AUnitActor.h"
#include "Player_Controller.h"
#include "Components/Button.h"

void UActionButton::NativeConstruct()
{
    Super::NativeConstruct();

    playerController = Cast<APlayer_Controller>(GetOwningPlayer());

	if (ActionButton)
	{
		ActionButton->OnClicked.AddDynamic(this, &UActionButton::OnButtonClicked);

	}

    if (playerController)
    {
        playerController->OnUnitSelectedChanged.AddDynamic(this, &UActionButton::RefreshButton);
    }

    
     GS = GetWorld()->GetGameState<ATacticalGameState>();
}


void UActionButton::OnButtonClicked()
{
   
    if (playerController && ActionClass)
    {
        playerController->SetSelectedAction(ActionClass);
    }

}

void UActionButton::RefreshButton(AAUnitActor* UnitSelected)
{
   
    if (ActionClass && UnitSelected) 
    {
        
        UPlayerAction* Action = ActionClass->GetDefaultObject<UPlayerAction>();
        if(Action)
        {
            bool CanExecute = Action->CanExecute(UnitSelected);  
           
            ActionButton->SetIsEnabled(CanExecute);
        }
        if(GS && UnitSelected->UnitDimension != GS->CurrentDimension)
        {
        
            ActionButton->SetIsEnabled(false);
           
        }
        
    }

}
