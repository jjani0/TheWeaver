#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"
#include "InputDirection.generated.h"

/**
 * EElementType
 * 게임 내 속성 타입 정의 (예: 화, 수, 목, 금, 토)
 *
 */
UENUM(BlueprintType)
enum class EInputDirection : uint8
{
	None            = 0 UMETA(DisplayName = "None"),
	Forward         = 1 UMETA(DisplayName = "Forward"),
	ForwardRight    = 2 UMETA(DisplayName = "ForwardRight"),
	Right           = 3 UMETA(DisplayName = "Right"),
	BackwardRight   = 4 UMETA(DisplayName = "BackwardRight"),
	Backward        = 5 UMETA(DisplayName = "Backward"),
	BackwardLeft    = 6 UMETA(DisplayName = "BackwardLeft"),
	Left            = 7 UMETA(DisplayName = "Left"),
	ForwardLeft     = 8 UMETA(DisplayName = "ForwardLeft")
};

inline EInputDirection GetInputDirectionFromCamera(const FVector2D& CachedWorldDirection)
{
	if (CachedWorldDirection.IsNearlyZero())
	{
		return EInputDirection::None;
	}

	float Threshold = 0.1f;
	
	if ( Threshold < CachedWorldDirection.X)
	{
		if (Threshold < CachedWorldDirection.Y)
		{
			return EInputDirection::ForwardRight;
		}else if (CachedWorldDirection.Y < -Threshold)
		{
			return EInputDirection::ForwardLeft;
		}
		return EInputDirection::Forward;
	}else if (CachedWorldDirection.X < -Threshold)
	{
		if (Threshold < CachedWorldDirection.Y)
		{
			return EInputDirection::BackwardRight;
		}else if (CachedWorldDirection.Y < -Threshold)
		{
			return EInputDirection::BackwardLeft;
		}
		return EInputDirection::Backward;
	}
	else
	{
		if (CachedWorldDirection.Y < -Threshold)
		{
			return EInputDirection::Left;
		}else if (Threshold < CachedWorldDirection.Y)
		{
			return EInputDirection::Right;
		}
	}

	return	EInputDirection::None;
	
}

inline float GetRelativeAngleDeg(const FVector2D& CachedWorldDirection, const ACharacter* Char)
{
	// 캐릭터 기준 방향으로 변환
	const FVector WorldVec = FVector(CachedWorldDirection.X, CachedWorldDirection.Y, 0.f);
	const FVector LocalVec = Char->GetMesh()->GetComponentTransform().InverseTransformVectorNoScale(WorldVec);

	// 각도 계산
	float AngleDeg = FMath::Atan2(LocalVec.Y, -LocalVec.X) * 180.f / PI;
	return AngleDeg;
}

inline EInputDirection GetInputDirectionRelative(const FVector2D& CachedWorldDirection, const ACharacter* Char)
{
	if (CachedWorldDirection.IsNearlyZero())
	{
		return EInputDirection::None;
	}

	const float AngleDeg = GetRelativeAngleDeg(CachedWorldDirection, Char);

	if (AngleDeg >= -22.5f && AngleDeg < 22.5f)
		return EInputDirection::Forward;
	else if (AngleDeg >= 22.5f && AngleDeg < 67.5f)
		return EInputDirection::ForwardRight;
	else if (AngleDeg >= 67.5f && AngleDeg < 112.5f)
		return EInputDirection::Right;
	else if (AngleDeg >= 112.5f && AngleDeg < 157.5f)
		return EInputDirection::BackwardRight;
	else if (AngleDeg >= 157.5f || AngleDeg < -157.5f)
		return EInputDirection::Backward;
	else if (AngleDeg >= -157.5f && AngleDeg < -112.5f)
		return EInputDirection::BackwardLeft;
	else if (AngleDeg >= -112.5f && AngleDeg < -67.5f)
		return EInputDirection::Left;
	else if (AngleDeg >= -67.5f && AngleDeg < -22.5f)
		return EInputDirection::ForwardLeft;

	return EInputDirection::None;
}