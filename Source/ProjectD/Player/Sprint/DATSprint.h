// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DPlayer.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "DATSprint.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDirection);

/**
 * 
 */
UCLASS()
class PROJECTD_API UDATSprint : public UAbilityTask
{
	GENERATED_BODY()

protected:
	virtual void Activate() override;
	virtual void TickTask(float DeltaTime) override;
	virtual void OnDestroy(bool bInOwnerFinished) override;
	
public:
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks", meta = (DefaultToSelf = "OwningAbility"))
	static UDATSprint* CreateATSprint(UGameplayAbility* OwningAbility, FName TaskInstanceName);
	
	UPROPERTY(BlueprintAssignable)
	FOnDirection OnHasDirection;

	UPROPERTY(BlueprintAssignable)
	FOnDirection OnNoneDirection;

	UPROPERTY()
	ADPlayer* CachedPlayer;
};
