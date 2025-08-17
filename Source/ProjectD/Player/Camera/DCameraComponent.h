// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraComponent.h"
#include "DCameraComponent.generated.h"


USTRUCT()
struct FFOVChangeData
{
	GENERATED_BODY()
	
	float TargetFOV;
	float TargetSpeed;
	
	float OriginFOV;
	float OriginSpeed;

	// FOV를 변경 해야 하는지?
	bool bFOVChange;
	// FOV를 Target으로? Origin으로? 변경해야 하는지?
	bool bTargetFOVChange;
};

/**
 * 
 */
UCLASS()
class PROJECTD_API UDCameraComponent : public UCameraComponent
{
	GENERATED_BODY()

protected:
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction) override;
	virtual void BeginPlay() override;


	FFOVChangeData FOVData;
	FORCEINLINE void FOVChange(float DeltaTime);
	
public:
	virtual void SetFieldOfView(float InFieldOfView) override;
	
	// 어떤 속도로 타겟 FOV로 바뀔것인지, 어떤 속도로 원래 FOV로 돌아올 것인지.
	UFUNCTION(BlueprintCallable, Category = "Effect")
	void FOVDeltaEffect(float InDeltaFOV,float TargetSpeed = 5.f, float OriginSpeed = 5.f);

	bool IsFOVDeltaEffect() {return FOVData.bFOVChange; }
};
