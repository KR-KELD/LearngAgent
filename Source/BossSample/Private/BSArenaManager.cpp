// Fill out your copyright notice in the Description page of Project Settings.


#include "BSArenaManager.h"

#include "BSArenaController.h"
#include "BSAICharacter.h"
#include "BSCombatInteractor.h"
#include "BSLearningHost.h"
#include "EngineUtils.h"

CSV_DEFINE_CATEGORY(RLMetrics, true);

void FAgentCombatMetrics::FlushMetrics(float DeltaSeconds)
{
    SecAcc += DeltaSeconds;
    StepFrames += 1;

    if (SecAcc >= 1.0)
    {
        const double HzSample = static_cast<double>(StepFrames) / SecAcc;

        const double a = FMath::Clamp(static_cast<double>(MetricsEMAAlpha), 0.0, 1.0);
        StepsPerSec = (1.0 - a) * StepsPerSec + a * HzSample;

        const double HitRatio = HitRate();
        const double DodgeRatio = DodgeRate();
        const double BlockRatio = BlockRate();

        // --- 기존 ---
        CSV_CUSTOM_STAT(RLMetrics, StepsPerSec, StepsPerSec, ECsvCustomStatOp::Set);
        CSV_CUSTOM_STAT(RLMetrics, Episodes, (double)Episodes, ECsvCustomStatOp::Set);

        // [선택] EMA 유지 시
        CSV_CUSTOM_STAT(RLMetrics, AvgEpisodeLen_EMA, AvgEpisodeLen, ECsvCustomStatOp::Set);

        // --- 신규: 타입별 집계 + SMA 평균 ---
        CSV_CUSTOM_STAT(RLMetrics, EpisodesEarly, (double)EpisodesEarly, ECsvCustomStatOp::Set);
        CSV_CUSTOM_STAT(RLMetrics, EpisodesTimeout, (double)EpisodesTimeout, ECsvCustomStatOp::Set);

        // 전투 지표
        CSV_CUSTOM_STAT(RLMetrics, AttackAttempts, (double)AttackAttempts, ECsvCustomStatOp::Set);
        CSV_CUSTOM_STAT(RLMetrics, AttackHits, (double)AttackHits, ECsvCustomStatOp::Set);
        CSV_CUSTOM_STAT(RLMetrics, AttackHitRate, HitRatio, ECsvCustomStatOp::Set);

        CSV_CUSTOM_STAT(RLMetrics, DodgeAttempts, (double)DodgeAttempts, ECsvCustomStatOp::Set);
        CSV_CUSTOM_STAT(RLMetrics, DodgeSuccess, (double)DodgeSuccess, ECsvCustomStatOp::Set);
        CSV_CUSTOM_STAT(RLMetrics, DodgeSuccessRate, DodgeRatio, ECsvCustomStatOp::Set);

        CSV_CUSTOM_STAT(RLMetrics, BlockAttempts, (double)BlockAttempts, ECsvCustomStatOp::Set);
        CSV_CUSTOM_STAT(RLMetrics, BlockSuccess, (double)BlockSuccess, ECsvCustomStatOp::Set);
        CSV_CUSTOM_STAT(RLMetrics, BlockSuccessRate, BlockRatio, ECsvCustomStatOp::Set);

        SecAcc = 0.0;
        StepFrames = 0;
    }
}

void FAgentCombatMetrics::MaybeDrawHUD(float DeltaSeconds)
{
    if (!bOnScreenMetrics)
    {
        return;
    }

    HudAcc += DeltaSeconds;
    if (HudAcc >= 1.0)
    {
        HudAcc = 0.0;

        const FString Hdr = FString::Printf(
            TEXT("EPS:%d  Steps/s:%.1f  Early:%d  Timeout:%d"),
            Episodes, StepsPerSec, EpisodesEarly, EpisodesTimeout);

        const double HitP = 100.0 * HitRate();
        const double DodgeP = 100.0 * DodgeRate();
        const double BlockP = 100.0 * BlockRate();

        const FString Line2 = FString::Printf(
            TEXT("Atk %d/%d (%.0f%%)   Ddg %d/%d (%.0f%%)   Blk %d/%d (%.0f%%)"),
            AttackHits, AttackAttempts, HitP,
            DodgeSuccess, DodgeAttempts, DodgeP,
            BlockSuccess, BlockAttempts, BlockP);

        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(reinterpret_cast<uint64>(this), 1.1f, FColor::Green, TEXT("Combat Stat"), false);
            GEngine->AddOnScreenDebugMessage(reinterpret_cast<uint64>(this) + 1, 1.1f, FColor::Green, Hdr, false);
            GEngine->AddOnScreenDebugMessage(reinterpret_cast<uint64>(this) + 2, 1.1f, FColor::Cyan, Line2, false);
        }
    }
}

