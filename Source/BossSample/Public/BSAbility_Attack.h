// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BSGameplayAbility.h"
#include "BSAbility_Attack.generated.h"


class UAbilityTask_WaitGameplayEvent;

UCLASS()
class BOSSSAMPLE_API UBSAbility_Attack : public UBSGameplayAbility
{
	GENERATED_BODY()
public:
	UBSAbility_Attack();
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

public:
};
