// Fill out your copyright notice in the Description page of Project Settings.


#include "BSExec_Damage.h"

#include "BSCombatSet.h"  // AttackPower
#include "BSHealthSet.h"  // Defense, Health
#include "BSGameplayTags.h"
#include "BSAbilitySystemComponent.h"
#include "BSCharacterBase.h"

// DECLARE 한 것을 여기서 DEFINE
FBSAttrCapture::FBSAttrCapture()
{
    AttackPowerDef = FGameplayEffectAttributeCaptureDefinition(
        UBSCombatSet::GetAttackPowerAttribute(),
        EGameplayEffectAttributeCaptureSource::Source,
        /*bSnapshot*/ false);

    CritChanceDef = FGameplayEffectAttributeCaptureDefinition(
        UBSCombatSet::GetCritChanceAttribute(),
        EGameplayEffectAttributeCaptureSource::Source,
        /*bSnapshot*/ false);

    CritMultDef = FGameplayEffectAttributeCaptureDefinition(
        UBSCombatSet::GetCritMultAttribute(),
        EGameplayEffectAttributeCaptureSource::Source,
        /*bSnapshot*/ false);

    DefenseDef = FGameplayEffectAttributeCaptureDefinition(
        UBSHealthSet::GetDefenseAttribute(),
        EGameplayEffectAttributeCaptureSource::Target,
        /*bSnapshot*/ false);
}

UBSExec_Damage::UBSExec_Damage()
{
    const FBSAttrCapture& Caps = GetCaptures();
    RelevantAttributesToCapture.Add(Caps.AttackPowerDef);
    RelevantAttributesToCapture.Add(Caps.CritChanceDef);
    RelevantAttributesToCapture.Add(Caps.CritMultDef);
    RelevantAttributesToCapture.Add(Caps.DefenseDef);
}

const FBSAttrCapture& UBSExec_Damage::GetCaptures()
{
    static FBSAttrCapture S; // 전역 초기화 순서 문제 회피
    return S;
}

void UBSExec_Damage::Execute_Implementation(
    const FGameplayEffectCustomExecutionParameters& P,
    FGameplayEffectCustomExecutionOutput& Out) const
{
    const UAbilitySystemComponent* SourceASC = P.GetSourceAbilitySystemComponent();
    const UAbilitySystemComponent* TargetASC = P.GetTargetAbilitySystemComponent();

    ABSCharacterBase* Attacker = SourceASC ? Cast<ABSCharacterBase>(SourceASC->GetAvatarActor()) : nullptr;
    ABSCharacterBase* Defender = TargetASC ? Cast<ABSCharacterBase>(TargetASC->GetAvatarActor()) : nullptr;

    const bool bServer = SourceASC && SourceASC->GetOwnerRole() == ROLE_Authority;
    if (!bServer)
    {
        return;
    }

    const FBSAttrCapture& Caps = GetCaptures();
    const FGameplayEffectSpec& Spec = P.GetOwningSpec();

    FGameplayTagContainer InvincibleTags;
    InvincibleTags.AddTag(BSGameplayTags::Status_Invincible);
    if (TargetHasAnyTags(P, Spec, InvincibleTags))
    {
#if !UE_BUILD_SHIPPING
        UE_LOG(LogTemp, Verbose, TEXT("[Exec_Damage] Skipped by Status.Invincible"));
#endif
		Defender->OnDodgeSuccess.Broadcast(Defender);
        return; // 피해 0
    }

    FAggregatorEvaluateParameters Eval;
    Eval.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
    Eval.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

    // === SetByCaller ===
    // 데미지
    const float InDamage = Spec.GetSetByCallerMagnitude(BSGameplayTags::SetByCaller_Damage, false, 0.f);
	// 공격력 계수
    const float APScale = Spec.GetSetByCallerMagnitude(BSGameplayTags::SetByCaller_APScale, false, 1.f);
	// 고정 추가 데미지
    const float BonusFlat = Spec.GetSetByCallerMagnitude(BSGameplayTags::SetByCaller_BonusFlat, false, 0.f);
	// 최종 배율
    const float FinalMult = Spec.GetSetByCallerMagnitude(BSGameplayTags::SetByCaller_FinalMult, false, 1.f);

    // === 캡처 값 ===
    float AP = 0.f;
    float DEF = 0.f;
	float CritChance = 0.f;
	float CritMult = 1.f;
    P.AttemptCalculateCapturedAttributeMagnitude(Caps.AttackPowerDef, Eval, AP);
    P.AttemptCalculateCapturedAttributeMagnitude(Caps.DefenseDef, Eval, DEF);
    P.AttemptCalculateCapturedAttributeMagnitude(Caps.CritChanceDef, Eval, CritChance);
    P.AttemptCalculateCapturedAttributeMagnitude(Caps.CritMultDef, Eval, CritMult);

    // === 타입 분기 (True만 방어 무시) ===
    const bool bTrueDamage = Spec.GetDynamicAssetTags().HasTagExact(BSGameplayTags::Damage_Type_True);

    // === 공식 ===
    float Base = FMath::Max(0.f, InDamage + (AP * APScale) + BonusFlat);
    const float Mitig = bTrueDamage ? 0.f : (DEF / (DEF + KArmor));
    float AfterArmor = Base * (1.f - FMath::Clamp(Mitig, 0.f, MaxMitigate));

    // === 치명 ===
    bool bCrit = (CritChance > 0.f) && (FMath::FRand() < CritChance);
    float Final = FMath::Max(MinDamage, AfterArmor) * (bCrit ? FMath::Max(1.f, CritMult) : 1.f);
    Final *= FMath::Max(0.f, FinalMult);

    FGameplayTagContainer BlockingTags;
    BlockingTags.AddTag(BSGameplayTags::State_Action_Block);

    const bool bIsBlocking = TargetHasAnyTags(P, Spec, BlockingTags);
    if (bIsBlocking)
    {
        const float BlockPct = 0.6f;
        const float BlockCone = 100.0f;
        if (IsInFrontCone(P, BlockCone, true))
        {
            Final *= FMath::Clamp(1.f - BlockPct, 0.f, 1.f);
#if !UE_BUILD_SHIPPING
            UE_LOG(LogTemp, Verbose, TEXT("[Exec_Damage] Blocked From Front: -%.0f%%"), BlockPct * 100.f);
#endif
            Defender->OnBlockSuccess.Broadcast(Defender);
        }
    }

    // === 적용 ===
    Out.AddOutputModifier(FGameplayModifierEvaluatedData(
        UBSHealthSet::GetHealthAttribute(),
        EGameplayModOp::Additive,
        -Final));

	Attacker->OnAttackLanded.Broadcast(Attacker, Final);

#if !UE_BUILD_SHIPPING
    UE_LOG(LogTemp, Verbose,
        TEXT("[Exec_Damage] In=%.1f AP=%.1f(APx%.2f) DEF=%.1f True=%d Base=%.1f AfterAr=%.1f Crit=%d x%.2f Final=%.1f"),
        InDamage, AP, APScale, DEF, bTrueDamage, Base, AfterArmor, bCrit, CritMult, Final);
#endif
}

