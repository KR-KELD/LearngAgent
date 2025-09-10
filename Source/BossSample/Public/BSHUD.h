// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "BSHUD.generated.h"

class UBSRootHUDWidget;
class UBSPlayerStatusVM;
class UAbilitySystemComponent;


UCLASS()
class BOSSSAMPLE_API ABSHUD : public AHUD
{
	GENERATED_BODY()
public:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UFUNCTION()
	void HandleASCReady(UAbilitySystemComponent* ASC);

private:

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UBSRootHUDWidget> RootHUDClass;
	UPROPERTY() 
	TObjectPtr<UBSRootHUDWidget> RootHUD;
	UPROPERTY()
	TObjectPtr<UBSPlayerStatusVM> PlayerStatusVM;

	bool bInitializeASC = false;
};
