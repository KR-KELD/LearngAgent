// Fill out your copyright notice in the Description page of Project Settings.


#include "BSPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "BSHealthSet.h"
#include "BSCombatSet.h"
#include "BSMeleeTraceComponent.h"
#include "BSAbilityDataAsset.h"
#include "BSPlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SkeletalMeshComponent.h"

ABSPlayerCharacter::ABSPlayerCharacter()
{
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->SetRelativeRotation(FRotator(-30.0f, 0.0f, 0.0f));
	CameraBoom->bDoCollisionTest = false;

	MeleeTraceComponent = CreateDefaultSubobject<UBSMeleeTraceComponent>(TEXT("MeleeTraceComponent"));

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	CashedMovementVector = FVector2D(1.0f, 0.0f);
}

void ABSPlayerCharacter::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	CashedMovementVector = MovementVector;

	DoMove(MovementVector.X, MovementVector.Y);
}
 
void ABSPlayerCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void ABSPlayerCharacter::Attack()
{
	DoAttack();
}

void ABSPlayerCharacter::Block()
{
	DoBlock();
}

void ABSPlayerCharacter::Dodge()
{
	DoDodge();
}

void ABSPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (ABSPlayerState* PS = GetPlayerState<ABSPlayerState>())
	{
		UBSAbilitySystemComponent* ASC = PS->GetASC();
		if (ASC)
		{
			ASC->InitAbilityActorInfo(PS, this);
			if (IsLocallyControlled())
			{
				BroadcastASCReady();
			}
		}

		if (!PS->bStartupAbilitiesGiven)
		{
			InitializeTags();
			InitializeAbilities();
			InitializeAttributes();
			InitializeEffects();
			PS->bStartupAbilitiesGiven = true;
		}
	}
}

void ABSPlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	ABSPlayerState* PS = GetPlayerState<ABSPlayerState>();
	if (!PS)
	{
		return;
	}

	UBSAbilitySystemComponent* ASC = PS->GetASC();
	if (!ASC)
	{
		return;
	}

	// 이미 같은 Owner/Avatar로 초기화되어 있으면 스킵 (중복 호출 방지)
	if (ASC->GetOwnerActor() != PS || ASC->GetAvatarActor() != this)
	{
		ASC->InitAbilityActorInfo(PS, this);
	}

	BroadcastASCReady();
	PostASCInitialized_Client();
}

void ABSPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		//EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABSPlayerCharacter::Move);

		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABSPlayerCharacter::Look);

		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, this, &ABSPlayerCharacter::Attack);
		EnhancedInputComponent->BindAction(BlockAction, ETriggerEvent::Triggered, this, &ABSPlayerCharacter::Block);
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Triggered, this, &ABSPlayerCharacter::Dodge);
	}
}

void ABSPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

UAbilitySystemComponent* ABSPlayerCharacter::GetAbilitySystemComponent() const
{
	if (const ABSPlayerState* PS = GetPlayerState<ABSPlayerState>())
	{
		return PS->GetAbilitySystemComponent();
	}

	return nullptr;
}

void ABSPlayerCharacter::InitializeAttributes()
{
	if (!HasAuthority())
	{
		return;
	}

	UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent());
	if (!ASC)
	{
		UE_LOG(LogTemp, Warning, TEXT("ABSPlayerCharacter::InitializeAttributes: AbilitySystemComponent is not valid!"));
		return;
	}

	// Attribute 초기화 테이블이 존재하지 않아서 생성후 GE로 초기화
	if (!ASC->GetSet<UBSHealthSet>())
	{
		ASC->InitStats(UBSHealthSet::StaticClass(), nullptr);
	}
	if (!ASC->GetSet<UBSCombatSet>())
	{
		ASC->InitStats(UBSCombatSet::StaticClass(), nullptr);
	}

	// 테이블 데이터로 대체해도 되고 직접 설정해도 됨
	const FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(DefaultAttributeEffect, 1.0f, ASC->MakeEffectContext());
	if (SpecHandle.IsValid())
	{
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_AttackPower, 10.0f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_CritChance, 0.1f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_CritMult, 1.5f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_MaxHealth, 100.0f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_Health, 80.0f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_MaxStamina, 100.0f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_Stamina, 70.0f);
		SpecHandle.Data->SetSetByCallerMagnitude(BSGameplayTags::Stat_Defense, 5.0f);

		ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
	}
}

void ABSPlayerCharacter::PostASCInitialized_Client()
{
	// HUD/AttributeChanged 바인딩 등
}

void ABSPlayerCharacter::BroadcastASCReady()
{
	if (UBSAbilitySystemComponent* ASC = Cast<UBSAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		OnASCReady.Broadcast(ASC);
	}
}

