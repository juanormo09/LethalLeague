// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "LethalLeagueGameMode.generated.h"

/**
 * 
 */
UCLASS()
class LETHALLEAGUE_API ALethalLeagueGameMode : public AGameMode
{
	GENERATED_BODY()

protected:

	virtual void BeginPlay() override;

	virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<APawn> LethalLeagueCharacterClass;
};
