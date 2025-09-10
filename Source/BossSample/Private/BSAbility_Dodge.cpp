// Fill out your copyright notice in the Description page of Project Settings.


#include "BSAbility_Dodge.h"

#include "BSAbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "BSPlayerCharacter.h"
#include "BSAbilityDataAsset.h"
#include "Animation/AnimMontage.h"
#include "BSCombatSet.h"
#include "BSGameplayTags.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_ApplyRootMotionMoveToForce.h"

UBSAbility_Dodge::UBSAbility_Dodge()
{
	AbilityIDTag = BSGameplayTags::Ability_Dodge;
	SetAssetTags(FGameplayTagContainer(AbilityIDTag));
	StateTag_OnActivate = BSGameplayTags::State_Action_Dodge;
	bBlockMovementDuringAbility = true;

	ActivationOwnedTags.AddTag(BSGameplayTags::Status_Invincible);
	ActivationBlockedTags.AddTag(BSGameplayTags::State_Action_Block);
	ActivationBlockedTags.AddTag(BSGameplayTags::State_Action_Attack);

	FAbilityTriggerData T;
	T.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	T.TriggerTag = BSGameplayTags::Event_Input_Dodge;
	AbilityTriggers.Add(T);
}

void UBSAbility_Dodge::OnAbilityActivated(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::OnAbilityActivated(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ABSCharacterBase* Character = GetBSCharacter();
	if (!Character)
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
		return;
	}

	FVector DodgeDirection = Character->GetActorForwardVector(); // 예: 입력 벡터나 바라보는 방향
	float DodgeDistance = 400.f;
	float Duration = 0.4f;

	FVector StartLocation = Character->GetActorLocation();
	FVector TargetLocation = StartLocation + DodgeDirection * DodgeDistance;

	UAbilityTask_ApplyRootMotionMoveToForce* MoveTask =
		UAbilityTask_ApplyRootMotionMoveToForce::ApplyRootMotionMoveToForce(
			this,
			FName("DodgeRM"),
			TargetLocation,
			Duration,
			false,
			EMovementMode::MOVE_Custom,
			true,
			nullptr,
			ERootMotionFinishVelocityMode::SetVelocity,
			FVector::ZeroVector,
			0.0f
		);

	if (MoveTask)
	{
		MoveTask->OnTimedOut.AddDynamic(this, &UBSAbility_Dodge::OnDodgeFinished);
		MoveTask->OnTimedOutAndDestinationReached.AddDynamic(this, &UBSAbility_Dodge::OnDodgeFinished);
		MoveTask->ReadyForActivation();
	}

	Character->NotifyOnDodge(Character);
}

void UBSAbility_Dodge::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UBSAbility_Dodge::OnDodgeFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}