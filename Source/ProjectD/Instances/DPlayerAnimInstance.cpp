// Fill out your copyright notice in the Description page of Project Settings.


#include "Instances/DPlayerAnimInstance.h"
#include "DGameInstance.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Character.h"
#include "Player/DPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "DLogger.h"
#include "DPlayer.h"

UDPlayerAnimInstance::UDPlayerAnimInstance()
{
	bIsCombat = false;
	bIsLockOn = false;
	MovingThreshould = 3.0f;
	JumpingThreshould = 100.0f;
	bIsIdle = true;
}

void UDPlayerAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
	bIsCombat = false;
	bIsLockOn = false;
	MovingThreshould = 3.0f;
	JumpingThreshould = 100.0f;
	bIsIdle = true;
	
	Owner = Cast<ADPlayer>(GetOwningActor());
	if (Owner)
	{
		Movement = Owner->GetCharacterMovement();
	}
}

void UDPlayerAnimInstance::UpdateAimOffset()
{
	APawn* OwnerPawn = TryGetPawnOwner();
	if (!OwnerPawn) return;

	FRotator ControlRot = OwnerPawn->GetControlRotation();           // 조준 방향
	FRotator ActorRot = OwnerPawn->GetActorRotation();               // 캐릭터 몸체 방향

	// 상대 회전값
	FRotator DeltaRot = UKismetMathLibrary::NormalizedDeltaRotator(ControlRot, ActorRot);

	// Clamp
	AimYaw = FMath::Clamp(DeltaRot.Yaw, -90.f, 90.f);
	AimPitch = FMath::Clamp(DeltaRot.Pitch, -90.f, 90.f);

}

void UDPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!Owner || !Movement) return;
	
	Velocity = Movement->Velocity;
	GroundSpeed = Velocity.Size2D();
	
	bIsIdle = GroundSpeed < MovingThreshould;
	//bIsFalling = Movement->IsFalling();
	//bIsJumping = bIsFalling & (Velocity.Z > JumpingThreshould);
	const FVector2D InputDirection = Owner->GetCurrentInputDirection();
	bIsTryingToMove = !InputDirection.IsNearlyZero();
	bIsRunning = Owner->IsSprinting();
	bIsCrouching = Owner->bIsCrouched;
	bIsCrouchMoving = bIsCrouching && GroundSpeed < MovingThreshould;
	bIsBlocking = Owner->IsBlocking();
	bIsLockOn = Owner->IsLockOn();
	bIsCombat = Owner->IsCombat();
	
	if (!Velocity.IsNearlyZero())
	{
		FRotator MoveRot = Velocity.ToOrientationRotator();
		FRotator DeltaRot = UKismetMathLibrary::NormalizedDeltaRotator(MoveRot, Owner->GetActorRotation());
		Direction = DeltaRot.Yaw;
	}
	else
	{
		Direction = 0.0f;
	}

	// 캐릭터 기준 방향으로 변환
	const FVector2D LastMoveVector = Owner->GetLastMoveDirection();
	const FVector WorldVec = FVector(LastMoveVector.X, LastMoveVector.Y, 0.f);
	const FVector LocalVec = Owner->GetMesh()->GetComponentTransform().InverseTransformVectorNoScale(WorldVec);

	// 각도 계산
	LastMoveDirection = FMath::Atan2(LocalVec.Y, -LocalVec.X) * 180.f / PI;
	
	if (!LastMoveVector.IsNearlyZero())
	{
	}
	else
	{
		LastMoveDirection = 0.0f; // 멈췄거나 입력 없음
	}

	// 공격 상태 업데이트
	if (UAbilitySystemComponent* ASC = Owner->GetAbilitySystemComponent())
	{
		bIsAttacking = ASC->HasMatchingGameplayTag(DTAG_STATE_ISATTACKING);
		bIsKnockingDown = ASC->HasMatchingGameplayTag(DTAG_STATE_KNOCKINGDOWN);
		bIsDowned = Owner->IsDowned();
	}

	// 몽타주 전환 가능 상태 업데이트
	bCanTransitionOutOfMontage = Owner->bCanTransitionOutOfMontage;

	bIsComboAttacking = Owner->bIsComboAttacking;

	if (UDGameInstance* GI = Cast<UDGameInstance>(GetWorld()->GetGameInstance()))
	{
		bIsCinematic = GI->bCinematic;
	}


	UpdateAimOffset();
}
