// Fill out your copyright notice in the Description page of Project Settings.
#include "DATFlameDash.h"

#include "DLogger.h"
#include "Player/DPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"

void UDATFlameDash::Activate()
{
	Super::Activate();

	bTickingTask = true;
}

void UDATFlameDash::TickTask(float DeltaTime)
{
	Super::TickTask(DeltaTime);

	CurDuration += DeltaTime;
	// 매 틱마다 일정 거리를 이동 할 수 있는지 확인하고 이동시킴.

	// 충돌하지 않고 끝까지 대쉬함.
	if (MaxDuration <= CurDuration)
	{
		OnFinishedDelegate.Broadcast();
		bTickingTask = false;
		EndTask();
		return;
	}
	
	ADPlayer* AvatarPlayer = Cast<ADPlayer>(Ability->GetCurrentActorInfo()->AvatarActor.Get());
	if (AvatarPlayer)
	{
		// 임시.
		float DashSpeed = 1500.f;
		
		FHitResult HitResult;
		FVector DashDelta = AvatarPlayer->GetActorForwardVector() * DashSpeed * GetWorld()->GetDeltaSeconds();
		
		UCharacterMovementComponent* Movement = AvatarPlayer->GetCharacterMovement();
		FRotator Rotation = AvatarPlayer->GetActorRotation(); // 그대로 유지
		Movement->SafeMoveUpdatedComponent(DashDelta, Rotation, true, HitResult);

		if (HitResult.bBlockingHit)
		{
			AActor* HitActor = HitResult.GetActor();
			const float Dot = FVector::DotProduct(HitResult.ImpactNormal, FVector::UpVector);
			const FVector GravDir = FVector(0.f, 0.f, -1.f); // 중력 방향
			if (0.5 <= Dot && Movement->StepUp(GravDir, DashDelta, HitResult))
			{
				DLOG(TEXT("StepUp"));
				return;
			}
			
			if (HitActor && HitActor->IsA<ACharacter>()) // 캐릭터인지
			{
				DLOGF(TEXT("캐릭터에 부딪힘: %s"), *HitActor->GetName());
			}
			else if (HitActor && HitActor->ActorHasTag("Wall")) // 태그로 구분하거나
			{
				DLOG(TEXT("벽에 부딪힘"));
			}
			else if (HitResult.Component.IsValid() &&
					 HitResult.Component->GetCollisionObjectType() == ECC_WorldStatic)
			{
				DLOG(TEXT("Static 벽에 부딪힘"));
			}
			
			FGameplayAbilityTargetDataHandle DataHandle;
			FGameplayAbilityTargetData_SingleTargetHit* TargetData = new FGameplayAbilityTargetData_SingleTargetHit(HitResult);
			// 핸들이 있는한 TargetData유지됨. 내부에서 SharedPtr로 관리
			DataHandle.Add(TargetData);
			OnHitFinishedDelegate.Broadcast(DataHandle);
			
			bTickingTask = false;
			EndTask();
		}
	}

}

void UDATFlameDash::OnDestroy(bool bInOwnerFinished)
{
	bTickingTask = false;
	Super::OnDestroy(bInOwnerFinished);
}

UDATFlameDash* UDATFlameDash::CreateATFlameDash(UGameplayAbility* OwningAbility, FName TaskInstanceName,
                                                float InMoveDuration)
{
	ADPlayer* Player = Cast<ADPlayer>(OwningAbility->GetAvatarActorFromActorInfo());
	if (!Player) return nullptr;
	
	UDATFlameDash* Task = NewAbilityTask<UDATFlameDash>(OwningAbility, TaskInstanceName);
	Task->CurDuration = 0.f;
	Task->MaxDuration = InMoveDuration;
	Task->StartLocation = Player->GetActorLocation();
	Task->Direction = Player->GetActorForwardVector();
	return Task;

}
