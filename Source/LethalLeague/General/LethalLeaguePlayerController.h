// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "LethalLeaguePlayerController.generated.h"

class UInputAction;
class UInputMappingContext;
class UInputComponent;
class ALethalLeagueCharacter;
class ALethalLeagueCamera;

struct FInputActionValue;
/**
 * 
 */
UCLASS()
class LETHALLEAGUE_API ALethalLeaguePlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<ALethalLeagueCharacter> Lizard;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<ALethalLeagueCamera> CameraManager;

protected:
	virtual void SetupInputComponent() override;
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* PawnToPossess) override;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> MoveLizard;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LizardJump;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LizardCrouch;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LizardHit;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> Directions;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	//Movement
	void InputMoveLizard(const FInputActionValue& Value);
	//Jump
	void JumpLizard(const FInputActionValue& Value);
	void CrouchLizard(const FInputActionValue& Value);
	void UnCrouchLizard(const FInputActionValue& Value);
	void Hit(const FInputActionValue& Value);
	void DirectionAxis(const FInputActionValue& Value);
	void InitailizeCamera();
};
