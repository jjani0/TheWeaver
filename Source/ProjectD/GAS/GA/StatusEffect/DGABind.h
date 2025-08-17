// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DGAStatusAbility.h"
#include "DGABind.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTD_API UDGABind : public UDGAStatusAbility
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly, meta=(AllowPrivateAccess=true))
	TSubclassOf<UGameplayEffect> Effect;
	
public:
	UDGABind();
	void PostActivateAbility(FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	                         FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData);
};
