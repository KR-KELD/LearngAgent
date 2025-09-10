// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"

#include "BSAbilityDataInterface.generated.h"

class UBSAbilityDataAsset;
struct FGameplayTag;

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UBSAbilityDataInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class BOSSSAMPLE_API IBSAbilityDataInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual UBSAbilityDataAsset* GetAbilityData(FGameplayTag InGameplayTag) const = 0;
	
};
