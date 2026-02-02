// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemBase.h"
#include "Weapon.generated.h"

class UNiagaraSystem;
class UNiagaraComponent;
class UBoxComponent;
class USoundBase;
UCLASS()
class TAINTEDGRAIL_API AWeapon : public AItemBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AWeapon();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UNiagaraComponent> WeaponEffect;

	//To attack components

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> CollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> TraceStart;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> TraceEnd;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Components")
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypesToDetect;

	//Collection of actors hitted
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TSet<AActor*> ActorsHitted;
	

	//trace to attack
	void BoxTrace();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	FVector TraceHalfSize = FVector(5,5,5);
	//Sphere Overlap
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;
	virtual void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) override;

	//Box Overlap
	UFUNCTION()
	virtual void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult);
	
	//Damage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	float Damage = 10.0f;
	
	//Explosion
	//Effects
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	TObjectPtr<UNiagaraSystem> ExplosionEffect;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	TObjectPtr<USoundBase> ExplosionSound;	
	
	//Sound
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	TObjectPtr<USoundBase> EquipSound;


public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	virtual void Equip(USceneComponent* SceneComponent,AActor* Owner, APawn* Instigator, FName SocketName);

	void AttachTo(USceneComponent* InstanceMesh ,FName SocketName);
	
	void SetWeaponCollision(ECollisionEnabled::Type NewCollision);
	void ResetActorsHitted();
	
	void MakeExplosion();
	
};
