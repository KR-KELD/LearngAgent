// Fill out your copyright notice in the Description page of Project Settings.


#include "BSMeleeTraceComponent.h"
#include "DrawDebugHelpers.h"
#include "BSCharacterBase.h"
#include "BSAbilitySystemComponent.h"
#include "Kismet/GameplayStatics.h"
#include "BSGameplayTags.h"
#include "BSUtil.h"
#include "GameplayEffect.h"
#include "BSDeveloperSettings.h"

UBSMeleeTraceComponent::UBSMeleeTraceComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UBSMeleeTraceComponent::BeginPlay()
{
	Super::BeginPlay();
    SetComponentTickEnabled(false);
}

void UBSMeleeTraceComponent::StartTrace(FName InSocketName, float InRadius, float InHalfHeight, FGameplayTag InGameplayTag, FVector InOffsetRotation, float InOffsetDistance)
{
    ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
    if (!OwnerChar)
    {
        return;
    }

    if (!OwnerChar->IsLocallyControlled() && !OwnerChar->HasAuthority())
    {
        return;
    }

	GameplayTag = InGameplayTag;
    SocketName = InSocketName;
    Radius = InRadius;
    HalfHeight = InHalfHeight;
	OffsetRotation = InOffsetRotation;
	OffsetDistance = InOffsetDistance;
    bTracing = true;
    FirstHitsThisSwing.Empty();
    LastSocketLocation = OwnerChar->GetMesh()->GetSocketLocation(SocketName);
    SetComponentTickEnabled(true);
}

void UBSMeleeTraceComponent::StopTrace()
{
    ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
    if (!OwnerChar)
    {
        return;
    }

    if (!OwnerChar->IsLocallyControlled() && !OwnerChar->HasAuthority())
    {
        return;
    }

    if (FirstHitsThisSwing.Num() > 0)
    {
        TArray<FHitResult> SendHits;
        FirstHitsThisSwing.GenerateValueArray(SendHits);
        Server_ReportMeleeHits(SendHits, GameplayTag);
    }

    bTracing = false;
    SetComponentTickEnabled(false);
    FirstHitsThisSwing.Empty();
}

void UBSMeleeTraceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (bTracing)
    {
        PerformSweep();
    }
}

void UBSMeleeTraceComponent::Server_ReportMeleeHits_Implementation(const TArray<FHitResult>& InHits, const FGameplayTag& InGameplayTag)
{
    ABSCharacterBase* OwnerChar = Cast<ABSCharacterBase>(GetOwner());
    if (!OwnerChar)
    {
        UE_LOG(LogTemp, Warning, TEXT("Server_ReportMeleeHits: Owner character is not valid!"));
        return;
    }

    UAbilitySystemComponent* ASC = OwnerChar->GetAbilitySystemComponent();
    if (!ASC)
    {
        UE_LOG(LogTemp, Warning, TEXT("Server_ReportMeleeHits: AbilitySystemComponent is not valid!"));
        return;
    }

    // --- 간단 유효성 체크
    const float MaxReportDist = 3000.f;   // 말도 안 되는 리치 차단
    const bool  bDoLOSCheck = false;    // 필요하면 true로 켜라

    FGameplayAbilityTargetDataHandle TDH;
    const FHitResult* FirstValidHit = nullptr;

    for (const FHitResult& HR : InHits)
    {
        AActor* Tgt = HR.GetActor();
        if (!IsValid(Tgt) || Tgt == OwnerChar)
        {
            continue;
        }

        // 거리 검증
        const float Dist = FVector::Dist(OwnerChar->GetActorLocation(), HR.ImpactPoint);
        if (Dist > MaxReportDist)
        {
            continue;
        }

        // (옵션) 가시선 검증
        if (bDoLOSCheck)
        {
            FHitResult LOS;
            FCollisionQueryParams QP(SCENE_QUERY_STAT(MeleeLOS), /*bTraceComplex=*/false, OwnerChar);
            if (!GetWorld()->LineTraceSingleByChannel(LOS, OwnerChar->GetActorLocation(), HR.ImpactPoint, ECC_Visibility, QP))
            {
                continue; // 가시선이 막혔거나 실패
            }

            if (LOS.GetActor() && LOS.GetActor() != Tgt)
            {
                continue;
            }
        }

        // TargetData에 그대로 HitResult 추가 (복사)
        TDH.Add(new FGameplayAbilityTargetData_SingleTargetHit(HR));
        if (!FirstValidHit) FirstValidHit = &HR;

        // (선택) 여기서 즉시 히트 이펙트를 쏘고 싶으면 GameplayCue 실행:
        // UAbilitySystemBlueprintLibrary::SendGameplayCueEvent(Tgt, BSGameplayTags::Cue_Hit_Melee, FGameplayCueParameters(HR));
    }

    if (TDH.Num() == 0)
    {
        // 유효한 히트 없음
        return;
    }

    // --- 데미지 적용: Exec_Damage 파이프(헬퍼)로 통일
    FBSDamageParams P;
    P.Damage = 0.f;
    P.APScale = 1.f;
    // Crit, Bonus 등은 Exec에서 Attribute 캡처로 처리하거나, 캐스트 가변이면 SetByCaller로 주입

    // 전역 설정(DeveloperSettings)에서 공용 DamageExec GE를 가져와 적용
    TSubclassOf<UGameplayEffect> DamageGE = UBSDeveloperSettings::GetDamageExecClass(); // 네가 만든 Settings 사용
    if (!DamageGE)
    {
        UE_LOG(LogTemp, Warning, TEXT("Server_ReportMeleeHits: Damage GE not set in CombatSettings"));
        return;
    }

    UBSUtil::ApplyExecDamageToTargetData(
        Cast<UAbilitySystemComponent>(ASC), // Source
        TDH,                                // Targets(검증 통과한 모든 히트)
        DamageGE,                           // 공용 GE_DamageExec
        P,
        *FirstValidHit                       // 첫 유효 히트만 컨텍스트에 추가(임팩트 위치/노멀 포함)
    );

    // (선택) 기존 이벤트 브로드캐스트가 필요하면 여기서 InGameplayTag로 전파
    // for (const FHitResult& HR : InHits) { ... }
}

