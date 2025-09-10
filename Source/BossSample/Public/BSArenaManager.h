// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LearningAgentsCompletions.h"

#include "ProfilingDebugging/CSVProfiler.h"

#include "BSArenaManager.generated.h"

class ABSArenaController;
class ABSAICharacter;
class ABSCharacterBase;
class UBSCombatInteractor;
class ABSLearningHost;
CSV_DECLARE_CATEGORY_EXTERN(RLMetrics);

USTRUCT()
struct FAgentCombatMetrics
{
    GENERATED_BODY()


    int32 Episodes = 0;
    int32 EpisodesEarly = 0;   // 제한시간 전에 끝난(= Termination)
    int32 EpisodesTimeout = 0;   // 제한시간 초과(= Truncation)

    double AvgEpisodeLen = 0.0;     // 초 단위 EMA
    double StepsPerSec = 0.0;       // 1초 주기 샘플  EMA
    double SecAcc = 0.0;            // 1초 버킷 누적 시간
    int32 StepFrames = 0;           // 버킷 내 StepAllArenas 호출 횟수
    float MetricsEMAAlpha = 0.1f;   // 0.05 0.2 권장
    bool bOnScreenMetrics = true;
    // 누적 (에피소드 기준/전체 기준 중 택1  여기선 전체 누적)
    int32 AttackAttempts = 0;
    int32 AttackHits = 0;
    int32 DodgeAttempts = 0;
    int32 DodgeSuccess = 0;
    int32 BlockAttempts = 0;
    int32 BlockSuccess = 0;

    // 파생
    double HitRate() const 
    { 
        return AttackAttempts > 0 ? double(AttackHits) / AttackAttempts : 0.0; 
    }
    double DodgeRate() const 
    { 
        return DodgeAttempts > 0 ? double(DodgeSuccess) / DodgeAttempts : 0.0;
    }
    double BlockRate() const
    { 
        return BlockAttempts > 0 ? double(BlockSuccess) / BlockAttempts : 0.0; 
    }

    void ResetEpisode()
    {
        Episodes = 0;
        EpisodesEarly = 0;
        EpisodesTimeout = 0;
        AvgEpisodeLen = 0.0;
        StepsPerSec = 0.0;
        SecAcc = 0.0;
        StepFrames = 0;
        AttackAttempts = 0;
        AttackHits = 0;
        DodgeAttempts = 0;
        DodgeSuccess = 0;
        BlockAttempts = 0;
        BlockSuccess = 0;
    }

private:
    double HudAcc = 0.0;

public:
    void FlushMetrics(float DeltaSeconds);
    void MaybeDrawHUD(float DeltaSeconds);
    void OnEpisodeComplete(float EpisodeLenSeconds, ELearningAgentsCompletion Completion)
    {
        Episodes += 1;
        const double SampleLen = static_cast<double>(EpisodeLenSeconds);
        const double a = FMath::Clamp(static_cast<double>(MetricsEMAAlpha), 0.0, 1.0);
        AvgEpisodeLen = (1.0 - a) * AvgEpisodeLen + a * SampleLen;

        if (Completion == ELearningAgentsCompletion::Termination)
        {
            EpisodesEarly += 1;
        }
        else
        {
            EpisodesTimeout += 1;
        }
	}

};

struct FArenaInfo 
{
    int32 ArenaId;
    ABSArenaController* Ctrl = nullptr;
    ABSAICharacter* P0 = nullptr;
    ABSAICharacter* P1 = nullptr;
    int32 Agent0 = INDEX_NONE;
    int32 Agent1 = INDEX_NONE;

    ELearningAgentsCompletion State = ELearningAgentsCompletion::Running;
    float StepReward0 = 0.f;
    float StepReward1 = 0.f;

    float PrevHP0 = 1.f;
    float PrevHP1 = 1.f;

    float Elapsed = 0.f;

    bool bDoneTerminated = false;
    bool bDoneTruncated = false;
};

UCLASS(BlueprintType, Blueprintable)
class BOSSSAMPLE_API ABSArenaManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABSArenaManager();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

	void InitializeArenas(ABSLearningHost* InLearningHost);

public:
    void ActionPenalty(ABSCharacterBase* InCharacter);

    UFUNCTION(BlueprintCallable)
    void ReportAttackAttempt(ABSCharacterBase* InCharacter);
    UFUNCTION(BlueprintCallable)
	void ReportDodgeAttempt(ABSCharacterBase* InCharacter);
    UFUNCTION(BlueprintCallable)
	void ReportBlockAttempt(ABSCharacterBase* InCharacter);

    // 공격이 '명중'했을 때: 데미지 정규화(0..1)와 함께 호출 (ex. Amount / MaxHealth)
    UFUNCTION(BlueprintCallable)
    void ReportAttackLanded(ABSCharacterBase* Attacker, float Damage);

    // 방어(블록) '성공'했을 때
    UFUNCTION(BlueprintCallable)
    void ReportBlockSuccess(ABSCharacterBase* Defender);

    // 회피(구르기) '성공'했을 때 (무적 프레임 회피 등)
    UFUNCTION(BlueprintCallable)
    void ReportDodgeSuccess(ABSCharacterBase* Dodger);
    
    void BindCharacterDelegates(ABSCharacterBase* C);

    ELearningAgentsCompletion ConsumeCompletion(int32 AgentId);

    // 보상 소비(한 스텝 보상만 trainer로 넘기고 0으로 리셋)
    float ConsumeStepReward(int32 AgentId);

    // 아레나 완료 처리(보상 플러시 + 완료 플래그 + 리셋 요청 + EndEpisode)
    void CompleteArena(int32 ArenaIndex, ELearningAgentsCompletion DoneType, FName ReasonTag);

    void ResetArenaByAgent(int32 AgentId);

	void StepAllArenas(float DeltaSeconds);

