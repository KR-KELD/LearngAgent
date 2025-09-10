// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BSUserWidget.h"
#include "BSRootHUDWidget.generated.h"

class UBSPlayerStatusVM;
class UBSAttributeWidget;

UCLASS()
class BOSSSAMPLE_API UBSRootHUDWidget : public UBSUserWidget
{
	GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable)
    void SetPlayerStatusVM(class UBSPlayerStatusVM* InVM);

    UPROPERTY(BlueprintReadOnly, meta = (ExposeOnSpawn = true))
    TObjectPtr<UBSPlayerStatusVM> PlayerStatusVM = nullptr;

protected:
	virtual void NativeConstruct() override; 

private:
    void ApplyViewModelToChildren();

protected:
    UPROPERTY(meta = (BindWidget))
    class UBSAttributeWidget* WBPAttributes;
};
