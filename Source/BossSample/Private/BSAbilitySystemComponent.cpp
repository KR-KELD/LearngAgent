// Fill out your copyright notice in the Description page of Project Settings.


#include "BSAbilitySystemComponent.h"

void UBSAbilitySystemComponent::SetExclusiveState(const FGameplayTag& StateGroupTag, const FGameplayTag& NewStateTag, bool bBroadcast)
{
    if (!StateGroupTag.IsValid())
    {
        return;
    }

    // 1) 그룹 검증: NewStateTag가 그룹 하위인지(계층 태그면)
    if (NewStateTag.IsValid() && !NewStateTag.MatchesTag(StateGroupTag))
    {
        UE_LOG(LogTemp, Warning, TEXT("NewStateTag %s is not under group %s"), *NewStateTag.ToString(), *StateGroupTag.ToString());
        return;
    }

    // 2) 현재 보유 태그 중 그룹에 속한 것들 제거
    FGameplayTagContainer Owned;
    GetOwnedGameplayTags(Owned);

    TArray<FGameplayTag> ToRemove;
    for (const FGameplayTag& T : Owned)
    {
        if (T.MatchesTag(StateGroupTag) && T != NewStateTag)
        {
            ToRemove.Add(T);
        }
    }
    for (const FGameplayTag& R : ToRemove)
    {
        RemoveLooseGameplayTag(R);
    }

    // 3) 새 태그 추가(있다면)
    if (NewStateTag.IsValid())
    {
        AddLooseGameplayTag(NewStateTag);
    }

    if (bBroadcast)
    {
        // 필요하면 델리게이트 브로드캐스트 추가 (UI 연결 등에 사용)
    }
}
