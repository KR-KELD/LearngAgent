// Fill out your copyright notice in the Description page of Project Settings.


#include "BSUtil.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "BSGameplayTags.h"

void UBSUtil::ApplyExecDamageToTargetData(UAbilitySystemComponent* SourceASC, const FGameplayAbilityTargetDataHandle& TargetData, TSubclassOf<UGameplayEffect> DamageExec, const FBSDamageParams& Params, const FHitResult& OptionalHit)
{
    if (!SourceASC || !DamageExec)
    {
        return;
    }

    // Spec + SetByCaller
    FGameplayEffectContextHandle Ctx = SourceASC->MakeEffectContext();
    Ctx.AddHitResult(OptionalHit);

    Ctx.AddSourceObject(SourceASC->GetAvatarActor());

    FGameplayEffectSpecHandle SH = SourceASC->MakeOutgoingSpec(DamageExec, 1, Ctx);
    if (!SH.IsValid())
    {
        return;
    }

    FGameplayEffectSpec& Spec = *SH.Data.Get();
    Spec.SetSetByCallerMagnitude(BSGameplayTags::SetByCaller_Damage, Params.Damage);
    Spec.SetSetByCallerMagnitude(BSGameplayTags::SetByCaller_APScale, Params.APScale);
    Spec.SetSetByCallerMagnitude(BSGameplayTags::SetByCaller_BonusFlat, Params.BonusFlat);
    Spec.SetSetByCallerMagnitude(BSGameplayTags::SetByCaller_FinalMult, Params.FinalMult);

    if (Params.DamageTypeTag.IsValid())
    {
        Spec.AddDynamicAssetTag(Params.DamageTypeTag);
    }

    // TargetData 전체에서 액터 추출 (Hit/ActorArray 모두 커버)
    TArray<AActor*> Targets = UAbilitySystemBlueprintLibrary::GetActorsFromTargetData(TargetData, /*IndexFilter=*/0);

    // 중복 제거(선택)
    TSet<AActor*> UniqueTargets(Targets);

    for (AActor* Tgt : UniqueTargets)
    {
        if (!IsValid(Tgt))
        {
            continue;
        }

        if (UAbilitySystemComponent* TgtASC = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Tgt))
        {
            TgtASC->ApplyGameplayEffectSpecToSelf(Spec);
        }
    }
}
