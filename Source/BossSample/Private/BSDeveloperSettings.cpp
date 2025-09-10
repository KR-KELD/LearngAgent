// Fill out your copyright notice in the Description page of Project Settings.


#include "BSDeveloperSettings.h"

#include "UObject/SoftObjectPath.h"
#include "Misc/ScopedSlowTask.h"
#include "Engine/StreamableManager.h"
#include "Engine/AssetManager.h"

TSubclassOf<UGameplayEffect> LoadGE(const TSoftClassPtr<UGameplayEffect>& SoftPtr, const TCHAR* What)
{
    if (SoftPtr.IsNull())
    {
        UE_LOG(LogTemp, Warning, TEXT("[CombatSettings] %s is not set in Project Settings."), What);
        return nullptr;
    }
    // 동기 로드 (툴/메뉴/서버 초기화 시점에 호출되는 것을 가정)
    return SoftPtr.LoadSynchronous();
}

TSubclassOf<UGameplayEffect> UBSDeveloperSettings::GetDamageExecClass()
{
    const UBSDeveloperSettings* S = GetDefault<UBSDeveloperSettings>();
    return LoadGE(S->GE_Damage, TEXT("GE_Damage"));
}
