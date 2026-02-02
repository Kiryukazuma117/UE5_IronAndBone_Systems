// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/PauseWidget.h"
#include "Components/Button.h"
#include "HUD/PlayerHUD.h"

void UPauseWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (ResumeButton)
	{
		ResumeButton->OnClicked.AddDynamic(this, &UPauseWidget::OnResumeButtonClicked);
	}
}

void UPauseWidget::OnResumeButtonClicked()
{
	if (PlayerHUD)
	{
		PlayerHUD->SetUnPauseGame();
	}
}

void UPauseWidget::GetPlayerHUDReference(APlayerHUD* PlayerHUDRef)
{
	PlayerHUD = PlayerHUDRef;
}
