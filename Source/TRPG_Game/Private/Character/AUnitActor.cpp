// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/AUnitActor.h"
#include "Kismet/GameplayStatics.h"
#include "Components/WidgetComponent.h"
#include "Ability/BaseAbility.h"
#include "TacticalGameState.h"
#include "Grid/Grid.h"
#include "FightManager.h"
#include "FightInterface.h"

AAUnitActor::AAUnitActor()
{
 	
	PrimaryActorTick.bCanEverTick = true;

	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootScene;

	
	UnitMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("UnitMesh"));
	UnitMesh->SetupAttachment(RootComponent);

	
	

}


void AAUnitActor::BeginPlay()
{
	Super::BeginPlay();
	
	Grid = Cast<AGrid>(UGameplayStatics::GetActorOfClass(GetWorld(), AGrid::StaticClass()));
	CurrentHealth = Health;
	if (AbilityClass)
	{
		Ability = NewObject<UBaseAbility>(this, AbilityClass);
		
	}
	 GS = GetWorld()->GetGameState<ATacticalGameState>();
}


void AAUnitActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


void AAUnitActor::ApplyDamage(int DamageAmount)
{
	CurrentHealth -= DamageAmount;
	SetHealthBar(CurrentHealth);

	if (CurrentHealth <= 0)
	{
		OnDeath.Broadcast(this);
		Death();
	
	}

}


void AAUnitActor::Death()
{
	//Animation de mort
	CurrentUnitState = EAnimeState::Death;
	
	//retirer unit case 
	Grid->RemoveUnitFromTile(CurrentUnitIndex);
	
	//detruire a la fin animation peut etre dans blueprint
	this->SetLifeSpan(2.0f);
}



void AAUnitActor::MoveUnit(TArray<int32> Path)
{
	
    if (Path.Num() > 0)
    {
		int32 TargetIndex = Path.Last();
		Path.RemoveAt(Path.Num() - 1);

		FTileData* Tile = Grid->GridData.Find(TargetIndex);

        if (Tile)
        {
			FVector startPosition = GetActorLocation();
			FVector endPosition = Tile->Transform.GetLocation();
			endPosition = Grid->GetActorTransform().TransformPosition(endPosition);
			
			StartMovement(startPosition, endPosition,Path);
			isActing = true;
			ActionsCount++;
        }
		
    }
	else
	{
		isActing = false;
		OnMoveFinished.Broadcast();

	}
	

}


void AAUnitActor::Attack(AAUnitActor* unitAttacked)
{
	CurrentUnitState = EAnimeState::Attack;
	UnitAttacked = unitAttacked;
	ActionsCount++;
}


void AAUnitActor::EndAttack()
{
	CurrentUnitState = EAnimeState::Idle;

	if (UnitAttacked)
	{
		UnitAttacked->ApplyDamage(Damage);
		if(UnitAttacked)
		{
			if (team == 1 && (UnitAttacked->CurrentHealth <= 0))
			{
				LevelUp();
				UE_LOG(LogTemp, Warning, TEXT("Level up"));
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("ECHOUEE"));
		
		}
	}

	OnAttackFinished.Broadcast();

	if (CurrentHealth > 0)
	{
		UnitPlayed();
	}
}


void AAUnitActor::StartAbility()
{
}


void AAUnitActor::UnitPlayed()
{
	
	//call interface
	if (AFightManager::Instance && this->team == 1)
	{
		AFightManager::Instance->SwitchTeam(false);
	}
}



void AAUnitActor::ResetSkills()
{
	canAttack = true;
	canMove = true;
	canUseAbility = true;
	canSwitch = true;
	
}


void AAUnitActor::ActivateEffect()
{
	bool stuck = (DimensionLockDuration > 0);
	ActivateNiagara(marked, stuck);

}

void AAUnitActor::LevelUp()
{
	XP += 100;
	int Limit = (Level * 100);

	if (XP >= Limit)
	{
		Level++;
		XP = 0;
		Damage += 10;
		Health += 20;
		CurrentHealth = Health;
	
		SetHealthBar(CurrentHealth);
		LevelUpFeedback();

	}
	
}



void AAUnitActor::SwitchDimension()
{
	if (UnitDimension == EDimension::Dimension_A)
	{
		UnitDimension = EDimension::Dimension_B;

	}
	else
	{
		UnitDimension = EDimension::Dimension_A;
	}

	if (InTutorial == false)
	{
		canSwitch = false;
	}
	

	if (GS)
	{
		if(team == 1)
		GS->SwitchDimension();

		IDimensionInterface::Execute_OnRefreshDimension(this, GS->CurrentDimension);
	}

	
}



void AAUnitActor::OnRefreshDimension_Implementation(EDimension NewWorldDim)
{

	if (UnitDimension != NewWorldDim)
	{
		UnitMesh->SetMaterial(0, GhostMaterial);
		
	}
	else
	{
		UnitMesh->SetMaterial(0, NormalMaterial);
		
	}

}
