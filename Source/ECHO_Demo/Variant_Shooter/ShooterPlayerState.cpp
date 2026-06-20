// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Shooter/ShooterPlayerState.h"
#include "Net/UnrealNetwork.h"

AShooterPlayerState::AShooterPlayerState()
{
	bReplicates = true;
}

void AShooterPlayerState::AddKill()
{
	++KillCount;
	SetScore(static_cast<float>(KillCount));
}

void AShooterPlayerState::AddDeath()
{
	++DeathCount;
}

void AShooterPlayerState::SetTeam(uint8 InTeamByte)
{
	TeamByte = InTeamByte;
}

void AShooterPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AShooterPlayerState, KillCount);
	DOREPLIFETIME(AShooterPlayerState, DeathCount);
	DOREPLIFETIME(AShooterPlayerState, TeamByte);
}
