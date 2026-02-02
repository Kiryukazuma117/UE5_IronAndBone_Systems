// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interfaces/CharacterInterface.h"
#include "Interfaces/HitInterface.h"
#include "States/CharacterStates.h"
#include "BaseCharacter.generated.h"

class UNiagaraSystem;
class UParticleSystem;
class UAttributes;
class UAnimInstance;
class AWeapon;

UCLASS()
class TAINTEDGRAIL_API ABaseCharacter : public ACharacter, public ICharacterInterface, public IHitInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UAttributes> CharacterAttributes;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Weapon")
	FName WeaponSocket = "WeaponSocket";

	//States
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "States")
	ELiveState LiveState = ELiveState::ELS_Alive;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "States")
	EOccupiedState OccupiedState = EOccupiedState::EOS_NotOcuppied;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "States")
	EEquippedState EquippedState = EEquippedState::EES_NotEquipped;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "States")
	EAdversaryState EnemyState = EAdversaryState::EAS_Pattrolling;

	UFUNCTION(BlueprintCallable)
	void SetUnoccupied();

	//Animation

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<FName> AttackSections;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<FName> DieSections;

	void PlayRandomMontageSection(UAnimMontage* Montage, TArray<FName> Sections);

	void PlayRandomAttack();

	void PlayRandomDeath();
	
	//Animation | HitReact
	
	virtual void HitReact(FVector AgressorLocation);
	
	void PlayHitReactMontage(float HitDegrees);
	
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	
	//Reactions of hitreact;
	virtual void Die();
	
	UFUNCTION(BlueprintImplementableEvent)
	void DieBlueprint();

	//Montages
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montages")
	UAnimMontage* AttackMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montages")
	UAnimMontage* DieMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montages")
	UAnimMontage* HitReactMontage;

	//Attack
	virtual void Attack();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<AWeapon> WeaponUsed;
	
	UFUNCTION(BlueprintCallable)
	void WeaponBoxCollisionEnabled(ECollisionEnabled::Type CollisionEnabled);
	
	UFUNCTION(BlueprintCallable)
	void AttackEnd();
	
	//Sounds
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	TObjectPtr<USoundBase> HitSound;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	TObjectPtr<USoundBase> DieSound;
	
	//Effects
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	TObjectPtr<UNiagaraSystem> HitEffect;
	
	UPROPERTY(EditDefaultsOnly, Category="Effects")
	TSubclassOf<UCameraShakeBase> HitCameraShakeClass;

	
	//Timers
	FTimerHandle TimeDilationTimerHandle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timers")
	float HitTimeDilation = 0.3f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timers")
	float TimeDilationLenght = 0.2f;
	
	void HitTimeDilatationFunction();
	
	void CreateCameraShake();
	
	
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void GetHit(FVector AgressorLocation, FVector ImpactPoint) override;

	FORCEINLINE ELiveState GetLiveState() const { return LiveState; }
	FORCEINLINE EOccupiedState GetOccupiedState() const { return OccupiedState; }
	FORCEINLINE EEquippedState GetEquippedState() const { return EquippedState; }

	
};