//void UBSMeleeTraceComponent::Server_ReportMeleeHits_Implementation(const TArray<AActor*>& InHitActors, const FGameplayTag& InGameplayTag)
//{
//    ABSCharacterBase* OwnerChar = Cast<ABSCharacterBase>(GetOwner());
//    if (!OwnerChar)
//    {
//        UE_LOG(LogTemp, Warning, TEXT("UBSMeleeTraceComponent::PerformSweep: Owner character is not valid!"));
//        return;
//    }
//
//    UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(OwnerChar->GetAbilitySystemComponent());
//    if (!ASC)
//    {
//        UE_LOG(LogTemp, Warning, TEXT("UBSMeleeTraceComponent::PerformSweep: AbilitySystemComponent is not valid!"));
//        return;
//    }
//
//    for (AActor* HitActor : InHitActors)
//    {
//        if (HitActor)
//        {
//            FGameplayEventData EventData;
//            EventData.EventTag = InGameplayTag;
//            EventData.Instigator = OwnerChar;
//            EventData.Target = HitActor;
//            EventData.ContextHandle = ASC->MakeEffectContext();
//            EventData.ContextHandle.AddSourceObject(OwnerChar);
//            EventData.ContextHandle.AddInstigator(OwnerChar->GetController(), OwnerChar);
//
//            ASC->HandleGameplayEvent(InGameplayTag, &EventData);
//        }
//    }
//}

void UBSMeleeTraceComponent::PerformSweep()
{
    ABSCharacterBase* OwnerChar = Cast<ABSCharacterBase>(GetOwner());
    if (!OwnerChar)
    {
		UE_LOG(LogTemp, Warning, TEXT("UBSMeleeTraceComponent::PerformSweep: Owner character is not valid!"));
        return;
    }

	UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(OwnerChar->GetAbilitySystemComponent());
    if (!ASC)
    {
        UE_LOG(LogTemp, Warning, TEXT("UBSMeleeTraceComponent::PerformSweep: AbilitySystemComponent is not valid!"));
        return;
	}

    FVector CurrentRotation = OwnerChar->GetMesh()->GetSocketRotation(SocketName).RotateVector(OffsetRotation);
    FVector CurrentLocation = OwnerChar->GetMesh()->GetSocketLocation(SocketName) + CurrentRotation * OffsetDistance;
    FQuat Rotation = FQuat::Identity;

    FCollisionShape Capsule = FCollisionShape::MakeCapsule(Radius, HalfHeight);
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(OwnerChar);

    TArray<FHitResult> Hits;
    GetWorld()->SweepMultiByChannel(
        Hits,
        LastSocketLocation,
        CurrentLocation,
        Rotation,
        ECC_Pawn,
        Capsule,
        Params
    );

    for (const FHitResult& Hit : Hits)
    {
        AActor* HitActor = Hit.GetActor();
        if (!HitActor || HitActor == OwnerChar)
        {
			continue;
        }

        if (!FirstHitsThisSwing.Contains(HitActor))
        {
            FirstHitsThisSwing.Add(HitActor, Hit);
        }
    }

    //DrawDebugCapsule(GetWorld(), CurrentLocation, HalfHeight, Radius, Rotation, FColor::Red, false, 0.1f);
    LastSocketLocation = CurrentLocation;
}
