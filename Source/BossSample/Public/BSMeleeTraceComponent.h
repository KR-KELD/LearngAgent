// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"

#include "BSMeleeTraceComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BOSSSAMPLE_API UBSMeleeTraceComponent : public UActorComponent
{
	GENERATED_BODY()

public:
    UBSMeleeTraceComponent();

	virtual void BeginPlay() override;

public:

    void StartTrace(FName InSocketName, float InRadius, float InHalfHeight, FGameplayTag InGameplayTag, FVector InOffsetRotation = FVector::ZeroVector, float InOffsetDistance = 0.0f);
    void StopTrace();
    void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UFUNCTION(Server, Reliable)
    void Server_ReportMeleeHits(const TArray<FHitResult>& InHits, const FGameplayTag& InGameplayTag);

private:
    FGameplayTag GameplayTag;
    FVector LastSocketLocation;
    FVector OffsetRotation;
	float OffsetDistance;
    FName SocketName;
    float Radius;
    float HalfHeight;

    TMap<TWeakObjectPtr<AActor>, FHitResult> FirstHitsThisSwing;
    bool bTracing = false;

    void PerformSweep();
};
