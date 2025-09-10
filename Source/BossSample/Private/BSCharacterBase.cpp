// Fill out your copyright notice in the Description page of Project Settings.


#include "BSCharacterBase.h"

#include "Net/UnrealNetwork.h"
#include "BSAbilityDataAsset.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BSAbilitySystemComponent.h"
#include "BSGameMode.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "BSHealthSet.h"


// Sets default values
ABSCharacterBase::ABSCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ABSCharacterBase::BeginPlay()
{
	Super::BeginPlay();

}

void ABSCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}

void ABSCharacterBase::UnPossessed()
{
	Super::UnPossessed();

    OnAttackLanded.Clear();
    OnBlockSuccess.Clear();
    OnDodgeSuccess.Clear();
    OnAttack.Clear();
    OnBlock.Clear();
    OnDodge.Clear();
}

void ABSCharacterBase::InitializeAbilities()
{
    if (!HasAuthority())
    {
        return;
	}

	UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent());
	if (!ASC)
	{
		UE_LOG(LogTemp, Warning, TEXT("ABSCharacterBase::InitializeAbilities: AbilitySystemComponent is not valid!"));
		return;
	}

	for (UBSAbilityDataAsset* AbilityData : AbilityDatas)
	{
		if (!AbilityData)
		{
			UE_LOG(LogTemp, Warning, TEXT("ABSCharacterBase::InitializeAbilities: Invalid AbilityDataAsset!"));
			continue;
		}

		FGameplayAbilitySpec Spec(AbilityData->AbilityClass, 1);
		ASC->GiveAbility(Spec);
	}
}

void ABSCharacterBase::InitializeEffects()
{
    UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent());
    if (!ASC)
    {
        UE_LOG(LogTemp, Warning, TEXT("ABSCharacterBase::InitializeAbilities: AbilitySystemComponent is not valid!"));
        return;
    }
 
    for (TSubclassOf<UGameplayEffect> GE : DefaultEffects)
    {
        if (GE)
        {
            const FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(GE, 1.0f, ASC->MakeEffectContext());
            ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
		}
    }
}

void ABSCharacterBase::InitializeTags()
{
    UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent());
    if (!ASC)
    {
        UE_LOG(LogTemp, Warning, TEXT("ABSCharacterBase::InitializeAbilities: AbilitySystemComponent is not valid!"));
        return;
    }

    ASC->SetExclusiveState(BSGameplayTags::State_Action, BSGameplayTags::State_Action_Idle);
    ASC->SetExclusiveState(BSGameplayTags::State_Vital, BSGameplayTags::State_Vital_Alive);

    for (const FGameplayTag& Tag : DefaultTags)
    {
        if (Tag.IsValid())
        {
            ASC->AddLooseGameplayTag(Tag);
        }
	}
}

void ABSCharacterBase::OnDeath()
{
    UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent());
    if (!ASC)
    {
        UE_LOG(LogTemp, Warning, TEXT("ABSCharacterBase::InitializeAbilities: AbilitySystemComponent is not valid!"));
        return;
    }

	ASC->SetExclusiveState(BSGameplayTags::State_Vital, BSGameplayTags::State_Vital_Dead);
}

void ABSCharacterBase::DoMove(float Right, float Forward)
{
    if (!GetController())
    {
        UE_LOG(LogTemp, Warning, TEXT("ABSCharacterBase::DoMove: Controller is not valid!"));
        return;
    }

    if (!IsPossibleMove())
    {
        return;
    }

    const FRotator Rotation = GetController()->GetControlRotation();
    const FRotator YawRotation(0, Rotation.Yaw, 0);

    const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    AddMovementInput(ForwardDirection, Forward);
    AddMovementInput(RightDirection, Right);
}

void ABSCharacterBase::DoLook(float Yaw, float Pitch)
{
    if (!GetController())
    {
        UE_LOG(LogTemp, Warning, TEXT("ABSPlayerCharacter::DoLook: Controller is not valid!"));
        return;
    }

    AddControllerYawInput(-Yaw);
    AddControllerPitchInput(Pitch);
}

void ABSCharacterBase::DoAttack()
{
    SendAbilityInputEvent(BSGameplayTags::Event_Input_Attack);
}

void ABSCharacterBase::DoBlock()
{
    SendAbilityInputEvent(BSGameplayTags::Event_Input_Block);
}

void ABSCharacterBase::DoDodge()
{
    SendAbilityInputEvent(BSGameplayTags::Event_Input_Dodge);
}

void ABSCharacterBase::SendAbilityInputEvent(const FGameplayTag& EventTag, float Magnitude)
{
    UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
    if (!ASC || !EventTag.IsValid())
    {
        return;
    }

    const bool bPredict = IsLocallyControlled();
    FScopedPredictionWindow Pred(ASC, bPredict);

    FGameplayEventData Payload;
    Payload.EventTag = EventTag;
    Payload.Instigator = this;
    Payload.Target = this;
    Payload.EventMagnitude = Magnitude;

    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, EventTag, Payload);
}

void ABSCharacterBase::Multicast_OnDeath_Implementation()
{
    // 이동/입력 막기
    if (UCharacterMovementComponent* Move = GetCharacterMovement())
    {
        Move->DisableMovement();
        Move->StopMovementImmediately();
    }

    // 캡슐 충돌로 히트 막거나, 적당히 조정
    if (UCapsuleComponent* Cap = GetCapsuleComponent())
    {
        Cap->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }

    // 컨트롤 입력 차단 (플레이어일 때)
    if (AController* C = GetController())
    {
        if (APlayerController* PC = Cast<APlayerController>(C))
        {
            PC->SetIgnoreMoveInput(true);
            PC->SetIgnoreLookInput(true);
        }
    }

    // 필요하면 여기서 Death 몽타주/사운드 재생 가능(지금은 생략)
}

