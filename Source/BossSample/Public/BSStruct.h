// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

#include "BSStruct.generated.h"


USTRUCT(BlueprintType)
struct BOSSSAMPLE_API FBSDamageParams
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Damage = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float APScale = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) 
    float CritChance = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) 
    float CritMult = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) 
    float BonusFlat = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float FinalMult = 1.f;

    // Damage.Type.* (可记, True搁 规绢 公矫)
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FGameplayTag DamageTypeTag;
};