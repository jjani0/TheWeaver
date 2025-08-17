// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "DAbilityTaskRotateTo.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRotateToDelegate);
/**
 * 
 */
UCLASS()
class PROJECTD_API UDAbilityTaskRotateTo : public UAbilityTask
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FRotateToDelegate OnRotateTo;

	virtual void TickTask(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "TRUE"))
	static UDAbilityTaskRotateTo* RotateTo(UGameplayAbility* OwningAbility, FRotator TargetRotation, float InterpSpeed = 15.0f, float Duration = 0.5f);

	virtual void Activate() override;
	
private:
	FRotator StartRotation;
	FRotator TargetRotation;
	float InterpSpeed;
	float Duration;
	float TimeElapsed;
};
