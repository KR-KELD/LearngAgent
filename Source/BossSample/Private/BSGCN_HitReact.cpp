// Fill out your copyright notice in the Description page of Project Settings.


#include "BSGCN_HitReact.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "BSCharacterBase.h"

UBSGCN_HitReact::UBSGCN_HitReact()
{
	//GameplayCueTag = BSGameplayTags::GameplayCue_Hit;
}

bool UBSGCN_HitReact::OnExecute_Implementation(AActor* Target, const FGameplayCueParameters& Parameters) const
{
    ABSCharacterBase* Character = Cast<ABSCharacterBase>(Target);
    if (!Character)
    {
        return false;
    }

    UAnimMontage* MontageToPlay = Character->GetHitReactMontage();
    if (!MontageToPlay)
    {
        return false;
    }

    if (MontageToPlay && Character->GetMesh())
    {
        if (UAnimInstance* AnimInstance = Character->GetMesh()->GetAnimInstance())
        {
            AnimInstance->Montage_Play(MontageToPlay);
        }
    }

	return true;
}
