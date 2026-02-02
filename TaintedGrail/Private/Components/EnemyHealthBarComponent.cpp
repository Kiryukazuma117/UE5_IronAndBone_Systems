// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/EnemyHealthBarComponent.h"
#include "Widgets/EnemyHealthBarWidget.h"


// Sets default values for this component's properties
UEnemyHealthBarComponent::UEnemyHealthBarComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UEnemyHealthBarComponent::BeginPlay()
{
	Super::BeginPlay();
	
	HealthBarWidget = Cast<UEnemyHealthBarWidget>(GetUserWidgetObject());
	if (HealthBarWidget)
	{
		SetHealth(1);
	}
	
	
}


// Called every frame
void UEnemyHealthBarComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                             FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UEnemyHealthBarComponent::SetHealth(float Health)
{
	if (HealthBarWidget)
	{
		HealthBarWidget->SetHealth(Health);
	}
}

