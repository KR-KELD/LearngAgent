// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "BSAbilityDataInterface.h"
#include "Abilities/GameplayAbilityTypes.h"

#include "BSGameplayAbility.generated.h"

class ABSCharacterBase;
class UAnimMontage;
class UAbilityTask_PlayMontageAndWait;
class UAbilityTask_WaitGameplayEvent;

/**
 * 베이스 GameplayAbility 클래스
 * - 확장성: 주요 함수 virtual 선언
 * - 이벤트 핸들러 분리 및 오버라이드 가능
 */
UCLASS()
class BOSSSAMPLE_API UBSGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
    UBSGameplayAbility();

    virtual void ActivateAbility(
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

    // 훅
    virtual void OnAbilityActivated(
        const FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo,
        const FGameplayEventData* TriggerEventData) {}

public:
    // AbilityData 조회 (캐시 포함)
    UBSAbilityDataAsset* ResolveAbilityDataChecked() const;
    const FGameplayTag& GetAbilityID() const { return AbilityIDTag; }
protected:

    // 유틸
    void ApplyState_OnActivate();
    void ApplyState_OnEnd();
    void BindGameplayEvent(const FGameplayTag& InGameplayTag);
    void CleanupTasks();
    ABSCharacterBase* GetBSCharacter();

    // 몽타주 실행을 함수화(파생에서 오버라이드 가능)
    virtual void PlayAbilityMontage(const UBSAbilityDataAsset* Data);
public:
    UFUNCTION()
    virtual void OnReceivedEvent(FGameplayEventData Payload) {}

    // 몽타주 콜백
    UFUNCTION()
    virtual void OnMontageCompleted();
    UFUNCTION()
    virtual void OnMontageInterrupted();
    UFUNCTION()
    virtual void OnMontageBlendOut();
    UFUNCTION()
    virtual void OnMontageCancelled();

protected:
    // ── 상태 그룹/태그
    UPROPERTY(EditDefaultsOnly, Category = "State")
    FGameplayTag StateGroupTag;

    UPROPERTY(EditDefaultsOnly, Category = "State")
    FGameplayTag StateTag_OnActivate;

    UPROPERTY(EditDefaultsOnly, Category = "State")
    FGameplayTag StateTag_OnEnd;

    // Ability 식별
    UPROPERTY(EditDefaultsOnly, Category = "Ability")
    FGameplayTag AbilityIDTag;

    UPROPERTY(EditDefaultsOnly, Category = "State")
    bool bBlockMovementDuringAbility = false;

    // 캐시: const 함수에서도 갱신할 수 있게 mutable
    mutable TWeakObjectPtr<UBSAbilityDataAsset> CachedAbilityData;

    // 태스크
    UPROPERTY()
    UAbilityTask_PlayMontageAndWait* MontageEventTask = nullptr;
    UPROPERTY()
    UAbilityTask_WaitGameplayEvent* GameplayEventTask = nullptr;

public:

    template<typename T>
    T* GetAvatarAs() const
    {
        const FGameplayAbilityActorInfo* AI = GetCurrentActorInfo();
        return AI ? Cast<T>(AI->AvatarActor.Get()) : nullptr;
    }

    template<typename T>
    T* GetOwnerAs() const
    {
        const FGameplayAbilityActorInfo* AI = GetCurrentActorInfo();
        return AI ? Cast<T>(AI->OwnerActor.Get()) : nullptr;
    }

    template<typename T>
    T* GetSourceAs() const
    {
        const UObject* Src = GetCurrentSourceObject();
        return Cast<T>(const_cast<UObject*>(Src));
    }

    // Avatar → Owner → Source 순으로 탐색
    template<typename T>
    T* GetAnyActorAs() const
    {
        if (T* A = GetAvatarAs<T>()) return A;
        if (T* O = GetOwnerAs<T>())  return O;
        if (const UObject* Src = GetCurrentSourceObject())
        {
            if (const AActor* SrcActor = Cast<AActor>(Src))
            {
                return Cast<T>(const_cast<AActor*>(SrcActor));
            }
        }
        return nullptr;
    }
};
