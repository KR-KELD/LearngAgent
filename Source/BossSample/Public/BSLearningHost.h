// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LearningAgentsObservations.h"
#include "LearningAgentsActions.h"
#include "GameplayTagContainer.h"
#include "LearningAgentsCompletions.h"
#include "LearningAgentsPolicy.h"
#include "LearningAgentsCritic.h"
#include "LearningAgentsPPOTrainer.h"
#include "LearningAgentsCommunicator.h"
#include "LearningAgentsTrainer.h"

#include "BSLearningHost.generated.h"

class ULearningAgentsManager;
class UBSCombatInteractor;
class ABSArenaController;
class UAbilitySystemComponent;
class ABSArenaManager;
class UBSLA_TrainingEnvironment;
class LearningAgentsNeuralNetwork;

UCLASS(BlueprintType, Blueprintable)
class BOSSSAMPLE_API ABSLearningHost : public AActor
{
	GENERATED_BODY()
public:
    ABSLearningHost();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	void InitializeHost();

    // === 에이전트 등록/해제 ===
    UFUNCTION(BlueprintCallable, Category = "LA")
    int32 AddAgentForCharacter(class ACharacter* Character);

    UFUNCTION(BlueprintCallable, Category = "LA")
    void RemoveAgent(int32 AgentId);

    UFUNCTION(BlueprintCallable, Category = "LA")
    ELearningAgentsCompletion GatherConsumeCompletion(int32 AgentId);

    UFUNCTION(BlueprintCallable, Category = "LA")
    float GatherConsumeReward(int32 AgentId);

    UFUNCTION(BlueprintCallable, Category = "LA")
    void RequestResetEpisode(int32 AgentId);
  
    UFUNCTION(BlueprintCallable, Category = "LA")
    void RunTrainingTick(float DeltaSeconds);

	void RequestCombatAction(int32 AgentId, int32 ActionIndex);
	void RequestMoveAction(int32 AgentId, float InX, float InY);

public:

    UPROPERTY(EditAnywhere, Category = "LA|Class")
    TSubclassOf<ABSArenaManager> ArenaManagerClass;

    UPROPERTY(EditAnywhere, Category = "LA|Class")
    TSubclassOf<UBSCombatInteractor> InteractorClass;

    UPROPERTY(EditAnywhere, Category = "LA|Class")
    TSubclassOf<UBSLA_TrainingEnvironment> TrainingEnvClass;

    // 데이터 네트워크

    UPROPERTY(EditAnywhere, Category = "LA|Object")
    TObjectPtr<ULearningAgentsNeuralNetwork> DA_Critic;

    UPROPERTY(EditAnywhere, Category = "LA|Object")
    TObjectPtr<ULearningAgentsNeuralNetwork> DA_Decoder;

    UPROPERTY(EditAnywhere, Category = "LA|Object")
    TObjectPtr<ULearningAgentsNeuralNetwork> DA_Encoder;

    UPROPERTY(EditAnywhere, Category = "LA|Object")
    TObjectPtr<ULearningAgentsNeuralNetwork> DA_Policy;

    // 객체

    UPROPERTY(EditAnywhere, Category = "LA|Object")
    ULearningAgentsManager* LAManager;;

    UPROPERTY(BlueprintReadWrite, Category = "LA|Object")
    ULearningAgentsInteractor* Interactor;

    UPROPERTY(BlueprintReadWrite, Category = "LA|Object")
    ABSArenaManager* ArenaManager;

    UPROPERTY(BlueprintReadWrite, Category = "LA|Object")
    ULearningAgentsTrainingEnvironment* TrainingEnv;

    UPROPERTY(BlueprintReadWrite, Category = "LA|Object")
    ULearningAgentsPolicy* Policy;

    UPROPERTY(BlueprintReadWrite, Category = "LA|Object")
    ULearningAgentsCritic* Critic;

    UPROPERTY(BlueprintReadWrite, Category = "LA|Object")
    ULearningAgentsPPOTrainer* Trainer;

    UPROPERTY(EditAnywhere, Category = "LA|Condition")
    bool RunInterface = false;

