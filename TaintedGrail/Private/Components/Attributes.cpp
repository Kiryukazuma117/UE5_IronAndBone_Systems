// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Attributes.h"


// Sets default values for this component's properties
UAttributes::UAttributes()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAttributes::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UAttributes::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

bool UAttributes::IsAlive()
{
	return Health > 0;
}

bool UAttributes::CanDodge()
{
	return Stamina > DodgeCost;
}

void UAttributes::AddStamina(float NewStamina)
{
	Stamina += NewStamina;
	Stamina = FMath::Clamp(Stamina, 0.0f, MaxStamina);
	
}

void UAttributes::AddHealth(float Amount)
{
	Health += Amount;
	Health = FMath::Clamp(Health, 0.0f, MaxHealth);
}

void UAttributes::RestHealth(float damage)
{
	Health -= damage;
	Health = FMath::Clamp(Health, 0.0f, MaxHealth);
}

void UAttributes::RestStamina(float damage)
{
	Stamina -= damage;
	Stamina = FMath::Clamp(Stamina, 0.0f, MaxStamina);
}

