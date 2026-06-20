// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "ShooterGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FShooterTeamScoreChangedSignature, uint8, TeamByte, int32, Score, int32, ScoreToWin);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FShooterMatchEndedSignature, const FString&, ResultMessage);

/**
 * Replicated match state for the shooter demo.
 */
UCLASS()
class ECHO_DEMO_API AShooterGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AShooterGameState();

protected:
	UPROPERTY(ReplicatedUsing=OnRep_Team0Score, BlueprintReadOnly, Category="Shooter")
	int32 Team0Score = 0;

	UPROPERTY(ReplicatedUsing=OnRep_Team1Score, BlueprintReadOnly, Category="Shooter")
	int32 Team1Score = 0;

	UPROPERTY(ReplicatedUsing=OnRep_WinningTeam, BlueprintReadOnly, Category="Shooter")
	int32 WinningTeam = INDEX_NONE;

	UPROPERTY(ReplicatedUsing=OnRep_MatchResultMessage, BlueprintReadOnly, Category="Shooter")
	FString MatchResultMessage;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Shooter")
	int32 ScoreToWin = 5;

protected:
	UFUNCTION()
	void OnRep_Team0Score();

	UFUNCTION()
	void OnRep_Team1Score();

	UFUNCTION()
	void OnRep_WinningTeam();

	UFUNCTION()
	void OnRep_MatchResultMessage();

	void BroadcastTeamScore(uint8 TeamByte);
	void BroadcastMatchEnded();

public:
	UPROPERTY(BlueprintAssignable, Category="Shooter")
	FShooterTeamScoreChangedSignature OnTeamScoreChanged;

	UPROPERTY(BlueprintAssignable, Category="Shooter")
	FShooterMatchEndedSignature OnMatchEnded;

	void SetScoreToWin(int32 InScoreToWin);
	void SetTeamScore(uint8 TeamByte, int32 NewScore);
	void SetWinningTeam(int32 InWinningTeam, const FString& InResultMessage);

	UFUNCTION(BlueprintPure, Category="Shooter")
	int32 GetTeamScore(uint8 TeamByte) const;

	UFUNCTION(BlueprintPure, Category="Shooter")
	int32 GetScoreToWin() const { return ScoreToWin; }

	UFUNCTION(BlueprintPure, Category="Shooter")
	bool HasWinner() const { return WinningTeam != INDEX_NONE; }

	UFUNCTION(BlueprintPure, Category="Shooter")
	int32 GetWinningTeam() const { return WinningTeam; }

	UFUNCTION(BlueprintPure, Category="Shooter")
	const FString& GetMatchResultMessage() const { return MatchResultMessage; }

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
