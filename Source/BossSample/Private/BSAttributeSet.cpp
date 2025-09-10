// Fill out your copyright notice in the Description page of Project Settings.


#include "BSAttributeSet.h"
#include "BSAbilitySystemComponent.h"

UBSAttributeSet::UBSAttributeSet()
{
}

UWorld* UBSAttributeSet::GetWorld() const
{
	const UObject* Outer = GetOuter();
	check(Outer);

	return Outer->GetWorld();
}

UBSAbilitySystemComponent* UBSAttributeSet::GetAbilitySystemComponent() const
{
	return Cast<UBSAbilitySystemComponent>(GetOwningAbilitySystemComponent());
}
