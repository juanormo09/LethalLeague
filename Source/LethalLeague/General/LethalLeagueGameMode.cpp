// Fill out your copyright notice in the Description page of Project Settings.


#include "General/LethalLeagueGameMode.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h" 
#include "Character/LethalLeagueCharacter.h"
#include "Kismet/GameplayStatics.h"

void ALethalLeagueGameMode::BeginPlay()
{
	Super::BeginPlay();
	if (UGameplayStatics::GetPlayerController(GetWorld(), 1) == nullptr)
	{
		UGameplayStatics::CreatePlayer(GetWorld(), 1, true);
	}
}

void ALethalLeagueGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{
	Super::HandleStartingNewPlayer_Implementation(NewPlayer);

	int32 PlayerIndex = UGameplayStatics::GetPlayerControllerID(NewPlayer);

	FName StartTag = (PlayerIndex == 0) ? FName("Player1Start") : FName("Player2Start");

	AActor* StartSpot =  nullptr;

	for (TActorIterator<APlayerStart>It(GetWorld()); It; ++It)
	{
		if (It->PlayerStartTag == StartTag)
		{
			StartSpot = *It;
			break;
		}
	}

	if (!StartSpot)
	{
		UE_LOG(LogTemp, Warning, TEXT("No se encontro player start con tag %s"), *StartTag.ToString());
		return;
	}

	TSubclassOf<APawn> ChoosenPanwClass = LethalLeagueCharacterClass;

	FTransform SpawnTransform = StartSpot->GetActorTransform();	
	ALethalLeagueCharacter* Lizard = GetWorld()->SpawnActor<ALethalLeagueCharacter>(ChoosenPanwClass, SpawnTransform);
	if (Lizard)
	{
		NewPlayer->Possess(Lizard);
	}
}
