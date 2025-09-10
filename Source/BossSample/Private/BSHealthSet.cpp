// Fill out your copyright notice in the Description page of Project Settings.


#include "BSHealthSet.h"

#include "BSAbilitySystemComponent.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"
#include "BSCharacterBase.h"


UBSHealthSet::UBSHealthSet()
	: MaxHealth(100.0f)
	, Health(100.0f)
	, MaxStamina(100.0f)
	, Stamina(100.0f)
	, Defense(0.0f)
	, ReceivedDamage(0.0f)
{
	
}

void UBSHealthSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	//UE_LOG(LogTemp, Log, TEXT("UBSHealthSet::PostGameplayEffectExecute: Attribute: %s, NewValue: %f"), *Data.EvaluatedData.Attribute.GetName(), Data.EvaluatedData.Magnitude);
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));

		if (GetOwningAbilitySystemComponent() && GetOwningAbilitySystemComponent()->GetOwnerRole() == ROLE_Authority)
		{
			if (GetHealth() <= 0.0f)
			{
				// Owner -> Avatar 캐릭터 찾아서 죽음 처리 호출 임시
				if (AActor* Av = GetOwningAbilitySystemComponent()->GetAvatarActor())
				{
					if (ABSCharacterBase* Ch = Cast<ABSCharacterBase>(Av))
					{
						Ch->OnDeath();
					}
				}
			}
		}
	}
	else if (Data.EvaluatedData.Attribute == GetStaminaAttribute())
	{
		SetStamina(FMath::Clamp(GetStamina(), 0.0f, GetMaxStamina()));
	}
}

void UBSHealthSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(UBSHealthSet, Health, COND_OwnerOnly);
	DOREPLIFETIME_CONDITION(UBSHealthSet, MaxHealth, COND_OwnerOnly);
	DOREPLIFETIME_CONDITION(UBSHealthSet, Stamina, COND_OwnerOnly);
	DOREPLIFETIME_CONDITION(UBSHealthSet, MaxStamina, COND_OwnerOnly);
	DOREPLIFETIME_CONDITION(UBSHealthSet, Defense, COND_OwnerOnly);
}

void UBSHealthSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBSHealthSet, Health, OldValue);
}

void UBSHealthSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBSHealthSet, MaxHealth, OldValue);
}

void UBSHealthSet::OnRep_Stamina(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBSHealthSet, Stamina, OldValue);
}

void UBSHealthSet::OnRep_MaxStamina(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBSHealthSet, MaxStamina, OldValue);
}

void UBSHealthSet::OnRep_Defense(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBSHealthSet, Defense, OldValue);
}
