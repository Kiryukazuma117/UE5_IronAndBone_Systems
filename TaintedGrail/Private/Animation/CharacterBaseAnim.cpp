// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/CharacterBaseAnim.h"
#include "Characters/BaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"

void UCharacterBaseAnim::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	Character = Cast<ABaseCharacter>(TryGetPawnOwner());
	if (Character)
	{
		CharacterMovementComponent = Character->GetCharacterMovement();
	}
}

void UCharacterBaseAnim::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (CharacterMovementComponent && Character)
	{
		IsCallending = CharacterMovementComponent->IsFalling();
		CurrentSpeed = CharacterMovementComponent->Velocity.Size2D();
		EquippedState = Character->GetEquippedState();
	}

}
