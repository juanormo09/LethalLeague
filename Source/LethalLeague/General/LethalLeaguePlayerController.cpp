// Fill out your copyright notice in the Description page of Project Settings.


#include "General/LethalLeaguePlayerController.h"
#include "Character/LethalLeagueCharacter.h"
#include "InputActionValue.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/LethalLeagueCamera.h"

void ALethalLeaguePlayerController::BeginPlay()
{
	Super::BeginPlay();
	InitailizeCamera();
}

void ALethalLeaguePlayerController::OnPossess(APawn* PawnToPossess)
{
	Super::OnPossess(PawnToPossess);
	Lizard = Cast<ALethalLeagueCharacter>(PawnToPossess);
}

void ALethalLeaguePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (UEnhancedInputLocalPlayerSubsystem* SubSystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		SubSystem->AddMappingContext(DefaultMappingContext, 0);
	}
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		//Movement
		EnhancedInputComponent->BindAction(MoveLizard, ETriggerEvent::Triggered, this, &ALethalLeaguePlayerController::InputMoveLizard);
		EnhancedInputComponent->BindAction(LizardJump, ETriggerEvent::Triggered, this, &ALethalLeaguePlayerController::JumpLizard);
		EnhancedInputComponent->BindAction(LizardCrouch, ETriggerEvent::Triggered, this, &ALethalLeaguePlayerController::CrouchLizard);
		EnhancedInputComponent->BindAction(LizardCrouch, ETriggerEvent::Completed, this, &ALethalLeaguePlayerController::UnCrouchLizard);
		EnhancedInputComponent->BindAction(LizardHit, ETriggerEvent::Triggered, this, &ALethalLeaguePlayerController::Hit);
		EnhancedInputComponent->BindAction(Directions, ETriggerEvent::Triggered, this, &ALethalLeaguePlayerController::DirectionAxis);
	}
}

void ALethalLeaguePlayerController::InputMoveLizard(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	if (IsValid(Lizard))
	{
		Lizard->Movement(MovementVector);
	}
}

void ALethalLeaguePlayerController::JumpLizard(const FInputActionValue& Value)
{
	if (IsValid(Lizard))
	{
		Lizard->Jump();
	}
}

void ALethalLeaguePlayerController::CrouchLizard(const FInputActionValue& Value)
{
	if (IsValid(Lizard))
	{
		Lizard->Crouch();
	}
}

void ALethalLeaguePlayerController::UnCrouchLizard(const FInputActionValue& Value)
{
	if (IsValid(Lizard))
	{
		Lizard->UnCrouch();
	}
}

void ALethalLeaguePlayerController::Hit(const FInputActionValue& Value)
{
	bool HitBall = Value.Get<bool>();
	if (IsValid(Lizard))
	{
		Lizard->HitBall(HitBall);
	}
}

void ALethalLeaguePlayerController::DirectionAxis(const FInputActionValue& Value)
{
	FVector2D DirectionAxis = Value.Get<FVector2D>();
	if (IsValid(Lizard))
	{
		Lizard->directionAxis(DirectionAxis);
	}
}

void ALethalLeaguePlayerController::InitailizeCamera()
{
	CameraManager = Cast<ALethalLeagueCamera>(UGameplayStatics::GetActorOfClass(GetWorld(), ALethalLeagueCamera::StaticClass()));

	if (!CameraManager)
	{
		UE_LOG(LogTemp, Display, TEXT("No se ha encontrado camara"));
		return;
	}

	SetViewTargetWithBlend(CameraManager);
}
