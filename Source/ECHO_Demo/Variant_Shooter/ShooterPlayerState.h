// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "ShooterPlayerState.generated.h"

/**
 * Replicated player score state for the shooter demo.
 */
UCLASS()
class ECHO_DEMO_API AShooterPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AShooterPlayerState();

protected:
	UPROPERTY(Replicated, BlueprintReadOnly, Category="Shooter")
	int32 KillCount = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Shooter")
	int32 DeathCount = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Shooter")
	uint8 TeamByte = 0;

public:
	void AddKill();
	void AddDeath();
	void SetTeam(uint8 InTeamByte);

	UFUNCTION(BlueprintPure, Category="Shooter")
	int32 GetKillCount() const { return KillCount; }

	UFUNCTION(BlueprintPure, Category="Shooter")
	int32 GetDeathCount() const { return DeathCount; }

	UFUNCTION(BlueprintPure, Category="Shooter")
	uint8 GetTeam() const { return TeamByte; }

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
