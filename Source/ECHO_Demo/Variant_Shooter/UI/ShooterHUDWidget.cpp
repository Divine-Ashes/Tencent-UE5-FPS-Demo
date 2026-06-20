// Copyright Epic Games, Inc. All Rights Reserved.

#include "Variant_Shooter/UI/ShooterHUDWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Blueprint/WidgetTree.h"

TSharedRef<SWidget> UShooterHUDWidget::RebuildWidget()
{
	WidgetTree->RootWidget = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	UCanvasPanel* RootCanvas = Cast<UCanvasPanel>(WidgetTree->RootWidget);

	ScoreTextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ScoreText"));
	ScoreTextBlock->SetText(FText::FromString(TEXT("Team 0: 0  |  Team 1: 0")));

	if (UCanvasPanelSlot* ScoreSlot = RootCanvas->AddChildToCanvas(ScoreTextBlock))
	{
		ScoreSlot->SetAutoSize(true);
		ScoreSlot->SetPosition(FVector2D(40.0f, 30.0f));
	}

	ResultTextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ResultText"));
	ResultTextBlock->SetVisibility(ESlateVisibility::Collapsed);

	if (UCanvasPanelSlot* ResultSlot = RootCanvas->AddChildToCanvas(ResultTextBlock))
	{
		ResultSlot->SetAutoSize(true);
		ResultSlot->SetPosition(FVector2D(40.0f, 80.0f));
	}

	RefreshScoreText();

	return Super::RebuildWidget();
}

void UShooterHUDWidget::UpdateTeamScore(uint8 TeamByte, int32 Score, int32 ScoreToWin)
{
	if (TeamByte == 0)
	{
		Team0Score = Score;
	}
	else
	{
		Team1Score = Score;
	}

	CachedScoreToWin = ScoreToWin;
	RefreshScoreText();
}

void UShooterHUDWidget::ShowMatchResult(const FString& ResultMessage)
{
	if (IsValid(ResultTextBlock))
	{
		ResultTextBlock->SetText(FText::FromString(ResultMessage));
		ResultTextBlock->SetVisibility(ESlateVisibility::Visible);
	}
}

void UShooterHUDWidget::RefreshScoreText()
{
	if (IsValid(ScoreTextBlock))
	{
		const FString ScoreString = FString::Printf(
			TEXT("Team 0: %d  |  Team 1: %d  |  Target: %d"),
			Team0Score,
			Team1Score,
			CachedScoreToWin);
		ScoreTextBlock->SetText(FText::FromString(ScoreString));
	}
}
