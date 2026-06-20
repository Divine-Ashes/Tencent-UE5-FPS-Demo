// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Shooter/ShooterGameState.h"
#include "Net/UnrealNetwork.h"

AShooterGameState::AShooterGameState()
{
	bReplicates = true;
}

void AShooterGameState::OnRep_Team0Score()
{
	BroadcastTeamScore(0);
}

void AShooterGameState::OnRep_Team1Score()
{
	BroadcastTeamScore(1);
}

void AShooterGameState::OnRep_WinningTeam()
{
	BroadcastMatchEnded();
}

void AShooterGameState::OnRep_MatchResultMessage()
{
	BroadcastMatchEnded();
}

void AShooterGameState::BroadcastTeamScore(uint8 TeamByte)
{
	OnTeamScoreChanged.Broadcast(TeamByte, GetTeamScore(TeamByte), ScoreToWin);
}

void AShooterGameState::BroadcastMatchEnded()
{
	if (WinningTeam != INDEX_NONE || !MatchResultMessage.IsEmpty())
	{
		OnMatchEnded.Broadcast(MatchResultMessage);
	}
}

void AShooterGameState::SetScoreToWin(int32 InScoreToWin)
{
	ScoreToWin = FMath::Max(1, InScoreToWin);
}

void AShooterGameState::SetTeamScore(uint8 TeamByte, int32 NewScore)
{
	if (TeamByte == 0)
	{
		Team0Score = NewScore;
		OnRep_Team0Score();
	}
	else
	{
		Team1Score = NewScore;
		OnRep_Team1Score();
	}
}

void AShooterGameState::SetWinningTeam(int32 InWinningTeam, const FString& InResultMessage)
{
	WinningTeam = InWinningTeam;
	MatchResultMessage = InResultMessage;
	OnRep_WinningTeam();
	OnRep_MatchResultMessage();
}

int32 AShooterGameState::GetTeamScore(uint8 TeamByte) const
{
	return TeamByte == 0 ? Team0Score : Team1Score;
}

void AShooterGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AShooterGameState, Team0Score);
	DOREPLIFETIME(AShooterGameState, Team1Score);
	DOREPLIFETIME(AShooterGameState, WinningTeam);
	DOREPLIFETIME(AShooterGameState, MatchResultMessage);
	DOREPLIFETIME(AShooterGameState, ScoreToWin);
}