protected:
    // 스폰 시 Agent 등록/맵핑
    void RegisterAgentsForArena(struct FArenaInfo& R);

    // Host 포인터 resolve
    void ResolveLearningHost();

    // 내부: AgentId  해당 아레나의 StepReward ref를 찾아주는 헬퍼
    float* FindStepRewardRefByAgent(int32 AgentId);

public:

    UPROPERTY(EditAnywhere, Category = "RL|Rewards")
    float RingOutWinBonus = 1.0f;      // 남은(안나간) 쪽이 받는 보상

    UPROPERTY(EditAnywhere, Category = "RL|Rewards")
    float RingOutLosePenalty = 1.0f;   // 나간 쪽이 받는 패널티

    UPROPERTY(EditAnywhere, Category = "RL|Episode")
    float TimeLimitSeconds = 30.f;           // 0 이면 제한 없음

    UPROPERTY(EditAnywhere, Category = "RL|Episode")
    bool bJudgeOnTime = true;                // 시간초과 시 HP로 판정할지

    UPROPERTY(EditAnywhere, Category = "RL|Rewards")
    float JudgeWinBonus = 0.5f;              // 시간초과 판정 시 보상(킬/링아웃보다 낮게)

    UPROPERTY(EditAnywhere, Category = "Learning|Rewards")
    float FacingBonusPerSecond = 0.05f; // 초당 가산

    UPROPERTY(EditAnywhere, Category = "Learning|Rewards", meta = (ClampMin = "0.0", ClampMax = "0.99"))
    float FacingDotDeadzone = 0.5f;     // cosθ 기준(0.5 => 약 60도 이내)

    UPROPERTY(EditAnywhere, Category = "Learning|Rewards")
    float NearyDistance = 200.f;        // 근거리 판정 거리

    UPROPERTY(EditAnywhere, Category = "Learning|Rewards")
    float NearyBonusPerSecond = 0.05f;      // 근거리 보너스 점수

    UPROPERTY(EditAnywhere, Category = "RL|Rewards")
    float TimePenaltyPerSecond = -0.03f;       // 선택: 장기전 억제 (-0.03~ -0.06 권장)

    UPROPERTY(EditAnywhere, Category = "RL|Rewards")
    float ActionPenaltyOfOutRange = -0.01f;     // 근거리가 아닐때 액션을 할 경우 패널티

    UPROPERTY(EditAnywhere, Category = "RL|Rewards")
    float AttackBonus = 0.3f;                   // 공격성공 보너스

    UPROPERTY(EditAnywhere, Category = "RL|Rewards")
	float BlockBonus = 0.1f;                   // 블록성공 보너스

    UPROPERTY(EditAnywhere, Category = "RL|Rewards")
	float DodgeBonus = 0.1f;                   // 회피성공 보너스

public:
    // 통계
	FAgentCombatMetrics CombatMetrics;

public:
    // 런타임 캐시
    UPROPERTY(Transient)
    TWeakObjectPtr<ABSLearningHost> LearningHost = nullptr;

    UPROPERTY(EditAnywhere) 
    int32 NumArenas = 15;

    UPROPERTY(EditAnywhere) 
    TSubclassOf<ABSArenaController> ArenaClass;

    UPROPERTY(EditAnywhere) 
    FVector2D GridStep = FVector2D(4000, 4000);

    UPROPERTY(EditAnywhere)
    int32 GridColumns = 0;

    UPROPERTY(EditAnywhere)
    bool bCenterGridOnManager = true;

public:

    UFUNCTION()
    void CombatAction(int32 AgentId, int32 ActionIndex);

    UFUNCTION()
    void MoveAction(int32 AgentId, float InX, float InY);

private:

    TArray<FArenaInfo> Arenas;
    int32 NextArenaId = 0;

    // --- Episode API ---
    void ResetArena(int32 ArenaIndex);
    void BeginEpisode(int32 ArenaIndex);
    void StepEpisode(int32 ArenaIndex, float DeltaSeconds);

    void LayoutArenasAutoSquare(TArray<FVector>& OutPositions, int32 Count) const;
    bool ResolveArenaAndSide(const ABSAICharacter* Who, int32& OutArenaIndex, bool& bOutIsP0) const;
	
};
