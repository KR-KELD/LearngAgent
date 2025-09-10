// Fill out your copyright notice in the Description page of Project Settings.


#include "BSArenaController.h"

#include "BSAICharacter.h"
#include "DrawDebugHelpers.h"
#include "BSCombatInteractor.h"

// Sets default values
ABSArenaController::ABSArenaController()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
    Radius = 1500.0f;
}

// Called when the game starts or when spawned
void ABSArenaController::BeginPlay()
{
	Super::BeginPlay();
	Center = GetActorLocation();
    SpawnArea[0] = SamplePointInArena();
    SpawnArea[1] = SamplePointInArena();
   
    SpawnCharacters();
}

// Called every frame
void ABSArenaController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	DrawDebugCircle(
		GetWorld(),
		Center,
		Radius,
		32,
		FColor::Red,
		false,
		-1.f,
		0,
		5.f,
		FVector(1,0,0),
		FVector(0,1,0),
		false
	);

    PrevDistToCharacters = DistToCharacters();
}

bool ABSArenaController::IsInArena(const FVector& Location) const
{
	return FVector::DistSquared2D(Center, Location) <= FMath::Square(Radius);
}

void ABSArenaController::SpawnCharacters()
{
    if (!HasAuthority())
    {
        UE_LOG(LogTemp, Warning, TEXT("[Arena] SpawnTwoCharacters: Server only."));
        return;
    }

    if (!CharacterClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("[Arena] SpawnTwoCharacters: CharacterClass not set."));
        return;
    }

    FTransform T0, T1;

	T0.SetLocation(SamplePointInArena());
	T1.SetLocation(SamplePointInArena());

    FActorSpawnParameters Params;
    Params.Owner = this;
    Params.Instigator = nullptr;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    ABSAICharacter* C0 = GetWorld()->SpawnActor<ABSAICharacter>(CharacterClass, T0, Params);
    if (!IsValid(C0))
    {
        UE_LOG(LogTemp, Error, TEXT("[Arena] Failed to spawn character 0."));
    }

    ABSAICharacter* C1 = GetWorld()->SpawnActor<ABSAICharacter>(CharacterClass, T1, Params);
    if (!IsValid(C1))
    {
        UE_LOG(LogTemp, Error, TEXT("[Arena] Failed to spawn character 1."));
        C0->Destroy();
    }

    C0->SpawnDefaultController();
    C1->SpawnDefaultController();

    SpawnedCharacter[0] = C0;
    SpawnedCharacter[1] = C1;

    UE_LOG(LogTemp, Log, TEXT("[Arena] Spawned two characters at %s and %s"),
        *C0->GetActorLocation().ToString(), *C1->GetActorLocation().ToString());

}

FVector ABSArenaController::SamplePointInArena()
{
    const float u = FMath::FRand();
    const float theta = FMath::FRandRange(0.f, 2 * PI);
    const float r = Radius * FMath::Sqrt(u);

    return Center + FVector(r * FMath::Cos(theta), r * FMath::Sin(theta), 0.0f);
}

float ABSArenaController::DistToCharacters() const
{
    if (SpawnedCharacter[0] && SpawnedCharacter[1])
    {
        return FVector::Dist2D(SpawnedCharacter[0]->GetActorLocation(), SpawnedCharacter[1]->GetActorLocation());
	}

    return 0.0f;
}
