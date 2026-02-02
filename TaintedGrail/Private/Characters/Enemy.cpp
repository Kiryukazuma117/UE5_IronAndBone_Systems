// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/Enemy.h"
#include "AIController.h"
#include "Components/Attributes.h"
#include "Components/CapsuleComponent.h"
#include "Components/EnemyHealthBarComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Items/Weapon.h"
#include "Items/ItemBase.h"
#include "Items/HeathItem.h"


// Sets default values
AEnemy::AEnemy()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	HealthBar = CreateDefaultSubobject<UEnemyHealthBarComponent>(TEXT("Health Bar"));
	HealthBar->SetupAttachment(RootComponent);
	// Crear componente percepción
	PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComponent"));
	// Crear y configurar sentido vista
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = SightRadiusDistance;
	SightConfig->LoseSightRadius = LoseSightRadiusDistance;
	SightConfig->PeripheralVisionAngleDegrees = SightDegrees;
	SightConfig->SetMaxAge(SightMaxAge);
 
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
 
	// Añadir configuración al componente
	PerceptionComponent->ConfigureSense(*SightConfig);
	PerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());
}

// Called when the game starts or when spawned
void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	IAController = Cast<AAIController>(GetController());
	GetWorldTimerManager().SetTimer(TickLiteTimerHandle,this, &AEnemy::TickLite, 0.1f, true);
	GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
	MoveToTarget(PatrolTarget);
	if (PerceptionComponent)
	{
		PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemy::OnTargetPerceptionUpdated);
	}
	if (EnemyWeaponClass)
	{
		FActorSpawnParameters SpawnParams;
		WeaponUsed = GetWorld()->SpawnActor<AWeapon>(EnemyWeaponClass, GetActorLocation(), FRotator::ZeroRotator, SpawnParams);
	}
	if (WeaponUsed)
	{
		WeaponUsed->Equip(GetMesh(), this, this, WeaponSocket);
	}
	if (HealthBar)
	{
		HealthBar->SetVisibility(false);
	}
	
}

void AEnemy::Die()
{
	Super::Die();
	HealthBar->SetVisibility(false);
	GetWorldTimerManager().ClearTimer(TickLiteTimerHandle);
	GetWorldTimerManager().ClearTimer(ChangePatrolTargetTimerHandle);
	GetWorldTimerManager().ClearTimer(AttackTimer);
	if (DieItem)
	{
		FVector ItemHeight =GetActorLocation() + FVector(0,0, DieItemHeight);
		AItemBase* SpawnedItem = GetWorld()->SpawnActor<AItemBase>(DieItem, ItemHeight, FRotator::ZeroRotator);
		
		if (AHeathItem* HeathItem = Cast<AHeathItem>(SpawnedItem))
		{
			HeathItem->SetHealth(ItemHealthValue);
		}
		
	}
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetWorldTimerManager().SetTimer(DeathTimerHandle, this, &AEnemy::DestroySelf, DestroyTime);
}

void AEnemy::SelfExplosion()
{
	if (WeaponUsed)
	{
		WeaponUsed->MakeExplosion();
	}
	Destroy();
}

void AEnemy::DestroySelf()
{
	if (WeaponUsed)
	{
		WeaponUsed->Destroy();
	}
	Destroy();
}

void AEnemy::HitReact(FVector AgressorLocation)
{
	Super::HitReact(AgressorLocation);
	if (HealthBar && CharacterAttributes)
	{
		HealthBar->SetVisibility(true);
		HealthBar->SetHealth(CharacterAttributes->GetHealthPercentage());
	}
	
}

void AEnemy::GetValidPatrolTarget()
{
	if (PatrolTargets.Num() > 0 && PatrolTarget)
	{
		TArray<AActor*> ValidTargets;
		for (AActor* Target : PatrolTargets)
		{
			if (Target != nullptr && Target != PatrolTarget)
			{
				ValidTargets.AddUnique(Target);
			}
		}
		if (ValidTargets.Num() > 0)
		{
		PatrolTarget = ValidTargets[FMath::RandRange(0, ValidTargets.Num() - 1)];
		}
		
	}
}

bool AEnemy::InRange(AActor* Target, float Range)
{
	if (Target == nullptr) return false;
	float Distance = (Target->GetActorLocation() - GetActorLocation()).Size();
	if (Distance <= Range)
	{
		return true;
	}else
	{
		return false;
	}
}

void AEnemy::MoveToTarget(AActor* Target)
{
	if (IAController && Target)
	{
		IAController->MoveToActor(Target, MoveToAcceptanceRadious);
	}
}

