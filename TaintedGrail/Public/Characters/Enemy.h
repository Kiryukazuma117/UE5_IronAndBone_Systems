// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "Enemy.generated.h"

class AAIController;
class UEnemyHealthBarComponent;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;
struct FAIStimulus;
class AWeapon;
class AItemBase;
UCLASS()
class TAINTEDGRAIL_API AEnemy : public ABaseCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	//Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UEnemyHealthBarComponent> HealthBar;
	
	//Die
	
	virtual void Die() override;
	
	UFUNCTION(BlueprintCallable)
	void SelfExplosion();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Die")
	TSubclassOf<AItemBase> DieItem;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Die")
	float ItemHealthValue = 20.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Die")
	float DieItemHeight = 40.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Die")
	float DestroyTime = 10.f;
	
	FTimerHandle DeathTimerHandle;
	
	UFUNCTION()
	void DestroySelf();
	
	//HitReact
	
	virtual void HitReact(FVector AgressorLocation) override;
	//AI
	// Targets
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Targets")
	TObjectPtr<AActor> PatrolTarget;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Targets")
	TArray<TObjectPtr<AActor>> PatrolTargets;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Targets")
	TObjectPtr<AActor> CombatTarget;
	
	// AI Navigation
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<AAIController> IAController;
	
	void GetValidPatrolTarget();
	
	bool InRange(AActor* Target, float Range);
	
	void MoveToTarget(AActor* Target);
	
	void CheckAndChangePatrolTarget();
	
	//Perception Sense
	UPROPERTY(VisibleAnywhere, Category = "AI")
	TObjectPtr<UAIPerceptionComponent> PerceptionComponent;
 
	UPROPERTY()
	TObjectPtr<UAISenseConfig_Sight> SightConfig;
 
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Senses")
	float SightRadiusDistance = 4000;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Senses")
	float LoseSightRadiusDistance = 4100;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Senses")
	float SightDegrees = 45.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Senses")
	float SightMaxAge = 1.f;
	
	//Check Condicions of the combat target
	bool CombatTargetLost();
	
	bool CanChase();
	
	bool CanAttack();

	void CheckCombatTarget();
	
	void ChaseCombatTarget();
	
	void ReturnToPatrol();
	
	
	//AI Ranges
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float ReachPatrolRange = 100.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float CombatRange = 100.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float ChaseRange = 800.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float MoveToAcceptanceRadious = 50.f;
	
	//Timers
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	FTimerHandle TickLiteTimerHandle;
	void TickLite();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	FTimerHandle ChangePatrolTargetTimerHandle;
	void MoveToNextTarget();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	FTimerHandle AttackTimer;
	virtual void Attack() override;
	
	
	//Movement
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float PatrolSpeed = 150.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float CombatSpeed = 600.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MinPatrolWaitTime = 5;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MaxPatrolWaitTime = 10;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float AttackTime = 1.5f;
	
	//TakeDamage
	
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
	
	//Weapon
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	TSubclassOf<AWeapon> EnemyWeaponClass;
	
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void GetHit(FVector AgressorLocation, FVector ImpactPoint) override;
};
