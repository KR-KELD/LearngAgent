// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BSCharacterBase.h"
#include "BSAICharacter.generated.h"

class ABSArenaManager;

UCLASS()
class BOSSSAMPLE_API ABSAICharacter : public ABSCharacterBase
{
	GENERATED_BODY()
	
public:
	ABSAICharacter();
	
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_Controller() override;
	virtual void InitializeAttributes() override;
	virtual void DoMove(float Right, float Forward) override;
	virtual void Tick(float DeltaSeconds) override;
public:
	bool IsBlockingAction() const;
	bool IsDodgingAction() const;
	float GetMaxHealth() const;
	float GetHPNormalized() const;
	float GetStaminaNormalized() const;

	void ResetForEpisode();

	virtual UBSMeleeTraceComponent* GetTraceComponent() const override { return MeleeTraceComponent; }

private:
	UPROPERTY(VisibleInstanceOnly, Category = "RL|Move")
	FVector2D MoveIntent = FVector2D::ZeroVector;

	UPROPERTY(VisibleInstanceOnly, Category = "RL|Move")
	FVector2D MoveSmoothed = FVector2D::ZeroVector;

	UPROPERTY(VisibleInstanceOnly, Category = "RL|Move")
	float IntentTimeLeft = 0.f;

	UPROPERTY(EditAnywhere, Category = "RL|Move")
	float MoveHoldSec = 0.12f;       // 샘플-앤-홀드 기간(=액션 반복)

	UPROPERTY(EditAnywhere, Category = "RL|Move")
	float MoveSmoothTau = 0.15f;     // 스무딩(지수이평) 시간상수

	UFUNCTION(BlueprintCallable, Category = "RL|Move")
	void SetMoveIntent(const FVector2D& V, float HoldSec = -1.f);

	void MoveIntentTick(float DeltaSeconds);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UBSMeleeTraceComponent* MeleeTraceComponent;

public:

	// 태그로 Ability 찾기
	UGameplayAbility* FindAbilityByGameplayTag(FGameplayTag AbilityTag) const;

	UFUNCTION(BlueprintCallable, Category = "Ability|Query")
	float GetCooldownNormalizedByAbilityTag(FGameplayTag AbilityTag) const;

	// 지금 사용할 수 있나? (쿨다운 0 && 스태미너 ≥ 코스트)
	UFUNCTION(BlueprintCallable, Category = "Ability|Query")
	bool CanUseAbilityByAbilityTag(FGameplayTag AbilityTag) const;

public:
	bool bStartupAbilitiesGiven;
};
