// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "Delegates/Delegate.h"
#include "DATFlameDash.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHitFinished, const FGameplayAbilityTargetDataHandle&, TargetDataHandle);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFinished);

/**
 * 
 */
UCLASS()
class PROJECTD_API UDATFlameDash : public UAbilityTask
{
	GENERATED_BODY()

protected:
	virtual void Activate() override;
	virtual void TickTask(float DeltaTime) override;
	virtual void OnDestroy(bool bInOwnerFinished) override;

public:
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (DefaultToSelf = "OwningAbility"))
	static UDATFlameDash* CreateATFlameDash(UGameplayAbility* OwningAbility, FName TaskInstanceName, float InMoveDuration);

	// 충돌하지 않고 끝.
	UPROPERTY(BlueprintAssignable)
	FOnFinished OnFinishedDelegate;
	
	// 무언가와 충돌하면서 끝. 
	UPROPERTY(BlueprintAssignable)
	FOnHitFinished OnHitFinishedDelegate;

	FVector StartLocation;
	FVector Direction;
	float MaxDuration;
	float CurDuration;
	
};
