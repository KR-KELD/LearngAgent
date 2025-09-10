// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "BSAttributeSet.generated.h"


class UBSAbilitySystemComponent;

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class BOSSSAMPLE_API UBSAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	UBSAttributeSet();

	UWorld* GetWorld() const override;

	UBSAbilitySystemComponent* GetAbilitySystemComponent() const;
};
