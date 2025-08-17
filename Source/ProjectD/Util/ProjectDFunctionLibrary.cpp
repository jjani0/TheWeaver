// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectDFunctionLibrary.h"

#include "DCharacter.h"
#include "DLogger.h"
#include "DPlayer.h"
#include "DPlayerController.h"
#include "Camera/DCameraComponent.h"
#include "Camera/DCameraShakeBase.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/Character.h"
#include "Camera/DHitCameraShake.h"
#include "Engine/OverlapResult.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Shakes/WaveOscillatorCameraShakePattern.h"

void UProjectDFunctionLibrary::FOVChangedEffect(ADPlayer* Player, float InDeltaFOV, float TargetSpeed, float OriginSpeed)
{
	if (!Player) return;

	UDCameraComponent* Camera = Player->GetCameraComponent();
	Camera->FOVDeltaEffect(InDeltaFOV, TargetSpeed, OriginSpeed);
	
}

void UProjectDFunctionLibrary::PlayHitCameraShake(ACharacter* Character, float Power, float MinDuration)
{
	if (!Character) return;

	APlayerController* PC = Cast<APlayerController>(Character->GetController());
	
	if (PC && PC->PlayerCameraManager)
	{
		// 카메라 쉐이크 시작
		UDHitCameraShake* ShakeInstance = Cast<UDHitCameraShake>(PC->PlayerCameraManager->StartCameraShake(UDHitCameraShake::StaticClass()));
		if (ShakeInstance)
		{
			// 동적으로 강도 조절 (Power 비율 반영)
			auto* Pattern = Cast<UWaveOscillatorCameraShakePattern>(ShakeInstance->GetRootShakePattern());
			if (Pattern)
			{
				// Duration
				Pattern->Duration = MinDuration + ( 0.1f + Power * 0.1f);

				// 위치 (Z축)
				Pattern->Z.Amplitude = 2.f + Power * 3.f;
				Pattern->Z.Frequency = 20.f + Power * 5.f;

				// 회전 (Pitch, Yaw)
				Pattern->Pitch.Amplitude = 1.f + Power * 2.f;
				Pattern->Pitch.Frequency = 25.f + Power * 5.f;

				Pattern->Yaw.Amplitude = 0.5f + Power * 1.5f;
				Pattern->Yaw.Frequency = 25.f + Power * 5.f;
			}
		}
	}
}

void UProjectDFunctionLibrary::PlayWorldCameraShake(UObject* WorldContextObject, const FVector& Location, float Power, float InnerRadius, float OuterRadius)
{
	UGameplayStatics::PlayWorldCameraShake(
		WorldContextObject,
		UDCameraShakeBase::StaticClass(), 
		Location,     
		InnerRadius,                           
		OuterRadius,                           
		1.f,                             
		true                              
	);
}

TArray<AActor*> UProjectDFunctionLibrary::GetEnemiesInForwardAngle(ADCharacter* SourceActor, float MaxDistance, float MaxAngleDeg)
{
	TArray<AActor*> Result;
	if (!SourceActor) return Result;
	
	FVector Origin = SourceActor->GetActorLocation();
	FVector Forward = SourceActor->GetActorForwardVector();
	
	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(SourceActor);
	
	bool bHit = SourceActor->GetWorld()->OverlapMultiByChannel(
		Overlaps,
		Origin,
		FQuat::Identity,
		ECC_Pawn, // 혹은 커스텀 채널
		FCollisionShape::MakeSphere(MaxDistance),
		Params
	);
	
	// 	DrawDebugCone(
	// 		SourceActor->GetWorld(),
	// 		Origin,                          // 시작 위치 (보통 캐릭터 위치)
	// 		Forward,                         // 정면 방향 벡터
	// 		MaxDistance,                     // 부채꼴 반경 (길이)
	// 		FMath::DegreesToRadians(MaxAngleDeg), // 부채꼴 반각 (좌우 각각)
	// 		FMath::DegreesToRadians(MaxAngleDeg),
	// 		16,                              // 세그먼트 수 (부채꼴 부드러움)
	// 		bHit? FColor::Red : FColor::Green,    // 색상
	// 		false,                           // 지속 여부
	// 		1.f                              // 지속 시간
	// );
	
	
	if (bHit)
	{
		
		for (const FOverlapResult& Overlap : Overlaps)
		{
			AActor* Enemy = Overlap.GetActor();
			FVector ToEnemy = (Enemy->GetActorLocation() - Origin);
			float Distance = ToEnemy.Size();
	
			if (Distance > MaxDistance)
				continue;
	
			FVector DirToEnemy = ToEnemy.GetSafeNormal();
			float Dot = FVector::DotProduct(Forward, DirToEnemy);
			float AngleDeg = FMath::RadiansToDegrees(FMath::Acos(Dot));
	
			if (AngleDeg <= MaxAngleDeg)
			{
				Result.Add(Enemy);
			}
		}
	}

	return Result;
	
}

AActor* UProjectDFunctionLibrary::FindTarget(ADCharacter* SourceActor, float MaxDistance, float MaxAngleDeg)
{
	if (!SourceActor) return nullptr;
	
	TArray<AActor*> FoundEnemies = GetEnemiesInForwardAngle(SourceActor, MaxDistance, MaxAngleDeg);

	FVector MyLocation = SourceActor->GetActorLocation();
	FVector Forward = SourceActor->GetControlRotation().Vector(); // SourceActor->GetActorForwardVector();
	
	AActor* BestTarget = nullptr;
	float BestDot = -1.f;

	for (AActor* Enemy : FoundEnemies)
	{
		FVector ToEnemy = (Enemy->GetActorLocation() - MyLocation).GetSafeNormal();
		float Dot = FVector::DotProduct(Forward, ToEnemy);
		float AngleDegrees = FMath::Acos(Dot) * (180.f / PI);

		if (AngleDegrees <= MaxAngleDeg)
		{
			if (Dot > BestDot) // 전방에 가장 가까운 애
			{
				BestDot = Dot;
				BestTarget = Enemy;
			}
		}
	}

	return BestTarget;
}

void UProjectDFunctionLibrary::LookTarget(ADCharacter* SourceActor, float MaxDistance, float MaxAngleDeg, float IgnoreAngleDeg)
{
	AActor* Target = FindTarget(SourceActor, MaxDistance, MaxAngleDeg);
	if (Target)
	{
		FRotator LookRotation = UKismetMathLibrary::FindLookAtRotation(SourceActor->GetActorLocation(), Target->GetActorLocation());

		ADPlayerController* PC = SourceActor->GetController<ADPlayerController>();
		if (!PC) return;

		FRotator CurrentRot = PC->GetControlRotation();
		float YawDelta = FMath::Abs(FRotator::NormalizeAxis(LookRotation.Yaw - CurrentRot.Yaw));

		if (YawDelta > IgnoreAngleDeg)
		{
			FRotator NewControlRot = CurrentRot;
			NewControlRot.Yaw = LookRotation.Yaw;
			PC->SetInterpControlRotation(NewControlRot);
			DLOGF(TEXT("Yaw Adjusted: Delta = %.2f"), YawDelta);
		}
		else
		{
			DLOGF(TEXT("Yaw NOT adjusted (Delta %.2f < IgnoreAngle %.2f)"), YawDelta, IgnoreAngleDeg);
		}
	}
}