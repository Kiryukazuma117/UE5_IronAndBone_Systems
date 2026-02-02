// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerOverlay.generated.h"

class UTextBlock;
class UProgressBar;
/**
 * 
 */
UCLASS()
class TAINTEDGRAIL_API UPlayerOverlay : public UUserWidget
{
	GENERATED_BODY()
protected:
	UPROPERTY(meta = (BindWidget))
	UProgressBar* HealthBar;
	
	UPROPERTY(meta = (BindWidget))
	UProgressBar* StaminaBar;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* GoldText;
public:
	void SetHealthPercent(float HealthPercent);
	void SetStaminaPercent(float StaminaPercent);
	void SetGold(int32 Gold);
	
};
