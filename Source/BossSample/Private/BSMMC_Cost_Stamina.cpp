// Fill out your copyright notice in the Description page of Project Settings.


#include "BSMMC_Cost_Stamina.h"

#include "GameplayTagContainer.h"
#include "BSGameplayAbility.h"
#include "BSAbilityDataAsset.h"

UBSMMC_Cost_Stamina::UBSMMC_Cost_Stamina()
{
}

float UBSMMC_Cost_Stamina::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
    float BaseCost = 0.f;

    if (const UGameplayAbility* GA = Spec.GetContext().GetAbilityInstance_NotReplicated())
    {
        if (const UBSGameplayAbility* BSGA = Cast<UBSGameplayAbility>(GA))
        {
            if (const UBSAbilityDataAsset* Data = BSGA->ResolveAbilityDataChecked())
            {
                BaseCost = Data->StaminaCost; // DataAsset ±âº»°ª
            }
        }
    }

    return -BaseCost;
}
