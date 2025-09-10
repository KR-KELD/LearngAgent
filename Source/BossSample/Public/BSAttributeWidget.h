// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BSUserWidget.h"
#include "BSAttributeWidget.generated.h"

class UBSPlayerStatusVM;
class UProgressBar;
class UTextBlock;

UCLASS()
class BOSSSAMPLE_API UBSAttributeWidget : public UBSUserWidget
{
	GENERATED_BODY()
	
public:
    UFUNCTION(BlueprintCallable)
    void SetPlayerStatusVM(UBSPlayerStatusVM* InVM);

    UFUNCTION(BlueprintImplementableEvent)
    void OnSetPlayerStatusVM();

protected:
    UPROPERTY(BlueprintReadOnly, Category = "MVVM", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UBSPlayerStatusVM> PlayerStatusVM = nullptr;

};
