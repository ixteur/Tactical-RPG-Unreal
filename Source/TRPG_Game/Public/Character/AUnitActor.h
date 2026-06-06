// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DimensionInterface.h"
#include "GameFramework/Actor.h"
#include "AUnitActor.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnUnitDeath, AAUnitActor*);
DECLARE_MULTICAST_DELEGATE(FOnMoveFinished);
DECLARE_MULTICAST_DELEGATE(FOnAttackFinished);

UENUM(BlueprintType)
enum class EAnimeState : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Move UMETA(DisplayName = "Move"),
	Death UMETA(DisplayName = "Death"),
	Attack UMETA(DisplayName = "Attack"),
	None UMETA(DisplayName = "None")

};




UCLASS()
class TRPG_GAME_API AAUnitActor : public AActor, public IDimensionInterface
{
	GENERATED_BODY()
	
public:	
	
	AAUnitActor();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // Components 
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class USceneComponent* RootScene;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USkeletalMeshComponent* UnitMesh;



    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Unit Stats")
    FString DescriptionUnit;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Unit Stats")
    FString UnitType;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Unit Stats")
    int Health;

    UPROPERTY()
    int CurrentUnitIndex;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Unit Stats")
    int Level = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool InTutorial;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Combat")
    int Damage;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int MaxAttackRange;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int MinAttackRange;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    bool DiagonalsAttack;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    TSubclassOf<class UBaseAbility> AbilityClass;

    UPROPERTY()
    class UBaseAbility* Ability;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement")
    int DeplacementUnit;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
    EAnimeState CurrentUnitState;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State")
    EDimension UnitDimension;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Team")
    int team;

    // Materials 
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Material")
    UMaterialInterface* GhostMaterial;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Material")
    UMaterialInterface* NormalMaterial;

    // Delegates / Events
    FOnUnitDeath OnDeath;
    FOnMoveFinished OnMoveFinished;
    FOnAttackFinished OnAttackFinished;

   
    void Attack(AAUnitActor* unitAttacked);
    void ApplyDamage(int DamageAmount);
    void StartAbility();
    void ResetSkills();
    void LevelUp();

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void EndAttack();

    UFUNCTION(BlueprintImplementableEvent, Category = "Combat")
    void SetHealthBar(int currentHealth);

    UFUNCTION(BlueprintImplementableEvent, Category = "Level")
    void LevelUpFeedback();

    UFUNCTION(BlueprintCallable, Category = "Movement")
    void MoveUnit(TArray<int32> Path);

    UFUNCTION(BlueprintImplementableEvent, Category = "Movement")
    void StartMovement(FVector StartPos, FVector EndPos, const TArray<int32>& Path);

    
    void UnitPlayed();
    void SwitchDimension();
    void ActivateEffect();

    UFUNCTION(BlueprintImplementableEvent, Category = "Visuals")
    void ActivateNiagara(bool marke, bool stuck);

    virtual void OnRefreshDimension_Implementation(EDimension NewWorldDim) override;

   
    bool canAttack = true;
    bool canMove = true;
    bool isActing = false;
    bool canUseAbility = true;
    bool canSwitch = true;
    bool marked = false;

    
    int ActionsCount = 0;
    int DimensionLockDuration = 0;

    UPROPERTY()
    class ATacticalGameState* GS;

    UPROPERTY()
    AAUnitActor* UnitAttacked;

	int CurrentHealth = 0;
	
private:
 
    class AGrid* Grid;

    
    int XP = 0;

   
    void Death();
   

};
