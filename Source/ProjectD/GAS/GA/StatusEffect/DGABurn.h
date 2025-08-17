// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DGAStatusAbility.h"
#include "DGABurn.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGABurn : public UDGAStatusAbility
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	TSubclassOf<UGameplayEffect> Effect;

	UPROPERTY(EditdefaultsOnly, meta=(AllowPrivateAccess=true))
	float BurnPercent;
	
public:
	UDGABurn();
	virtual void PostActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

};
