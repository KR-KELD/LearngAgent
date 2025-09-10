// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BSGameplayAbility.h"
#include "BSAbility_Dodge.generated.h"

/**
 * 
 */
UCLASS()
class BOSSSAMPLE_API UBSAbility_Dodge : public UBSGameplayAbility
{
	GENERATED_BODY()
public:
	UBSAbility_Dodge();

protected:

	virtual void OnAbilityActivated(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

private:
	UFUNCTION()
	void OnDodgeFinished();
};
