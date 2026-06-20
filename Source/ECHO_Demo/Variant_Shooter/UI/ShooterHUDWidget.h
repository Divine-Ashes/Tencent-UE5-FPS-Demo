// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShooterHUDWidget.generated.h"

class UTextBlock;

/**
 * Simple runtime HUD for score and match result display.
 */
UCLASS()
class ECHO_DEMO_API UShooterHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual TSharedRef<SWidget> RebuildWidget() override;

	void UpdateTeamScore(uint8 TeamByte, int32 Score, int32 ScoreToWin);
	void ShowMatchResult(const FString& ResultMessage);

protected:
	UPROPERTY()
	TObjectPtr<UTextBlock> ScoreTextBlock;

	UPROPERTY()
	TObjectPtr<UTextBlock> ResultTextBlock;

	int32 Team0Score = 0;
	int32 Team1Score = 0;
	int32 CachedScoreToWin = 0;

	void RefreshScoreText();
};
