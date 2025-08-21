// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LethalLeagueCamera.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class LETHALLEAGUE_API ALethalLeagueCamera : public AActor
{
	GENERATED_BODY()
	
public:	

	ALethalLeagueCamera();

protected:

	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UCameraComponent> ViewCamera;

};
