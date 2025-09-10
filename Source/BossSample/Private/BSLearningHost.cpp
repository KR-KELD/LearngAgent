// Fill out your copyright notice in the Description page of Project Settings.


#include "BSLearningHost.h"

#include "LearningAgentsManager.h"
#include "EngineUtils.h"
#include "GameFramework/Character.h"
#include "BSAbilitySystemComponent.h"
#include "BSAICharacter.h"
#include "BSGameplayTags.h"
#include "BSArenaManager.h"
#include "BSCombatInteractor.h"
#include "BSArenaController.h"
#include "BSLA_TrainingEnvironment.h"
#include "Kismet/GameplayStatics.h"
#include "LearningAgentsNeuralNetwork.h"

// Sets default values
ABSLearningHost::ABSLearningHost()
{
	PrimaryActorTick.bCanEverTick = true;

	LAManager = CreateDefaultSubobject<ULearningAgentsManager>(TEXT("LearningAgentsManager"));
}

void ABSLearningHost::BeginPlay()
{
	Super::BeginPlay();
	InitializeHost();
}

void ABSLearningHost::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	if (RunInterface)
	{
		if (Policy)
		{
			Policy->RunInference();
		}
	}
	else
	{
		if (Trainer)
		{
			Trainer->RunTraining(TrainerTrainingSettings, TrainingGameSettings);
		}
	}
}

