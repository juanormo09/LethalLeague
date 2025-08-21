// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "LethalLeagueCharacter.generated.h"

class UAnimMontage;
class USphereComponent;
class ULizardAnimInstance;

UCLASS()
class LETHALLEAGUE_API ALethalLeagueCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ALethalLeagueCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Montages")
	TObjectPtr<UAnimMontage> HitMontage;

	FTimerHandle CoolDownAttack;

	UPROPERTY(EditDefaultsOnly, Category = "layers")
	TSubclassOf<ULizardAnimInstance> LizardAnimLayer;

	

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	FVector DirectionMovement;

	bool bIsAttacking = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite);
	TObjectPtr<USphereComponent> HandHit;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Movement(FVector2D Move);
	void HitBall(bool Value);
	void ResetAttack();
	void directionAxis(FVector2D DirectionAxis);

	bool StartAttacking();
};
