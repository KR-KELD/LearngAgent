// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BSAttributeSet.h"
#include "BSAbilitySystemComponent.h"
#include "NativeGameplayTags.h"

#include "BSCombatSet.generated.h"

UCLASS()
class BOSSSAMPLE_API UBSCombatSet : public UBSAttributeSet
{
	GENERATED_BODY()
public:
	UBSCombatSet();

	ATTRIBUTE_ACCESSORS(UBSCombatSet, AttackPower);
	ATTRIBUTE_ACCESSORS(UBSCombatSet, CritChance);
	ATTRIBUTE_ACCESSORS(UBSCombatSet, CritMult);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_AttackPower(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_CritChance(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_CritMult(const FGameplayAttributeData& OldValue);
protected:

	UPROPERTY(BlueprintReadOnly, Category = "Combat", Meta = (AllowPrivateAccess = true), ReplicatedUsing = OnRep_AttackPower)
	FGameplayAttributeData AttackPower;

	UPROPERTY(BlueprintReadOnly, Category = "Combat", Meta = (AllowPrivateAccess = true), ReplicatedUsing = OnRep_CritChance)
	FGameplayAttributeData CritChance; // [0..1]
	UPROPERTY(BlueprintReadOnly, Category = "Combat", Meta = (AllowPrivateAccess = true), ReplicatedUsing = OnRep_CritMult)
	FGameplayAttributeData CritMult;   // >=1
};
