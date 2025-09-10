// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BSGameMode.generated.h"

/**
 * 
 */
UCLASS()
class BOSSSAMPLE_API ABSGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void RequestRespawn(AController* Controller, AActor* DeadActor);
};
