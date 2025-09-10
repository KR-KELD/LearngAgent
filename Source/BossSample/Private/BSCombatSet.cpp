// Fill out your copyright notice in the Description page of Project Settings.


#include "BSCombatSet.h"
#include "BSAbilitySystemComponent.h"
#include "Net/UnrealNetwork.h"

UBSCombatSet::UBSCombatSet()
	: AttackPower(10.0f)
	, CritChance(0.1f)
	, CritMult(1.5f)
{

}

void UBSCombatSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION(UBSCombatSet, AttackPower, COND_OwnerOnly);
	DOREPLIFETIME_CONDITION(UBSCombatSet, CritChance, COND_OwnerOnly);
	DOREPLIFETIME_CONDITION(UBSCombatSet, CritMult, COND_OwnerOnly);
}

void UBSCombatSet::OnRep_AttackPower(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBSCombatSet, AttackPower, OldValue);
}

void UBSCombatSet::OnRep_CritChance(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBSCombatSet, CritChance, OldValue);
}

void UBSCombatSet::OnRep_CritMult(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBSCombatSet, CritMult, OldValue);
}
