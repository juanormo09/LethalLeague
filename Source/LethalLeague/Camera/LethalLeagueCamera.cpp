// Fill out your copyright notice in the Description page of Project Settings.


#include "Camera/LethalLeagueCamera.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

// Sets default values
ALethalLeagueCamera::ALethalLeagueCamera()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("Camera Boom"));
	SetRootComponent(CameraBoom);
	CameraBoom->bUsePawnControlRotation = false;

	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("View Camera"));
	ViewCamera->SetupAttachment(CameraBoom);
	ViewCamera->bUsePawnControlRotation = false;

}

// Called when the game starts or when spawned
void ALethalLeagueCamera::BeginPlay()
{
	Super::BeginPlay();
	
}

