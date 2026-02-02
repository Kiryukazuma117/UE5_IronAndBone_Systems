// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WinLoseWidget.generated.h"
class UTextBlock;
class UButton;
class APlayerHUD;
/**
 * 
 */
UCLASS()
class TAINTEDGRAIL_API UWinLoseWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void OnReplayButtonClicked();
	
	UPROPERTY()
	TObjectPtr<APlayerHUD> PlayerHUD;
	
	UPROPERTY(meta = (BindWidget))
	UButton* ReplayButton;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* WinLoseText;
	
public:
	void GetPlayerHUDReference(APlayerHUD* PlayerHUDRef);
	void SetWinLoseText(FString WinLoseTextRef);
};
