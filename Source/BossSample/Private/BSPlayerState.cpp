// Fill out your copyright notice in the Description page of Project Settings.


#include "BSPlayerState.h"

#include "Net/UnrealNetwork.h"

ABSPlayerState::ABSPlayerState()
{
    AbilitySystemComponent = CreateDefaultSubobject<UBSAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
    AbilitySystemComponent->SetIsReplicated(true);
    AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

    bStartupAbilitiesGiven = false;
}

UAbilitySystemComponent* ABSPlayerState::GetAbilitySystemComponent() const
{
    return AbilitySystemComponent;
}

void ABSPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ABSPlayerState, bStartupAbilitiesGiven);
}