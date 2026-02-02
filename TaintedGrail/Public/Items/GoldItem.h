// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemBase.h"
#include "GoldItem.generated.h"

UCLASS()
class TAINTEDGRAIL_API AGoldItem : public AItemBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGoldItem();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	int32 GoldValue = 10;
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
