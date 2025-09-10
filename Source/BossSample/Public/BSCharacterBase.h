// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "BSAbilityDataInterface.h"
#include "BSGameplayAbility.h"
#include "BSGameplayTags.h"
#include "BSAbilitySystemComponent.h"

#include "BSCharacterBase.generated.h"

class UBSAbilityDataAsset;
class UBSMeleeTraceComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAttackLanded, ABSCharacterBase*, Attacker, float, Damage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBlockSuccess, ABSCharacterBase*, Defender);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDodgeSuccess, ABSCharacterBase*, Dodger);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTryAction, ABSCharacterBase*, Character);

UCLASS()
class BOSSSAMPLE_API ABSCharacterBase : public ACharacter, public IAbilitySystemInterface, public IBSAbilityDataInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABSCharacterBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void UnPossessed() override;

	virtual void InitializeAbilities();
	virtual void InitializeAttributes() {}
	virtual void InitializeEffects();
	virtual void InitializeTags();

	//virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
public:	
	UFUNCTION()
	void OnDeath();

	void  SetTargetActor(AActor* NewTarget) { TargetActor = NewTarget; }
	AActor* GetTargetActor() const { return TargetActor; }

	UFUNCTION(BlueprintCallable)
	virtual void DoMove(float Right, float Forward);

	UFUNCTION(BlueprintCallable)
	virtual void DoLook(float Yaw, float Pitch);

	UFUNCTION(BlueprintCallable)
	virtual void DoAttack();

	UFUNCTION(BlueprintCallable)
	virtual void DoBlock();

	UFUNCTION(BlueprintCallable)
	virtual void DoDodge();

	UFUNCTION(BlueprintCallable, Category = "GAS|Input")
	void SendAbilityInputEvent(const FGameplayTag& EventTag, float Magnitude = 0.f);

protected:
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_OnDeath(); // 시각적/상태 반영(입력/이동 막기 등)

public:

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual UBSAbilityDataAsset* GetAbilityData(FGameplayTag InGameplayTag) const override;

	// 어빌리티 시스템 초기화
	virtual void InitializeAbilitySystem();

	bool IsPossibleMove();
	void SetMoveLock(bool bLock);
	bool IsDie() const;

	UFUNCTION(BlueprintCallable)
	virtual UAnimMontage* GetHitReactMontage();

	virtual UBSMeleeTraceComponent* GetTraceComponent() const { return nullptr; };

public:
	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnAttackLanded OnAttackLanded;

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnBlockSuccess OnBlockSuccess;

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnDodgeSuccess OnDodgeSuccess;

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnTryAction OnAttack;

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnTryAction OnBlock;

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnTryAction OnDodge;

public:
	void NotifyOnAttack(ABSCharacterBase* InCharacter);
	void NotifyOnBlock(ABSCharacterBase* InCharacter);
	void NotifyOnDodge(ABSCharacterBase* InCharacter);

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bIsDead = false;

	UPROPERTY()
	AActor* TargetActor = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UBSAbilitySystemComponent> AbilitySystemComponent;

	// 데이터 에셋
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Data")
	TArray<TObjectPtr<UBSAbilityDataAsset>> AbilityDatas;

	// 이펙트
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Data")
	TSubclassOf<UGameplayEffect> DefaultAttributeEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Data")
	TArray<TSubclassOf<UGameplayEffect>> DefaultEffects;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Data")
	TArray<FGameplayTag> DefaultTags;

	// 몽타주
	UPROPERTY(EditDefaultsOnly, Category = "Data")
	TMap<FGameplayTag, UAnimMontage*> HitReactionMontageMap;
};
