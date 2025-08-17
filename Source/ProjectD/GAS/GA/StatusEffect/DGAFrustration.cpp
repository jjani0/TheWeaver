// Fill out your copyright notice in the Description page of Project Settings.


#include "DGAFrustration.h"
#include "DTags.h"
UDGAFrustration::UDGAFrustration()
{
	InitTag(DTAG_DEBUFF_FRUSTRATION);
}

void UDGAFrustration::PostActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::PostActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(Effect, EffectLevel);
	// 데이터 추가.
	ActiveEffectOnlyOne(Effect, SpecHandle);
	
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
