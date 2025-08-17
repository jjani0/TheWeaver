// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraShakeBase.h"
#include "DCameraShakeBase.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDCameraShakeBase : public UCameraShakeBase
{
	GENERATED_BODY()

public:
	static float Power;
	
	UDCameraShakeBase(const FObjectInitializer& ObjectInitializer);
	
};

