// Fill out your copyright notice in the Description page of Project Settings.


#include "BSAbility_Attack.h"

#include "BSAbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "BSCharacterBase.h"
#include "BSAbilityDataAsset.h"
#include "Animation/AnimMontage.h"
#include "BSCombatSet.h"
#include "BSGameplayTags.h"
#include "AbilitySystemBlueprintLibrary.h"

UBSAbility_Attack::UBSAbility_Attack()
{
	AbilityIDTag = BSGameplayTags::Ability_Attack;
	SetAssetTags(FGameplayTagContainer(AbilityIDTag));
	StateTag_OnActivate = BSGameplayTags::State_Action_Attack;
	bBlockMovementDuringAbility = true;

	ActivationBlockedTags.AddTag(BSGameplayTags::State_Action_Dodge);
	ActivationBlockedTags.AddTag(BSGameplayTags::State_Action_Block);

	FAbilityTriggerData T;
	T.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	T.TriggerTag = BSGameplayTags::Event_Input_Attack;
	AbilityTriggers.Add(T);
}

void UBSAbility_Attack::OnAbilityActivated(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::OnAbilityActivated(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ABSCharacterBase* Character = GetBSCharacter();
	if (Character)
	{
		Character->NotifyOnAttack(Character);
	}
}

void UBSAbility_Attack::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
