// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DATFlameDash.h"
#include "DGameplayAbility.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "DGAFlameDash.generated.h"

class UGameplayEffect;
class ADCharacter;

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGAFlameDash : public UDGameplayAbility
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly,Category = "Dash|Damage",  meta=(AllowPrivateAccess=true))
	TSubclassOf<UGameplayEffect> DamageEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Dash|Damage", meta=(AllowPrivateAccess=true))
	FScalableFloat Damage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Dash|Montage", meta=(AllowPrivateAccess=true))
	TObjectPtr<UAnimMontage> DashMontage;

	UDATFlameDash* MoveTask;
	UAbilityTask_PlayMontageAndWait* MontageTask;

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	                             const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	UFUNCTION()
	void OnHitFinished(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

	UFUNCTION()
	void OnFinished();

	void OnHitCharacter(ADCharacter* Target, const FHitResult* HitResult);
	void OnHitWorld();

	

public:
	UDGAFlameDash();
};
