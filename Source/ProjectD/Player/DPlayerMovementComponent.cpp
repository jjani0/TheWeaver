// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/DPlayerMovementComponent.h"
#include "Player/DPlayer.h"
#include "InputDirection.h"

void UDPlayerMovementComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	ADPlayer* Player = Cast<ADPlayer>(GetPawnOwner());
	if (Player)
	{
		float NewMaxWalkSpeed = MaxWalkSpeedBase;
		EInputDirection Direction = Player->GetInputDirection();
		if (Direction != EInputDirection::None)
		{
			if (Player->IsSprinting())
			{
				NewMaxWalkSpeed *= SprintSpeedRate;
			}
			else if (Player->IsBlocking())
			{
				NewMaxWalkSpeed *= BlockSpeedRate;
			}
			
			if (Direction == EInputDirection::Backward || Direction == EInputDirection::BackwardLeft || Direction == EInputDirection::BackwardRight)
			{
				NewMaxWalkSpeed *= BackwardSpeedRate;
			}
			else if (Direction == EInputDirection::Left || Direction == EInputDirection::Right)
			{
				NewMaxWalkSpeed *= SideSpeedRate;
			}

			if (Player->IsAttacking())
			{
				NewMaxWalkSpeed *= AttackMoveSpeedRate;
			}

			if (Player->IsCrouching())
			{
				NewMaxWalkSpeed *= CrouchSpeedRate;
				MaxWalkSpeedCrouched = NewMaxWalkSpeed;
			}
		

			MaxWalkSpeed = NewMaxWalkSpeed;
		}
	}

	
}

UDPlayerMovementComponent::UDPlayerMovementComponent()
{
	

}

void UDPlayerMovementComponent::BeginPlay()
{
	Super::BeginPlay();
	// bOrientRotationToMovement = false;
	 RotationRate = FRotator(0.f, 720.f, 0.f);
	GetNavAgentPropertiesRef().bCanCrouch = true;
	// MaxWalkSpeed = WalkSpeed;
}

/*
void UDPlayerMovementComponent::SetIsRunning(bool bIsRunning)
{
	if (IsCrouching())
	{
		MaxWalkSpeed = CrouchSpeed;
		RotationRate = FRotator(0.0f, 180.0f, 0.0f);
	}
	else
	{
		MaxWalkSpeed = bIsRunning ? RunSpeed : WalkSpeed;
		RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	}
}


float UDPlayerMovementComponent::GetMaxSpeed() const
{
	ADPlayer* Player = Cast<ADPlayer>(GetPawnOwner());

	if (!Player)
	{
		return Super::GetMaxSpeed();
	}

	// Crouch 상태 우선 처리
	if (Player->bIsCrouched)
	{
		
		// 앉은 상태에서도 달릴 수 있게 하고 싶다면
		return Player->IsRunning() ? RunSpeed * 0.7f : CrouchSpeed;

		// 달리기 불가능하게 하려면 아래로 교체
		// return CrouchSpeed;
	}

	return Player->IsRunning() ? RunSpeed : WalkSpeed;
}

*/