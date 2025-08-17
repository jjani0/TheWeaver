// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputTriggers.h"
#include "DITDoubleTap.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDITDoubleTap : public UInputTrigger
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Config, BlueprintReadWrite, Category = "Trigger Setting")
	float Delay = 0.25f;

protected:
	virtual ETriggerState UpdateState_Implementation(const UEnhancedPlayerInput* PlayerInput, FInputActionValue ModifiedValue, float DeltaTime) override;

private:
	float LastTapTime = 0.f;
};
