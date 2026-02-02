// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/PlayerHUD.h"
#include "Widgets/PlayerOverlay.h"
#include "Widgets/PauseWidget.h"
#include "Widgets/WinLoseWidget.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

void APlayerHUD::BeginPlay()
{
	Super::BeginPlay();
	PlayerOverlay = CreateWidget<UPlayerOverlay>(GetWorld(), PlayerOverlayClass);
	if (PlayerOverlay)
	{
		PlayerOverlay->AddToViewport();
	}
	GetOwningPlayerController()->SetInputMode(FInputModeGameOnly());
	GetOwningPlayerController()->bShowMouseCursor = false;
}

void APlayerHUD::SetPauseGame()
{
	if (!PauseWidgetClass || !GetWorld()) return;
	if (PauseWidget && PauseWidget->IsInViewport()) return;
	PauseWidget = CreateWidget<UPauseWidget>(GetWorld(), PauseWidgetClass);
	if (PauseWidget)
	{
		PauseWidget->AddToViewport();
		PauseWidget->SetVisibility(ESlateVisibility::Visible);
		PauseWidget->GetPlayerHUDReference(this);
		APlayerController* PC = GetOwningPlayerController();
		if (PC)
		{
			PC->SetInputMode(FInputModeUIOnly());
			PC->bShowMouseCursor = true;
		}
		UGameplayStatics::SetGamePaused(GetWorld(), true);
	}


}

void APlayerHUD::SetUnPauseGame()
{
	if (!PauseWidgetClass || !GetWorld()) return;
	if (PauseWidget && PauseWidget->IsInViewport())
	{
		PauseWidget->RemoveFromParent();
		PauseWidget = nullptr;
	}
	APlayerController* PC = GetOwningPlayerController();
	if (PC)
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
	}
	UGameplayStatics::SetGamePaused(GetWorld(), false);
}

void APlayerHUD::SetWinLoseGameScreen(const FString& WinLoseMessage)
{
	if (!GetWorld() || !WinLoseWidgetClass) return;
	if (WinLoseWidget && WinLoseWidget->IsInViewport()) return;
	WinLoseWidget = CreateWidget<UWinLoseWidget>(GetWorld(), WinLoseWidgetClass);
	if (WinLoseWidget)
	{
		WinLoseWidget->AddToViewport();
		WinLoseWidget->SetWinLoseText(WinLoseMessage);
		WinLoseWidget->GetPlayerHUDReference(this);
	}
	APlayerController* PC = GetOwningPlayerController();
	if (PC)
	{
		PC->SetInputMode(FInputModeUIOnly());
		PC->bShowMouseCursor = true;
	}
	UGameplayStatics::SetGamePaused(GetWorld(), true);
}

void APlayerHUD::ReplayGame()
{
	if (WinLoseWidget)
	{
		WinLoseWidget->RemoveFromParent();
		WinLoseWidget = nullptr;
	}
	if (PauseWidget)
	{
		PauseWidget->RemoveFromParent();
		PauseWidget = nullptr;
	}
	if(PlayerOverlay)
	{
		PlayerOverlay->RemoveFromParent();
		PlayerOverlay = nullptr;
	}
	if (APlayerController* PC = GetOwningPlayerController())
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->bShowMouseCursor = false;
	}
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	UGameplayStatics::OpenLevel(GetWorld(), "MainLevel");
}

void APlayerHUD::SetPlayerHealth(float Health)
{
	if (PlayerOverlay)
	{
		PlayerOverlay->SetHealthPercent(Health);
	}
}

void APlayerHUD::SetPlayerStamina(float Stamina)
{
	if (PlayerOverlay)
	{
		PlayerOverlay->SetStaminaPercent(Stamina);
	}
}

void APlayerHUD::SetPlayerGold(int32 Gold)
{
	if (PlayerOverlay)
	{
		PlayerOverlay->SetGold(Gold);
	}
}