// Sets default values
ABSArenaManager::ABSArenaManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

void ABSArenaManager::BeginPlay()
{
    Super::BeginPlay();
}

void ABSArenaManager::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
}

void ABSArenaManager::InitializeArenas(ABSLearningHost* InLearningHost)
{
    if (!InLearningHost)
    {
        UE_LOG(LogTemp, Warning, TEXT("ABSArenaManager::InitializeArenas: LearningHost is null"));
        return;
	}

    LearningHost = InLearningHost;

    TArray<FVector> GridPositions;
    LayoutArenasAutoSquare(GridPositions, NumArenas);

    // 2) 아레나 스폰 & 등록
    Arenas.Reset();

    // 2) 아레나 그리드로 스폰
    Arenas.Reserve(NumArenas);
    for (int32 i = 0; i < NumArenas; ++i)
    {
        const int32 ArenaId = NextArenaId++;
        const FVector Pos = GridPositions[i];

        ABSArenaController* Arena = GetWorld()->SpawnActor<ABSArenaController>(ArenaClass, Pos, FRotator::ZeroRotator);
        // 틱 정렬
        Arena->AddTickPrerequisiteActor(InLearningHost);
        FArenaInfo Info;
        Info.ArenaId = ArenaId;
        Info.Ctrl = Arena;

        // Arena가 BeginPlay에서 캐릭터 2명을 스폰한다고 가정 (이미 네 프로젝트 구조)
        Info.P0 = Arena ? Arena->SpawnedCharacter[0] : nullptr;
        Info.P1 = Arena ? Arena->SpawnedCharacter[1] : nullptr;

        BindCharacterDelegates(Arena->SpawnedCharacter[0]);
        BindCharacterDelegates(Arena->SpawnedCharacter[1]);

        // AgentId 발급
        RegisterAgentsForArena(Info);

        LearningHost->SetArenaForId(ArenaId, Arena);
        LearningHost->MapAgentToArena(Info.Agent0, ArenaId);
        LearningHost->MapAgentToArena(Info.Agent1, ArenaId);

        // 에피소드 초기값
        Info.State = ELearningAgentsCompletion::Running;
        Info.StepReward0 = Info.StepReward1 = 0.f;
        Info.PrevHP0 = 1.f;
        Info.PrevHP1 = 1.f;

        Arenas.Add(Info);
    }

}

void ABSArenaManager::ActionPenalty(ABSCharacterBase* InCharacter)
{
    ABSAICharacter* Character = Cast<ABSAICharacter>(InCharacter);
    if (!Character)
    {
        return;
    }

    int32 idx = INDEX_NONE;
    bool IsP0 = false;
    if (!ResolveArenaAndSide(Character, idx, IsP0))
    {
        return;
    }

    FArenaInfo& R = Arenas[idx];
    if (R.State != ELearningAgentsCompletion::Running)
    {
        return;
    }

    bool bNeary = true;
    if (NearyDistance > 0.f)
    {
        const float Dist2D = FVector::Dist2D(R.P0->GetActorLocation(), R.P1->GetActorLocation());
        bNeary = (Dist2D <= NearyDistance);
    }

    if (!bNeary)
    {
        if (IsP0)
        {
            R.StepReward0 += ActionPenaltyOfOutRange;
        }
        else
        {
            R.StepReward1 += ActionPenaltyOfOutRange;
        }
    }
}

void ABSArenaManager::ReportAttackAttempt(ABSCharacterBase* InCharacter)
{
    //ActionPenalty(InCharacter);
    CombatMetrics.AttackAttempts++;
}

void ABSArenaManager::ReportDodgeAttempt(ABSCharacterBase* InCharacter)
{
    //ActionPenalty(InCharacter);
	CombatMetrics.DodgeAttempts++;
}

void ABSArenaManager::ReportBlockAttempt(ABSCharacterBase* InCharacter)
{
    //ActionPenalty(InCharacter);
	CombatMetrics.BlockAttempts++;
}

