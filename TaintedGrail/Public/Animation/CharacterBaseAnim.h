// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "States/CharacterStates.h"
#include "CharacterBaseAnim.generated.h"

/**
 * 
 */

class UCharacterMovementComponent;
class ABaseCharacter;
UCLASS()
class TAINTEDGRAIL_API UCharacterBaseAnim : public UAnimInstance
{
	GENERATED_BODY()
protected:
	//Character Reference
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OwnerCharacter")
	TObjectPtr<ABaseCharacter> Character;

	//Character Movement Related

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OwnerCharacter")
	TObjectPtr<UCharacterMovementComponent> CharacterMovementComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool IsCallending;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float CurrentSpeed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	EEquippedState EquippedState = EEquippedState::EES_NotEquipped;
	
	
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
};
