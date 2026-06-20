// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ShooterGameMode.generated.h"

class UShooterUI;
class AShooterGameState;
class AShooterPlayerState;
class AController;

/**
 *  Simple GameMode for a first person shooter game
 *  Manages game UI
 *  Keeps track of team scores
 */
UCLASS(abstract)
class ECHO_DEMO_API AShooterGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Shooter")
	int32 ScoreToWin = 5;

protected:

	/** Determines how many local players should be spawned on game start */
	UPROPERTY(EditDefaultsOnly, Category="Local Multiplayer", meta = (ClampMin = 1, ClampMax = 4))
	int32 NumberOfLocalPlayers = 1;

	/** Used to assign players to different PlayerStarts in the level */
	int32 CurrentPlayerStartAssignment = 0;

protected:

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	virtual void PostLogin(APlayerController* NewPlayer) override;

	virtual void InitGameState() override;

	/** Assigns a PlayerStart to a specific player */
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

public:
	AShooterGameMode();

	/** Registers a kill and checks the match win condition */
	void RegisterKill(AController* KillerController, AController* VictimController, uint8 VictimTeamByte);

	/** Returns true if enemy NPCs should be used */
	bool ShouldSpawnEnemyNPCs() const;

protected:
	uint8 GetAssignedTeamForPlayer(AController* Controller) const;
	AShooterGameState* GetShooterGameState() const;
	void CheckForWinCondition(uint8 TeamByte, int32 NewScore);
	void EndShooterMatch(int32 WinningTeam, const FString& ResultMessage);
};
