// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/LethalLeagueCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimMontage.h"
#include "Components/SphereComponent.h"
#include "LizardAnimInstance.h"

// Sets default values
ALethalLeagueCharacter::ALethalLeagueCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;

	HandHit = CreateDefaultSubobject<USphereComponent>(TEXT("Hand Hit"));
	HandHit->SetupAttachment(GetMesh(), FName("HandSocket"));
	HandHit->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HandHit->SetCollisionObjectType(ECC_Pawn); 
	HandHit->SetCollisionResponseToAllChannels(ECR_Ignore);
	HandHit->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);

}

// Called when the game starts or when spawned
void ALethalLeagueCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (HandHit->GetGenerateOverlapEvents())
	{
		UE_LOG(LogTemp, Warning, TEXT("HandHit está listo para detectar overlaps"));
	}
	GetMesh()->LinkAnimClassLayers(LizardAnimLayer);
}

// Called every frame
void ALethalLeagueCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ALethalLeagueCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ALethalLeagueCharacter::Movement(FVector2D Move)
{
	if (Move.X != 0)
	{
		FRotator NewRotation = GetActorRotation();
		NewRotation.Yaw = (Move.X > 0.f) ? 0.f : 180.f;
		SetActorRotation(NewRotation);
	}

	AddMovementInput(FVector::ForwardVector, Move.X);
}

void ALethalLeagueCharacter::HitBall(bool Value)
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && HitMontage && !bIsAttacking)
	{
		bIsAttacking = true;
		AnimInstance->Montage_Play(HitMontage);
		GetWorld()->GetTimerManager().SetTimer(CoolDownAttack, this, &ALethalLeagueCharacter::ResetAttack, 1.0f, false);
	}
}

void ALethalLeagueCharacter::ResetAttack()
{
	bIsAttacking = false;
}

void ALethalLeagueCharacter::directionAxis(FVector2D DirectionAxis)
{
	DirectionMovement = FVector(DirectionAxis.X, 0.0f, DirectionAxis.Y);
	DirectionMovement = DirectionMovement.GetSafeNormal();
	//UE_LOG(LogTemp, Warning, TEXT(" the vector value is: %s"), *DirectionMovement.ToString());
}

bool ALethalLeagueCharacter::StartAttacking()
{
	return bIsAttacking;
}
