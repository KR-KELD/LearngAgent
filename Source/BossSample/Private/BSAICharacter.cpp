// Fill out your copyright notice in the Description page of Project Settings.


#include "BSAICharacter.h"
#include "BSHealthSet.h"
#include "BSCombatSet.h"
#include "BSAbilitySystemComponent.h"
#include "BSAbilityDataAsset.h"
#include "GameFramework/CharacterMovementComponent.h"


ABSAICharacter::ABSAICharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	AbilitySystemComponent = CreateDefaultSubobject<UBSAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	// 리플리케이트
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	MeleeTraceComponent = CreateDefaultSubobject<UBSMeleeTraceComponent>(TEXT("MeleeTraceComponent"));
}

void ABSAICharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		ASC->InitAbilityActorInfo(this, this);
	}

	InitializeAbilitySystem();

	if (!bStartupAbilitiesGiven)
	{
		InitializeTags();
		InitializeAbilities();
		InitializeAttributes();
		InitializeEffects();
		bStartupAbilitiesGiven = true;
	}
}

void ABSAICharacter::OnRep_Controller()
{
	Super::OnRep_Controller();
	if (UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		ASC->InitAbilityActorInfo(this, this);
	}
}

void ABSAICharacter::InitializeAttributes()
{
	if (!HasAuthority())
	{
		return;
	}

	UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent());
	if (!ASC)
	{
		UE_LOG(LogTemp, Warning, TEXT("ABSPlayerCharacter::InitializeAttributes: AbilitySystemComponent is not valid!"));
		return;
	}

	// Attribute 초기화 테이블이 존재하지 않아서 생성후 GE로 초기화
	if (!ASC->GetSet<UBSHealthSet>())
	{
		ASC->InitStats(UBSHealthSet::StaticClass(), nullptr);
	}
	if (!ASC->GetSet<UBSCombatSet>())
	{
		ASC->InitStats(UBSCombatSet::StaticClass(), nullptr);
	}

	// 테이블 데이터로 대체해도 되고 직접 설정해도 됨
	const FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(DefaultAttributeEffect, 1.0f, ASC->MakeEffectContext());
	if (SpecHandle.IsValid())
	{
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_AttackPower, 30.0f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_MaxHealth, 100.0f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_Health, 100.0f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_MaxStamina, 100.0f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_Stamina, 100.0f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_Defense, 5.0f);

		ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
	}
}

void ABSAICharacter::DoMove(float Right, float Forward)
{
	FVector2D Input = FVector2D(Right, Forward);
	SetMoveIntent(Input);
}

void ABSAICharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	MoveIntentTick(DeltaSeconds);
}

bool ABSAICharacter::IsBlockingAction() const
{
	const UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	{
		return ASC && ASC->HasMatchingGameplayTag(BSGameplayTags::State_Action_Block);
	}
}

bool ABSAICharacter::IsDodgingAction() const
{
	const UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	{
		return ASC && ASC->HasMatchingGameplayTag(BSGameplayTags::State_Action_Dodge);
	}
}

float ABSAICharacter::GetMaxHealth() const
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC)
	{
		return 0.0f;
	}

	return ASC->GetNumericAttribute(UBSHealthSet::GetMaxHealthAttribute());
}

float ABSAICharacter::GetHPNormalized() const
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC)
	{
		return 0.0f;
	}

	const float CurrentHP = ASC->GetNumericAttribute(UBSHealthSet::GetHealthAttribute());
	const float MaxHP = ASC->GetNumericAttribute(UBSHealthSet::GetMaxHealthAttribute());

	return CurrentHP / MaxHP;
}

float ABSAICharacter::GetStaminaNormalized() const
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC)
	{
		return 0.0f;
	}
	const float CurrentStamina = ASC->GetNumericAttribute(UBSHealthSet::GetStaminaAttribute());
	const float MaxStamina = ASC->GetNumericAttribute(UBSHealthSet::GetMaxStaminaAttribute());
	return CurrentStamina / MaxStamina;
}

