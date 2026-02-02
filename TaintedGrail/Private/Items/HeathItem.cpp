// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/HeathItem.h"
#include "Interfaces/PlayerInterface.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AHeathItem::AHeathItem()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AHeathItem::BeginPlay()
{
	Super::BeginPlay();
	
}

void AHeathItem::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnSphereOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
	if (IsOverlapPlayer(OtherActor))
	{
		IPlayerInterface* PlayerInterface = Cast<IPlayerInterface>(OtherActor);
		if (PlayerInterface)
		{
			PlayerInterface->AddHealth(HeathValue);
			Destroy();
			if (TakenSound)
			{
				UGameplayStatics::PlaySoundAtLocation(this, TakenSound, GetActorLocation());
			}
		}
	}
}

// Called every frame
void AHeathItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AHeathItem::SetHealth(float Heath)
{
	HeathValue = Heath;
}

