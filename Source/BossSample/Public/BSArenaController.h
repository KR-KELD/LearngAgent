// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BSArenaController.generated.h"

class ABSAICharacter;
class UBSCombatInteractor;

UCLASS()
class BOSSSAMPLE_API ABSArenaController : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABSArenaController();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	bool IsInArena(const FVector& Location) const;

	void SpawnCharacters();

	FVector SamplePointInArena();

	float DistToCharacters() const;

public:

	// Arena
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arena")
	FVector Center;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arena", meta = (ClampMin = "0.0", UIMin = "0.0"))
	float Radius;

	FVector SpawnArea[2];

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arena")
	TSubclassOf<ABSAICharacter> CharacterClass;

	UPROPERTY()
	ABSAICharacter* SpawnedCharacter[2];

	float PrevDistToCharacters = MAX_flt;
};
