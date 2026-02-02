// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/PlayerOverlay.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"

void UPlayerOverlay::SetHealthPercent(float HealthPercent)
{
	if (HealthBar)
	{
	HealthBar->SetPercent(HealthPercent);
		
	}
}

void UPlayerOverlay::SetStaminaPercent(float StaminaPercent)
{
	if (StaminaBar)
	{
		StaminaBar->SetPercent(StaminaPercent);
	}
}

void UPlayerOverlay::SetGold(int32 Gold)
{
	FText GoldNumber = FText::AsNumber(Gold);
	if (GoldText)
	{
		GoldText->SetText(GoldNumber);
	}
	
}
