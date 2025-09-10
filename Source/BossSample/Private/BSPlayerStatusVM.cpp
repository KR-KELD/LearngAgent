// Fill out your copyright notice in the Description page of Project Settings.


#include "BSPlayerStatusVM.h"
#include "BSHealthSet.h"

FText UBSPlayerStatusVM::GetHealthText() const
{
	return FText::Format(NSLOCTEXT("VM", "HPFmt", "{0}/{1}"),
		FText::AsNumber(FMath::RoundToInt(Health)),
		FText::AsNumber(FMath::RoundToInt(MaxHealth)));
}

FText UBSPlayerStatusVM::GetStaminaText() const
{
	return FText::Format(NSLOCTEXT("VM", "STFmt", "{0}/{1}"),
		FText::AsNumber(FMath::RoundToInt(Stamina)),
		FText::AsNumber(FMath::RoundToInt(MaxStamina)));
}

void UBSPlayerStatusVM::OnBindASC()
{
	if (!ASC)
	{
		return;
	}

	const FGameplayAttribute HealthAttribute = UBSHealthSet::GetHealthAttribute();
	const FGameplayAttribute MaxHealthAttribute = UBSHealthSet::GetMaxHealthAttribute();
	const FGameplayAttribute StaminaAttribute = UBSHealthSet::GetStaminaAttribute();
	const FGameplayAttribute MaxStaminaAttribute = UBSHealthSet::GetMaxStaminaAttribute();

	SetHealth(ASC->GetNumericAttribute(HealthAttribute));
	SetMaxHealth(ASC->GetNumericAttribute(MaxHealthAttribute));
	SetStamina(ASC->GetNumericAttribute(StaminaAttribute));
	SetMaxStamina(ASC->GetNumericAttribute(MaxStaminaAttribute));

	HealthHandle = ASC->GetGameplayAttributeValueChangeDelegate(HealthAttribute).AddLambda([this](const FOnAttributeChangeData& D) { SetHealth(D.NewValue); });

	MaxHealthHandle = ASC->GetGameplayAttributeValueChangeDelegate(MaxHealthAttribute).AddLambda([this](const FOnAttributeChangeData& D) { SetMaxHealth(D.NewValue); });

	StaminaHandle = ASC->GetGameplayAttributeValueChangeDelegate(StaminaAttribute).AddLambda([this](const FOnAttributeChangeData& D) { SetStamina(D.NewValue); });

	MaxStaminaHandle = ASC->GetGameplayAttributeValueChangeDelegate(MaxStaminaAttribute).AddLambda([this](const FOnAttributeChangeData& D) { SetMaxStamina(D.NewValue); });
}

void UBSPlayerStatusVM::OnUnbindASC()
{
	if (!ASC)
	{
		return;
	}

	if (HealthHandle.IsValid())
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UBSHealthSet::GetHealthAttribute()).Remove(HealthHandle);
	}

	if (MaxHealthHandle.IsValid())
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UBSHealthSet::GetMaxHealthAttribute()).Remove(MaxHealthHandle);
	}

	if (StaminaHandle.IsValid())
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UBSHealthSet::GetStaminaAttribute()).Remove(StaminaHandle);
	}

	if (MaxStaminaHandle.IsValid())
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UBSHealthSet::GetMaxStaminaAttribute()).Remove(MaxStaminaHandle);
	}

	HealthHandle.Reset();
	MaxHealthHandle.Reset();
	StaminaHandle.Reset();
	MaxStaminaHandle.Reset();
}

void UBSPlayerStatusVM::SetHealth(float V)
{
	UE_MVVM_SET_PROPERTY_VALUE(Health, V);
	UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthText);
	UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthPercent);
}

void UBSPlayerStatusVM::SetMaxHealth(float V)
{
	UE_MVVM_SET_PROPERTY_VALUE(MaxHealth, V);
	UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthText);
	UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthPercent);
}

void UBSPlayerStatusVM::SetStamina(float V)
{
	UE_MVVM_SET_PROPERTY_VALUE(Stamina, V);
	UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetStaminaText);
	UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetStaminaPercent);
}

void UBSPlayerStatusVM::SetMaxStamina(float V)
{
	UE_MVVM_SET_PROPERTY_VALUE(MaxStamina, V);
	UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetStaminaText);
	UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetStaminaPercent);
}
