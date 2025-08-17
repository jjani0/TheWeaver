// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "DATAbilityTaskTick.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTraceTickDelegate, float, DeltaTime);

/**
 * 
 */
UCLASS()
class PROJECTD_API UDATAbilityTaskTick : public UAbilityTask
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FTraceTickDelegate OnTick;

	virtual void Activate() override;
	virtual void TickTask(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (HidePin = "OwningAbility", DefaultToSelf = "OwningAbility", BlueprintInternalUseOnly = "TRUE"))
	static UDATAbilityTaskTick* CreateTask(UGameplayAbility* OwningAbility, FName TaskInstanceName);

};
