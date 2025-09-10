// Fill out your copyright notice in the Description page of Project Settings.


#include "BSGameMode.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

void ABSGameMode::RequestRespawn(AController* Controller, AActor* DeadActor)
{
    if (!Controller)
    {
        return;
    }

    // 죽은 Pawn 정리
    if (APawn* P = Controller->GetPawn())
    {
        Controller->UnPossess();
        P->Destroy();
    }
    else if (DeadActor)
    {
        DeadActor->Destroy();
    }

    // 새 위치 선택(기본 PlayerStart)
    RestartPlayer(Controller);
}
