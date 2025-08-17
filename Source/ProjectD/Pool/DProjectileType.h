#pragma once

#include "CoreMinimal.h"

UENUM(BlueprintType)
enum class DProjectileType : uint8
{
	Bullet      UMETA(DisplayName = "Bullet"),
	Missile      UMETA(DisplayName = "Missile"),

	MAX         UMETA(Hidden)
};