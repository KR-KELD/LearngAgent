// Fill out your copyright notice in the Description page of Project Settings.


#include "BSMMC_Cooldown.h"

#include "BSGameplayAbility.h"
#include "BSAbilityDataAsset.h"
#include "GameplayTagContainer.h"

UBSMMC_Cooldown::UBSMMC_Cooldown()
{
}

float UBSMMC_Cooldown::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
    // 1) DataAsset ±âº» Äð´Ù¿î
    float BaseCD = 0.f;

    if (const UGameplayAbility* GA = Spec.GetContext().GetAbilityInstance_NotReplicated())
    {
        if (const UBSGameplayAbility* BSGA = Cast<UBSGameplayAbility>(GA))
        {
            if (const UBSAbilityDataAsset* Data = BSGA->ResolveAbilityDataChecked())
            {
                BaseCD = Data->CooldownTime;
            }
        }
    }

    return BaseCD;
}
