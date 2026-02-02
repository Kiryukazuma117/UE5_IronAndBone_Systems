// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/PlayerBase.h"
#include "EnhancedInputComponent.h"      // Para usar UEnhancedInputComponent
#include "EnhancedInputSubsystems.h"     // Para acceder a UEnhancedInputLocalPlayerSubsystem
#include "InputAction.h"                 // Para usar UInputAction
#include "GameFramework/PlayerController.h"
#include "Camera/CameraComponent.h"
#include "Components/Attributes.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Items/Weapon.h"
#include "HUD/PlayerHUD.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
APlayerBase::APlayerBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->bUsePawnControlRotation = true;
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent);
	

}

// Called when the game starts or when spawned
void APlayerBase::BeginPlay()
{
	Super::BeginPlay();
	AddInputMappingContext();
	Tags.Add(FName("Player"));
	PlayerHUD = Cast<APlayerHUD>(MyPlayerController->GetHUD());
	GetWorldTimerManager().SetTimer(StaminaTimer, this, &APlayerBase::StaminaTimerFunction, StaminaTimerRate, true);
	if (CharacterAttributes && PlayerHUD)
	{
		PlayerHUD->SetPlayerHealth(CharacterAttributes->GetHealthPercentage());
		PlayerHUD->SetPlayerGold(CharacterAttributes->GetGold());
	}
	
}

void APlayerBase::AddInputMappingContext()
{
	MyPlayerController = Cast<APlayerController>(GetController());
	if (!MyPlayerController)
	{
		return;
	}

	ULocalPlayer* LocalPlayer = MyPlayerController->GetLocalPlayer();
	if (!LocalPlayer)
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (!Subsystem)
	{
		return;
	}

	Subsystem->AddMappingContext(PlayerInputMappingContext, 0);
}

void APlayerBase::UpppFunction()
{
	if (!CanMove()) return;
	Jump();
	if (JumpStartMontage && !GetCharacterMovement()->IsFalling())
	{
		PlayAnimMontage(JumpStartMontage);
	}
}

void APlayerBase::LookFunction(const FInputActionValue& Value)
{
	const FVector2D LookVector = Value.Get<FVector2D>();
	AddControllerYawInput(LookVector.X);
	AddControllerPitchInput(LookVector.Y);
}

void APlayerBase::MoveFunction(const FInputActionValue& Value)
{
	if (!CanMove()) return;
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (Controller && MovementVector != FVector2D::ZeroVector)
	{
		// Solo yaw para movimiento horizontal
		const FRotator YawRot(0.f, Controller->GetControlRotation().Yaw, 0.f);
 
		// Direcciones forward y right relativas a la cámara
		const FVector ForwardDir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::X);
		const FVector RightDir = FRotationMatrix(YawRot).GetUnitAxis(EAxis::Y);
 
		AddMovementInput(ForwardDir, MovementVector.Y);
		AddMovementInput(RightDir, MovementVector.X);
		
	}
}

void APlayerBase::DodgeFunction()
{
	if (DodgeMontage && CanDodge() && PlayerHUD)
	{
		PlayAnimMontage(DodgeMontage);
		OccupiedState = EOccupiedState::EOS_Ocuppied;
		CharacterAttributes->RestStamina(CharacterAttributes->GetDodgeCost());
		PlayerHUD->SetPlayerStamina(CharacterAttributes->GetStaminaPercentage());
	}
}

void APlayerBase::DodgeInvulnerability(ECollisionEnabled::Type CollisionEnabled)
{
	if (GetMesh())
	{
		GetMesh()->SetCollisionEnabled(CollisionEnabled);
	}
}

void APlayerBase::PauseFunction()
{
	if (PlayerHUD)
	{
		PlayerHUD->SetPauseGame();
	}
}

bool APlayerBase::CanMove()
{
	return OccupiedState == EOccupiedState::EOS_NotOcuppied &&
	LiveState == ELiveState::ELS_Alive;
}

bool APlayerBase::CanAttack()
{
	return EquippedState == EEquippedState::EES_Equipped &&
		LiveState == ELiveState::ELS_Alive &&
			WeaponUsed != nullptr &&
				OccupiedState == EOccupiedState::EOS_NotOcuppied &&
					!GetCharacterMovement()->IsFalling();
}

bool APlayerBase::CanEquipUnequip()
{
	return WeaponUsed &&
		LiveState == ELiveState::ELS_Alive && 
			OccupiedState == EOccupiedState::EOS_NotOcuppied && 
				!GetCharacterMovement()->IsFalling();
}