void ABSArenaManager::ReportAttackLanded(ABSCharacterBase* Attacker, float Damage)
{
    ABSAICharacter* Character = Cast<ABSAICharacter>(Attacker);
    if (!Character)
    {
        return;
	}

    int32 idx = INDEX_NONE; 
    bool IsP0 = false;
    if (!ResolveArenaAndSide(Character, idx, IsP0))
    {
        return;
    }

    FArenaInfo& R = Arenas[idx];
    if (R.State != ELearningAgentsCompletion::Running)
    {
        return;
    }

	float MaxHp = Character->GetMaxHealth();
	float DamageRatio = MaxHp > KINDA_SMALL_NUMBER ? Damage / MaxHp : 0.f;

    if (IsP0)
    {
        R.StepReward0 += AttackBonus * FMath::Clamp(DamageRatio, 0.f, 1.f);
    }
    else
    {
        R.StepReward1 += AttackBonus * FMath::Clamp(DamageRatio, 0.f, 1.f);
    }

	CombatMetrics.AttackHits++;
}

void ABSArenaManager::ReportBlockSuccess(ABSCharacterBase* Defender)
{
    ABSAICharacter* Character = Cast<ABSAICharacter>(Defender);
    if (!Character)
    {
        return;
    }

    int32 idx = INDEX_NONE;
    bool IsP0 = false;
    if (!ResolveArenaAndSide(Character, idx, IsP0))
    {
        return;
    }

    FArenaInfo& R = Arenas[idx];
    if (R.State != ELearningAgentsCompletion::Running)
    {
        return;
    }

    if (IsP0)
    {
        R.StepReward0 += BlockBonus;
    }
    else
    {
        R.StepReward1 += BlockBonus;
    }

    CombatMetrics.BlockSuccess++;
}

void ABSArenaManager::ReportDodgeSuccess(ABSCharacterBase* Dodger)
{
    ABSAICharacter* Character = Cast<ABSAICharacter>(Dodger);
    if (!Character)
    {
        return;
    }

    int32 idx = INDEX_NONE;
    bool IsP0 = false;
    if (!ResolveArenaAndSide(Character, idx, IsP0))
    {
        return;
    }

    FArenaInfo& R = Arenas[idx];
    if (R.State != ELearningAgentsCompletion::Running)
    {
        return;
    }

    if (IsP0)
    {
        R.StepReward0 += DodgeBonus;
    }
    else
    {
        R.StepReward1 += DodgeBonus;
    }

	CombatMetrics.DodgeSuccess++;
}

void ABSArenaManager::BindCharacterDelegates(ABSCharacterBase* C)
{
    if (!C)
    {
        return;
    }
    C->OnAttackLanded.RemoveAll(this);
    C->OnBlockSuccess.RemoveAll(this);
    C->OnDodgeSuccess.RemoveAll(this);
    C->OnAttack.RemoveAll(this);
	C->OnBlock.RemoveAll(this);
	C->OnDodge.RemoveAll(this);
    C->OnAttackLanded.AddDynamic(this, &ABSArenaManager::ReportAttackLanded);
    C->OnBlockSuccess.AddDynamic(this, &ABSArenaManager::ReportBlockSuccess);
    C->OnDodgeSuccess.AddDynamic(this, &ABSArenaManager::ReportDodgeSuccess);
	C->OnAttack.AddDynamic(this, &ABSArenaManager::ReportAttackAttempt);
	C->OnBlock.AddDynamic(this, &ABSArenaManager::ReportBlockAttempt);
    C->OnDodge.AddDynamic(this, &ABSArenaManager::ReportDodgeAttempt);
}

ELearningAgentsCompletion ABSArenaManager::ConsumeCompletion(int32 AgentId)
{
    if (!LearningHost.IsValid())
    {
        return ELearningAgentsCompletion::Running;
    }

    const int32* ArenaIdx = LearningHost->AgentToArena.Find(AgentId);
    if (!ArenaIdx || !Arenas.IsValidIndex(*ArenaIdx))
    {
        return ELearningAgentsCompletion::Running;
    }

    FArenaInfo& R = Arenas[*ArenaIdx];
    return R.State;
}

float ABSArenaManager::ConsumeStepReward(int32 AgentId)
{
    if (!LearningHost.IsValid())
    {
        return 0.f;
    }

    const int32* ArenaIdx = LearningHost->AgentToArena.Find(AgentId);
    if (!ArenaIdx || !Arenas.IsValidIndex(*ArenaIdx))
    {
        return 0.f;
    }

    FArenaInfo& R = Arenas[*ArenaIdx];

    if (AgentId == R.Agent0)
    {
        const float Reward = R.StepReward0; 
        R.StepReward0 = 0.0f;
        return Reward;
    }
    if (AgentId == R.Agent1)
    {
        const float Reward = R.StepReward1;
        R.StepReward1 = 0.0f;
        return Reward;
    }

    return 0.f;
}

