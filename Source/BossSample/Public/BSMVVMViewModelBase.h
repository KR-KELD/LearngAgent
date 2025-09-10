// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"

#include "BSMVVMViewModelBase.generated.h"


class UAbilitySystemComponent;

UCLASS(BlueprintType)
class BOSSSAMPLE_API UBSMVVMViewModelBase : public UMVVMViewModelBase
{
    GENERATED_BODY()
public:
    // ASC 연결/해제(오너 클라에서만 호출)
    void InitializeFromASC(class UAbilitySystemComponent* InASC);

    void Release();
protected:
    UPROPERTY()
    TObjectPtr<UAbilitySystemComponent> ASC = nullptr;

    // 자식이 구현할 훅
    virtual void OnBindASC() {}
    virtual void OnUnbindASC() {}
	
};