void AEnemy::TickLite()
{
	if (EnemyState == EAdversaryState::EAS_Pattrolling && LiveState == ELiveState::ELS_Alive && OccupiedState == EOccupiedState::EOS_NotOcuppied)
	{
		CheckAndChangePatrolTarget();
	}
	if (LiveState == ELiveState::ELS_Alive && OccupiedState == EOccupiedState::EOS_NotOcuppied)
	{
		CheckCombatTarget();
	}
}

void AEnemy::MoveToNextTarget()
{
	MoveToTarget(PatrolTarget);
}

void AEnemy::Attack()
{
	Super::Attack();
	GetCharacterMovement()->MaxWalkSpeed = CombatSpeed;
}



void AEnemy::CheckAndChangePatrolTarget()
{
	if (IAController && PatrolTarget)
	{
		if (InRange(PatrolTarget, ReachPatrolRange))
		{
			GetValidPatrolTarget();
			GetWorldTimerManager().SetTimer(ChangePatrolTargetTimerHandle, this, &AEnemy::MoveToNextTarget, FMath::RandRange(MinPatrolWaitTime, MaxPatrolWaitTime));
		}
	}
}

void AEnemy::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor)
		return;
 
	if (Actor->ActorHasTag(FName("Player")))
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			UE_LOG(LogTemp, Warning, TEXT("Enemy ha percibido al jugador."));
			CombatTarget = Actor;
			
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Enemy ha perdido de vista al jugador."));
			
			// Lógica cuando el jugador ya no se percibe
		}
	}
}

bool AEnemy::CombatTargetLost()
{
	return !InRange(CombatTarget, ChaseRange) && EnemyState != EAdversaryState::EAS_Pattrolling && OccupiedState ==
		EOccupiedState::EOS_NotOcuppied && LiveState == ELiveState::ELS_Alive;
}

bool AEnemy::CanChase()
{
	return InRange(CombatTarget, ChaseRange) && EnemyState != EAdversaryState::EAS_Chasing && !
		InRange(CombatTarget, CombatRange) && OccupiedState == EOccupiedState::EOS_NotOcuppied && LiveState == ELiveState::ELS_Alive;
}

bool AEnemy::CanAttack()
{
	return InRange(CombatTarget, CombatRange) && EnemyState != EAdversaryState::EAS_Attacking && OccupiedState ==
		EOccupiedState::EOS_NotOcuppied && LiveState == ELiveState::ELS_Alive;
}

void AEnemy::CheckCombatTarget()
{
	if (CombatTargetLost())
	{
		ReturnToPatrol();
		HealthBar->SetVisibility(false);
	}else if (CanChase())
	{
		ChaseCombatTarget();
		HealthBar->SetVisibility(true);
	}else if (CanAttack())
	{
		EnemyState = EAdversaryState::EAS_Attacking;
		GetWorldTimerManager().ClearTimer(ChangePatrolTargetTimerHandle);
		GetWorldTimerManager().SetTimer(AttackTimer, this, &AEnemy::Attack, AttackTime);
		HealthBar->SetVisibility(true);
	}
}

void AEnemy::ChaseCombatTarget()
{
	GetWorldTimerManager().ClearTimer(ChangePatrolTargetTimerHandle);
	GetWorldTimerManager().ClearTimer(AttackTimer);
	EnemyState = EAdversaryState::EAS_Chasing;
	GetCharacterMovement()->MaxWalkSpeed = CombatSpeed;
	MoveToTarget(CombatTarget);
}

void AEnemy::ReturnToPatrol()
{
	CombatTarget = nullptr;
	EnemyState = EAdversaryState::EAS_Pattrolling;
	OccupiedState = EOccupiedState::EOS_NotOcuppied;
	GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
	MoveToTarget(PatrolTarget);
}


float AEnemy::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator,
                         AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (IsValid(EventInstigator) && EventInstigator->GetPawn())
	{
		if (EventInstigator->GetPawn()->ActorHasTag(FName("Player")))
		{
			CombatTarget = EventInstigator->GetPawn();
			// Opcional: Forzar el cambio de estado aquí mismo para que reaccione instantáneo
			// y no espere al siguiente TickLite
			CheckCombatTarget(); 
		}
	}
	return DamageAmount;
}

// Called every frame
void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AEnemy::GetHit(FVector AgressorLocation, FVector ImpactPoint)
{
	Super::GetHit(AgressorLocation, ImpactPoint);
	GetWorldTimerManager().ClearTimer(ChangePatrolTargetTimerHandle);
	GetWorldTimerManager().ClearTimer(AttackTimer);
	if (CombatTarget)
	{
		CheckCombatTarget();
	}
}



