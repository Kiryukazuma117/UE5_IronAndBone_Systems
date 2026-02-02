// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseWidget.generated.h"

class APlayerHUD;
class UButton;
/**
 * 
 */
UCLASS()
class TAINTEDGRAIL_API UPauseWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void OnResumeButtonClicked();
	
	UPROPERTY()
	TObjectPtr<APlayerHUD> PlayerHUD;
	
	UPROPERTY(meta = (BindWidget))
	UButton* ResumeButton;
	
public:
	void GetPlayerHUDReference(APlayerHUD* PlayerHUDRef);
	
};
