// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/LizardAnimInstance.h"
#include "Character/LethalLeagueCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void ULizardAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	Lizard = Cast<ALethalLeagueCharacter>(TryGetPawnOwner());
	if (Lizard)
	{
		LizardMovement = Lizard->GetCharacterMovement();
	}
}

void ULizardAnimInstance::NativeUpdateAnimation(float DeltaTime)
{
	Super::NativeUpdateAnimation(DeltaTime);

	if (LizardMovement)
	{
		GroundSpeed = UKismetMathLibrary::VSizeXY(LizardMovement->Velocity);
		bIsFalling = LizardMovement->IsFalling();
		bIsCrouch = LizardMovement->IsCrouching();
	}
}