void ABSLearningHost::InitializeHost()
{
	if (!LAManager)
	{
		return;
	}

	if (InteractorClass && !Interactor)
	{
		Interactor = UBSCombatInteractor::MakeInteractor(LAManager, InteractorClass, TEXT("BSCombatInteractor"));

		UBSCombatInteractor* BSCombatInteractor = Cast<UBSCombatInteractor>(Interactor);
		if (BSCombatInteractor)
		{
			BSCombatInteractor->SetLearningHost(this);
		}
	}

	if (ArenaManagerClass && !ArenaManager)
	{
		ArenaManager = GetWorld()->SpawnActorDeferred<ABSArenaManager>(ArenaManagerClass, GetActorTransform(), this, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (ArenaManager)
		{
			UGameplayStatics::FinishSpawningActor(ArenaManager, GetActorTransform());
		}
	}

	if (!Policy)
	{
		Policy = NewObject<ULearningAgentsPolicy>(this);
		Policy = Policy->MakePolicy(
			LAManager,
			Interactor,
			ULearningAgentsPolicy::StaticClass(),
			TEXT("LAPolicy"),
			DA_Encoder,
			DA_Policy,
			DA_Decoder,
			!RunInterface,
			!RunInterface,
			!RunInterface,
			PolicySettings
		);
	}

	if (!Critic)
	{
		Critic = NewObject<ULearningAgentsCritic>(this);
		Critic = Critic->MakeCritic(
			LAManager,
			Interactor,
			Policy,
			ULearningAgentsCritic::StaticClass(),
			TEXT("LACritic"),
			DA_Critic,
			!RunInterface,
			CriticSettings
		);

	}

	if (TrainingEnvClass && !TrainingEnv)
	{
		TrainingEnv = TrainingEnv->MakeTrainingEnvironment(LAManager, TrainingEnvClass, TEXT("BSTrainingEnv"));

		UBSLA_TrainingEnvironment* BS_TrainingEnv = Cast<UBSLA_TrainingEnvironment>(TrainingEnv);
		if (BS_TrainingEnv)
		{
			BS_TrainingEnv->SetLearningHost(this);
		}
	}

	FLearningAgentsSharedMemoryTrainerProcess TrainerProsess = ULearningAgentsCommunicatorLibrary::SpawnSharedMemoryTrainingProcess(TrainerProcessSettings, CommunicatorSettings);
	Communicator = ULearningAgentsCommunicatorLibrary::MakeSharedMemoryCommunicator(TrainerProsess, TrainerProcessSettings, CommunicatorSettings);

	if (!Trainer)
	{
		Trainer = NewObject<ULearningAgentsPPOTrainer>(this);
		Trainer = Trainer->MakePPOTrainer(
			LAManager,
			Interactor,
			TrainingEnv,
			Policy,
			Critic,
			Communicator,
			ULearningAgentsPPOTrainer::StaticClass(),
			TEXT("LAPPOTrainer"),
			TrainerSettings
		);
	}

	ArenaManager->InitializeArenas(this);
}

int32 ABSLearningHost::AddAgentForCharacter(ACharacter* Character)
{
    if (!LAManager || !Character)
    {
        UE_LOG(LogTemp, Warning, TEXT("[LA Host] AddAgentForCharacter: Manager or Character missing."));
        return INDEX_NONE;
    }

	return LAManager->AddAgent(Character);;
}

void ABSLearningHost::RemoveAgent(int32 AgentId)
{
    if (!LAManager)
    {
		UE_LOG(LogTemp, Warning, TEXT("[LA Host] AddAgentForCharacter: Manager or Character missing."));
        return;
    }

	LAManager->RemoveAgent(AgentId);
}

ELearningAgentsCompletion ABSLearningHost::GatherConsumeCompletion(int32 AgentId)
{
	if (ArenaManager)
	{
		return ArenaManager->ConsumeCompletion(AgentId);
	}

	return ELearningAgentsCompletion::Running;
}

float ABSLearningHost::GatherConsumeReward(int32 AgentId)
{
	if (ArenaManager)
	{
		return ArenaManager->ConsumeStepReward(AgentId);
	}
	return 0.0f;
}

void ABSLearningHost::RequestResetEpisode(int32 AgentId)
{
	if (ArenaManager)
	{
		ArenaManager->ResetArenaByAgent(AgentId);
	}
}

void ABSLearningHost::RunTrainingTick(float DeltaSeconds)
{
	if (ArenaManager)
	{
		ArenaManager->StepAllArenas(DeltaSeconds);
	}
}

void ABSLearningHost::RequestCombatAction(int32 AgentId, int32 ActionIndex)
{
	if (ArenaManager)
	{
		ArenaManager->CombatAction(AgentId, ActionIndex);
	}
}

void ABSLearningHost::RequestMoveAction(int32 AgentId, float InX, float InY)
{
	if (ArenaManager)
	{
		ArenaManager->MoveAction(AgentId, InX, InY);
	}
}

// ===== 내부 유틸: 관측 빌드 =====
void ABSLearningHost::BuildObservationForAgent(
	FLearningAgentsObservationObjectElement& OutElement,
	ULearningAgentsObservationObject* ObsObject,
	int32 AgentId)
{
	const TWeakObjectPtr<AActor> Self = AgentIdToActor.FindRef(AgentId);

	// 1) 기본값 계산(프로젝트 API로 치환 권장)
	const float SelfHealth01 = TryGetNormalizedHealth(Self.Get());
	const float EnemyHealth01 = TryGetNormalizedEnemyHealth(AgentId);
	const bool  bBlocking = TryGetIsBlocking(Self.Get());
	const bool  bDodging = TryGetIsDodging(Self.Get());
	const bool  bAlive = TryGetIsAlive(Self.Get());
	const bool bInArena = IsAgentInsideArena(AgentId, Self.Get());

	const float Stamina01 = TryGetStamina(Self.Get());

	// 2) 쿨다운(남은/총) 정규화
	const float CD_Attack = TryGetCooldown(Self.Get(), BSGameplayTags::Ability_Attack);
	const float CD_Dodge = TryGetCooldown(Self.Get(), BSGameplayTags::Ability_Dodge);
	const float CD_Block = TryGetCooldown(Self.Get(), BSGameplayTags::Ability_Block);

	// 3) 가능 여부
	const bool  bCanAttack = TryGetCanAbility(Self.Get(), BSGameplayTags::Ability_Attack);
	const bool  bCanDodge = TryGetCanAbility(Self.Get(), BSGameplayTags::Ability_Dodge);
	const bool  bCanBlock = TryGetCanAbility(Self.Get(), BSGameplayTags::Ability_Block);


	float  Dist01 = 0.f;
	FVector DirWS = FVector::ForwardVector;
	FTransform Rel = FTransform::Identity;
	ComputeEnemyDistanceAndDirection(AgentId, Dist01, DirWS, Rel);

	const auto O_Self = ULearningAgentsObservations::MakeFloatObservation(ObsObject, SelfHealth01, UBSCombatInteractor::TAG_SelfHealth);
	const auto O_Enemy = ULearningAgentsObservations::MakeFloatObservation(ObsObject, EnemyHealth01, UBSCombatInteractor::TAG_EnemyHealth);
	const auto O_Dist = ULearningAgentsObservations::MakeFloatObservation(ObsObject, Dist01, UBSCombatInteractor::TAG_DistanceToEnemy);
	// 방향 관측은 시그니처 그대로 유지(방향, 기준 트랜스폼, 태그).
	const auto O_Dir = ULearningAgentsObservations::MakeDirectionObservation(ObsObject, DirWS, Rel, UBSCombatInteractor::TAG_DirToEnemy);
	// 0/1 플래그들은 스케일이 1이므로 그냥 값과 태그만.
	const auto O_Block = ULearningAgentsObservations::MakeFloatObservation(ObsObject, bBlocking ? 1.f : 0.f, UBSCombatInteractor::TAG_IsBlocking);
	const auto O_Dodge = ULearningAgentsObservations::MakeFloatObservation(ObsObject, bDodging ? 1.f : 0.f, UBSCombatInteractor::TAG_IsDodging);
	const auto O_Alive = ULearningAgentsObservations::MakeFloatObservation(ObsObject, bAlive ? 1.f : 0.f, UBSCombatInteractor::TAG_IsAlive);
	const auto O_InArena = ULearningAgentsObservations::MakeFloatObservation(ObsObject, bInArena ? 1.f : 0.f, UBSCombatInteractor::TAG_IsInArena);

	const auto O_Stamina = ULearningAgentsObservations::MakeFloatObservation(ObsObject, Stamina01, UBSCombatInteractor::TAG_Stamina);
	const auto O_CD_Attack = ULearningAgentsObservations::MakeFloatObservation(ObsObject, CD_Attack, UBSCombatInteractor::TAG_CD_Attack);
	const auto O_CD_Dodge = ULearningAgentsObservations::MakeFloatObservation(ObsObject, CD_Dodge, UBSCombatInteractor::TAG_CD_Dodge);
	const auto O_CD_Block = ULearningAgentsObservations::MakeFloatObservation(ObsObject, CD_Block, UBSCombatInteractor::TAG_CD_Block);
	const auto O_CanAttack = ULearningAgentsObservations::MakeFloatObservation(ObsObject, bCanAttack ? 1.f : 0.f, UBSCombatInteractor::TAG_CanAttack);
	const auto O_CanDodge = ULearningAgentsObservations::MakeFloatObservation(ObsObject, bCanDodge ? 1.f : 0.f, UBSCombatInteractor::TAG_CanDodge);
	const auto O_CanBlock = ULearningAgentsObservations::MakeFloatObservation(ObsObject, bCanBlock ? 1.f : 0.f, UBSCombatInteractor::TAG_CanBlock);
	// 3) Struct로 패킹
	TArray<FName> Names =
	{
		UBSCombatInteractor::TAG_SelfHealth,
		UBSCombatInteractor::TAG_EnemyHealth,
		UBSCombatInteractor::TAG_DistanceToEnemy,
		UBSCombatInteractor::TAG_DirToEnemy,
		UBSCombatInteractor::TAG_IsBlocking,
		UBSCombatInteractor::TAG_IsDodging,
		UBSCombatInteractor::TAG_IsAlive,
		UBSCombatInteractor::TAG_IsInArena,
		UBSCombatInteractor::TAG_Stamina,
		UBSCombatInteractor::TAG_CD_Attack,
		UBSCombatInteractor::TAG_CD_Dodge,
		UBSCombatInteractor::TAG_CD_Block,
		UBSCombatInteractor::TAG_CanAttack,
		UBSCombatInteractor::TAG_CanDodge,
		UBSCombatInteractor::TAG_CanBlock,
	};

	TArray<FLearningAgentsObservationObjectElement> Leafs =
	{
		O_Self,
		O_Enemy,
		O_Dist,
		O_Dir,
		O_Block,
		O_Dodge,
		O_Alive,
		O_InArena,
		O_Stamina,
		O_CD_Attack,
		O_CD_Dodge,
		O_CD_Block,
		O_CanAttack,
		O_CanDodge,
		O_CanBlock,
	};

	OutElement = ULearningAgentsObservations::MakeStructObservationFromArrays(ObsObject, Names, Leafs, UBSCombatInteractor::TAG_ObsRoot);
}

void ABSLearningHost::RegisterAgent(int32 AgentId, AActor* Actor)
{
    if (AgentId >= 0 && IsValid(Actor))
    {
        AgentIdToActor.Add(AgentId, Actor);
    }
}

void ABSLearningHost::UnregisterAgent(int32 AgentId)
{
    AgentIdToActor.Remove(AgentId);
    OpponentOf.Remove(AgentId);

    // 역참조 제거
    for (auto It = OpponentOf.CreateIterator(); It; ++It)
    {
        if (It->Value == AgentId) { It.RemoveCurrent(); }
    }
}

void ABSLearningHost::SetOpponent(int32 AgentId, int32 OpponentAgentId)
{
    OpponentOf.Add(AgentId, OpponentAgentId);
}

void ABSLearningHost::PairOpponents(int32 A, int32 B)
{
    SetOpponent(A, B);
    SetOpponent(B, A);
}

void ABSLearningHost::GetMaskedSkillIndices(TArray<int32>& OutIndices, int32 AgentId)
{
	OutIndices.Empty();
	const TWeakObjectPtr<AActor> Self = AgentIdToActor.FindRef(AgentId);
	if (!Self.IsValid())
	{
		return;
	}

	const bool bCanAttack = TryGetCanAbility(Self.Get(), BSGameplayTags::Ability_Attack);
	const bool bCanDodge = TryGetCanAbility(Self.Get(), BSGameplayTags::Ability_Dodge);
	const bool bCanBlock = TryGetCanAbility(Self.Get(), BSGameplayTags::Ability_Block);

	if (!bCanAttack)
	{
		OutIndices.Add(1);
	}

	if (!bCanBlock)
	{
		OutIndices.Add(2);
	}

	if (!bCanDodge)
	{
		OutIndices.Add(3);
	}

	float Dist01 = 0.f; 
	FVector DirWS;
	FTransform Rel;
	ComputeEnemyDistanceAndDirection(AgentId, Dist01, DirWS, Rel); // 이미 Host에 있음
	float NearyThresh = 0.3f;
	const bool bNeary = (Dist01 <= NearyThresh);
	const FVector2D ToEnemy = FVector2D(DirWS.GetSafeNormal2D());
	const FVector2D Fwd = FVector2D(Self->GetActorForwardVector().GetSafeNormal2D());
	const float Dot = FVector2D::DotProduct(Fwd, ToEnemy);
	const bool bFacing = (Dot > 0.5f);

	if (!bNeary || !bFacing)
	{
		if (!OutIndices.Contains(1))
		{
			OutIndices.Add(1);
		}

		if (!OutIndices.Contains(2))
		{
			OutIndices.Add(2);
		}

		if (!OutIndices.Contains(3))
		{
			OutIndices.Add(3);
		}
	}

	if (OutIndices.Contains(0))
	{
		OutIndices.Remove(0);
	}
}

float ABSLearningHost::GetArenaRadius(int32 AgentId) const
{
	const int32* ArenaId = AgentToArena.Find(AgentId);
	if (!ArenaId)
	{
		return 1.f;
	}

	const TWeakObjectPtr<ABSArenaController>* ArenaPtr = ArenaById.Find(*ArenaId);
	if (!ArenaPtr || !ArenaPtr->IsValid())
	{
		return 1.f;
	}

	return ArenaPtr->Get()->Radius;
}

float ABSLearningHost::GetAgentMaxHealth(int32 AgentId) const
{
	const TWeakObjectPtr<ABSAICharacter> Self = Cast<ABSAICharacter>(AgentIdToActor.FindRef(AgentId));
	if (!Self.IsValid())
	{
		return 1.0f;
	}
	return Self->GetMaxHealth();
}

// ===== 내부 유틸: 안전 기본값 구현(프로젝트 API로 교체) =====
float ABSLearningHost::TryGetNormalizedHealth(const AActor* Actor) const
{
	if (const ABSAICharacter* C = Cast<ABSAICharacter>(Actor))
	{
		return FMath::Clamp(C->GetHPNormalized(), 0.f, 1.f);
	}

	return 0.f;
}

float ABSLearningHost::TryGetNormalizedEnemyHealth(int32 AgentId) const
{
	const int32* OppId = OpponentOf.Find(AgentId);
	if (!OppId)
	{
		return 1.0f;
	}

	const ABSAICharacter* Opp = Cast<ABSAICharacter>(AgentIdToActor.FindRef(*OppId));
	return TryGetNormalizedHealth(Opp);
}

bool ABSLearningHost::TryGetIsBlocking(const AActor* Actor) const
{
	if (const ABSAICharacter* C = Cast<ABSAICharacter>(Actor))
	{
		return C->IsBlockingAction();
	}

	return false;
}

bool ABSLearningHost::TryGetIsDodging(const AActor* Actor) const
{
	if (const ABSAICharacter* C = Cast<ABSAICharacter>(Actor))
	{
		return C->IsDodgingAction();
	}

	return false;
}

bool ABSLearningHost::TryGetIsAlive(const AActor* Actor) const
{
	if (const ABSAICharacter* C = Cast<ABSAICharacter>(Actor))
	{
		return !C->IsDie();
	}

	return false;
}

bool ABSLearningHost::IsAgentInsideArena(int32 AgentId, const AActor* Self) const
{
	const int32* ArenaId = AgentToArena.Find(AgentId);
	if (!ArenaId || !Self)
	{
		return false;
	}

	const TWeakObjectPtr<ABSArenaController>* ArenaPtr = ArenaById.Find(*ArenaId);
	if (!ArenaPtr || !ArenaPtr->IsValid())
	{
		return false;
	}
	return ArenaPtr->Get()->IsInArena(Self->GetActorLocation());
}

UAbilitySystemComponent* ABSLearningHost::TryGetASC(const AActor* Actor) const
{
	if (!IsValid(Actor))
	{
		return nullptr;
	}

	if (const IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(Actor))
	{
		return ASI->GetAbilitySystemComponent();
	}

	return nullptr;
}

float ABSLearningHost::TryGetStamina(const AActor* Actor) const
{
	if (const ABSAICharacter* C = Cast<ABSAICharacter>(Actor))
	{
		return FMath::Clamp(C->GetStaminaNormalized(), 0.f, 1.f);
	}

	return 0.f;
}

float ABSLearningHost::TryGetCooldown(const AActor* Actor, const FGameplayTag& AbilityTag) const
{
	const ABSAICharacter* C = Cast<ABSAICharacter>(Actor);
	if (!C)
	{
		return 0.f;
	}
	return C->GetCooldownNormalizedByAbilityTag(AbilityTag); // [0..1]
}

bool ABSLearningHost::TryGetCanAbility(const AActor* Actor, const FGameplayTag& AbilityTag) const
{
	const ABSAICharacter* C = Cast<ABSAICharacter>(Actor);
	if (!C)
	{
		return false;
	}
	return C->CanUseAbilityByAbilityTag(AbilityTag);
}

void ABSLearningHost::ComputeEnemyDistanceAndDirection(
	int32 AgentId,
	float& OutDistanceNorm,
	FVector& OutDirWorld,
	FTransform& OutRelativeXf) const
{
	OutDistanceNorm = 0.f;
	OutDirWorld = FVector::ForwardVector;
	OutRelativeXf = FTransform::Identity;

	const TWeakObjectPtr<AActor> Self = AgentIdToActor.FindRef(AgentId);
	const int32* OppId = OpponentOf.Find(AgentId);
	const TWeakObjectPtr<AActor> Opp = OppId ? AgentIdToActor.FindRef(*OppId) : nullptr;

	if (!Self.IsValid() || !Opp.IsValid())
	{
		return;
	}

	const FVector A = Self->GetActorLocation();
	const FVector B = Opp->GetActorLocation();
	const FVector Delta = (B - A);
	const float Dist = Delta.Size();
	const float DistanceScale = GetArenaRadius(AgentId);

	OutDistanceNorm = DistanceScale > 0.001f ? FMath::Clamp(Dist / DistanceScale, 0.f, 1.f) : 0.f;
	OutDirWorld = Delta.IsNearlyZero() ? FVector::ForwardVector : Delta.GetSafeNormal();
	OutRelativeXf = Self->GetActorTransform(); // 상대 방향을 자기 기준으로 인코딩
}