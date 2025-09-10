// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "BSAbilitySystemComponent.h"

#include "BSPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class BOSSSAMPLE_API ABSPlayerState : public APlayerState, public IAbilitySystemInterface
{
    GENERATED_BODY()
public:
    ABSPlayerState();

    virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

    UBSAbilitySystemComponent* GetASC() const { return AbilitySystemComponent; }

protected:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:
    UPROPERTY(Replicated)
    bool bStartupAbilitiesGiven;

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UBSAbilitySystemComponent> AbilitySystemComponent;
};
