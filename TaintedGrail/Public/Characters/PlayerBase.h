// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "InputActionValue.h"
#include "Interfaces/PlayerInterface.h"
#include "PlayerBase.generated.h"


class AWeapon;
class UInputMappingContext;
class UInputAction;
class APlayerController;
class UCharacterMovementComponent;
class UCameraComponent;
class USpringArmComponent;
class UAnimMontage;
class APlayerHUD;
UCLASS()

class TAINTEDGRAIL_API APlayerBase : public ABaseCharacter, public IPlayerInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//Player Extra Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpringArmComponent> SpringArmComponent;

	// Input Components
	// Player Controller
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<APlayerController> MyPlayerController;
	
	// InputMappingContext
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<class UInputMappingContext> PlayerInputMappingContext;

	void AddInputMappingContext();

	// Input Actions with their functions

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> UpppAction;
	void UpppFunction();
	
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;
	void LookFunction(const FInputActionValue& Value);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;
	void MoveFunction(const FInputActionValue& Value);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> EquipAction;
	void EquipFunction();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> AttackAction;
	void AttackFunction();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> EquipUnequipAction;
	void EquipUnequipFunction();
	UFUNCTION(BlueprintCallable)
	void AttachToBack();
	UFUNCTION(BlueprintCallable)
	void AttachToHand();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> DodgeAction;
	void DodgeFunction();
	UFUNCTION(BlueprintCallable)
	void DodgeInvulnerability(ECollisionEnabled::Type CollisionEnabled);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> PauseAction;
	void PauseFunction();
	

	//CanDo
	bool CanMove();

	bool CanAttack();
	
	bool CanEquipUnequip();
	
	bool CanDodge();

	//Weapon Used
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<AWeapon> WeaponOverlapped;

	//Montages
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montages")
	TObjectPtr<UAnimMontage> EquipMontage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montages")
	TObjectPtr<UAnimMontage> UnequipMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montages")
	TObjectPtr<UAnimMontage> DodgeMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Montages")
	TObjectPtr<UAnimMontage> JumpStartMontage;
	

	//Inteface Player
	virtual void AddHealth(float Health) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	TObjectPtr<APlayerHUD> PlayerHUD;
	
	//Take Damage

	virtual float TakeDamage(float Damage, struct FDamageEvent const & DamageEvent, class AController * EventInstigator, AActor * DamageCauser) override;
	
	//Dodge Values
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timers")
	float AddStaminaValue = .4;
	//Timers
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Timers")
	FTimerHandle StaminaTimer;
	void StaminaTimerFunction();
	float StaminaTimerRate = .1;
	
	//Die
	
	virtual void Die() override;
	
	//WinLose 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WinLose")
	FString WinText = "You Win!";
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WinLose")
	FString LoseText = "You Lose!";
	
	UFUNCTION(BlueprintCallable)
	void CreateWinScreen();
	
	UFUNCTION(BlueprintCallable)
	void CreateLoseScreen();
	
	//Sounds
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	TObjectPtr<USoundBase> WinSound;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sounds")
	TObjectPtr<USoundBase> LoseSound;
	

	

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void GetWeaponReference(AWeapon* Weapon) override;
	
	virtual void AddGold(int32 Gold) override;
	
	void WinGameScreen();
	
	void LoseGameScreen();
	
};
