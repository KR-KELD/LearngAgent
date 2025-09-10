// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BSMVVMViewModelBase.h"
#include "BSPlayerStatusVM.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class BOSSSAMPLE_API UBSPlayerStatusVM : public UBSMVVMViewModelBase
{
	GENERATED_BODY()
public:
    UFUNCTION(BlueprintPure, FieldNotify)
    float GetHealthPercent() const { return MaxHealth > 0.f ? Health / MaxHealth : 0.f; }
    UFUNCTION(BlueprintPure, FieldNotify)
    float GetStaminaPercent() const { return MaxStamina > 0.f ? Stamina / MaxStamina : 0.f; }

    UFUNCTION(BlueprintPure, FieldNotify, Category = "UI")
    FText GetHealthText() const;

    UFUNCTION(BlueprintPure, FieldNotify, Category = "UI")
    FText GetStaminaText() const;

protected:
    virtual void OnBindASC() override;
    virtual void OnUnbindASC() override;

private:
    void SetHealth(float V);
    void SetMaxHealth(float V);
    void SetStamina(float V);
    void SetMaxStamina(float V);

private:
    // 델리게이트 핸들 보관
    FDelegateHandle HealthHandle;
    FDelegateHandle MaxHealthHandle;
    FDelegateHandle StaminaHandle;
    FDelegateHandle MaxStaminaHandle;

public:
    UPROPERTY(BlueprintReadOnly, FieldNotify)
    float Health = 0.f;
    UPROPERTY(BlueprintReadOnly, FieldNotify)
    float MaxHealth = 0.f;
    UPROPERTY(BlueprintReadOnly, FieldNotify)
    float Stamina = 0.f;
    UPROPERTY(BlueprintReadOnly, FieldNotify)
    float MaxStamina = 0.f;
};