void ABSArenaManager::CompleteArena(int32 ArenaIndex, ELearningAgentsCompletion DoneType, FName ReasonTag)
{
    if (!Arenas.IsValidIndex(ArenaIndex) || !LearningHost.IsValid())
    {
        return;
    }
    FArenaInfo& R = Arenas[ArenaIndex];

    R.State = DoneType;
}

void ABSArenaManager::ResetArenaByAgent(int32 AgentId)
{
    const int32* ArenaIdx = LearningHost->AgentToArena.Find(AgentId);
    if (!ArenaIdx || !Arenas.IsValidIndex(*ArenaIdx))
    {
        return;
    }

    FArenaInfo& R = Arenas[*ArenaIdx];

    CombatMetrics.OnEpisodeComplete(R.Elapsed, R.State);

    ResetArena(*ArenaIdx);
}

void ABSArenaManager::StepAllArenas(float DeltaSeconds)
{
    for (int32 idx = 0; idx < Arenas.Num(); ++idx)
    {
        StepEpisode(idx, DeltaSeconds);
    }

    CombatMetrics.FlushMetrics(DeltaSeconds);
    CombatMetrics.MaybeDrawHUD(DeltaSeconds);
}

void ABSArenaManager::RegisterAgentsForArena(FArenaInfo& R)
{
    if (!LearningHost.IsValid())
    {
        ResolveLearningHost();
    }

    // 캐릭터 스폰이 끝난 시점 가정
    const int32 Id0 = LearningHost->AddAgentForCharacter(R.P0);
    const int32 Id1 = LearningHost->AddAgentForCharacter(R.P1);

    R.Agent0 = Id0;
    R.Agent1 = Id1;

    // 기존 NextAgentId/수동 맵핑 제거
    // Interactor에 Agent 등록/상대 매핑이 있다면 여기서 함께 세팅
    if (LearningHost.IsValid())
    {
        LearningHost->RegisterAgent(Id0, R.P0);
        LearningHost->RegisterAgent(Id1, R.P1);
        LearningHost->PairOpponents(Id0, Id1); // 양방향 매핑 헬퍼 (앞서 만들었으면)
    }
}

void ABSArenaManager::ResolveLearningHost()
{
    if (LearningHost.IsValid())
    {
        return;
    }

    // 맵에서 자동 탐색(옵션)
    for (TActorIterator<ABSLearningHost> It(GetWorld()); It; ++It)
    {
        LearningHost = *It;
        break;
    }
}

float* ABSArenaManager::FindStepRewardRefByAgent(int32 AgentId)
{
    for (FArenaInfo& R : Arenas)
    {
        if (AgentId == R.Agent0) { return &R.StepReward0; }
        if (AgentId == R.Agent1) { return &R.StepReward1; }
    }
    return nullptr;
}

void ABSArenaManager::CombatAction(int32 AgentId, int32 ActionIndex)
{
    if (!LearningHost.IsValid())
    {
        return;
    }

    AActor* Actor = LearningHost->AgentIdToActor.FindRef(AgentId).Get();
    ABSAICharacter* Char = Cast<ABSAICharacter>(Actor);
    if (!Char)
    {
        return;
    }

    switch (ActionIndex)
    {
    case 1: Char->DoAttack();             break;
    case 2: Char->DoBlock();              break;
    case 3: Char->DoDodge();              break;
    default: /* Idle */                   break;
    }
}

void ABSArenaManager::MoveAction(int32 AgentId, float InX, float InY)
{
    if (!LearningHost.IsValid())
    {
        return;
    }

    AActor* Actor = LearningHost->AgentIdToActor.FindRef(AgentId).Get();
    ABSAICharacter* Char = Cast<ABSAICharacter>(Actor);
    if (!Char)
    {
        return;
    }

	Char->DoMove(InX, InY);
}

