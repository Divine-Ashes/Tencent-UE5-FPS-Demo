// Copyright Epic Games, Inc. All Rights Reserved.


#include "Variant_Shooter/ShooterGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"
#include "Variant_Shooter/ShooterPlayerController.h"
#include "Variant_Shooter/ShooterGameState.h"
#include "Variant_Shooter/ShooterPlayerState.h"

AShooterGameMode::AShooterGameMode()
{
	GameStateClass = AShooterGameState::StaticClass();
	PlayerStateClass = AShooterPlayerState::StaticClass();
}

void AShooterGameMode::BeginPlay()
{
	Super::BeginPlay();

	// create each additional local player.
	// Player 0 will be created automatically as part of regular game init
	for (int32 i = 2; i <= NumberOfLocalPlayers; ++i)
	{
		if (AShooterPlayerController* NewPlayer = Cast<AShooterPlayerController>(UGameplayStatics::CreatePlayer(GetWorld(), -1, true)))
		{
			NewPlayer->SetTeam(GetAssignedTeamForPlayer(NewPlayer));
		}
	}
}

void AShooterGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (AShooterPlayerController* ShooterPC = Cast<AShooterPlayerController>(NewPlayer))
	{
		const uint8 TeamByte = GetAssignedTeamForPlayer(ShooterPC);
		ShooterPC->SetTeam(TeamByte);

		if (AShooterPlayerState* ShooterPS = ShooterPC->GetPlayerState<AShooterPlayerState>())
		{
			ShooterPS->SetTeam(TeamByte);
		}
	}
}

void AShooterGameMode::InitGameState()
{
	Super::InitGameState();

	if (AShooterGameState* ShooterGS = GetShooterGameState())
	{
		ShooterGS->SetScoreToWin(ScoreToWin);
	}
}

AActor* AShooterGameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	// build the current player tag
	FName PlayerTag = FName(*FString::Printf(TEXT("Player%d"), CurrentPlayerStartAssignment));

	// find all player starts with the matching player tag
	TArray<AActor*> PlayerStarts;

	UGameplayStatics::GetAllActorsOfClassWithTag(GetWorld(), APlayerStart::StaticClass(), PlayerTag, PlayerStarts);

	// increment the player start assignment index
	++CurrentPlayerStartAssignment;

	// if no PlayerStarts were found, default to all PlayerStarts instead
	if (PlayerStarts.IsEmpty())
	{
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), PlayerStarts);
	}

	// have we found at least one PlayerStart?
	if (!PlayerStarts.IsEmpty())
	{
		return PlayerStarts[ FMath::RandRange(0, PlayerStarts.Num() - 1) ];
	}

	// no PlayerStarts in the level
	return nullptr;
}

void AShooterGameMode::RegisterKill(AController* KillerController, AController* VictimController, uint8 VictimTeamByte)
{
	if (VictimController)
	{
		if (AShooterPlayerState* VictimPS = VictimController->GetPlayerState<AShooterPlayerState>())
		{
			VictimPS->AddDeath();
		}
	}

	if (!KillerController || KillerController == VictimController)
	{
		return;
	}

	AShooterPlayerState* KillerPS = KillerController->GetPlayerState<AShooterPlayerState>();
	if (!KillerPS)
	{
		return;
	}

	KillerPS->AddKill();

	const uint8 KillerTeam = KillerPS->GetTeam();

	if (KillerTeam == VictimTeamByte)
	{
		return;
	}

	if (AShooterGameState* ShooterGS = GetShooterGameState())
	{
		const int32 NewScore = ShooterGS->GetTeamScore(KillerTeam) + 1;
		ShooterGS->SetTeamScore(KillerTeam, NewScore);
		CheckForWinCondition(KillerTeam, NewScore);
	}
}

bool AShooterGameMode::ShouldSpawnEnemyNPCs() const
{
	return GetNumPlayers() <= 1;
}

uint8 AShooterGameMode::GetAssignedTeamForPlayer(AController* Controller) const
{
	if (const APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		return static_cast<uint8>(PlayerController->GetLocalPlayer() ? PlayerController->GetLocalPlayer()->GetControllerId() % 2 : (NumPlayers % 2));
	}

	return 1;
}

AShooterGameState* AShooterGameMode::GetShooterGameState() const
{
	return GetGameState<AShooterGameState>();
}

void AShooterGameMode::CheckForWinCondition(uint8 TeamByte, int32 NewScore)
{
	if (NewScore < ScoreToWin)
	{
		return;
	}

	const FString ResultMessage = FString::Printf(TEXT("Team %d wins with %d points"), TeamByte, NewScore);
	EndShooterMatch(TeamByte, ResultMessage);
}

void AShooterGameMode::EndShooterMatch(int32 WinningTeam, const FString& ResultMessage)
{
	if (AShooterGameState* ShooterGS = GetShooterGameState())
	{
		if (ShooterGS->HasWinner())
		{
			return;
		}

		ShooterGS->SetWinningTeam(WinningTeam, ResultMessage);
	}
}
