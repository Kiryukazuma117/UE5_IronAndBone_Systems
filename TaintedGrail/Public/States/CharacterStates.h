#pragma once

UENUM(BlueprintType)
enum class ELiveState : uint8
{
	ELS_Alive,
	ELS_Dead
};

UENUM(BlueprintType)
enum class EOccupiedState : uint8
{
	EOS_NotOcuppied,
	EOS_Ocuppied
};

UENUM(BlueprintType)
enum class EEquippedState : uint8
{
	EES_NotEquipped,
	EES_Equipped
};

UENUM(BlueprintType)
enum class EAdversaryState : uint8
{
	EAS_NoState,
	EAS_Pattrolling,
	EAS_Chasing,
	EAS_Attacking,
};