void ABSArenaManager::ResetArena(int32 ArenaIndex)
{
    if (!Arenas.IsValidIndex(ArenaIndex))
    {
        return;
    }

    FArenaInfo& R = Arenas[ArenaIndex];

    // 개선 랜덤배치 및 랜덤각도
    R.P0->SetActorLocation(R.Ctrl->SamplePointInArena());
    R.P1->SetActorLocation(R.Ctrl->SamplePointInArena());
   
    R.P0->SetActorRotation(FRotator(0, FMath::RandRange(0.0f, 359.0f), 0.0f));
    R.P1->SetActorRotation(FRotator(0, FMath::RandRange(0.0f, 359.0f), 0.0f));

    // 정면 배치 초기데이터
    //const FVector Center = R.Ctrl->GetActorLocation();
    //R.P0->SetActorLocation(Center + FVector(0.0f, -300.0f, 0.0f));
    //R.P1->SetActorLocation(Center + FVector(0.0f, 300.0f, 0.0f));
    //
    //R.P0->SetActorRotation(FRotator(0.0f, 90.0f, 0.0f));
    //R.P1->SetActorRotation(FRotator(0.0f, -90.0f, 0.0f));

    // 캐릭터 내부 리셋(태그/효과/속성 초기화)
    R.P0->ResetForEpisode();
    R.P1->ResetForEpisode();

    R.StepReward0 = R.StepReward1 = 0.f;
    R.PrevHP0 = R.P0->GetHPNormalized();
    R.PrevHP1 = R.P1->GetHPNormalized();
    R.Elapsed = 0.f;

    BeginEpisode(ArenaIndex);
}

void ABSArenaManager::BeginEpisode(int32 ArenaIndex)
{
    if (!Arenas.IsValidIndex(ArenaIndex))
    {
        return;
    }

    Arenas[ArenaIndex].State = ELearningAgentsCompletion::Running;
}

void ABSArenaManager::StepEpisode(int32 ArenaIndex, float DeltaSeconds)
{
    if (!Arenas.IsValidIndex(ArenaIndex))
    {
        return;
    }

    FArenaInfo& R = Arenas[ArenaIndex];
    if (R.State != ELearningAgentsCompletion::Running || !R.Ctrl || !R.P0 || !R.P1)
    {
        return;
    }

    R.Elapsed += DeltaSeconds;
    if (TimePenaltyPerSecond < 0.f)
    {
        R.StepReward0 += TimePenaltyPerSecond * DeltaSeconds;
        R.StepReward1 += TimePenaltyPerSecond * DeltaSeconds;
    }

    const bool In0 = R.Ctrl->IsInArena(R.P0->GetActorLocation());
    const bool In1 = R.Ctrl->IsInArena(R.P1->GetActorLocation());

    if (!In0 || !In1)
    {
        if (!In0 && In1)
        {
            // P0가 나감  P1 승
            R.StepReward0 -= RingOutLosePenalty;
            R.StepReward1 += RingOutWinBonus;
            CompleteArena(ArenaIndex, ELearningAgentsCompletion::Termination, "RingOut");
            return;
        }
        else if (In0 && !In1)
        {
            // P1이 나감  P0 승
            R.StepReward0 += RingOutWinBonus;
            R.StepReward1 -= RingOutLosePenalty;
            CompleteArena(ArenaIndex, ELearningAgentsCompletion::Termination, "RingOut");
            return;
        }
        else
        {
            CompleteArena(ArenaIndex, ELearningAgentsCompletion::Termination, "DoubleRingOut");
            return;
        }
    }

    // ─────────────────────────────────────────────────────────────
    // [시선 보상] 적을 바라볼수록 가산 + 가까우면 가산
    // ─────────────────────────────────────────────────────────────
    const FVector P0 = R.P0->GetActorLocation();
    const FVector P1 = R.P1->GetActorLocation();

    const FVector2D To1 = FVector2D((P1 - P0).GetSafeNormal2D());
    const FVector2D To0 = -To1;

    const FVector2D Fwd0 = FVector2D(R.P0->GetActorForwardVector().GetSafeNormal2D());
    const FVector2D Fwd1 = FVector2D(R.P1->GetActorForwardVector().GetSafeNormal2D());


    if (NearyDistance > 0.f)
    {
        const float Dist2D = FVector::Dist2D(P0, P1);

        // 보상 스케일 기준 거리(최대 거리). NearyDistance가 0/작으면 안전값 사용
        const float MaxDistForReward = (NearyDistance > KINDA_SMALL_NUMBER)
            ? NearyDistance
            : 200.f; // 환경 스케일에 맞게 기본값 조정

        // 근접도: 0(멀다) ~ 1(완전 밀착)
        const float Proximity01 = FMath::Clamp(1.0f - (Dist2D / MaxDistForReward), 0.0f, 1.0f);

        // 가까울수록 더 큰 보상 (초/틱 가산)
        const float NearyGain = NearyBonusPerSecond * Proximity01 * DeltaSeconds;

        R.StepReward0 += NearyGain;
        R.StepReward1 += NearyGain;
    }

    const float Dot0 = FVector2D::DotProduct(Fwd0, To1); // P0가 P1을 바라보는 정도(-1..+1)
    const float Dot1 = FVector2D::DotProduct(Fwd1, To0); // P1이 P0을 바라보는 정도(-1..+1)

    //float FaceDegree0 = (Dot0 > FacingDotDeadzone) ? (Dot0 - FacingDotDeadzone) / (1.f - FacingDotDeadzone) : 0.f;
    //float FaceDegree1 = (Dot1 > FacingDotDeadzone) ? (Dot1 - FacingDotDeadzone) / (1.f - FacingDotDeadzone) : 0.f;

    R.StepReward0 += (FacingBonusPerSecond) * Dot0 * DeltaSeconds;
    R.StepReward1 += (FacingBonusPerSecond) * Dot1 * DeltaSeconds;

    // ─────────────────────────────────────────────────────────────
    // [리워드 #3] 사망/승패 터미널 보상
    //  - 내가 죽음: -1.0, 상대 죽음: +1.0
    // ─────────────────────────────────────────────────────────────
    const bool dead0 = R.P0->IsDie();
    const bool dead1 = R.P1->IsDie();
    if (dead0 || dead1)
    {
        if (dead0 && !dead1) 
        {
            R.StepReward1 += 1.0f;
            R.StepReward0 -= 1.0f; 
        } // P1 승
        if (dead1 && !dead0)
        {
            R.StepReward0 += 1.0f;
            R.StepReward1 -= 1.0f;
        } // P0 승
        // 동시 사망이면 (무승부) 0 또는 아주 소액 패널티/보상 선택 가능
        CompleteArena(ArenaIndex, ELearningAgentsCompletion::Termination, "Death");
        return;
    }

    if (TimeLimitSeconds > 0.f && R.Elapsed >= TimeLimitSeconds)
    {
        if (bJudgeOnTime)
        {
            const float hp0 = R.P0->GetHPNormalized();
            const float hp1 = R.P1->GetHPNormalized();
            if (hp0 > hp1 + KINDA_SMALL_NUMBER)
            {
                R.StepReward0 += +JudgeWinBonus;
                R.StepReward1 += -JudgeWinBonus;
            }
            else if (hp1 > hp0 + KINDA_SMALL_NUMBER)
            { 
                R.StepReward0 += -JudgeWinBonus; 
                R.StepReward1 += +JudgeWinBonus; 
            }
        }
        CompleteArena(ArenaIndex, ELearningAgentsCompletion::Truncation, "TimeLimit");
        return;
    }
}

