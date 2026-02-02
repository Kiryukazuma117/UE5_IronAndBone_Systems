// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "PlayerHUD.generated.h"

class UWinLoseWidget;
class UPauseWidget;
class UPlayerOverlay;
/**
 * 
 */
UCLASS()
class TAINTEDGRAIL_API APlayerHUD : public AHUD
{
	GENERATED_BODY()
protected:
	virtual void BeginPlay() override;
	
	//Player Overlay
	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	TSubclassOf<UPlayerOverlay> PlayerOverlayClass;
	
	UPROPERTY(VisibleAnywhere, Category = "HUD")
	TObjectPtr<UPlayerOverlay> PlayerOverlay;
	
	//Pause Widget
	
	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	TSubclassOf<UPauseWidget> PauseWidgetClass;
	
	UPROPERTY(VisibleAnywhere, Category = "HUD")
	TObjectPtr<UPauseWidget> PauseWidget;
	
	//WinLose Widget
	
	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	TSubclassOf<UWinLoseWidget> WinLoseWidgetClass;
	
	UPROPERTY(VisibleAnywhere, Category = "HUD")
	TObjectPtr<UWinLoseWidget> WinLoseWidget;
	
	
	
public:
	//Calleable Functions
	//PlayerOverlay
	void SetPlayerHealth(float Health);
	
	void SetPlayerStamina(float Stamina);
	
	void SetPlayerGold(int32 Gold);
	
	//Pause
	void SetPauseGame();
	
	void SetUnPauseGame();
	
	//WinLose
	void SetWinLoseGameScreen(const FString& WinLoseMessage);
	void ReplayGame();
	
};
