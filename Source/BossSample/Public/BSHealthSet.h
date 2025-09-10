// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BSAttributeSet.h"
#include "BSAbilitySystemComponent.h"
#include "NativeGameplayTags.h"

#include "BSHealthSet.generated.h"

UCLASS()
class BOSSSAMPLE_API UBSHealthSet : public UBSAttributeSet
{
	GENERATED_BODY()
public:
	UBSHealthSet();

public:
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

public:

	ATTRIBUTE_ACCESSORS(UBSHealthSet, Health);
	ATTRIBUTE_ACCESSORS(UBSHealthSet, MaxHealth);
	ATTRIBUTE_ACCESSORS(UBSHealthSet, Stamina);
	ATTRIBUTE_ACCESSORS(UBSHealthSet, MaxStamina);
	ATTRIBUTE_ACCESSORS(UBSHealthSet, ReceivedDamage);
	ATTRIBUTE_ACCESSORS(UBSHealthSet, Defense);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_Stamina(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_MaxStamina(const FGameplayAttributeData& OldValue);
	UFUNCTION()
	void OnRep_Defense(const FGameplayAttributeData& OldValue);

protected:
	UPROPERTY(BlueprintReadOnly, Category = "Health", Meta = (AllowPrivateAccess = true), ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	UPROPERTY(BlueprintReadOnly, Category = "Health", Meta = (AllowPrivateAccess = true), ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health;

	UPROPERTY(BlueprintReadOnly, Category = "Health", Meta = (AllowPrivateAccess = true), ReplicatedUsing = OnRep_MaxStamina)
	FGameplayAttributeData MaxStamina;
	UPROPERTY(BlueprintReadOnly, Category = "Health", Meta = (AllowPrivateAccess = true), ReplicatedUsing = OnRep_Stamina)
	FGameplayAttributeData Stamina;

	UPROPERTY(BlueprintReadOnly, Category = "Health", Meta = (AllowPrivateAccess = true), ReplicatedUsing = OnRep_Defense)
	FGameplayAttributeData Defense;

	// 피격시 받은 피해량 임시저장
	UPROPERTY(BlueprintReadOnly, Category = "Health", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData ReceivedDamage;

	//bool bOutOfHealth = false;

	//float HealthBeforeChange = 0.f;
	//float MaxHealthBeforeChange = 0.f;
};
