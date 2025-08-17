// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Instances/DAnimInstance_Base.h"
#include "DPlayerAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDPlayerAnimInstance : public UDAnimInstance_Base
{
	GENERATED_BODY()
		
public:
	UDPlayerAnimInstance();

	UFUNCTION(BlueprintCallable, Category="Death")
	void SetIsDead(bool bDead)
	{
		bIsDead = bDead;
	}

protected:
	virtual void NativeInitializeAnimation() override;

	void UpdateAimOffset();
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Character)
	TObjectPtr<class ADPlayer> Owner;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Character)
	TObjectPtr<class UCharacterMovementComponent> Movement;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	FVector Velocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	float GroundSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	uint8 bIsIdle : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	uint8 bIsBlocking : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	uint8 bIsCombat : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	uint8 bIsLockOn : 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	float MovingThreshould;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	uint8 bIsFalling : 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	uint8 bIsJumping : 1;

	// Sprint.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	uint8 bIsRunning : 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	uint8 bIsCrouching : 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	uint8 bIsCrouchMoving: 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Character)
	bool bIsDead = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Character)
	float Direction;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Character)
	float LastMoveDirection;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Character)
	bool bIsAttacking = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Character)
	bool bCanTransitionOutOfMontage = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Character)
	bool bIsTryingToMove = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Character)
	bool bIsComboAttacking = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Character)
	bool bIsKnockingDown = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Character)
	bool bIsDowned = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character)
	float JumpingThreshould;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Character)
	float AimYaw;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = Character)
	float AimPitch;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Character, Meta = (ExposeToCinematic = "true"))
	bool bIsCinematic = false;

	UFUNCTION(BlueprintCallable, Category= Character)
	void SetCinematic(bool bCinematic)
	{
		bIsCinematic = bCinematic;
	}

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Cinematic", meta = (ExposeToCinematic = "true"))
	float Cine_Speed = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Cinematic", meta = (ExposeToCinematic = "true"))
	float Cine_WalkRange = 100.0f;
};
