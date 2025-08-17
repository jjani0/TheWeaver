// Fill out your copyright notice in the Description page of Project Settings.

#include "DCharacterAnimInstance.h"
#include "ProjectD/DCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h" // CalculateDirection 함수를 사용하기 위해 추가

void UDCharacterAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation(); // 부모 클래스 함수 호출

	OwningDCharacter = Cast<ADCharacter>(TryGetPawnOwner());

	if (OwningDCharacter)
	{
		OwningMovementComponent = OwningDCharacter->GetCharacterMovement();
	}
}

void UDCharacterAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds); // 부모 클래스 함수 호출

	if (!OwningDCharacter || !OwningMovementComponent)
	{
		return;
	}

	GroundSpeed = OwningDCharacter->GetVelocity().Size2D();
	bHasAcceleration = OwningMovementComponent->GetCurrentAcceleration().SizeSquared2D() > 0.f;

	const FRotator ActorRotation = OwningDCharacter->GetActorRotation();
	const FVector Velocity = OwningDCharacter->GetVelocity();

	// 캐릭터의 현재 Yaw 값을 변수에 저장
	Yaw = ActorRotation.Yaw;
    
	// 캐릭터의 이동 방향과 바라보는 방향 사이의 각도를 계산하여 변수에 저장
	Direction = UKismetAnimationLibrary::CalculateDirection(Velocity, ActorRotation);
}