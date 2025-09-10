// Fill out your copyright notice in the Description page of Project Settings.


#include "BSGameplayAbility.h"
#include "BSCharacterBase.h"
#include "GameFramework/Controller.h"
#include "Animation/AnimInstance.h"
#include "BSAbilityDataAsset.h"
#include "Animation/AnimMontage.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

UBSGameplayAbility::UBSGameplayAbility()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
    bReplicateInputDirectly = true;

    StateGroupTag = BSGameplayTags::State_Action;
    StateTag_OnActivate = FGameplayTag(); // 파생에서 지정
    StateTag_OnEnd = BSGameplayTags::State_Action_Idle; // 기본 Idle 복귀
}

// ─────────────────────────────────────────────
// Activate / End
// ─────────────────────────────────────────────
void UBSGameplayAbility::ActivateAbility(
    const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo,
    const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    const UBSAbilityDataAsset* Data = ResolveAbilityDataChecked();
    if (!Data)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
	}

    if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    ApplyState_OnActivate();

    PlayAbilityMontage(Data);

    OnAbilityActivated(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UBSGameplayAbility::EndAbility(
    const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo,
    bool bReplicateEndAbility, bool bWasCancelled)
{
    CleanupTasks();
    ApplyState_OnEnd();

    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

// ─────────────────────────────────────────────
// AbilityData 조회 (캐시 사용)
// ─────────────────────────────────────────────
UBSAbilityDataAsset* UBSGameplayAbility::ResolveAbilityDataChecked() const
{
    // 1) 캐시 우선
    if (CachedAbilityData.IsValid())
    {
        return CachedAbilityData.Get();
    }

    // 2) AbilityIDTag 필수
    if (!AbilityIDTag.IsValid())
    {
        UE_LOG(LogTemp, Warning, TEXT("ResolveAbilityDataChecked: AbilityIDTag invalid (%s)"), *GetName());
        return nullptr;
    }

    const FGameplayAbilityActorInfo* AbilityInfo = GetCurrentActorInfo();
    if (!AbilityInfo)
    {
        UE_LOG(LogTemp, Warning, TEXT("ResolveAbilityDataChecked: ActorInfo null (%s)"), *GetName());
        return nullptr;
    }

    if (!AbilityInfo->AvatarActor.IsValid())
    {
        return nullptr;
    }

    IBSAbilityDataInterface* AbilityDataInterface = Cast<IBSAbilityDataInterface>(AbilityInfo->AvatarActor.Get());
    if (!AbilityDataInterface)
    {
        UE_LOG(LogTemp, Warning, TEXT("ResolveAbilityDataChecked: No IBSAbilityDataInterface on Avatar/Owner (%s)"), *GetName());
        return nullptr;
    }

    UBSAbilityDataAsset* Data = AbilityDataInterface->GetAbilityData(AbilityIDTag);
    if (!IsValid(Data))
    {
        UE_LOG(LogTemp, Warning, TEXT("ResolveAbilityDataChecked: Data not found for %s (%s)"), *AbilityIDTag.ToString(), *GetName());
        return nullptr;
    }

    // 3) 캐시에 저장 (mutable 덕에 const에서도 갱신 가능)
    CachedAbilityData = Data;
    return Data;
}

void UBSGameplayAbility::ApplyState_OnActivate()
{
    if (!StateGroupTag.IsValid())
    {
        return;
    }

    if (UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponentFromActorInfo()))
    {
        ASC->SetExclusiveState(StateGroupTag, StateTag_OnActivate);

        if (bBlockMovementDuringAbility)
        {
            ASC->AddLooseGameplayTag(BSGameplayTags::Status_MovementBlocked);
        }
    }
}

void UBSGameplayAbility::ApplyState_OnEnd()
{
    if (!StateGroupTag.IsValid())
    {
        return;
    }

    if (UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponentFromActorInfo()))
    {
        ASC->SetExclusiveState(StateGroupTag, StateTag_OnEnd);

        if (bBlockMovementDuringAbility)
        {
            ASC->RemoveLooseGameplayTag(BSGameplayTags::Status_MovementBlocked);
        }
    }
}

// ─────────────────────────────────────────────
// 이벤트/콜백/정리
// ─────────────────────────────────────────────
void UBSGameplayAbility::BindGameplayEvent(const FGameplayTag& InGameplayTag)
{
    if (!InGameplayTag.IsValid())
    {
        return;
    }

    if (GameplayEventTask)
    {
        GameplayEventTask->EndTask();
        GameplayEventTask = nullptr;
    }

    GameplayEventTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, InGameplayTag, nullptr, false, false);
    GameplayEventTask->EventReceived.AddDynamic(this, &UBSGameplayAbility::OnReceivedEvent);
    GameplayEventTask->ReadyForActivation();
}

void UBSGameplayAbility::CleanupTasks()
{
    if (MontageEventTask)
    {
        MontageEventTask->EndTask();
        MontageEventTask = nullptr;
    }

    if (GameplayEventTask)
    {
        GameplayEventTask->EndTask();
        GameplayEventTask = nullptr;
    }
}

ABSCharacterBase* UBSGameplayAbility::GetBSCharacter()
{
    return GetAnyActorAs<ABSCharacterBase>();
}

// ─────────────────────────────────────────────
// 몽타주 실행 함수화
// ─────────────────────────────────────────────
void UBSGameplayAbility::PlayAbilityMontage(const UBSAbilityDataAsset* Data)
{
    if (!Data || !Data->Montage)
    {
        return;
    }

    MontageEventTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
        this,
        NAME_None,
        Data->Montage,
        1.0f,
        NAME_None,
        false // StopWhenAbilityEnds
    );

    MontageEventTask->OnCompleted.AddDynamic(this, &UBSGameplayAbility::OnMontageCompleted);
    MontageEventTask->OnInterrupted.AddDynamic(this, &UBSGameplayAbility::OnMontageInterrupted);
    MontageEventTask->OnBlendOut.AddDynamic(this, &UBSGameplayAbility::OnMontageBlendOut);
    MontageEventTask->OnCancelled.AddDynamic(this, &UBSGameplayAbility::OnMontageCancelled);
    MontageEventTask->ReadyForActivation();

}

void UBSGameplayAbility::OnMontageCompleted()
{
    EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, false);
}
void UBSGameplayAbility::OnMontageInterrupted()
{
    EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, true);
}
void UBSGameplayAbility::OnMontageBlendOut()
{
    EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, false);
}
void UBSGameplayAbility::OnMontageCancelled()
{
    EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, true);
}