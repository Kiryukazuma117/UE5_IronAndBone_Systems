// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DestructibleItemSpawner.generated.h"
class UBoxComponent;
class AItemBase;
class UCapsuleComponent;
class USoundBase;
UCLASS

()
class TAINTEDGRAIL_API ADestructibleItemSpawner : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADestructibleItemSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	//Components
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> Capsule;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Destruction")
	UGeometryCollectionComponent* GeometryCollectionComponent;
	
	//Items to spawn
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Destruction")
	TArray<TSubclassOf<AItemBase>> ItemClasses;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Destruction")
	float ItemSpawnHeight = 20.f;
	
	UPROPERTY()
	bool CanSpawn = true;
	
	//Break Event
	
	UFUNCTION()
	void OnChaosBreakEvent(const FChaosBreakEvent& BreakEvent);
	
	//Sounds
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	TObjectPtr<USoundBase> BreakSound;
	
	//LifeEnd
	
	FTimerHandle LifeEndTimerHandle;
	
	void DestroySelf();

	

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