    // 세팅 구조체
	FLearningAgentsPolicySettings PolicySettings;
	FLearningAgentsCriticSettings CriticSettings;
	FLearningAgentsPPOTrainerSettings TrainerSettings;
	FLearningAgentsPPOTrainingSettings TrainerTrainingSettings;
	FLearningAgentsSharedMemoryCommunicatorSettings CommunicatorSettings;
	FLearningAgentsCommunicator Communicator;

	FLearningAgentsTrainingGameSettings TrainingGameSettings;
	FLearningAgentsTrainerProcessSettings TrainerProcessSettings;

public:
    // 내부 유틸: 단일 에이전트의 관측 구성
    void BuildObservationForAgent(
        FLearningAgentsObservationObjectElement& OutElement,
        ULearningAgentsObservationObject* ObsObject,
        int32 AgentId);

    void SetArenaForId(int32 ArenaId, ABSArenaController* InArena) { ArenaById.FindOrAdd(ArenaId) = InArena; }
    void MapAgentToArena(int32 AgentId, int32 ArenaId) { AgentToArena.FindOrAdd(AgentId) = ArenaId; }

    // 에이전트 등록/해제: 스폰 직후 AddAgent로 AgentId 받으면 여기 등록
    UFUNCTION(BlueprintCallable, Category = "Combat|Agents")
    void RegisterAgent(int32 AgentId, AActor* Actor);

    UFUNCTION(BlueprintCallable, Category = "Combat|Agents")
    void UnregisterAgent(int32 AgentId);

    // 1:1 전투 상대 설정(양방향으로 각각 호출하거나, 바깥에서 두 번 호출)
    UFUNCTION(BlueprintCallable, Category = "Combat|Agents")
    void SetOpponent(int32 AgentId, int32 OpponentAgentId);

    UFUNCTION(BlueprintCallable)
    void PairOpponents(int32 A, int32 B);

    void GetMaskedSkillIndices(TArray<int32>& OutIndices, int32 AgentId);

private:
	float GetArenaRadius(int32 AgentId) const;
	float GetAgentMaxHealth(int32 AgentId) const;

    // 값이 없을 때를 고려한 안전 기본 구현(프로젝트 API로 교체 권장)
    float TryGetNormalizedHealth(const AActor* Actor) const;     // 0~1
    float TryGetNormalizedEnemyHealth(int32 AgentId) const;      // 0~1
    bool TryGetIsBlocking(const AActor* Actor) const;           // bool
    bool TryGetIsDodging(const AActor* Actor) const;            // bool
    bool TryGetIsAlive(const AActor* Actor) const;

    bool IsAgentInsideArena(int32 AgentId, const AActor* Self) const;

    // 헬퍼들
    UAbilitySystemComponent* TryGetASC(const AActor* Actor) const;

    float TryGetStamina(const AActor* Actor) const; // 현재/최대

    // AbilityTag/CooldownTag를 넘겨서 쿨다운 정규화 (남은/총)
    float TryGetCooldown(const AActor* Actor, const FGameplayTag& AbilityTag) const;

    // 스태미너 코스트/쿨다운 둘 다 확인해서 사용 가능 여부
    bool  TryGetCanAbility(const AActor* Actor, const FGameplayTag& AbilityTag) const;

    // 상대와의 거리/방향 계산(거리: 0~1 정규화, 방향: 월드→자기 기준)
    void ComputeEnemyDistanceAndDirection(
        int32 AgentId,
        float& OutDistanceNorm,      // 0~1
        FVector& OutDirWorld,        // 월드 방향
        FTransform& OutRelativeXf) const; // 상대를 자기 기준으로 인코딩할 Transform

public:

    // ===== 에이전트 매핑 =====
    UPROPERTY()
    TMap<int32, TWeakObjectPtr<AActor>> AgentIdToActor;

    UPROPERTY()
    TMap<int32, int32> OpponentOf;

    TMap<int32, int32> AgentToArena; // AgentId -> ArenaId
    TMap<int32, TWeakObjectPtr<ABSArenaController>> ArenaById;

};