void ABSAICharacter::ResetForEpisode()
{
	if (!HasAuthority())
	{
		return;
	}

	UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent());
	if (!ASC)
	{
		return;
	}

	// 1) 실행중 어빌리티 취소
	ASC->CancelAllAbilities();

	// 2) 모든 활성 GameplayEffect 제거 (쿨다운/버프/디버프 포함)
	{
		FGameplayEffectQuery AnyQuery; // 빈 쿼리 = 전체
		TArray<FActiveGameplayEffectHandle> Handles = ASC->GetActiveEffects(AnyQuery);
		for (const FActiveGameplayEffectHandle& H : Handles)
		{
			ASC->RemoveActiveGameplayEffect(H, 1);
		}
	}

	// 3) 모든 GameplayCue 제거(시각/상태 이펙트 잔재 제거)
	ASC->RemoveAllGameplayCues();

	// 4) 모든 소유 태그 정리 (LooseTag를 0으로)
	FGameplayTagContainer Owned;
	ASC->GetOwnedGameplayTags(Owned);

	// Owned에는 GE로 부여된 태그도 섞여 있으나, 위에서 GE를 다 제거했으므로
	// 남은 것은 거의 Loose일 가능성이 높다. 모두 0으로 만든다.
	for (const FGameplayTag& T : Owned)
	{
		ASC->SetLooseGameplayTagCount(T, 0);
	}

	InitializeTags();
	InitializeAttributes();
}

void ABSAICharacter::SetMoveIntent(const FVector2D& V, float HoldSec)
{
	MoveIntent = V;
	IntentTimeLeft = (HoldSec > 0.f) ? HoldSec : MoveHoldSec;
}

void ABSAICharacter::MoveIntentTick(float DeltaSeconds)
{
	if (!IsPossibleMove())
	{
		return;
	}

	if (IntentTimeLeft > 0.f)
	{
		IntentTimeLeft -= DeltaSeconds;
	}
	else
	{
		MoveIntent = FVector2D::ZeroVector;
	}

	// (b) 스무딩(지수 이동 평균)
	const float Alpha = 1.f - FMath::Exp(-DeltaSeconds / FMath::Max(0.001f, MoveSmoothTau));
	MoveSmoothed = FMath::Lerp(MoveSmoothed, MoveIntent, Alpha);

	// (c) 데드존
	auto DZ = [](float v, float dz = 0.10f) { return (FMath::Abs(v) < dz) ? 0.f : v; };
	const float X = DZ(MoveSmoothed.X);
	const float Y = DZ(MoveSmoothed.Y);

	// (d) 매 프레임 실제 이동 적용 (CharacterMovement 이용)
	AddMovementInput(GetActorRightVector(), X);
	AddMovementInput(GetActorForwardVector(), Y);
}

UGameplayAbility* ABSAICharacter::FindAbilityByGameplayTag(FGameplayTag AbilityTag) const
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC || !AbilityTag.IsValid()) return nullptr;

	FGameplayTagContainer Want;
	Want.AddTag(AbilityTag);
	TArray<FGameplayAbilitySpec*> Specs;
	ASC->GetActivatableGameplayAbilitySpecsByAllMatchingTags(Want, Specs);

	for (FGameplayAbilitySpec* Spec : Specs)
	{
		if (Spec && Spec->Ability)
		{
			return Spec->Ability; // 필요하면 프로젝트형 Ability로 캐스팅
		}
	}
	return nullptr;
}

float ABSAICharacter::GetCooldownNormalizedByAbilityTag(FGameplayTag AbilityTag) const
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC)
	{
		return 0.f;
	}

	UGameplayAbility* GA = FindAbilityByGameplayTag(AbilityTag);
	if (!GA)
	{
		return 0.f;
	}

	// Ability가 노출하는 CooldownTags 취득
	const FGameplayTagContainer* CooldownTags;
	CooldownTags = GA->GetCooldownTags();

	if (CooldownTags->IsEmpty())
	{
		// 쿨다운 태그 없으면 쿨다운 없음으로 간주
		return 0.f;
	}

	// 쿼리는 "EffectTags" 기준으로 만들어야 쿨다운 GE(AssetTags)에 매치된다.
	FGameplayEffectQuery Q = FGameplayEffectQuery::MakeQuery_MatchAnyEffectTags(*CooldownTags);

	TArray<TPair<float, float>> RemainAndTotal;
	RemainAndTotal = ASC->GetActiveEffectsTimeRemainingAndDuration(Q);
	if (RemainAndTotal.Num() == 0)
	{
		return 0.f;
	}

	return RemainAndTotal[0].Key / RemainAndTotal[0].Value;
}

bool ABSAICharacter::CanUseAbilityByAbilityTag(FGameplayTag AbilityTag) const
{
	// 1) 쿨다운 체크
	if (GetCooldownNormalizedByAbilityTag(AbilityTag) > 0.f)
	{
		return false;
	}

	// 2) 스태미너 vs 코스트
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC)
	{
		return false;
	}

	const float CurStamina = ASC->GetNumericAttribute(UBSHealthSet::GetStaminaAttribute());

	float Cost = 0.f;
	if (UBSAbilityDataAsset* Data = GetAbilityData(AbilityTag))
	{
		Cost = FMath::Max(0.f, Data->StaminaCost);
	}

	return (CurStamina + KINDA_SMALL_NUMBER) >= Cost;
}