bool UBSExec_Damage::TargetHasAnyTags(const FGameplayEffectCustomExecutionParameters& P, const FGameplayEffectSpec& Spec, const FGameplayTagContainer& Tags) const
{
    const UAbilitySystemComponent* TargetASC = P.GetTargetAbilitySystemComponent();
    if (TargetASC && TargetASC->HasAnyMatchingGameplayTags(Tags))
    {
        return true;
    }

    return false;
}

bool UBSExec_Damage::TargetHasAllTags(const FGameplayEffectCustomExecutionParameters& P, const FGameplayEffectSpec& Spec, const FGameplayTagContainer& Tags) const
{
    const UAbilitySystemComponent* TargetASC = P.GetTargetAbilitySystemComponent();
    if (TargetASC && TargetASC->HasAllMatchingGameplayTags(Tags))
    {
        return true;
    }

    return false;
}

bool UBSExec_Damage::ComputeDirTargetToSource(const FGameplayEffectCustomExecutionParameters& P, FVector& OutDirWorld) const
{
    OutDirWorld = FVector::ZeroVector;

    const UAbilitySystemComponent* TargetASC = P.GetTargetAbilitySystemComponent();
    const UAbilitySystemComponent* SourceASC = P.GetSourceAbilitySystemComponent();
    const AActor* Target = TargetASC ? TargetASC->GetAvatarActor_Direct() : nullptr;
    const AActor* Source = SourceASC ? SourceASC->GetAvatarActor_Direct() : nullptr;
    if (!Target || !Source)
    {
        return false;
    }

    OutDirWorld = (Source->GetActorLocation() - Target->GetActorLocation());
    if (OutDirWorld.IsNearlyZero())
    {
        return false;
    }

    OutDirWorld.Normalize();
    return true;
}

bool UBSExec_Damage::IsInFrontCone(const FGameplayEffectCustomExecutionParameters& P, float ConeDegrees, bool bHorizontalOnly) const
{
    const UAbilitySystemComponent* TargetASC = P.GetTargetAbilitySystemComponent();
    const UAbilitySystemComponent* SourceASC = P.GetSourceAbilitySystemComponent();
    const AActor* Target = TargetASC ? TargetASC->GetAvatarActor_Direct() : nullptr;
    const AActor* Source = SourceASC ? SourceASC->GetAvatarActor_Direct() : nullptr;
    if (!Target || !Source)
    {
        return false;
    }

    FVector Delta = Source->GetActorLocation() - Target->GetActorLocation();
    if (bHorizontalOnly)
    {
        Delta.Z = 0.f;
    }

    if (Delta.IsNearlyZero())
    {
        return true;
    }

    // 타겟의 로컬 기준(전방=X+)로 회전 해제
    const FVector Local = Target->GetActorRotation().UnrotateVector(Delta);
    FVector DirLocal = Local;
    if (bHorizontalOnly)
    {
        DirLocal.Z = 0.f;
    }
    DirLocal.Normalize();

    const float Half = FMath::Max(0.f, ConeDegrees) * 0.5f;
    const float CosHalf = FMath::Cos(FMath::DegreesToRadians(Half));

    // 전방(X+)와의 내적이 임계값 이상이면 콘 내부
    const float Dot = FVector::DotProduct(DirLocal, FVector::ForwardVector); // (1,0,0)
    return Dot >= CosHalf;
}
