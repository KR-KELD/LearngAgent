// Fill out your copyright notice in the Description page of Project Settings.


#include "BSAbility_ComboAttack.h"
#include "BSAbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"
#include "Animation/AnimMontage.h"
#include "BSGameplayTags.h"
#include "BSAbilityDataAsset.h"

UBSAbility_ComboAttack::UBSAbility_ComboAttack()
{
    AbilityIDTag = BSGameplayTags::Ability_Attack;
    SetAssetTags(FGameplayTagContainer(AbilityIDTag));
    StateTag_OnActivate = BSGameplayTags::State_Action_Attack;
    bBlockMovementDuringAbility = true;

    FAbilityTriggerData T;
    T.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
    T.TriggerTag = BSGameplayTags::Event_Input_Attack;
    AbilityTriggers.Add(T);

    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
    NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted; // 로컬 예측
    ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateYes;

    // 기본 섹션 네이밍(원하면 에디터에서 덮어씀)
    if (Sections.Num() == 0)
    {
        Sections = { FName(TEXT("Combo1")), FName(TEXT("Combo2")), FName(TEXT("Combo3")) };
    }
}

void UBSAbility_ComboAttack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    if (Sections.Num() == 0)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true); return;
    }

    ComboIndex = 0;
    bWindowOpen = false;
    bQueuedNext = false;

    StartFirstSection();

	UE_LOG(LogTemp, Log, TEXT("UBSAbility_ComboAttack::ActivateAbility: Combo Attack Activated"));
}

void UBSAbility_ComboAttack::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

    UnbindWindowEvents();
    if (PlayTask)
    {
        PlayTask->EndTask();
    }

    if (InputTask)
    {
        InputTask->EndTask();
    }

    PlayTask = nullptr; 
    InputTask = nullptr;

	UE_LOG(LogTemp, Log, TEXT("UBSAbility_ComboAttack::EndAbility: Combo Attack Ended"));
}

void UBSAbility_ComboAttack::PlayAbilityMontage(const UBSAbilityDataAsset* Data)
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
        Sections[0]
    );

    MontageEventTask->OnCompleted.AddDynamic(this, &UBSGameplayAbility::OnMontageCompleted);
    MontageEventTask->OnInterrupted.AddDynamic(this, &UBSGameplayAbility::OnMontageInterrupted);
    MontageEventTask->OnBlendOut.AddDynamic(this, &UBSGameplayAbility::OnMontageBlendOut);
    MontageEventTask->OnCancelled.AddDynamic(this, &UBSGameplayAbility::OnMontageCancelled);
    MontageEventTask->ReadyForActivation();
}

void UBSAbility_ComboAttack::QueueNextSection()
{
    if (!ASC())
    {
        return;
    }

    if (bTransitionScheduled)
    {
        return;
    }
    if (ComboIndex + 1 >= Sections.Num())
    {
        return;
    }

    ASC()->CurrentMontageSetNextSectionName(Sections[ComboIndex], Sections[ComboIndex + 1]);

    bTransitionScheduled = true;
    ComboIndex++; // 예약 시점에 내부 인덱스 갱신
}

void UBSAbility_ComboAttack::StartFirstSection()
{
    BindWindowEvents();

    // 입력 대기(버퍼링 허용)
    InputTask = UAbilityTask_WaitInputPress::WaitInputPress(this, /*bTestAlreadyPressed=*/true);
    InputTask->OnPress.AddDynamic(this, &UBSAbility_ComboAttack::OnInputPressed);
    InputTask->ReadyForActivation();
}

void UBSAbility_ComboAttack::BindWindowEvents()
{
    OpenTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, BSGameplayTags::Event_Attack_ComboOpen);
    OpenTask->EventReceived.AddDynamic(this, &UBSAbility_ComboAttack::OnComboWindowOpen);
    OpenTask->ReadyForActivation();

    CloseTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, BSGameplayTags::Event_Attack_ComboClose);
    CloseTask->EventReceived.AddDynamic(this, &UBSAbility_ComboAttack::OnComboWindowClose);
    CloseTask->ReadyForActivation();
}

void UBSAbility_ComboAttack::UnbindWindowEvents()
{
    if (OpenTask)
    {
        OpenTask->EndTask();
    }

    if (CloseTask)
    {
        CloseTask->EndTask();
    }

    OpenTask = nullptr; CloseTask = nullptr;
}

void UBSAbility_ComboAttack::OnComboWindowOpen(const FGameplayEventData Payload)
{
    bWindowOpen = true;
    if (bQueuedNext)
    {
        QueueNextSection();
        bQueuedNext = false;
    }
}

void UBSAbility_ComboAttack::OnComboWindowClose(const FGameplayEventData Payload)
{
    bWindowOpen = false;

    // (선택) 막판에도 한번 더 보정 소비해 누락 방지
    if (bQueuedNext && !bTransitionScheduled)
    {
        QueueNextSection();
        bQueuedNext = false;
    }

    // 다음 섹션으로 넘어갔다면, 다음 타에서도 Open/Close를 다시 듣도록 재바인딩
    if (bTransitionScheduled)
    {
        bTransitionScheduled = false; // 다음 타를 위한 리셋
        UnbindWindowEvents();
        BindWindowEvents();
    }
}

void UBSAbility_ComboAttack::OnInputPressed(float TimeWaited)
{
    if (bWindowOpen)
    {
        bQueuedNext = true;
        QueueNextSection();  //
        bQueuedNext = false; // 소비 완료
    }
    else
    {
        bQueuedNext = true;  // 나중에 Open에서 소비
    }
}
