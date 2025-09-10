// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "GameplayEffect.h"

#include "BSDeveloperSettings.generated.h"

/**
 * 
 */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Combat Settings"))
class BOSSSAMPLE_API UBSDeveloperSettings : public UDeveloperSettings
{
	GENERATED_BODY()
public:
    /** 메뉴 트리에서 카테고리 위치를 바꾸고 싶으면 CategoryName/SectionName 오버라이드 */
    virtual FName GetCategoryName() const override { return TEXT("Game"); }        // Project Settings > Game
    virtual FName GetSectionName()  const override { return TEXT("Developer Settings"); }

    /** 공용 DamageExec GE (Instant, Executions = GE_Damage, Modifiers=0) */
    UPROPERTY(EditAnywhere, Config, Category = "GameplayEffects", meta = (ToolTip = "Global DamageExec GameplayEffect (Instant, Executions=GE_Damage)"))
    TSoftClassPtr<UGameplayEffect> GE_Damage;

    /** 동기 로드 도우미 */
    static TSubclassOf<UGameplayEffect> GetDamageExecClass();

};
