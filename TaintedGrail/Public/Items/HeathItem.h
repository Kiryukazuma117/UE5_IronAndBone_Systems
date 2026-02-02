// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemBase.h"
#include "HeathItem.generated.h"

UCLASS()
class TAINTEDGRAIL_API AHeathItem : public AItemBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AHeathItem();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;
	
	//Heath
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	float HeathValue = 20.f;
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	void SetHealth(float Heath);
};
