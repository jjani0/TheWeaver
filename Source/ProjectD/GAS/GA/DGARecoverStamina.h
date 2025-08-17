// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/GA/DGameplayAbility.h"
#include "DGARecoverStamina.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGARecoverStamina : public UDGameplayAbility
{
	GENERATED_BODY()

public:
	UDGARecoverStamina();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	TSubclassOf<UGameplayEffect> StaminaRegenEffect;

private:
	// 적용된 효과 추적 핸들
	FActiveGameplayEffectHandle ActiveHandle;
};
