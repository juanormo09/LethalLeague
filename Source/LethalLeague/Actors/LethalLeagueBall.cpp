// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/LethalLeagueBall.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Character/LethalLeagueCharacter.h"

// Sets default values
ALethalLeagueBall::ALethalLeagueBall()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BallCollision = CreateDefaultSubobject<USphereComponent>(TEXT("Ball Collision"));
	SetRootComponent(BallCollision);
	BallCollision->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);

	Ball = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ball"));
	Ball->SetupAttachment(BallCollision);
	Ball->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
}

// Called when the game starts or when spawned
void ALethalLeagueBall::BeginPlay()
{
	Super::BeginPlay();
	MovementDirection = FVector::UpVector;
	BallCollision->OnComponentBeginOverlap.AddDynamic(this, &ALethalLeagueBall::OnBallBeginOverlap);
	BallCollision->OnComponentHit.AddDynamic(this, &ALethalLeagueBall::OnHitBall);
	if (BallCollision->GetGenerateOverlapEvents())
	{
		UE_LOG(LogTemp, Warning, TEXT("Overlap está activado en BallCollision"));
	}

}

// Called every frame
void ALethalLeagueBall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!MovementDirection.IsZero())
	{
		FVector NewBallLocation = GetActorLocation() + (MovementDirection * Speed * DeltaTime);
		SetActorLocation(NewBallLocation, true);
	}

}

void ALethalLeagueBall::OnBallBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ALethalLeagueCharacter* Character = Cast<ALethalLeagueCharacter>(OtherActor);
	if (Character && OtherComp->ComponentHasTag("Hand"))
	{
		if (Character->StartAttacking())
		{
			UE_LOG(LogTemp, Display, TEXT("chocando"));
			//MovementDirection = Character->DirectionMovement;
			//UE_LOG(LogTemp, Warning, TEXT("¡Golpe registrado por %s!"), *Character->GetName());
			//obtener direccion de la mano
			FVector HitDirection = OtherComp->GetForwardVector();
			HitDirection.Y = 0;
			//atualizar direccion de la pelota 
			MovementDirection = HitDirection.GetSafeNormal();
		}
	}
}

void ALethalLeagueBall::OnHitBall(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("chocando"));
		FVector ReboundDirection = MovementDirection.MirrorByVector(Hit.ImpactNormal);
		MovementDirection = ReboundDirection;
		MovementDirection.GetSafeNormal();
	}
}

