// Fill out your copyright notice in the Description page of Project Settings.


#include "Destructible/DestructibleItemSpawner.h"
#include "Components/BoxComponent.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Items/ItemBase.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ADestructibleItemSpawner::ADestructibleItemSpawner()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	Capsule = CreateDefaultSubobject<UBoxComponent>(TEXT("Capsule Component"));
	SetRootComponent(Capsule);
	GeometryCollectionComponent = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("Geometry Collection Component"));
	GeometryCollectionComponent->SetupAttachment(RootComponent);
	GeometryCollectionComponent->SetNotifyBreaks(true);
}

// Called when the game starts or when spawned
void ADestructibleItemSpawner::BeginPlay()
{
	Super::BeginPlay();
	GeometryCollectionComponent->OnChaosBreakEvent.AddDynamic(this, &ADestructibleItemSpawner::OnChaosBreakEvent);
	
}

void ADestructibleItemSpawner::OnChaosBreakEvent(const FChaosBreakEvent& BreakEvent)
{
	UE_LOG(LogTemp, Warning, TEXT("OnChaosBreakEvent triggered at location: %s"), *BreakEvent.Location.ToString());
	if (ItemClasses.Num() > 0 && CanSpawn)
	{
		int32 ItemIndex = FMath::RandRange(0, ItemClasses.Num() - 1);
		FVector SpawnLocation = GetActorLocation() + FVector(0.f, 0.f, ItemSpawnHeight);
		GetWorld()->SpawnActor<AItemBase>(ItemClasses[ItemIndex], SpawnLocation, FRotator::ZeroRotator);
		CanSpawn = false;
		if (BreakSound)
		{
			UGameplayStatics::SpawnSoundAtLocation(this, BreakSound, SpawnLocation);
		}
		GetWorldTimerManager().SetTimer(LifeEndTimerHandle,this, &ADestructibleItemSpawner::DestroySelf, 10);
	}
	Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ADestructibleItemSpawner::DestroySelf()
{
	Destroy();
}

// Called every frame
void ADestructibleItemSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

