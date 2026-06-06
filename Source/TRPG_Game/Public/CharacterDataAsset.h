

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"

#include "CharacterDataAsset.generated.h"


UENUM(BlueprintType)
enum class EUnitTypes : uint8
{
	None        UMETA(DisplayName = "None"),
	Barbare		 UMETA(DisplayName = "Barbare"),
	Knight     UMETA(DisplayName = "Knight"),
	Skeleton UMETA(DisplayName = "Skeleton"),
	Mage      UMETA(DisplayName = "Mage")

};



class UBaseAbility;

UCLASS(BlueprintType)
class TRPG_GAME_API UCharacterDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	int32 Health;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Damage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USkeletalMesh* UnitMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EUnitTypes UnitType;


	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int UnitTeam;



	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int DistanceDeplacement;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int MaxAttackRange;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int MinAttackRange;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool DiagonalsAttack;


	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UBaseAbility> Ability;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Description;



};
