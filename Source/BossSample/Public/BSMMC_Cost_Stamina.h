// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "BSMMC_Cost_Stamina.generated.h"

/**
 * 
 */
UCLASS()
class BOSSSAMPLE_API UBSMMC_Cost_Stamina : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()
	
public:
	UBSMMC_Cost_Stamina();

	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

};
