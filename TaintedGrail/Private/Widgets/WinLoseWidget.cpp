// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/WinLoseWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "HUD/PlayerHUD.h"

void UWinLoseWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (ReplayButton)
	{
		ReplayButton->OnClicked.AddDynamic(this, &UWinLoseWidget::OnReplayButtonClicked);
	}
}

void UWinLoseWidget::OnReplayButtonClicked()
{
	if (PlayerHUD)
	{
		PlayerHUD->ReplayGame();
	}
}

void UWinLoseWidget::GetPlayerHUDReference(APlayerHUD* PlayerHUDRef)
{
	PlayerHUD = PlayerHUDRef;
}

void UWinLoseWidget::SetWinLoseText(FString WinLoseTextRef)
{
	WinLoseText->SetText(FText::FromString(WinLoseTextRef));
}
