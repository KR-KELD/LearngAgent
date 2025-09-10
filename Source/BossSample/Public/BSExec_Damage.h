// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"

#include "BSExec_Damage.generated.h"

struct FBSAttrCapture
{
	// Source: UBSCombatSet
	DECLARE_ATTRIBUTE_CAPTUREDEF(AttackPower);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CritChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CritMult);
	// Target: UBSHealthSet
	DECLARE_ATTRIBUTE_CAPTUREDEF(Defense);

	FBSAttrCapture();
};

UCLASS()
class BOSSSAMPLE_API UBSExec_Damage : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()

public:
	UBSExec_Damage();

	virtual void Execute_Implementation(
		const FGameplayEffectCustomExecutionParameters& ExecutionParams,
		FGameplayEffectCustomExecutionOutput& OutExecOutput) const override;

private:
    // 1) 타겟이 전달된 태그(들)를 보유하고 있는지 (ASC의 현재 태그 + Spec 캡처 태그 모두 확인)
    bool TargetHasAnyTags(
        const FGameplayEffectCustomExecutionParameters& P,
        const FGameplayEffectSpec& Spec,
        const FGameplayTagContainer& Tags) const;

    bool TargetHasAllTags(
        const FGameplayEffectCustomExecutionParameters& P,
        const FGameplayEffectSpec& Spec,
        const FGameplayTagContainer& Tags) const;

	bool ComputeDirTargetToSource(
		const FGameplayEffectCustomExecutionParameters& P,
		FVector& OutDirWorld) const;

	bool IsInFrontCone(
		const FGameplayEffectCustomExecutionParameters& P,
		float ConeDegrees,
		bool bHorizontalOnly) const;

	static const FBSAttrCapture& GetCaptures();

private:
	// 튜닝 상수
	static constexpr float KArmor = 100.f; // 방어력 체감 상수(75~150 시작 추천)
	static constexpr float MaxMitigate = 0.90f; // 최대 경감 한도
	static constexpr float MinDamage = 1.f;   // 최소 피해
};
