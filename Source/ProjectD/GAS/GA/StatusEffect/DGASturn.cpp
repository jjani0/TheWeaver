// Fill out your copyright notice in the Description page of Project Settings.


#include "DGASturn.h"
#include "DTags.h"
UDGASturn::UDGASturn()
{
	InitTag(DTAG_DEBUFF_STURN);
}

void UDGASturn::PostActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::PostActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(Effect, EffectLevel);
	// 데이터 추가.
	ActiveEffectOnlyOne(Effect, SpecHandle);
	
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
