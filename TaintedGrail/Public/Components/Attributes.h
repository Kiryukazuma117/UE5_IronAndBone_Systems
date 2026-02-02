// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Attributes.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class TAINTEDGRAIL_API UAttributes : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UAttributes();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	//Health

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float Health = 100.0f;

	UPROPERTY(editAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxHealth = 100.0f;

	//Stamina
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float Stamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxStamina = 100.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float DodgeCost = 26.f;

	//Gold
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	int32 Gold = 0;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	bool IsAlive();
	bool CanDodge();
	FORCEINLINE float GetHealth() const { return Health; }
	FORCEINLINE float GetHealthPercentage() const { return Health / MaxHealth; }
	FORCEINLINE float GetStamina() const { return Stamina; }
	FORCEINLINE float GetStaminaPercentage() const { return Stamina / MaxStamina; }
	FORCEINLINE float GetDodgeCost() const { return DodgeCost; }
	FORCEINLINE int32 GetGold() const { return Gold; }
	void AddStamina(float NewStamina);
	void AddHealth(float Amount);
	FORCEINLINE void AddGold(int32 Amount) { Gold += Amount; }
	void RestHealth(float damage);
	void RestStamina(float damage);
};
