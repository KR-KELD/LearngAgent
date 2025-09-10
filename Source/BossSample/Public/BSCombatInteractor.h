// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LearningAgentsInteractor.h"

#include "BSCombatInteractor.generated.h"

class ULearningAgentsObservationSchema;
class ULearningAgentsActionSchema;
class ULearningAgentsObservationObject;
class ULearningAgentsActionObject;
class ABSLearningHost;

/**
 * 전투용 인터랙터(Interactor).
 * - 관측 스키마/런타임 관측 생성
 * - 액션 스키마/런타임 액션 해석
 * - 싸움 상대 매핑 및 경기장 정보 보관
 *
 * 주의:
 *  - LearningAgents 5.5+ 기준으로 Gather/Perform의 오버라이드 이름이 단수형인 경우가 있다.
 *  - 프로젝트 엔진 버전에 맞춰 이 클래스 오버라이드 시그니처가 실제 플러그인과 일치하는지 확인할 것.
 */

UCLASS()
class BOSSSAMPLE_API UBSCombatInteractor : public ULearningAgentsInteractor
{
	GENERATED_BODY()
public:

	// ===== 관측 태그(스키마/런타임에서 동일 태그 사용) =====
	static const FName TAG_ObsRoot;        // 루트 Struct
	static const FName TAG_SelfHealth;     // 실수(스케일 HealthScale)
	static const FName TAG_EnemyHealth;    // 실수(스케일 HealthScale)
	static const FName TAG_DistanceToEnemy;// 실수(스케일 DistanceScale)
	static const FName TAG_DirToEnemy;     // Direction(상대 방향, 자기 기준)
	static const FName TAG_IsBlocking;     // 0/1
	static const FName TAG_IsDodging;      // 0/1
	static const FName TAG_IsAlive;        // 0/1
	static const FName TAG_IsInArena;		// 0/1: 경기장 내부 여부
	static const FName TAG_Stamina;     // [0..1]
	static const FName TAG_CD_Dodge;    // [0..1] 남은/총
	static const FName TAG_CD_Block;    // [0..1]
	static const FName TAG_CD_Attack;    // [0..1]
	static const FName TAG_CanDodge;    // 0/1
	static const FName TAG_CanBlock;    // 0/1
	static const FName TAG_CanAttack;   // 0/1

	// ===== 액션 태그 =====
	static const FName TAG_ActionRoot;    // 루트 Struct
	static const FName TAG_Move;
	static const FName TAG_CombatAction;   // 배타적 이산 하나로 묶음(여러 선택지 중 1개)

protected:

	// ===== 스키마 정의(UE5.6 시그니처에 정확히 일치) =====
	virtual void SpecifyAgentObservation_Implementation(
		FLearningAgentsObservationSchemaElement& OutObservationSchemaElement,
		ULearningAgentsObservationSchema* InObservationSchema) override;

	virtual void SpecifyAgentAction_Implementation(
		FLearningAgentsActionSchemaElement& OutActionSchemaElement,
		ULearningAgentsActionSchema* InActionSchema) override;

	// ===== 관측 수집(단일/배치) =====
	virtual void GatherAgentObservation_Implementation(
		FLearningAgentsObservationObjectElement& OutObservationObjectElement,
		ULearningAgentsObservationObject* InObservationObject,
		const int32 AgentId) override;

	virtual void GatherAgentObservations_Implementation(
		TArray<FLearningAgentsObservationObjectElement>& OutObservationObjectElements,
		ULearningAgentsObservationObject* InObservationObject,
		const TArray<int32>& AgentIds) override;

	// ===== 액션 적용(단일/배치) =====
	virtual void PerformAgentAction_Implementation(
		const ULearningAgentsActionObject* InActionObject,
		const FLearningAgentsActionObjectElement& InActionObjectElement,
		const int32 AgentId) override;

	virtual void PerformAgentActions_Implementation(
		const ULearningAgentsActionObject* InActionObject,
		const TArray<FLearningAgentsActionObjectElement>& InActionObjectElements,
		const TArray<int32>& AgentIds) override;



	virtual void MakeAgentActionModifier_Implementation(
		FLearningAgentsActionModifierElement& OutActionModifierElement,
		ULearningAgentsActionModifier* InActionModifier,
		const ULearningAgentsObservationObject* InObservationObject,
		const FLearningAgentsObservationObjectElement& InObservationObjectElement,
		const int32 AgentId) override;

	virtual void MakeAgentActionModifiers_Implementation(
		TArray<FLearningAgentsActionModifierElement>& OutActionModifierElements,
		ULearningAgentsActionModifier* InActionModifier,
		const ULearningAgentsObservationObject* InObservationObject,
		const TArray<FLearningAgentsObservationObjectElement>& InObservationObjectElements,
		const TArray<int32>& AgentIds) override;

public:

	UPROPERTY()
	TWeakObjectPtr<ABSLearningHost> LearningHost = nullptr;

	void SetLearningHost(ABSLearningHost* InHost) { LearningHost = InHost; }
};
