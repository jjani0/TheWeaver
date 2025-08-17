// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "DCharacterAnimInstance.generated.h"

class ADCharacter;
class UCharacterMovementComponent;

UCLASS()
class PROJECTD_API UDCharacterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Character")
	TObjectPtr<ADCharacter> OwningDCharacter;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Character")
	TObjectPtr<UCharacterMovementComponent> OwningMovementComponent;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	float GroundSpeed;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool bHasAcceleration;
	
	/** 캐릭터의 현재 Yaw 회전값입니다. (-180 ~ 180) */
	UPROPERTY(BlueprintReadOnly, Category = "Movement|Rotation")
	float Yaw;

	/** 캐릭터의 이동 방향과 바라보는 방향 사이의 각도입니다. (-180 ~ 180) */
	UPROPERTY(BlueprintReadOnly, Category = "Movement|Rotation")
	float Direction;
};