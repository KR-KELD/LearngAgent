// Fill out your copyright notice in the Description page of Project Settings.


#include "BSMVVMViewModelBase.h"

#include "BSAbilitySystemComponent.h"

void UBSMVVMViewModelBase::InitializeFromASC(UAbilitySystemComponent* InASC)
{
    Release();
    ASC = InASC;
    OnBindASC();
}

void UBSMVVMViewModelBase::Release()
{
    OnUnbindASC();           // 자식 클래스가 구독 해제
    ASC = nullptr;
}
