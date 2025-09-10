// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "BSAbilitySystemComponent.generated.h"

/**
 * 
 */
UCLASS()
class BOSSSAMPLE_API UBSAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
public:

	void SetExclusiveState(const FGameplayTag& StateGroupTag, const FGameplayTag& NewStateTag, bool bBroadcast = false);;

};
