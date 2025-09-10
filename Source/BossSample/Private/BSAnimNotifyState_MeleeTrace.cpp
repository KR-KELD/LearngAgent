// Fill out your copyright notice in the Description page of Project Settings.


#include "BSAnimNotifyState_MeleeTrace.h"
#include "BSMeleeTraceComponent.h"

void UBSAnimNotifyState_MeleeTrace::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration)
{
	if (MeshComp)
	{
		UBSMeleeTraceComponent* TraceComponent = MeshComp->GetOwner()->FindComponentByClass<UBSMeleeTraceComponent>();
		if (TraceComponent)
		{
			TraceComponent->StartTrace(SocketName, Radius, HalfHeight, GameplayTag, OffsetRotation, OffsetDistance);
		}
	}
}

void UBSAnimNotifyState_MeleeTrace::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	if (MeshComp)
	{
		UBSMeleeTraceComponent* TraceComponent = MeshComp->GetOwner()->FindComponentByClass<UBSMeleeTraceComponent>();
		if (TraceComponent)
		{
			TraceComponent->StopTrace();
		}
	}
}


