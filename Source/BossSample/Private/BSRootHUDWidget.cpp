// Fill out your copyright notice in the Description page of Project Settings.


#include "BSRootHUDWidget.h"
#include "BSPlayerStatusVM.h"
#include "BSAttributeWidget.h"

void UBSRootHUDWidget::SetPlayerStatusVM(class UBSPlayerStatusVM* InVM)
{
    PlayerStatusVM = InVM;
    ApplyViewModelToChildren();
}

void UBSRootHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();
	ApplyViewModelToChildren();
}

void UBSRootHUDWidget::ApplyViewModelToChildren()
{
    if (!PlayerStatusVM)
    {
        return;
    }

    if (WBPAttributes)
    {
        WBPAttributes->SetPlayerStatusVM(PlayerStatusVM);
    }
}
