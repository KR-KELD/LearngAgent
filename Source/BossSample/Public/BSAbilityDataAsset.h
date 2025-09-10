// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GameplayAbilitySpec.h"
#include "GameplayEffect.h"

#include "BSAbilityDataAsset.generated.h"


UCLASS(BlueprintType)
class BOSSSAMPLE_API UBSAbilityDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag AbilityTag;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayAbility> AbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UAnimMontage* Montage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> GameplayEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float StaminaCost = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float CooldownTime = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float Damage = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float APScale = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float BonusFlat = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float FinalMult = 1.f;
};
