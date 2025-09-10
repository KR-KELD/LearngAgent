// Fill out your copyright notice in the Description page of Project Settings.


#include "BSHUD.h"
#include "BSPlayerCharacter.h"
#include "BSPlayerStatusVM.h"
#include "BSRootHUDWidget.h"
#include "BSUserWidget.h"


void ABSHUD::BeginPlay()
{
    Super::BeginPlay();

    APlayerController* PC = GetOwningPlayerController();
    if (!PC)
    {
        return;
    }

    RootHUD = CreateWidget<UBSRootHUDWidget>(PC, RootHUDClass);
    if (RootHUD)
    {
        RootHUD->AddToViewport();
    }

    if (ABSPlayerCharacter* Char = Cast<ABSPlayerCharacter>(PC->GetPawn()))
    {
        // 이미 ASC가 준비됐으면 바로 호출되게, 브로드캐스트 전에 바인딩하거나,
        // 아니면 캐릭터가 보유한 ASC를 즉시 전달해도 됨.
        Char->OnASCReady.AddDynamic(this, &ABSHUD::HandleASCReady);

        if (UAbilitySystemComponent* ASC = Char->GetAbilitySystemComponent())
        {
            // (선택) ActorInfo까지 들어간 상태만 받으려면 다음 조건 추가:
            // if (ASC->GetAvatarActor() == Char && ASC->GetOwnerActor() == Char->GetPlayerState())
            HandleASCReady(ASC);
        }
    }
}

void ABSHUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);

    APlayerController* PC = GetOwningPlayerController();
    if (PC)
    {
        if (ABSPlayerCharacter* Char = Cast<ABSPlayerCharacter>(PC->GetPawn()))
        {
            Char->OnASCReady.RemoveDynamic(this, &ABSHUD::HandleASCReady);
        }
    }
}

void ABSHUD::HandleASCReady(UAbilitySystemComponent* ASC)
{
    if (!ASC || !RootHUD || bInitializeASC)
    {
        return;
    }

    if (!PlayerStatusVM)
    {
        PlayerStatusVM = NewObject<UBSPlayerStatusVM>(this);
    }
    PlayerStatusVM->InitializeFromASC(ASC);

    RootHUD->SetPlayerStatusVM(PlayerStatusVM);

    bInitializeASC = true;
}
