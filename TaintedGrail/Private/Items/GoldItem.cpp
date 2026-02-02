// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/GoldItem.h"

#include "Interfaces/PlayerInterface.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AGoldItem::AGoldItem()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AGoldItem::BeginPlay()
{
	Super::BeginPlay();
	
}

void AGoldItem::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnSphereOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
	if (IsOverlapPlayer(OtherActor))
	{
		IPlayerInterface* PlayerInterface = Cast<IPlayerInterface>(OtherActor);
		if (PlayerInterface)
		{
			PlayerInterface->AddGold(GoldValue);
			Destroy();
			if (TakenSound)
			{
				UGameplayStatics::PlaySoundAtLocation(this, TakenSound, GetActorLocation());
			}
		}
	}
}

// Called every frame
void AGoldItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

