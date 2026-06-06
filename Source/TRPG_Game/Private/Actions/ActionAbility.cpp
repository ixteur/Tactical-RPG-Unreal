// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/ActionAbility.h"

#include "Player_Controller.h"
#include "Ability/BaseAbility.h"

void UActionAbility::ExecuteAction(int indexHit, AAUnitActor* UnitActor)
{
	if (UnitActor && UnitActor->Ability)
	{
		if(UnitActor->Ability->CanExecute(indexHit, UnitActor))
        {
            UnitActor->canUseAbility = false;
            UnitActor->ActionsCount++;
            PC->callMoveCam(UnitActor->GetActorLocation());
        }
        UnitActor->canUseAbility = false;
        
      
	}

}

void UActionAbility::StartAction(int indexUnit, AAUnitActor* UnitActor)
{
   
    if(UnitActor && UnitActor->Ability)
    {
        UnitSelected = UnitActor;
        UnitActor->Ability->CleanGrid();
        UnitActor->Ability->ShowTile(Grid, UnitActor);
    }
    

}

bool UActionAbility::CanExecute(AAUnitActor* UnitSelect)
{
    
	return UnitSelect->canUseAbility;
}

void UActionAbility::CleanGrid()
{
    if(UnitSelected)
    UnitSelected->Ability->CleanGrid();
}




