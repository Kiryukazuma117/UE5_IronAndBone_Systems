// Fill out your copyright notice in the Description page of Project Settings.


#include "TaintedGrail/Public/Characters/BaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/Attributes.h"
#include "Items/Weapon.h"
#include "NiagaraFunctionLibrary.h"
#include "Camera/CameraShakeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"


// Sets default values
ABaseCharacter::ABaseCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CharacterAttributes = CreateDefaultSubobject<UAttributes>(TEXT("CharacterAttributes"));
	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
}

// Called when the game starts or when spawned
void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ABaseCharacter::SetUnoccupied()
{
	OccupiedState = EOccupiedState::EOS_NotOcuppied;
	EnemyState = EAdversaryState::EAS_NoState;
}


void ABaseCharacter::PlayRandomMontageSection(UAnimMontage* Montage, TArray<FName> Sections)
{
	if (!Montage || Sections.Num() == 0) return;
	int NumSections = Sections.Num() - 1;
	int RandomSection = FMath::RandRange(0, NumSections);
	FName SectionName = Sections[RandomSection];
	PlayAnimMontage(Montage);
	GetMesh()->GetAnimInstance()->Montage_JumpToSection(SectionName);
}

void ABaseCharacter::PlayRandomAttack()
{
	PlayRandomMontageSection(AttackMontage, AttackSections);
}

void ABaseCharacter::PlayRandomDeath()
{
	PlayRandomMontageSection(DieMontage, DieSections);
}

void ABaseCharacter::HitReact(FVector AgressorLocation)
{
	const FVector HitLocationLowered = FVector(AgressorLocation.X, AgressorLocation.Y, GetActorLocation().Z);
	const FVector HitLocationNormalized = (HitLocationLowered - GetActorLocation()).GetSafeNormal();
	const FVector ForwardVector = GetActorForwardVector();
	float DotProduct = FVector::DotProduct(HitLocationNormalized, ForwardVector);
	float RadiansDistance = FMath::Acos(DotProduct);
	float Degreeshitangle = FMath::RadiansToDegrees(RadiansDistance);
	float Crossproduct = FVector::CrossProduct(HitLocationNormalized, ForwardVector).Z;
	if (Crossproduct < 0)
	{
		Degreeshitangle *= -1;
	}
	PlayHitReactMontage(Degreeshitangle);
	
	
	
}

void ABaseCharacter::PlayHitReactMontage(float HitDegrees)
{
	if (!HitReactMontage)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayHitReactMontage: HitReactMontage is nullptr"));
		return;
	}
 
	USkeletalMeshComponent* MeshComp = GetMesh();
	if (!MeshComp)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayHitReactMontage: SkeletalMeshComponent is nullptr"));
		return;
	}
 
	UAnimInstance* AnimInstance = MeshComp->GetAnimInstance();
	if (!AnimInstance)
	{
		UE_LOG(LogTemp, Error, TEXT("PlayHitReactMontage: AnimInstance is nullptr"));
		return;
	}
 
	FName HitReactSection = FName("FromBack");
	if (HitDegrees <= 45 && HitDegrees > -45)
	{
		HitReactSection = FName("FromFront");
	}
	else if (HitDegrees > 45 && HitDegrees <= 135)
	{
		HitReactSection = FName("FromLeft");
	}
	else if (HitDegrees > -135 && HitDegrees < -45)
	{
		HitReactSection = FName("FromRight");
	}
 
	float MontageDuration = AnimInstance->Montage_Play(HitReactMontage);
	if (MontageDuration > 0.f)
	{
		AnimInstance->Montage_JumpToSection(HitReactSection, HitReactMontage);
		UE_LOG(LogTemp, Log, TEXT("Playing HitReact Section: %s"), *HitReactSection.ToString());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("PlayHitReactMontage: Montage_Play failed"));
	}
	
}

float ABaseCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	if (CharacterAttributes)
	{
		CharacterAttributes->RestHealth(DamageAmount);
	}
	return DamageAmount;
	
	
}

void ABaseCharacter::Die()
{
	if (LiveState == ELiveState::ELS_Dead) return;
	PlayRandomDeath();
	LiveState = ELiveState::ELS_Dead;
	if (DieSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, DieSound, GetActorLocation());
	}
	DieBlueprint();
}


void ABaseCharacter::Attack()
{
	if (AttackMontage && AttackSections.Num() > 0)
	{
		PlayRandomAttack();
		
	}
	OccupiedState = EOccupiedState::EOS_Ocuppied;
}

void ABaseCharacter::WeaponBoxCollisionEnabled(ECollisionEnabled::Type CollisionEnabled)
{
	if (WeaponUsed)
	{
		WeaponUsed->SetWeaponCollision(CollisionEnabled);
	}
}

void ABaseCharacter::AttackEnd()
{
	OccupiedState = EOccupiedState::EOS_NotOcuppied;
	EnemyState = EAdversaryState::EAS_NoState;
	if (WeaponUsed)
	{
		WeaponUsed->ResetActorsHitted();
	}
	
}

void ABaseCharacter::HitTimeDilatationFunction()
{
	UWorld* World = GetWorld();
	if (World)
	{
		// Limpia cualquier timer activo para evitar solapamientos
		World->GetTimerManager().ClearTimer(TimeDilationTimerHandle);
 
		// Aplica dilatación global de tiempo 0.3 (30% velocidad)
		World->GetWorldSettings()->SetTimeDilation(HitTimeDilation);
 
		// Programa restaurar tiempo normal después de 0.5s
		World->GetTimerManager().SetTimer(TimeDilationTimerHandle, [World]()
		{
			if (World && World->GetWorldSettings())
			{
				World->GetWorldSettings()->SetTimeDilation(1.0f);
			}
		}, TimeDilationLenght, false);
	}
}

void ABaseCharacter::CreateCameraShake()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (PC && HitCameraShakeClass)
	{
		PC->PlayerCameraManager->StartCameraShake(HitCameraShakeClass, 1.f);
	}
}

// Called every frame
void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void ABaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void ABaseCharacter::GetHit(FVector AgressorLocation, FVector ImpactPoint)
{
	if (CharacterAttributes->IsAlive())
	{
		HitReact(AgressorLocation);
	}else
	{
		Die();
	}
	if (HitEffect)
	{
		FVector SelfLocation = GetActorLocation();
		FVector HitDirection = (ImpactPoint - SelfLocation).GetSafeNormal();
		FRotator HitRotation = HitDirection.Rotation();
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this,
			HitEffect,
			ImpactPoint,
			HitRotation);
	}
	if (HitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, HitSound, ImpactPoint);
	}
	OccupiedState = EOccupiedState::EOS_Ocuppied;
	HitTimeDilatationFunction();
	CreateCameraShake();
	if (WeaponUsed)
	{
		WeaponUsed->SetWeaponCollision(ECollisionEnabled::NoCollision);
	}
	
}

