// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "BSMMC_Cooldown.generated.h"

/**
 * 
 */
UCLASS()
class BOSSSAMPLE_API UBSMMC_Cooldown : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
public:
	UBSMMC_Cooldown();

	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
	
};
