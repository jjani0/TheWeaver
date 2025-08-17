// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ProjectDFunctionLibrary.generated.h"

class ADCharacter;
/**
 * 
 */
UCLASS()
class PROJECTD_API UProjectDFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "ProjectD|Camera")	
	static void FOVChangedEffect(ADPlayer* Player, float InDeltaFOV,float TargetSpeed = 5.f, float OriginSpeed = 5.f);
	
	UFUNCTION(BlueprintCallable, Category="ProjectD|Camera")
	static void PlayHitCameraShake(ACharacter* Character, float Power, float MinDuration = 0.f);

	UFUNCTION(BlueprintCallable, Category="ProjectD|Camera", meta = (WorldContext="WorldContextObject"))
	static void PlayWorldCameraShake(UObject* WorldContextObject, const FVector& Location, float Power, float InnerRadius = 300.f, float OuterRadius = 2000.f);

	// 캐릭터 정면방향으로 지정한 거리와 각도 내의 모든 액터 반환
	UFUNCTION(blueprintCallable, Category="ProjectD|Camera")
	static TArray<AActor*> GetEnemiesInForwardAngle(ADCharacter* SourceActor, float MaxDistance, float MaxAngleDeg);

	// 캐릭터 정면방향으로 지정한 거리와 각도 내에서 가장 가까운 액터 반환.
	UFUNCTION(BlueprintCallable, Category="ProjectD|Camera")
	static AActor* FindTarget(ADCharacter* SourceActor,float MaxDistance, float MaxAngleDeg);

	// FindTarget을 이용하여, 가장 가까운 적을 향해 회전.
	UFUNCTION(BlueprintCallable, Category="ProjectD|Camera")
	static void LookTarget(ADCharacter* SourceActor, float MaxDistance = 400, float MaxAngleDeg = 80, float IgnoreAngle = 25);

};
