// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Weapon.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Interfaces/PlayerInterface.h"
#include "Interfaces/HitInterface.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AWeapon::AWeapon()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	WeaponEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Weapon Effect"));
	WeaponEffect->SetupAttachment(RootComponent);
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision Box"));
	CollisionBox->SetupAttachment(RootComponent);
	TraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("Trace Start"));
	TraceStart->SetupAttachment(RootComponent);
	TraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("Trace End"));
	TraceEnd->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AWeapon::OnBoxOverlap);
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
}

void AWeapon::ResetActorsHitted()
{
	ActorsHitted.Empty();
}

void AWeapon::MakeExplosion()
{
	BoxTrace();
	if (ExplosionEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		GetWorld(),              // Mundo actual
		ExplosionEffect,         // El sistema Niagara asignado en el editor
		GetActorLocation(),      // Posición donde quieres spawn
		GetActorRotation(),      // Rotación opcional
		FVector(1.0f),          // Escala (1 = tamaño original)
		true,                   // AutoDestroy para eliminar el sistema cuando termine
		true,                   // AutoActivate para que el efecto se active al crear
		ENCPoolMethod::None,    // Pooling (puedes cambiar si optimizas)
		true                    // PreCullCheck
	);
		if (ExplosionSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, ExplosionSound, GetActorLocation());
		}
		Destroy();
	}
}

void AWeapon::AttachTo(USceneComponent* InstanceMesh, FName SocketName)
{
	Mesh->AttachToComponent(InstanceMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);
}

void AWeapon::SetWeaponCollision(ECollisionEnabled::Type NewCollision)
{
	CollisionBox->SetCollisionEnabled(NewCollision);
}


void AWeapon::BoxTrace()
{
	TArray<FHitResult> HitResults;
	FVector TraceStartLocation = TraceStart->GetComponentLocation();
	FVector TraceEndLocation = TraceEnd->GetComponentLocation();
	FRotator TraceRotation = GetActorRotation();
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.AddUnique(this);
	ActorsToIgnore.AddUnique(GetOwner());
	for (AActor* Actor : ActorsHitted)
	{
		ActorsToIgnore.AddUnique(Actor);
	}
	
	UKismetSystemLibrary::BoxTraceMultiForObjects(this, TraceStartLocation, TraceEndLocation, TraceHalfSize, TraceRotation, ObjectTypesToDetect, false, ActorsToIgnore, EDrawDebugTrace::None, HitResults, true);
	for (FHitResult Hit : HitResults)
	{
		AActor* HitActor = Hit.GetActor();
		if (ActorsHitted.Contains(HitActor)) continue;
		if (!HitActor) continue;
		UGameplayStatics::ApplyDamage(HitActor, Damage, GetInstigatorController(), this, UDamageType::StaticClass());
		if (IHitInterface* HitInterface = Cast<IHitInterface>(HitActor))
		{
			HitInterface->GetHit(GetOwner()->GetActorLocation(), Hit.ImpactPoint);
		}
		ActorsHitted.Add(HitActor);
		
	}
}

void AWeapon::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                              UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnSphereOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
	if (OtherActor->ActorHasTag("Player"))
	{
		IPlayerInterface* PlayerInterface = Cast<IPlayerInterface>(OtherActor);
		if (PlayerInterface)
		{
			PlayerInterface->GetWeaponReference(this);
		}
		
	}
}

void AWeapon::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	Super::OnSphereEndOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex);
	if (OtherActor->ActorHasTag("Player"))
	{
		IPlayerInterface* PlayerInterface = Cast<IPlayerInterface>(OtherActor);
		if (PlayerInterface)
		{
			PlayerInterface->GetWeaponReference(nullptr);
		}
	}
}

void AWeapon::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	BoxTrace();
}

void AWeapon::Equip(USceneComponent* SceneComponent, AActor* CharacterOwner, APawn* CharacterInstigator, FName SocketName)
{
	SetOwner(CharacterOwner);
	SetInstigator(CharacterInstigator);
	Mesh->AttachToComponent(SceneComponent,FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ItemState = EItemState::EIS_Equipped;
	if (EquipSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, EquipSound, GetActorLocation());
	}
	if (SpawnEffect)
	{
		SpawnEffect->Deactivate();
	}
}



// Called every frame
void AWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