UAbilitySystemComponent* ABSCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UBSAbilityDataAsset* ABSCharacterBase::GetAbilityData(FGameplayTag InGameplayTag) const
{
	for (UBSAbilityDataAsset* Data : AbilityDatas)
	{
		if (!Data)
		{
			continue;
		}

		if (Data->AbilityTag == InGameplayTag)
		{
			return Data;
		}
	}

	return nullptr;
}

void ABSCharacterBase::InitializeAbilitySystem()
{
    if (!HasAuthority())
    {
        return;
    }

    UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent());
    if (!ASC)
    {
        UE_LOG(LogTemp, Warning, TEXT("ABSPlayerCharacter::InitializeAbilitySystem: AbilitySystemComponent is not valid!"));
        return;
    }

    ASC->SetExclusiveState(BSGameplayTags::State_Action, BSGameplayTags::State_Action_Idle);
}

bool ABSCharacterBase::IsPossibleMove()
{
    if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
    {
        // 이동 불가 조건들
        if (ASC->HasMatchingGameplayTag(BSGameplayTags::Status_MovementBlocked))
        {
            return false;
        }

        if (ASC->HasMatchingGameplayTag(BSGameplayTags::State_Control_Stun))
        {
            return false;
        }

        if (ASC->HasMatchingGameplayTag(BSGameplayTags::State_Vital_Dead))
        {
            return false;
        }
    }

    return true;
}

void ABSCharacterBase::SetMoveLock(bool bLock)
{
    if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
    {
        if (bLock)
        {
            ASC->AddLooseGameplayTag(BSGameplayTags::Status_MovementBlocked);
        }
        else
        {
            ASC->RemoveLooseGameplayTag(BSGameplayTags::Status_MovementBlocked);
        }
    }
}

bool ABSCharacterBase::IsDie() const
{
    return AbilitySystemComponent && AbilitySystemComponent->HasMatchingGameplayTag(BSGameplayTags::State_Vital_Dead);
}

UAnimMontage* ABSCharacterBase::GetHitReactMontage()
{
    UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
    if (!ASC)
    {
        return nullptr;
    }

    // 현재 보유 태그 스냅샷
    FGameplayTagContainer OwnedTags;
    ASC->GetOwnedGameplayTags(OwnedTags);

    // 맵에서 유효한 몽타주 찾는 헬퍼
    auto FindMontageByTag = [&](const FGameplayTag& Tag) -> UAnimMontage*
        {
            if (!Tag.IsValid())
            {
                return nullptr;
            }

            if (UAnimMontage** Found = HitReactionMontageMap.Find(Tag))
            {
                if (IsValid(*Found))
                {
                    return *Found;
                }
            }
            return nullptr;
        };

    // ─────────────────────────────────────
    // 우선순위 후보 구성
    // 추천 우선순위: Vital.Die > Control.Stun > Movement.Airborne > Action.Hit
    // ─────────────────────────────────────
    TArray<FGameplayTag> Candidates;

    // 1) Die
    if (OwnedTags.HasTag(BSGameplayTags::State_Vital_Dead))
    {
        Candidates.Add(BSGameplayTags::State_Vital_Dead);
    }

    // 2) Stun
    if (OwnedTags.HasTag(BSGameplayTags::State_Control_Stun))
    {
        Candidates.Add(BSGameplayTags::State_Control_Stun);
    }

    // 3) Airborne
    if (OwnedTags.HasTag(BSGameplayTags::State_Movement_Airborne))
    {
        Candidates.Add(BSGameplayTags::State_Movement_Airborne);
    }

    // 4) 상황별 세분화가 필요하면 여기에 더 추가:
    //    - Block 중 피격: State.Action.Block
    //    - Attack 중 피격: State.Action.Attack
    //    위 상태별 히트 리액션을 따로 쓰고 싶다면 아래 주석 해제.

    if (OwnedTags.HasTag(BSGameplayTags::State_Action_Block))
    {
        Candidates.Add(BSGameplayTags::State_Action_Block);
    }

    /*
    if (OwnedTags.HasTag(BSGameplayTags::State_Action_Attack))
    {
        Candidates.Add(BSGameplayTags::State_Action_Attack);
    }
    */

    // 5) 마지막 기본 히트 리액션
    Candidates.Add(BSGameplayTags::State_Action_Hit);

    // ─────────────────────────────────────
    // 순서대로 탐색
    // ─────────────────────────────────────
    for (const FGameplayTag& T : Candidates)
    {
        if (UAnimMontage* M = FindMontageByTag(T))
        {
            return M;
        }
    }

    // 최종 폴백
    if (UAnimMontage* Fallback = FindMontageByTag(BSGameplayTags::State_Action_Hit))
    {
        return Fallback;
    }

    return nullptr;
}

void ABSCharacterBase::NotifyOnAttack(ABSCharacterBase* InCharacter)
{
    OnAttack.Broadcast(InCharacter);
}

void ABSCharacterBase::NotifyOnBlock(ABSCharacterBase* InCharacter)
{
    OnBlock.Broadcast(InCharacter);
}

void ABSCharacterBase::NotifyOnDodge(ABSCharacterBase* InCharacter)
{
    OnDodge.Broadcast(InCharacter);
}
