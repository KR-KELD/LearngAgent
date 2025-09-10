// Fill out your copyright notice in the Description page of Project Settings.


#include "BSPlayerController.h"

#include "DrawDebugHelpers.h"

ABSPlayerController::ABSPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ABSPlayerController::Tick(float DeltaTime)
{
	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn)
	{
		const FVector Start = ControlledPawn->GetActorLocation();
		const FVector Forward = ControlledPawn->GetActorForwardVector();
		const FVector Velocity = ControlledPawn->GetVelocity();

		const float ArrowSize = 100.f;
		const float ArrowThickness = 10.f;

		DrawDebugDirectionalArrow(
			GetWorld(),
			Start,
			Start + Forward * ArrowSize,
			50.f,
			FColor::Red,
			false,            
			0.0f,
			0,
			ArrowThickness
		);


		DrawDebugDirectionalArrow(
			GetWorld(),
			Start,
			Start + Velocity,
			50.f,
			FColor::Blue,
			false,
			0.0f,
			0,
			ArrowThickness
		);
	}
}
