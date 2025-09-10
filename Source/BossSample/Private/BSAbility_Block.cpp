// Fill out your copyright notice in the Description page of Project Settings.


#include "BSAbility_Block.h"

#include "BSAbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "BSCharacterBase.h"
#include "BSAbilityDataAsset.h"
#include "Animation/AnimMontage.h"
#include "BSGameplayTags.h"

UBSAbility_Block::UBSAbility_Block()
{
	AbilityIDTag = BSGameplayTags::Ability_Block;
	SetAssetTags(FGameplayTagContainer(AbilityIDTag));
	StateTag_OnActivate = BSGameplayTags::State_Action_Block;
	bBlockMovementDuringAbility = true;

	ActivationBlockedTags.AddTag(BSGameplayTags::State_Action_Dodge);
	ActivationBlockedTags.AddTag(BSGameplayTags::State_Action_Attack);

	FAbilityTriggerData T;
	T.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	T.TriggerTag = BSGameplayTags::Event_Input_Block;
	AbilityTriggers.Add(T);
}

void UBSAbility_Block::OnAbilityActivated(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::OnAbilityActivated(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	ABSCharacterBase* Character = GetBSCharacter();
	if (Character)
	{
		Character->NotifyOnBlock(Character);
	}
}

void UBSAbility_Block::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
