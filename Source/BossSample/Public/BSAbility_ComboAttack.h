// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BSGameplayAbility.h"

#include "BSAbility_ComboAttack.generated.h"

class UAnimMontage;
class UAbilityTask_PlayMontageAndWait;
class UAbilityTask_WaitGameplayEvent;
class UAbilityTask_WaitInputPress;

UCLASS()
class BOSSSAMPLE_API UBSAbility_ComboAttack : public UBSGameplayAbility
{
	GENERATED_BODY()
public:
    UBSAbility_ComboAttack();

    virtual void ActivateAbility(
        const FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo,
        const FGameplayEventData* TriggerEventData) override;

    virtual void EndAbility(
        const FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo,
        bool bReplicateEndAbility, bool bWasCancelled) override;

	virtual void PlayAbilityMontage(const UBSAbilityDataAsset* Data) override;

protected:

    // 섹션 순서(몬타주에 맞춰서 입력): "Attack_1","Attack_2","Attack_3"…
    UPROPERTY(EditDefaultsOnly, Category = "Combo")
    TArray<FName> Sections;

    // 콤보 리셋 시간(선택): 입력 없으면 이 시간 지나면 끊기도록 할 때 사용 가능
    UPROPERTY(EditDefaultsOnly, Category = "Combo")
    float ComboResetTime = 0.6f;

private:
    // 러ntime
    UPROPERTY()
    UAbilityTask_PlayMontageAndWait* PlayTask = nullptr;
    UPROPERTY()
    UAbilityTask_WaitGameplayEvent* OpenTask = nullptr;
    UPROPERTY()
    UAbilityTask_WaitGameplayEvent* CloseTask = nullptr;
    UPROPERTY()
    UAbilityTask_WaitInputPress* InputTask = nullptr;

    int32 ComboIndex = 0;     // 현재 섹션 인덱스
    bool bWindowOpen = false; // 입력 윈도우 열림 여부
    bool bQueuedNext = false; // 윈도우 밖에서 누른 입력 버퍼

    bool bTransitionScheduled = false;

    void QueueNextSection();

    FORCEINLINE class UAbilitySystemComponent* ASC() const
    {
        return GetAbilitySystemComponentFromActorInfo();
    }

    void StartFirstSection();
    void BindWindowEvents();
    void UnbindWindowEvents();

    // 콤보 윈도우 오픈/클로즈
    UFUNCTION()
    void OnComboWindowOpen(const FGameplayEventData Payload);
    UFUNCTION()
    void OnComboWindowClose(const FGameplayEventData Payload);

    // 입력 수신
    UFUNCTION()
    void OnInputPressed(float TimeWaited);
};