void ABSArenaManager::LayoutArenasAutoSquare(TArray<FVector>& OutPositions, int32 Count) const
{
    OutPositions.Reset();
    if (Count <= 0)
        return;

    const FVector Origin = GetActorLocation();
    // 열 개수 자동 계산(또는 사용자가 지정한 값)
    const int32 Cols = (GridColumns > 0) ? GridColumns : FMath::CeilToInt(FMath::Sqrt((float)Count));
    const int32 Rows = FMath::CeilToInt((float)Count / (float)Cols);

    const float TotalW = (Cols - 1) * GridStep.X;
    const float TotalH = (Rows - 1) * GridStep.Y;

    const FVector Start = bCenterGridOnManager
        ? FVector(Origin.X - TotalW * 0.5f, Origin.Y - TotalH * 0.5f, Origin.Z)
        : Origin;

    for (int32 i = 0; i < Count; ++i)
    {
        const int32 col = i % Cols;
        const int32 row = i / Cols;
        const FVector P = Start + FVector(col * GridStep.X, row * GridStep.Y, 0.f);
        OutPositions.Add(P);
    }
}

bool ABSArenaManager::ResolveArenaAndSide(const ABSAICharacter* Who, int32& OutArenaIndex, bool& bOutIsP0) const
{
    OutArenaIndex = INDEX_NONE;
    bOutIsP0 = false;

    for (int32 i = 0; i < Arenas.Num(); ++i)
    {
        const FArenaInfo& R = Arenas[i];
        if (R.P0 == Who) 
        { 
            OutArenaIndex = i;
            bOutIsP0 = true;
            return true; 
        }
        if (R.P1 == Who)
        { 
            OutArenaIndex = i;
            bOutIsP0 = false;
            return true;
        }
    }
    return false; // 못 찾음
}
