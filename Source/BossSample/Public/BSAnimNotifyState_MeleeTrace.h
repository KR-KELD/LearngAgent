// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GameplayTagContainer.h"

#include "BSAnimNotifyState_MeleeTrace.generated.h"

/**
 * 
 */
UCLASS()
class BOSSSAMPLE_API UBSAnimNotifyState_MeleeTrace : public UAnimNotifyState
{
	GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, Category = "Trace")
    FName SocketName = "";

    UPROPERTY(EditAnywhere, Category = "Trace")
    float Radius = 10.0f;

    UPROPERTY(EditAnywhere, Category = "Trace")
    float HalfHeight = 30.0f;

    UPROPERTY(EditAnywhere, Category = "Trace")
    FVector OffsetRotation = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, Category = "Trace")
    float OffsetDistance = 0.0f;

    UPROPERTY(EditAnywhere, Category = "Trace")
    FGameplayTag GameplayTag;

    virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration) override;
    virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation) override;
};
