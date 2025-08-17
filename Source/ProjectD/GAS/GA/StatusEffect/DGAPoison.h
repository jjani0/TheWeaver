// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DGAStatusAbility.h"
#include "DGAPoison.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGAPoison : public UDGAStatusAbility
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	TSubclassOf<UGameplayEffect> PoisonEffect;

	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	TSubclassOf<UGameplayEffect> HealBanEffect;

	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	float PoisonPercent;

public:
	UDGAPoison();
	virtual void PostActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

};
