// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DLockOnComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECTD_API UDLockOnComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// 대상 탐색 거리 
	UPROPERTY(EditAnywhere, Category="LockOn")
	float MaxLockOnDistance = 4000.f;

	// ( + 멀어지면 타겟팅 취소)
	UPROPERTY(EditAnywhere, Category="LockOn")
	float LockOnCancelDistance = 8000.f;
	
	// 카메라 회전 속도
	UPROPERTY(EditAnywhere, Category="LockOn")
	float LockOnRotationSpeed = 5.f;

	// 정조준 기준 스크린 거리
	UPROPERTY(EditAnywhere, Category="LockOn")
	float MaxScreenRadius = 0.3f; 

	bool bIsLockOn;
	
	UPROPERTY()
	TObjectPtr<AActor> TargetActor;

	// 회전 보간
	void UpdateRotationToTarget(float DeltaTime);

	bool IsTargetVisibleToCamera(AActor* Target) const;
	float GetScreenDistanceFromCenter(AActor* Target) const;
	
public:
	// Sets default values for this component's properties
	UDLockOnComponent();
	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	bool IsLockOn() const;
	AActor* FindBestTarget();

	void ClearTarget();
	void LockOnTarget(AActor* InTargetActor);

	void ToggleLockOn();
};