bool APlayerBase::CanDodge()
{
	return CanMove() &&
		DodgeMontage != nullptr &&
			CharacterAttributes->CanDodge() &&
				!GetCharacterMovement()->IsFalling();
}

void APlayerBase::EquipFunction()
{
	if (WeaponOverlapped)
	{
		WeaponUsed = WeaponOverlapped;
		WeaponUsed->Equip(GetMesh(), this, this, WeaponSocket);
		EquippedState = EEquippedState::EES_Equipped;
	}
}

void APlayerBase::EquipUnequipFunction()
{
	if (!CanEquipUnequip()) return;
	if (EquippedState == EEquippedState::EES_Equipped)
	{
		if (UnequipMontage)
		{
			PlayAnimMontage(UnequipMontage);
			EquippedState = EEquippedState::EES_NotEquipped;
			OccupiedState = EOccupiedState::EOS_Ocuppied;
		}
		
	}
	else
	{
		if (EquipMontage)
		{
			PlayAnimMontage(EquipMontage);
			EquippedState = EEquippedState::EES_Equipped;
			OccupiedState = EOccupiedState::EOS_Ocuppied;
		}
		
	}
	
}

void APlayerBase::AttachToBack()
{
	if (WeaponUsed)
	{
		WeaponUsed->AttachTo(GetMesh(), FName("BackSocket"));
	}
}

void APlayerBase::AttachToHand()
{
	if (WeaponUsed)
	{
		WeaponUsed->AttachTo(GetMesh(), FName("WeaponSocket"));
	}
}

void APlayerBase::AttackFunction()
{
	if (!CanAttack()) return;
	Attack();
}


void APlayerBase::AddHealth(float Health)
{
	if (CharacterAttributes && PlayerHUD)
	{
		CharacterAttributes->AddHealth(Health);
		PlayerHUD->SetPlayerHealth(CharacterAttributes->GetHealthPercentage());
	}
}

float APlayerBase::TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, class AController* EventInstigator,
	AActor* DamageCauser)
{
	Super::TakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);
	if (PlayerHUD && CharacterAttributes)
	{
		PlayerHUD->SetPlayerHealth(CharacterAttributes->GetHealthPercentage());
	}
	return Damage;
}

void APlayerBase::StaminaTimerFunction()
{
	if (CharacterAttributes && PlayerHUD)
	{
		CharacterAttributes->AddStamina(AddStaminaValue);
		PlayerHUD->SetPlayerStamina(CharacterAttributes->GetStaminaPercentage());
	}
}

void APlayerBase::Die()
{
	Super::Die();
}

void APlayerBase::CreateWinScreen()
{
	WinGameScreen();
	if (WinSound)
	{
		UGameplayStatics::PlaySound2D(this, WinSound);
	}
}

void APlayerBase::CreateLoseScreen()
{
	LoseGameScreen();
	if (LoseSound)
	{
		UGameplayStatics::PlaySound2D(this, LoseSound);
	}
}

// Called every frame
void APlayerBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void APlayerBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (UpppAction)
		{
			EnhancedInputComponent->BindAction(UpppAction, ETriggerEvent::Triggered, this, &APlayerBase::UpppFunction);
		}
		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerBase::LookFunction);
		}
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerBase::MoveFunction);
		}
		if (EquipAction)
		{
			EnhancedInputComponent->BindAction(EquipAction, ETriggerEvent::Started, this, &APlayerBase::EquipFunction);
		}
		if (EquipUnequipAction)
		{
			EnhancedInputComponent->BindAction(EquipUnequipAction, ETriggerEvent::Started, this, &APlayerBase::EquipUnequipFunction);
		}
		if (AttackAction)
		{
			EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &APlayerBase::AttackFunction);
		}
		if (DodgeAction)
		{
			EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Started, this, &APlayerBase::DodgeFunction);
		}
		if (PauseAction)
		{
			EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Started, this, &APlayerBase::PauseFunction);
		}
	
	}
}

void APlayerBase::GetWeaponReference(AWeapon* Weapon)
{
	WeaponOverlapped = Weapon;
}

void APlayerBase::AddGold(int32 Gold)
{
	if (CharacterAttributes && PlayerHUD)
	{
		CharacterAttributes->AddGold(Gold);
		PlayerHUD->SetPlayerGold(CharacterAttributes->GetGold());
	}
}

void APlayerBase::WinGameScreen()
{
	if (PlayerHUD)
	{
		PlayerHUD->SetWinLoseGameScreen(WinText);
	}
}

void APlayerBase::LoseGameScreen()
{
	if (PlayerHUD)
	{
		PlayerHUD->SetWinLoseGameScreen(LoseText);
	}
}


