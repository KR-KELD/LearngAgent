// Fill out your copyright notice in the Description page of Project Settings.


#include "BSAnimNotify_GameplayEvent.h"
#include "AbilitySystemBlueprintLibrary.h"

void UBSAnimNotify_GameplayEvent::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
    if (!MeshComp)
    {
        return;
    }

    AActor* Owner = MeshComp->GetOwner();
    if (!Owner || !EventTag.IsValid())
    {
        return;
    }

    FGameplayEventData Data;
    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Owner, EventTag, Data);
}
