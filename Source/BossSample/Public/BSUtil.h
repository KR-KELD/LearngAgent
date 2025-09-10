// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Abilities/GameplayAbilityTargetTypes.h"
#include "BSStruct.h"

#include "BSUtil.generated.h"

class UAbilitySystemComponent;
class UGameplayEffect;


UCLASS()
class BOSSSAMPLE_API UBSUtil : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:

    UFUNCTION(BlueprintCallable, Category = "BS|Combat")
    static void ApplyExecDamageToTargetData(UAbilitySystemComponent* SourceASC,
        const FGameplayAbilityTargetDataHandle& TargetData,
        TSubclassOf<UGameplayEffect> DamageExec,
        const FBSDamageParams& Params,
        const FHitResult& OptionalHit);
};
