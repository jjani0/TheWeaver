// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/GA/DGameplayAbility.h"
#include "DGAKnockdown.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGAKnockdown : public UDGameplayAbility
{
	GENERATED_BODY()

public:
	UDGAKnockdown();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Montage")
	TObjectPtr<UAnimMontage> KnockdownMontage;

	UFUNCTION()
	void OnKnockdownMontageCompleted();

	UFUNCTION()
	void OnGetUpMontageCompleted();

	UFUNCTION()
	void OnGetUpInputEvent(FGameplayEventData Payload);

	UFUNCTION()
	void OnDelayFinished();
};
